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
}
VM_BASE = 0x20000000
KERNEL_VERSION = b"nextstep-run: emulated Mach kernel"


class MachError(Exception):
    """A request with a wrong format."""


class Mach:
    """The Mach state of one emulated task."""

    def __init__(self, machine):
        """Make the state for machine (a nextstep-run.py Machine)."""
        self.m = machine
        self.uc = machine.uc
        self.end = machine.end
        self.page = 0x2000 if machine.m68k else 0x1000
        self.next_vm = VM_BASE
        self.regions = {}
        self.ports = {TASK: 3, THREAD: 3, HOST: 1, HOST_PRIV: 1, REPLY: 3, BOOTSTRAP: 1}
        self.next_port = 100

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
            return THREAD
        if num in (11, 26):    # thread_reply, mach_reply_port
            return REPLY
        if num in (29, 55):    # mach_host_self, host_self
            return HOST
        if num == 56:          # host_priv_self
            return HOST_PRIV
        if num in (59, 60):    # swtch_pri, swtch
            return 0
        if num == 61:          # thread_switch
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

    # Memory.
    def allocate(self, size, addr=None):
        """Map size bytes (rounded to pages) at addr or at a free address."""
        size = (size + self.page - 1) & ~(self.page - 1)
        if addr is None:
            addr = self.next_vm
            self.next_vm += size + self.page
        self.uc.mem_map(addr, size)
        self.regions[addr] = size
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
            if self.regions.get(addr) is None:
                return KERN_INVALID_ADDRESS, b""
            self.uc.mem_unmap(addr, self.regions.pop(addr))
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
        if mid == 2065:  # thread_get_state: 4 words that thread_set_state stored
            state = getattr(self, "state", [0, 0, 0, 0])
            return KERN_SUCCESS, self.long_type(MSG_TYPE_INTEGER_32, 32, len(state), 1) + \
                struct.pack(e + f"{len(state)}i", *state)
        if mid == 2066:  # thread_set_state
            self.state = v[1]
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
        return MIG_BAD_ID, b""


PORT_NULL = 0
