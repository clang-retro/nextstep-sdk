# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The Mach traps and a few Mach kernel calls (MIG messages), for
nextstep-run.py.

The traps return ports with fixed names. msg_rpc_trap reads the request
in the Mach 2.5 message format, examines each type descriptor and writes
the reply. Only the calls that the tests use are known. Each other call
gets the reply MIG_BAD_ID.

A request that does not have the expected format stops the program with
an error, so that the tests find a wrong message layout.
"""

import struct
import sys

# Port names of this emulated task.
TASK, THREAD, HOST, HOST_PRIV, REPLY, BOOTSTRAP = 1, 2, 3, 4, 5, 6

MSG_TYPE_BOOLEAN = 0
MSG_TYPE_INTEGER_32 = 2
MSG_TYPE_PORT_ALL = 5
MSG_TYPE_PORT = 6
MSG_TYPE_BYTE = 9
MSG_TYPE_STRING = 12
MSG_TYPE_RPC = 0x100
MIG_BAD_ID = -303
KERN_SUCCESS = 0
KERN_INVALID_ADDRESS = 1
KERN_INVALID_ARGUMENT = 4

# For each known request: the items that the request must have, as
# (type name, size in bits, number or None, inline, long form). The first
# argument is the remote port of the header.
INT = (MSG_TYPE_INTEGER_32, 32, 1, 1, 0)
BOOL = (MSG_TYPE_BOOLEAN, 32, 1, 1, 0)
PORT = (MSG_TYPE_PORT, 32, 1, 1, 0)
OOL_BYTES = (MSG_TYPE_BYTE, 8, None, 0, 1)
LONG_INTS = (MSG_TYPE_INTEGER_32, 32, None, 1, 1)
STR80 = (MSG_TYPE_STRING, 640, 1, 1, 1)     # netname_name_t
STR128 = (MSG_TYPE_STRING, 1024, 1, 1, 1)   # name_t of the bootstrap server
REQUESTS = {
    2021: [INT, INT, BOOL],          # vm_allocate
    2023: [INT, INT],                # vm_deallocate
    2024: [INT, INT, BOOL, INT],     # vm_protect
    2026: [INT, INT],                # vm_read
    2027: [INT, OOL_BYTES],          # vm_write
    2028: [INT, INT, INT],           # vm_copy
    2030: [],                        # vm_statistics
    2035: [],                        # unix_pid
    2058: [INT],                     # task_get_special_port
    2060: [INT],                     # task_info
    2065: [INT],                     # thread_get_state
    2066: [INT, LONG_INTS],          # thread_set_state
    2011: [],                        # task_threads
    2074: [INT],                     # port_type
    2076: [],                        # port_allocate
    2077: [INT],                     # port_deallocate
    2087: [(MSG_TYPE_PORT_ALL, 32, 1, 1, 0), INT],  # port_insert_receive
    2601: [INT],                     # host_info
    2618: [],                        # host_kernel_version
    2622: [INT, BOOL],               # processor_set_max_priority
    2016: [],                        # thread_terminate
    2061: [],                        # thread_create
    2063: [],                        # thread_resume
    2619: [INT, BOOL],               # thread_priority
    1040: [STR80, PORT, PORT],       # netname_check_in
    1041: [STR80, STR80],            # netname_look_up
    1042: [STR80, PORT],             # netname_check_out
    1043: [],                        # netname_version
    402: [STR128],                   # bootstrap_check_in
    403: [STR128, PORT],             # bootstrap_register
    404: [STR128],                   # bootstrap_look_up
    405: [(MSG_TYPE_STRING, 1024, None, 0, 1)],  # bootstrap_look_up_array
    407: [STR128],                   # bootstrap_status
    408: [],                         # bootstrap_info
    409: [PORT],                     # bootstrap_subset
    410: [STR128],                   # bootstrap_create_service
}
VM_BASE = 0x20000000
KERNEL_VERSION = b"nextstep-run: emulated Mach kernel"


def _i386_regs():
    """Return the unicorn registers in the order of i386_thread_state_t
    (the eight general registers, then eflags and eip)."""
    from unicorn import x86_const as X
    return [X.UC_X86_REG_EAX, X.UC_X86_REG_EBX, X.UC_X86_REG_ECX, X.UC_X86_REG_EDX,
            X.UC_X86_REG_EDI, X.UC_X86_REG_ESI, X.UC_X86_REG_EBP, X.UC_X86_REG_ESP,
            X.UC_X86_REG_EFLAGS, X.UC_X86_REG_EIP]


class MachError(Exception):
    """A request with a wrong format."""


class Mach:
    """The Mach state of one emulated task."""

    def __init__(self, machine):
        """Make the state for machine (a nextstep-run.py Machine)."""
        self.m = machine
        self.I386_REGS = _i386_regs()
        self.uc = machine.uc
        self.end = machine.end
        self.page = 0x2000 if machine.m68k else 0x1000
        self.next_vm = VM_BASE
        self.pages = set()  # the pages that vm_allocate mapped
        self.ports = {TASK: 3, THREAD: 3, HOST: 1, HOST_PRIV: 1, REPLY: 3, BOOTSTRAP: 1}
        self.next_port = 100
        # The threads: port -> {"run": runnable, "ctx": saved registers,
        # "regs": (flavor, words) from thread_set_state before the start}.
        self.threads = {THREAD: {"run": True, "ctx": None, "regs": None}}
        self.current = THREAD
        self.switch = False
        # The bootstrap server: name -> [port, active]. The name server:
        # name -> (port, signature).
        self.services = {}
        self.netnames = {}

    # Type descriptors.
    def pack_type(self, name, size, number, inline=1, longform=0):
        """Return the bytes of a short type descriptor."""
        if self.end == ">":
            w = (name << 24) | (size << 16) | (number << 4) | (inline << 3) | (longform << 2)
        else:
            w = name | (size << 8) | (number << 16) | (inline << 28) | (longform << 29)
        return struct.pack(self.end + "I", w)

    def unpack_type(self, w):
        """Return (name, size, number, inline, longform) of a descriptor word."""
        if self.end == ">":
            return (w >> 24, (w >> 16) & 0xFF, (w >> 4) & 0xFFF, (w >> 3) & 1, (w >> 2) & 1)
        return (w & 0xFF, (w >> 8) & 0xFF, (w >> 16) & 0xFFF, (w >> 28) & 1, (w >> 29) & 1)

    def long_type(self, name, size, number, inline):
        """Return the bytes of a long type descriptor."""
        return self.pack_type(0, 0, 0, inline, 1) + struct.pack(self.end + "HHI", name, size, number)

    def item_int(self, value, name=MSG_TYPE_INTEGER_32):
        """Return a short item with one 32-bit value."""
        return self.pack_type(name, 32, 1) + struct.pack(self.end + "i", value)

    # Traps.
    def trap(self, num, a):
        """Do Mach trap num with arguments a; return the result."""
        if num in (10, 28):    # task_self, mach_task_self
            return TASK
        if num in (13, 27):    # thread_self, mach_thread_self
            return self.current
        if num in (11, 26):    # thread_reply, mach_reply_port
            return REPLY
        if num in (29, 55):    # mach_host_self, host_self
            return HOST
        if num == 56:          # host_priv_self
            return HOST_PRIV
        if num in (59, 60):    # swtch_pri, swtch
            self.switch = True
            return 0
        if num == 61:          # thread_switch
            self.switch = True
            return KERN_SUCCESS
        if num == 22:          # msg_rpc_trap
            return self.rpc(*a[:4])
        print(f"nextstep-run: Mach trap {num} is not known", file=sys.stderr)
        return KERN_INVALID_ARGUMENT

    def word(self, addr):
        """Read one word in the program's byte order."""
        return struct.unpack(self.end + "I", self.uc.mem_read(addr, 4))[0]

    def rpc(self, hdr, option, send_size, rcv_size):
        """Do msg_rpc_trap: check the request at hdr and write the reply."""
        raw = bytes(self.uc.mem_read(hdr, 24))
        # msg_simple is the last byte of the first word in both byte orders.
        simple = raw[3]
        size, mtype, local, remote, mid = struct.unpack(self.end + "iiiii", raw[4:24])
        if size != send_size or size < 24:
            raise MachError(f"request {mid}: size {size}, send size {send_size}")
        if mtype != MSG_TYPE_RPC:
            raise MachError(f"request {mid}: msg_type {mtype:#x}")
        if local != REPLY:
            raise MachError(f"request {mid}: reply port {local}")
        items = self.parse(hdr, size, mid)
        complex_ = any(i[0] in (MSG_TYPE_PORT, MSG_TYPE_PORT_ALL) or not i[3] for i in items)
        if simple != (0 if complex_ else 1):
            raise MachError(f"request {mid}: msg_simple {simple}")
        if mid in REQUESTS:
            want = REQUESTS[mid]
            got = [(i[0], i[1], i[2] if w[2] is not None else None, i[3], i[4])
                   for i, w in zip(items, want)]
            if len(items) != len(want) or got != want:
                raise MachError(f"request {mid}: items {items}, expected {want}")
            code, body = self.call(mid, remote, [i[5] for i in items])
        else:
            code, body = MIG_BAD_ID, b""
        reply = self.item_int(code) + (body if code == KERN_SUCCESS else b"")
        total = 24 + len(reply)
        if total > rcv_size:
            raise MachError(f"reply {mid + 100}: {total} bytes, receive size {rcv_size}")
        complex_reply = 0 if code != KERN_SUCCESS else int(getattr(self, "reply_complex", 0))
        head = bytes([0, 0, 0, 0 if complex_reply else 1])
        head += struct.pack(self.end + "iiiii", total, mtype, PORT_NULL, local, mid + 100)
        self.uc.mem_write(hdr, head + reply)
        self.reply_complex = 0
        return 0

    def parse(self, hdr, size, mid):
        """Return the items of a request: (name, size, number, inline,
        longform, values or address)."""
        items = []
        pos = 24
        while pos < size:
            (name, bits, number, inline, longform) = self.unpack_type(self.word(hdr + pos))
            pos += 4
            if longform:
                name, bits, number = struct.unpack(self.end + "HHI",
                                                   self.uc.mem_read(hdr + pos, 8))
                pos += 8
            if inline:
                nbytes = (bits * number // 8 + 3) & ~3
                data = bytes(self.uc.mem_read(hdr + pos, nbytes))
                if bits == 32:
                    value = list(struct.unpack(self.end + f"{number}i", data[:4 * number]))
                else:
                    value = data
                pos += nbytes
            else:
                value = (self.word(hdr + pos), number)
                pos += 4
            items.append((name, bits, number, inline, longform, value))
        if pos != size:
            raise MachError(f"request {mid}: items end at {pos}, size {size}")
        return items

    # Threads.
    I386_REGS = None

    def maybe_switch(self):
        """After a trap: give the processor to the next runnable thread if
        the trap asked for it."""
        if not self.switch:
            return
        self.switch = False
        order = sorted(self.threads)
        i = order.index(self.current)
        nxt = None
        for p in order[i + 1:] + order[:i]:
            if self.threads[p]["run"]:
                nxt = p
                break
        cur = self.threads[self.current]
        if nxt is None:
            if cur.get("dead"):
                raise MachError("the last thread stopped")
            return
        if cur.get("dead"):
            del self.threads[self.current]
        else:
            cur["ctx"] = self.uc.context_save()
        t = self.threads[nxt]
        self.current = nxt
        if t["ctx"] is not None:
            self.uc.context_restore(t["ctx"])
            return
        flavor, words = t["regs"]
        words = [w & 0xFFFFFFFF for w in words]
        if self.m.m68k:
            from unicorn import m68k_const as M
            regs = [getattr(M, f"UC_M68K_REG_D{i}") for i in range(8)] + \
                [getattr(M, f"UC_M68K_REG_A{i}") for i in range(8)]
            for r, w in zip(regs, words[:16]):
                self.uc.reg_write(r, w)
            self.uc.reg_write(M.UC_M68K_REG_PC, words[17])
        else:
            for r, w in zip(self.I386_REGS[:8], words[:8]):
                self.uc.reg_write(r, w)
            from unicorn import x86_const as X
            self.uc.reg_write(X.UC_X86_REG_EIP, words[10])

    # Memory.
    def allocate(self, size, addr=None):
        """Map size bytes (rounded to pages) at addr or at a free address."""
        size = (size + self.page - 1) & ~(self.page - 1)
        if addr is None:
            addr = self.next_vm
            self.next_vm += size + self.page
        self.uc.mem_map(addr, size)
        self.pages.update(range(addr, addr + size, self.page))
        return addr

    def ool(self, data):
        """Put data in new memory and return its address (for a reply)."""
        addr = self.allocate(max(len(data), 1))
        self.uc.mem_write(addr, data)
        self.reply_complex = 1
        return addr

    def call(self, mid, target, v):
        """Do request mid for port target with the values v. Return the
        return code and the bytes of the results."""
        e = self.end
        if mid == 2021:  # vm_allocate
            addr, size, anywhere = v[0][0] & 0xFFFFFFFF, v[1][0], v[2][0]
            if size <= 0:
                return KERN_INVALID_ARGUMENT, b""
            addr = self.allocate(size, None if anywhere else addr)
            return KERN_SUCCESS, self.item_int(addr)
        if mid == 2023:  # vm_deallocate
            addr, size = v[0][0] & 0xFFFFFFFF, v[1][0]
            size = (size + self.page - 1) & ~(self.page - 1)
            pages = range(addr, addr + size, self.page)
            if addr % self.page or not size or any(p not in self.pages for p in pages):
                return KERN_INVALID_ADDRESS, b""
            self.uc.mem_unmap(addr, size)
            self.pages.difference_update(pages)
            return KERN_SUCCESS, b""
        if mid == 2024:  # vm_protect
            return KERN_SUCCESS, b""
        if mid == 2026:  # vm_read
            addr, size = v[0][0] & 0xFFFFFFFF, v[1][0]
            data = bytes(self.uc.mem_read(addr, size))
            return KERN_SUCCESS, self.long_type(MSG_TYPE_BYTE, 8, size, 0) + struct.pack(
                e + "I", self.ool(data))
        if mid == 2027:  # vm_write
            addr = v[0][0] & 0xFFFFFFFF
            src, count = v[1]
            self.uc.mem_write(addr, bytes(self.uc.mem_read(src, count)))
            return KERN_SUCCESS, b""
        if mid == 2028:  # vm_copy
            src, size, dst = (x[0] & 0xFFFFFFFF for x in v)
            self.uc.mem_write(dst, bytes(self.uc.mem_read(src, size)))
            return KERN_SUCCESS, b""
        if mid == 2030:  # vm_statistics
            stats = [self.page, 1000, 200, 100, 50, 0, 0, 0, 0, 0, 0, 0, 0]
            return KERN_SUCCESS, self.pack_type(MSG_TYPE_INTEGER_32, 32, 13) + struct.pack(
                e + "13i", *stats)
        if mid == 2035:  # unix_pid
            return KERN_SUCCESS, self.item_int(1234)
        if mid == 2058:  # task_get_special_port
            which = v[0][0]
            port = {1: TASK, 4: BOOTSTRAP}.get(which, 0)
            self.reply_complex = 1
            return KERN_SUCCESS, self.item_int(port, MSG_TYPE_PORT)
        if mid == 2060:  # task_info: TASK_BASIC_INFO
            if v[0][0] != 1:
                return KERN_INVALID_ARGUMENT, b""
            info = [0, 12, 0x100000, 0x80000, 1, 500000, 0, 250000]
            return KERN_SUCCESS, self.long_type(MSG_TYPE_INTEGER_32, 32, 8, 1) + struct.pack(
                e + "8i", *info)
        if mid == 2011:  # task_threads
            return KERN_SUCCESS, self.long_type(MSG_TYPE_PORT, 32, 1, 0) + struct.pack(
                e + "I", self.ool(struct.pack(e + "I", THREAD)))
        if mid == 2065 and not self.m.m68k and v[0][0] == -1:
            # thread_get_state(i386_THREAD_STATE) of this thread
            r = [self.uc.reg_read(x) for x in self.I386_REGS]
            state = r[:8] + [0x17, r[8], r[9], 0xF, 0x17, 0x17, 0x17, 0x17]
            return KERN_SUCCESS, self.long_type(MSG_TYPE_INTEGER_32, 32, 16, 1) + \
                struct.pack(e + "16I", *state)
        if mid == 2065:  # thread_get_state: the words that thread_set_state stored
            state = getattr(self, "state", [0, 0, 0, 0])
            return KERN_SUCCESS, self.long_type(MSG_TYPE_INTEGER_32, 32, len(state), 1) + \
                struct.pack(e + f"{len(state)}i", *state)
        if mid == 2066:  # thread_set_state
            if target == self.current:
                self.state = v[1]
            elif target in self.threads:
                self.threads[target]["regs"] = (v[0][0], v[1])
            else:
                return 16, b""  # KERN_INVALID_TASK
            return KERN_SUCCESS, b""
        if mid == 2061:  # thread_create
            self.next_port += 1
            self.threads[self.next_port] = {"run": False, "ctx": None, "regs": None}
            self.reply_complex = 1
            return KERN_SUCCESS, self.item_int(self.next_port, MSG_TYPE_PORT)
        if mid == 2063:  # thread_resume
            if target not in self.threads:
                return 16, b""
            self.threads[target]["run"] = True
            return KERN_SUCCESS, b""
        if mid == 2016:  # thread_terminate
            if target not in self.threads:
                return 16, b""
            if target == self.current:
                self.threads[target]["run"] = False
                self.threads[target]["dead"] = True
                self.switch = True
            else:
                del self.threads[target]
            return KERN_SUCCESS, b""
        if mid == 2619:  # thread_priority
            return KERN_SUCCESS, b""
        if mid == 2074:  # port_type
            t = self.ports.get(v[0][0])
            if t is None:
                return 15, b""  # KERN_INVALID_NAME
            return KERN_SUCCESS, self.item_int(t)
        if mid == 2076:  # port_allocate
            self.next_port += 1
            self.ports[self.next_port] = 7
            return KERN_SUCCESS, self.item_int(self.next_port)
        if mid == 2077:  # port_deallocate
            if self.ports.pop(v[0][0], None) is None:
                return 15, b""
            return KERN_SUCCESS, b""
        if mid == 2087:  # port_insert_receive
            self.ports[v[1][0]] = 7
            return KERN_SUCCESS, b""
        if mid == 2601:  # host_info: HOST_BASIC_INFO
            if v[0][0] != 1:
                return KERN_INVALID_ARGUMENT, b""
            cpu = (6, 1) if self.m.m68k else (7, 3)
            info = [1, 1, 16 << 20, cpu[0], cpu[1]]
            return KERN_SUCCESS, self.long_type(MSG_TYPE_INTEGER_32, 32, 5, 1) + struct.pack(
                e + "5i", *info)
        if mid == 2618:  # host_kernel_version
            data = KERNEL_VERSION.ljust(512, b"\0")
            return KERN_SUCCESS, self.long_type(MSG_TYPE_STRING, 4096, 1, 1) + data
        if mid == 2622:  # processor_set_max_priority
            return KERN_SUCCESS, b""
        if 1040 <= mid <= 1043:
            return self.netname(mid, v)
        if 402 <= mid <= 410:
            return self.bootstrap(mid, v)
        return MIG_BAD_ID, b""

    @staticmethod
    def cstr(data):
        """Return the text of a string item."""
        return data.split(b"\0", 1)[0].decode("latin-1")

    def new_port(self):
        """Allocate a port name with all the rights."""
        self.next_port += 1
        self.ports[self.next_port] = 7
        return self.next_port

    def reply_port(self, port):
        """Return a reply item with one port."""
        self.reply_complex = 1
        return self.item_int(port, MSG_TYPE_PORT)

    def netname(self, mid, v):
        """Do a request of the network name service (one local host)."""
        if mid == 1043:  # netname_version
            return KERN_SUCCESS, self.long_type(MSG_TYPE_STRING, 640, 1, 1) + \
                b"nextstep-run".ljust(80, b"\0")
        name = self.cstr(v[0])
        if mid == 1040:  # netname_check_in
            old = self.netnames.get(name)
            if old is not None and old[1] != v[1][0]:
                return 1000, b""  # NETNAME_NOT_YOURS
            self.netnames[name] = (v[2][0], v[1][0])
            return KERN_SUCCESS, b""
        if mid == 1041:  # netname_look_up: the host name is in v[0]
            if name not in ("", "*", "localhost"):
                return 1003, b""  # NETNAME_HOST_NOT_FOUND
            entry = self.netnames.get(self.cstr(v[1]))
            if entry is None:
                return 1001, b""  # NETNAME_NOT_CHECKED_IN
            return KERN_SUCCESS, self.reply_port(entry[0])
        entry = self.netnames.get(name)  # netname_check_out
        if entry is None:
            return 1001, b""
        if entry[1] != v[1][0]:
            return 1000, b""
        del self.netnames[name]
        return KERN_SUCCESS, b""

    def bootstrap(self, mid, v):
        """Do a request of the bootstrap server."""
        e = self.end
        if mid == 408:  # bootstrap_info
            names = b"".join(n.encode().ljust(128, b"\0") for n in self.services)
            servers = b"".join(b"nextstep-run".ljust(128, b"\0") for n in self.services)
            active = struct.pack(e + f"{len(self.services)}i",
                                 *[int(x[1]) for x in self.services.values()])
            n = len(self.services)
            return KERN_SUCCESS, (
                self.long_type(MSG_TYPE_STRING, 1024, n, 0) + struct.pack(e + "I", self.ool(names))
                + self.long_type(MSG_TYPE_STRING, 1024, n, 0)
                + struct.pack(e + "I", self.ool(servers))
                + self.long_type(MSG_TYPE_BOOLEAN, 32, n, 0)
                + struct.pack(e + "I", self.ool(active)))
        if mid == 409:  # bootstrap_subset
            return KERN_SUCCESS, self.reply_port(self.new_port())
        if mid == 405:  # bootstrap_look_up_array
            addr, n = v[0]
            data = bytes(self.uc.mem_read(addr, 128 * n))
            ports = [self.services.get(self.cstr(data[128 * i:128 * i + 128]), [0])[0]
                     for i in range(n)]
            return KERN_SUCCESS, (
                self.long_type(MSG_TYPE_PORT, 32, n, 0)
                + struct.pack(e + "I", self.ool(struct.pack(e + f"{n}i", *ports)))
                + self.item_int(int(all(ports)), MSG_TYPE_BOOLEAN))
        name = self.cstr(v[0])
        svc = self.services.get(name)
        if mid == 403:  # bootstrap_register
            if svc is not None and svc[1]:
                return 1101, b""  # BOOTSTRAP_NAME_IN_USE
            self.services[name] = [v[1][0], True]
            return KERN_SUCCESS, b""
        if mid == 410:  # bootstrap_create_service
            if svc is not None:
                return 1101, b""
            self.services[name] = [self.new_port(), False]
            return KERN_SUCCESS, self.reply_port(self.services[name][0])
        if svc is None:
            return 1102, b""  # BOOTSTRAP_UNKNOWN_SERVICE
        if mid == 402:  # bootstrap_check_in
            if svc[1]:
                return 1103, b""  # BOOTSTRAP_SERVICE_ACTIVE
            svc[1] = True
            return KERN_SUCCESS, self.reply_port(svc[0])
        if mid == 404:  # bootstrap_look_up
            return KERN_SUCCESS, self.reply_port(svc[0])
        return KERN_SUCCESS, self.item_int(int(svc[1]), MSG_TYPE_BOOLEAN)  # bootstrap_status


PORT_NULL = 0
