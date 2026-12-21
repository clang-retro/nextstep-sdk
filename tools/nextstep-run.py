#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Run a static NeXTSTEP command-line program (68k or i386 Mach-O) on the
host, for tests.

The CPU is emulated with Unicorn. The program's 4.3BSD system calls (trap
#4 on the 68k, lcall $0x2b,$0 on the i386) are done by this script with the
host's own calls. Only the calls that the SDK's C library makes are
known. The Mach traps (trap #3, lcall $0x33,$0) and some Mach kernel calls
are done by nextstep_mach.py. NeXT's shared libraries are not known.

Usage: nextstep-run.py PROGRAM [ARG...]
The exit status is the program's.
"""

import errno
import fcntl
import os
import select
import struct
import sys
import time

import unicorn
import nextstep_mach
from unicorn import m68k_const as M
from unicorn import x86_const as X

MH_MAGIC = 0xFEEDFACE
CPU_TYPE_MC680X0 = 6
CPU_TYPE_I386 = 7
LC_SEGMENT = 1
LC_UNIXTHREAD = 5
# Unicorn maps memory in 4 KB pages. (NeXTSTEP's pages are 8 KB on the 68k
# and 4 KB on the i386; ld_classic aligns the segments to them.)
PAGE = 0x1000
# lcall $0x2b,$0: the i386 BSD system call.
LCALL = bytes([0x9A, 0, 0, 0, 0, 0x2B, 0])
# lcall $0x33,$0: the i386 Mach trap.
LCALL_MACH = bytes([0x9A, 0, 0, 0, 0, 0x33, 0])
TRACE = bool(os.environ.get("NEXTSTEP_RUN_TRACE"))
STACK_TOP = 0x04000000
STACK_SIZE = 0x00100000


# Host error numbers that differ from NeXTSTEP's (NEXTSTEP 3.3's
# <errno.h>). The first 34 are the same everywhere.
BSD_ERRNO = {
    errno.EAGAIN: 35, errno.EINPROGRESS: 36, errno.ENOTSOCK: 38,
    errno.EOPNOTSUPP: 45, errno.ETIMEDOUT: 60, errno.ELOOP: 62,
    errno.ENAMETOOLONG: 63, errno.ENOTEMPTY: 66, errno.EDEADLK: 78,
    errno.ENOLCK: 79, errno.ENOSYS: 87,
}


class Exit(Exception):
    """Raised when the program calls exit."""

    def __init__(self, status):
        """Keep the exit status."""
        super().__init__(status)
        self.status = status


# open() of this path gives an emulated terminal, for tests of the
# terminal calls.
FAKE_TTY = "/dev/nextstep-run-tty"


def FAKE_TERMIOS(end):
    """Return the kernel termios of a new emulated terminal: BRKINT,
    ICRNL, IXON; OPOST, ONLCR; CS8, CREAD, HUPCL; ECHOE, ECHOK, ECHO,
    ICANON, ISIG, IEXTEN; the usual control characters; 9600 baud."""
    cc = bytes([4, 0xFF, 0x7F, 0x15, 3, 0x1C, 0x1A, 0x11, 0x13, 1, 0, 0x17,
                0x12, 0x16, 0x0F, 0x19, 0xFF])
    return struct.pack(end + "4I", 0x302, 0x3, 0x4B00, 0xEE) + cc + bytes([13, 13, 0])


class SigReturn(Exception):
    """Raised by sigreturn: the registers are already set."""


# Signals whose default action does nothing: SIGURG, SIGCONT, SIGCHLD,
# SIGIO, SIGWINCH. The stop signals (SIGSTOP, SIGTSTP, SIGTTIN, SIGTTOU)
# also do nothing here.
SIG_DEFAULT_IGNORE = {16, 19, 20, 23, 28, 17, 18, 21, 22}
# SIGKILL and SIGSTOP cannot be caught or blocked.
SIG_CANTMASK = (1 << 8) | (1 << 16)


class Machine:
    """One emulated NeXTSTEP process."""

    def __init__(self, path, argv):
        """Load the program and make its stack with argv and the environment."""
        with open(path, "rb") as f:
            self.image = f.read()
        magic_be = struct.unpack_from(">I", self.image)[0]
        magic_le = struct.unpack_from("<I", self.image)[0]
        if magic_be == MH_MAGIC:
            self.end = ">"
        elif magic_le == MH_MAGIC:
            self.end = "<"
        else:
            raise SystemExit(f"{path}: not a 32-bit Mach-O file")
        (_, cputype, _, filetype, ncmds, _, _) = struct.unpack_from(
            self.end + "7I", self.image)
        if filetype != 2:
            raise SystemExit(f"{path}: not an executable (MH_EXECUTE)")
        self.m68k = cputype == CPU_TYPE_MC680X0
        if not self.m68k and cputype != CPU_TYPE_I386:
            raise SystemExit(f"{path}: CPU type {cputype} is not 68k or i386")
        if self.m68k:
            self.uc = unicorn.Uc(unicorn.UC_ARCH_M68K, unicorn.UC_MODE_BIG_ENDIAN)
            self.uc.ctl_set_cpu_model(M.UC_CPU_M68K_M68040)
        else:
            self.uc = unicorn.Uc(unicorn.UC_ARCH_X86, unicorn.UC_MODE_32)
        self.entry = None
        self.load(ncmds)
        self.setup_stack([path] + argv)
        self.fds = {0: 0, 1: 1, 2: 2}
        self.fake_ttys = {}  # descriptor: [termios bytes, pgrp, window size bytes]
        self.rlimits = {r: (0x7FFFFFFF, 0x7FFFFFFF) for r in range(6)}  # 4.3BSD limits
        self.sigvecs = [(0, 0, 0)] * 32  # handler, mask, flags
        self.sigmask = 0       # bit n - 1 blocks signal n
        self.sigpending = 0
        self.pause_mask = None  # the mask to restore after sigpause
        self.mach = nextstep_mach.Mach(self)
        self.uc.hook_add(unicorn.UC_HOOK_INTR, self.on_interrupt)
        if not self.m68k:
            # Unicorn does not always raise an exception for the far call
            # (it has no descriptor tables), so catch each one before it runs.
            for addr in self.lcalls:
                self.uc.hook_add(unicorn.UC_HOOK_CODE, self.on_lcall,
                                 begin=addr, end=addr)

    def load(self, ncmds):
        """Map the segments, find the entry point and the i386 system calls."""
        self.lcalls = []
        off = 28
        for _ in range(ncmds):
            cmd, size = struct.unpack_from(self.end + "2I", self.image, off)
            if cmd == LC_SEGMENT:
                (vmaddr, vmsize, fileoff, filesize) = struct.unpack_from(
                    self.end + "4I", self.image, off + 24)
                # __PAGEZERO, at address 0, stays unmapped.
                if vmsize and vmaddr != 0:
                    start = vmaddr & ~(PAGE - 1)
                    stop = (vmaddr + vmsize + PAGE - 1) & ~(PAGE - 1)
                    self.uc.mem_map(start, stop - start)
                    data = self.image[fileoff:fileoff + filesize]
                    self.uc.mem_write(vmaddr, data)
                    for pattern in (LCALL, LCALL_MACH):
                        i = data.find(pattern)
                        while i >= 0:
                            self.lcalls.append(vmaddr + i)
                            i = data.find(pattern, i + 1)
            elif cmd == LC_UNIXTHREAD:
                state = off + 16
                if self.m68k:
                    # struct m68k_thread_state_regs: d0-d7, a0-a7, pad, sr, pc
                    self.entry = struct.unpack_from(">I", self.image, state + 68)[0]
                else:
                    # struct i386_thread_state: eax ... eflags, eip
                    self.entry = struct.unpack_from("<I", self.image, state + 40)[0]
            off += size
        if self.entry is None:
            raise SystemExit("no LC_UNIXTHREAD")

    def setup_stack(self, args):
        """Put argc, argv and envp on the stack, as the kernel does."""
        self.uc.mem_map(STACK_TOP - STACK_SIZE, STACK_SIZE)
        env = [f"{k}={v}" for k, v in os.environ.items()]
        strings = b""
        ptrs = []
        base = STACK_TOP - 0x10000
        for s in args + env:
            ptrs.append(base + len(strings))
            strings += s.encode() + b"\0"
        self.uc.mem_write(base, strings)
        words = [len(args)] + ptrs[:len(args)] + [0] + ptrs[len(args):] + [0]
        sp = (base - 4 * len(words) - 64) & ~15
        self.uc.mem_write(sp, struct.pack(self.end + f"{len(words)}I", *words))
        self.sp = sp

    def run(self):
        """Run the program; return its exit status."""
        if self.m68k:
            # User mode first, so that a7 is the user stack pointer.
            self.uc.reg_write(M.UC_M68K_REG_SR, 0x0000)
            self.uc.reg_write(M.UC_M68K_REG_A7, self.sp)
        else:
            self.uc.reg_write(X.UC_X86_REG_ESP, self.sp)
            # The kernel starts each process with the FPU state of
            # fninit: 64-bit precision, round to nearest, all exceptions
            # masked. The unicorn default (0) is 24-bit precision.
            self.uc.reg_write(X.UC_X86_REG_FPCW, 0x037F)
        try:
            self.uc.emu_start(self.entry, 0xFFFFFFFF)
        except Exit as e:
            return e.status
        except unicorn.UcError as e:
            pc = self.uc.reg_read(M.UC_M68K_REG_PC if self.m68k else X.UC_X86_REG_EIP)
            print(f"nextstep-run: {e} at pc 0x{pc:08x}", file=sys.stderr)
            return 139
        if self.status is not None:
            return self.status
        return 0

    status = None

    # Memory helpers.
    def word(self, addr):
        """Read a 32-bit word in the program's byte order."""
        return struct.unpack(self.end + "I", self.uc.mem_read(addr, 4))[0]

    def cstr(self, addr):
        """Read a null-terminated string from emulated memory."""
        out = b""
        while True:
            chunk = bytes(self.uc.mem_read(addr, 64))
            i = chunk.find(b"\0")
            if i >= 0:
                return (out + chunk[:i]).decode("latin-1")
            out += chunk
            addr += 64

    def on_lcall(self, uc, addr, size, _):
        """Do the i386 system call (lcall $0x2b,$0) or Mach trap
        (lcall $0x33,$0) at addr."""
        if bytes(uc.mem_read(addr, 7)) == LCALL_MACH:
            sp = uc.reg_read(X.UC_X86_REG_ESP)
            num = -uc.reg_read(X.UC_X86_REG_EAX) & 0xFFFFFFFF
            if num > 0x7FFFFFFF:
                num -= 1 << 32
            args = [self.word(sp + 4 + 4 * i) for i in range(7)]
            result = self.mach_trap(abs(num), args)
            if result is not None:
                uc.reg_write(X.UC_X86_REG_EAX, result & 0xFFFFFFFF)
                uc.reg_write(X.UC_X86_REG_EIP, addr + 7)
                self.switch_thread()
            return
        self.on_interrupt(uc, 13, None)

    def switch_thread(self):
        """Run another emulated thread if the last Mach trap asked for it."""
        try:
            self.mach.maybe_switch()
        except nextstep_mach.MachError as e:
            print(f"nextstep-run: {e}", file=sys.stderr)
            self.status = 134
            self.uc.emu_stop()

    def mach_trap(self, num, args):
        """Do Mach trap num; return its result, or None if the program
        must stop."""
        if TRACE:
            print(f"nextstep-run: Mach trap {num} {[hex(x) for x in args]}", file=sys.stderr)
        try:
            return self.mach.trap(num, args)
        except nextstep_mach.MachError as e:
            print(f"nextstep-run: {e}", file=sys.stderr)
            self.status = 134
            self.uc.emu_stop()
            return None

    def on_interrupt(self, uc, intno, _):
        """Do a system call, or stop on any other exception."""
        if self.m68k and intno == 35:  # trap #3: a Mach trap
            num = uc.reg_read(M.UC_M68K_REG_D0)
            if num > 0x7FFFFFFF:
                num = (1 << 32) - num
            args = [uc.reg_read(r) for r in (M.UC_M68K_REG_D1, M.UC_M68K_REG_D2,
                                              M.UC_M68K_REG_D3, M.UC_M68K_REG_D4,
                                              M.UC_M68K_REG_D5, M.UC_M68K_REG_D6,
                                              M.UC_M68K_REG_D7)]
            result = self.mach_trap(num, args)
            if result is not None:
                pc = uc.reg_read(M.UC_M68K_REG_PC)
                if bytes(uc.mem_read(pc, 2)) == b"\x4e\x43":
                    uc.reg_write(M.UC_M68K_REG_PC, pc + 2)
                uc.reg_write(M.UC_M68K_REG_D0, result & 0xFFFFFFFF)
                self.switch_thread()
            return
        if self.m68k:
            if intno != 36:  # trap #4
                pc = uc.reg_read(M.UC_M68K_REG_PC)
                print(f"nextstep-run: 68k exception {intno} at 0x{pc:08x}", file=sys.stderr)
                self.status = 134
                uc.emu_stop()
                return
            num = uc.reg_read(M.UC_M68K_REG_D0)
            # The arguments are in d1 to d6.
            args = [uc.reg_read(r) for r in (M.UC_M68K_REG_D1, M.UC_M68K_REG_D2,
                                              M.UC_M68K_REG_D3, M.UC_M68K_REG_D4,
                                              M.UC_M68K_REG_D5, M.UC_M68K_REG_D6)]
        else:
            eip = uc.reg_read(X.UC_X86_REG_EIP)
            code = bytes(uc.mem_read(eip, 7))
            if code != LCALL:
                print(f"nextstep-run: x86 exception {intno} at 0x{eip:08x}", file=sys.stderr)
                self.status = 134
                uc.emu_stop()
                return
            sp = uc.reg_read(X.UC_X86_REG_ESP)
            num = uc.reg_read(X.UC_X86_REG_EAX)
            # The arguments are on the stack above a return address.
            args = [self.word(sp + 4 + 4 * i) for i in range(6)]
        second = None
        try:
            result = self.syscall(num, args)
            if isinstance(result, tuple):
                result, second = result
            err = False
        except OSError as e:
            result = e.errno if e.errno <= 34 else BSD_ERRNO.get(e.errno, 22)
            err = True
        except Exit as e:
            self.status = e.status
            uc.emu_stop()
            return
        except SigReturn:
            self.deliver_signals()
            return
        result &= 0xFFFFFFFF
        if self.m68k:
            # Unicorn stops with the pc at the trap instruction; the kernel
            # returns to the instruction after it.
            pc = uc.reg_read(M.UC_M68K_REG_PC)
            if bytes(uc.mem_read(pc, 2)) == b"\x4e\x44":
                uc.reg_write(M.UC_M68K_REG_PC, pc + 2)
            uc.reg_write(M.UC_M68K_REG_D0, result)
            if second is not None:
                uc.reg_write(M.UC_M68K_REG_D1, second & 0xFFFFFFFF)
            sr = uc.reg_read(M.UC_M68K_REG_SR)
            uc.reg_write(M.UC_M68K_REG_SR, (sr | 1) if err else (sr & ~1))
        else:
            uc.reg_write(X.UC_X86_REG_EAX, result)
            if second is not None:
                uc.reg_write(X.UC_X86_REG_EDX, second & 0xFFFFFFFF)
            fl = uc.reg_read(X.UC_X86_REG_EFLAGS)
            uc.reg_write(X.UC_X86_REG_EFLAGS, (fl | 1) if err else (fl & ~1))
            uc.reg_write(X.UC_X86_REG_EIP, eip + 7)
        self.switch_thread()
        self.deliver_signals()

    # Signals.
    def post_signal(self, sig):
        """Send signal sig to the program: do the default action now, or
        mark the signal as pending for its handler."""
        handler = self.sigvecs[sig][0]
        if handler == 1:  # SIG_IGN
            return
        if handler == 0:  # SIG_DFL
            if sig in SIG_DEFAULT_IGNORE:
                return
            raise Exit(128 + sig)
        self.sigpending |= 1 << (sig - 1)

    def deliver_signals(self):
        """Call the handler of the first pending signal that is not
        blocked, as the kernel does: save the registers in a sigcontext
        on the stack, and start the trampoline with sig, code and scp."""
        ready = self.sigpending & ~(self.sigmask & ~SIG_CANTMASK)
        if not ready:
            return
        sig = (ready & -ready).bit_length()
        self.sigpending &= ~(1 << (sig - 1))
        handler, hmask, _ = self.sigvecs[sig]
        old_mask = self.sigmask if self.pause_mask is None else self.pause_mask
        self.pause_mask = None
        uc = self.uc
        if self.m68k:
            sp = uc.reg_read(M.UC_M68K_REG_A7)
            sc = [0, old_mask, sp, uc.reg_read(M.UC_M68K_REG_PC),
                  uc.reg_read(M.UC_M68K_REG_SR) & 0xFF, uc.reg_read(M.UC_M68K_REG_D0)]
        else:
            sp = uc.reg_read(X.UC_X86_REG_ESP)
            sc = [0, old_mask] + [uc.reg_read(r) for r in (
                X.UC_X86_REG_EAX, X.UC_X86_REG_EBX, X.UC_X86_REG_ECX, X.UC_X86_REG_EDX,
                X.UC_X86_REG_EDI, X.UC_X86_REG_ESI, X.UC_X86_REG_EBP, X.UC_X86_REG_ESP,
                X.UC_X86_REG_SS, X.UC_X86_REG_EFLAGS, X.UC_X86_REG_EIP, X.UC_X86_REG_CS,
                X.UC_X86_REG_DS, X.UC_X86_REG_ES, X.UC_X86_REG_FS, X.UC_X86_REG_GS)]
        scp = (sp - 4 * len(sc) - 64) & ~3
        uc.mem_write(scp, struct.pack(self.end + f"{len(sc)}I", *sc))
        frame = scp - 12
        uc.mem_write(frame, struct.pack(self.end + "3I", sig, 0, scp))
        self.sigmask |= hmask | (1 << (sig - 1))
        if self.m68k:
            uc.reg_write(M.UC_M68K_REG_A7, frame)
            uc.reg_write(M.UC_M68K_REG_PC, handler)
        else:
            uc.reg_write(X.UC_X86_REG_ESP, frame)
            uc.reg_write(X.UC_X86_REG_EIP, handler)

    def sigreturn(self, scp):
        """Set the registers and the signal mask from the sigcontext at
        scp."""
        uc = self.uc
        if self.m68k:
            sc = struct.unpack(self.end + "6I", uc.mem_read(scp, 24))
            uc.reg_write(M.UC_M68K_REG_A7, sc[2])
            uc.reg_write(M.UC_M68K_REG_PC, sc[3])
            sr = uc.reg_read(M.UC_M68K_REG_SR)
            uc.reg_write(M.UC_M68K_REG_SR, (sr & ~0xFF) | (sc[4] & 0xFF))
            uc.reg_write(M.UC_M68K_REG_D0, sc[5])
        else:
            sc = struct.unpack(self.end + "18I", uc.mem_read(scp, 72))
            for r, v in zip((X.UC_X86_REG_EAX, X.UC_X86_REG_EBX, X.UC_X86_REG_ECX,
                             X.UC_X86_REG_EDX, X.UC_X86_REG_EDI, X.UC_X86_REG_ESI,
                             X.UC_X86_REG_EBP, X.UC_X86_REG_ESP), sc[2:10]):
                uc.reg_write(r, v)
            uc.reg_write(X.UC_X86_REG_EFLAGS, sc[11])
            uc.reg_write(X.UC_X86_REG_EIP, sc[12])
        self.sigmask = sc[1] & ~SIG_CANTMASK
        raise SigReturn()

    def fake_tty_ioctl(self, tty, req, arg):
        """Do terminal ioctl req on the emulated terminal tty."""
        uc = self.uc
        if req == 0x40247413:  # TIOCGETA
            uc.mem_write(arg, tty[0])
        elif req in (0x80247414, 0x80247415, 0x80247416):  # TIOCSETA, W, F
            tty[0] = bytes(uc.mem_read(arg, 36))
        elif req == 0x40067408:  # TIOCGETP
            uc.mem_write(arg, bytes(6))
        elif req == 0x40047477:  # TIOCGPGRP
            uc.mem_write(arg, struct.pack(self.end + "i", tty[1]))
        elif req == 0x80047476:  # TIOCSPGRP
            tty[1] = struct.unpack(self.end + "i", uc.mem_read(arg, 4))[0]
        elif req == 0x40087468:  # TIOCGWINSZ
            uc.mem_write(arg, tty[2])
        elif req == 0x80087467:  # TIOCSWINSZ
            tty[2] = bytes(uc.mem_read(arg, 8))
        elif req not in (0x80047410, 0x2000745E, 0x2000746E, 0x2000746F,
                         0x2000747A, 0x2000747B):
            # Not TIOCFLUSH, TIOCDRAIN, TIOCSTART, TIOCSTOP, TIOCCBRK,
            # TIOCSBRK, which do nothing here.
            raise OSError(errno.EINVAL, "ioctl")
        return 0

    def select(self, a):
        """Do select for the a[0] descriptors in the sets at a[1], a[2] and
        a[3], with the timeout at a[4] (no timeout if 0). Each set is an
        array of 32-bit words, with descriptor n in bit n % 32 of word
        n / 32. Write the ready sets back and return the number of ready
        descriptors."""
        uc = self.uc
        nwords = (a[0] + 31) // 32
        sets = []
        for addr in a[1:4]:
            fds = []
            if addr and nwords:
                words = struct.unpack(self.end + "%dI" % nwords, uc.mem_read(addr, 4 * nwords))
                fds = [n for n in range(a[0]) if words[n // 32] >> (n % 32) & 1]
            sets.append(fds)
        timeout = None
        if a[4]:
            sec, usec = struct.unpack(self.end + "ii", uc.mem_read(a[4], 8))
            timeout = sec + usec / 1e6
        if not any(sets):
            if timeout is None:
                print("nextstep-run: select would wait forever", file=sys.stderr)
                raise Exit(134)
            time.sleep(timeout)
            # A thread that sleeps lets the other threads run, as in the
            # kernel (nanosleep and the timed waits use select).
            self.mach.switch = True
            return 0
        host = [{self.fd(n): n for n in fds} for fds in sets]
        ready = select.select(list(host[0]), list(host[1]), list(host[2]), timeout)
        count = 0
        for addr, hmap, got in zip(a[1:4], host, ready):
            if not addr or not nwords:
                continue
            words = [0] * nwords
            for h in got:
                n = hmap[h]
                words[n // 32] |= 1 << (n % 32)
                count += 1
            uc.mem_write(addr, struct.pack(self.end + "%dI" % nwords, *words))
        return count

    def new_fd(self, h):
        """Give the lowest free program descriptor to host descriptor h."""
        n = 0
        while n in self.fds:
            n += 1
        self.fds[n] = h
        return n

    def getdirentries(self, a):
        """Put the 4.3BSD entries of the directory a[0] in the buffer a[1]
        (a[2] bytes) and the position in *a[3]. Each call gives all the
        entries that fit, from the current position."""
        h = self.fd(a[0])
        pos = os.lseek(h, 0, os.SEEK_CUR)
        names = [".", ".."] + sorted(os.listdir(h))
        out = b""
        i = pos
        while i < len(names):
            name = names[i].encode("latin-1")
            try:
                ino = os.stat(name, dir_fd=h, follow_symlinks=False).st_ino if i > 1 else (
                    os.fstat(h).st_ino if i == 0 else 2)
            except OSError:
                ino = 0
            reclen = (8 + len(name) + 1 + 3) & ~3
            if len(out) + reclen > a[2]:
                break
            rec = struct.pack(self.end + "IHH", ino & 0xFFFFFFFF or 1, reclen, len(name))
            out += (rec + name + b"\0").ljust(reclen, b"\0")
            i += 1
        if a[3]:
            self.uc.mem_write(a[3], struct.pack(self.end + "i", pos))
        self.uc.mem_write(a[1], out)
        os.lseek(h, i, os.SEEK_SET)
        return len(out)

    def fd(self, n):
        """Return the host file descriptor for program descriptor n."""
        if n not in self.fds:
            raise OSError(errno.EBADF, "bad fd")
        return self.fds[n]

    def stat_bytes(self, st):
        """Pack a host stat result into NeXTSTEP's 4.3BSD struct stat."""
        if self.m68k:
            # 2-byte alignment: no padding.
            fmt = ">hIHhhhhi" + "i" * 6 + "iiii"
        else:
            fmt = "<h2xIHhhhhxxi" + "i" * 6 + "iiii"
        return struct.pack(fmt, st.st_dev & 0x7FFF, st.st_ino & 0xFFFFFFFF, st.st_mode & 0xFFFF,
                           min(st.st_nlink, 0x7FFF), st.st_uid & 0x7FFF, st.st_gid & 0x7FFF,
                           st.st_rdev & 0x7FFF, min(st.st_size, 0x7FFFFFFF),
                           int(st.st_atime), 0, int(st.st_mtime), 0, int(st.st_ctime), 0,
                           st.st_blksize, st.st_blocks, 0, 0)

    def syscall(self, num, a):
        """Do 4.3BSD system call num with arguments a; return the result."""
        uc = self.uc
        if TRACE:
            print(f"nextstep-run: call {num} {[hex(x) for x in a]}", file=sys.stderr)
        if num == 1:  # exit
            raise Exit(a[0] & 0xFF)
        if num == 3:  # read
            data = os.read(self.fd(a[0]), a[2])
            uc.mem_write(a[1], data)
            return len(data)
        if num == 4:  # write
            return os.write(self.fd(a[0]), bytes(uc.mem_read(a[1], a[2])))
        if num == 5:  # open
            f = a[1]
            flags = f & 3
            for bit, host in ((0x8, os.O_APPEND), (0x200, os.O_CREAT), (0x400, os.O_TRUNC),
                              (0x800, os.O_EXCL), (0x4, os.O_NONBLOCK), (0x10, os.O_NOCTTY)):
                if f & bit:
                    flags |= host
            path = self.cstr(a[0])
            if path == FAKE_TTY:
                n = self.new_fd(os.open(os.devnull, os.O_RDWR))
                self.fake_ttys[n] = [FAKE_TERMIOS(self.end), os.getpid(),
                                     struct.pack(self.end + "4H", 24, 80, 0, 0)]
                return n
            return self.new_fd(os.open(path, flags, a[2] & 0o7777))
        if num == 6:  # close
            h = self.fd(a[0])
            del self.fds[a[0]]
            self.fake_ttys.pop(a[0], None)
            if h > 2:
                os.close(h)
            return 0
        if num == 10:  # unlink
            os.unlink(self.cstr(a[0]))
            return 0
        if num == 12:  # chdir
            os.chdir(self.cstr(a[0]))
            return 0
        if num == 19:  # lseek
            off = struct.unpack("i", struct.pack("I", a[1]))[0]
            return os.lseek(self.fd(a[0]), off, a[2])
        if num == 20:  # getpid: the process and the parent process IDs
            return os.getpid(), os.getppid()
        if num == 33:  # access
            if not os.access(self.cstr(a[0]), a[1]):
                raise OSError(errno.EACCES, "access")
            return 0
        if num == 37:  # kill
            if a[0] not in (0, os.getpid()):
                raise OSError(errno.EPERM, "kill")
            if not 0 <= a[1] < 32:
                raise OSError(errno.EINVAL, "kill")
            if a[1]:
                self.post_signal(a[1])
            return 0
        if num == 52:  # sigpending
            return self.sigpending & self.sigmask
        if num == 103:  # sigreturn: the argument is on the user stack
            if self.m68k:
                self.sigreturn(self.word(uc.reg_read(M.UC_M68K_REG_A7) + 4))
            self.sigreturn(a[0])
        if num == 108:  # sigvec
            sig = a[0]
            if not 0 < sig < 32 or sig in (9, 17):
                raise OSError(errno.EINVAL, "sigvec")
            old = self.sigvecs[sig]
            if a[1]:
                self.sigvecs[sig] = struct.unpack(self.end + "3I", uc.mem_read(a[1], 12))
            if a[2]:
                uc.mem_write(a[2], struct.pack(self.end + "3I", *old))
            return 0
        if num == 109:  # sigblock
            old = self.sigmask
            self.sigmask |= a[0] & ~SIG_CANTMASK
            return old
        if num == 110:  # sigsetmask
            old = self.sigmask
            self.sigmask = a[0] & ~SIG_CANTMASK
            return old
        if num == 111:  # sigpause: wait for a signal with the mask a[0]
            old = self.sigmask
            self.sigmask = a[0] & ~SIG_CANTMASK
            if not self.sigpending & ~self.sigmask:
                print("nextstep-run: sigpause would wait forever", file=sys.stderr)
                raise Exit(134)
            self.pause_mask = old
            raise OSError(errno.EINTR, "sigpause")
        if num == 112:  # sigstack
            if a[1]:
                uc.mem_write(a[1], bytes(8))
            return 0
        if num in (38, 40, 62):  # stat, lstat, fstat
            if num == 38:
                st = os.stat(self.cstr(a[0]))
            elif num == 40:
                st = os.lstat(self.cstr(a[0]))
            else:
                st = os.fstat(self.fd(a[0]))
            uc.mem_write(a[1], self.stat_bytes(st))
            return 0
        if num == 54:  # ioctl
            if a[0] in self.fake_ttys:
                return self.fake_tty_ioctl(self.fake_ttys[a[0]], a[1], a[2])
            if a[1] == 0x40067408:  # TIOCGETP
                if not os.isatty(self.fd(a[0])):
                    raise OSError(errno.ENOTTY, "ioctl")
                uc.mem_write(a[2], bytes(6))
                return 0
            if (a[1] >> 8) & 0xFF == ord("t"):
                self.fd(a[0])
                raise OSError(errno.ENOTTY, "ioctl")
            raise OSError(errno.EINVAL, "ioctl")
        if num == 116:  # gettimeofday
            t = time.time()
            if a[0]:
                uc.mem_write(a[0], struct.pack(self.end + "ii", int(t), int((t % 1) * 1e6)))
            return 0
        if num == 128:  # rename
            os.rename(self.cstr(a[0]), self.cstr(a[1]))
            return 0
        if num == 136:  # mkdir
            os.mkdir(self.cstr(a[0]), a[1])
            return 0
        if num == 137:  # rmdir
            os.rmdir(self.cstr(a[0]))
            return 0
        if num == 24:  # getuid: real and effective user IDs
            return os.getuid(), os.geteuid()
        if num == 47:  # getgid: real and effective group IDs
            return os.getgid(), os.getegid()
        if num == 41:  # dup
            return self.new_fd(os.dup(self.fd(a[0])))
        if num == 90:  # dup2
            h = os.dup(self.fd(a[0]))
            if a[1] in self.fds and self.fds[a[1]] > 2:
                os.close(self.fds[a[1]])
            self.fds[a[1]] = h
            return a[1]
        if num == 42:  # pipe: the read and the write descriptors
            r, w = os.pipe()
            return self.new_fd(r), self.new_fd(w)
        if num == 60:  # umask
            return os.umask(a[0] & 0o777)
        if num == 64:  # getpagesize
            return 8192
        if num == 87:  # gethostname
            name = b"nextstep-run"
            uc.mem_write(a[0], name[:a[1] - 1] + b"\0")
            return 0
        if num == 89:  # getdtablesize
            return 256
        if num == 92:  # fcntl: only the descriptor and status flags
            h = self.fd(a[0])
            if a[1] in (1, 2):  # F_GETFD, F_SETFD
                return 0
            if a[1] == 3:  # F_GETFL
                f = fcntl.fcntl(h, fcntl.F_GETFL)
                out = f & 3
                if f & os.O_NONBLOCK:
                    out |= 0x4
                if f & os.O_APPEND:
                    out |= 0x8
                return out
            if a[1] == 4:  # F_SETFL
                return 0
            raise OSError(errno.EINVAL, "fcntl")
        if num == 93:  # select
            return self.select(a)
        if num == 130:  # ftruncate
            os.ftruncate(self.fd(a[0]), a[1])
            return 0
        if num in (144, 145):  # getrlimit, setrlimit: a table in the emulator
            if not 0 <= a[0] < 6:
                raise OSError(errno.EINVAL, "rlimit")
            if num == 145:
                self.rlimits[a[0]] = struct.unpack(self.end + "ii", uc.mem_read(a[1], 8))
            else:
                uc.mem_write(a[1], struct.pack(self.end + "ii", *self.rlimits[a[0]]))
            return 0
        if num == 44:  # profil: accepted, but the emulator does not count
            return 0
        if num == 156:  # getdirentries
            return self.getdirentries(a)
        print(f"nextstep-run: system call {num} is not known", file=sys.stderr)
        raise OSError(errno.ENOSYS, "ENOSYS")


def main():
    """Run the program named on the command line."""
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    sys.exit(Machine(sys.argv[1], sys.argv[2:]).run())


if __name__ == "__main__":
    main()
