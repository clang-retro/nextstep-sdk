# NeXTSTEP SDK

This document tells you how to build and run static command-line programs
for NeXTSTEP and OPENSTEP. It also gives the program format and the known
limits.

## Tools that you need

- clang and the LLVM tools from clang-retro/llvm. The build must include
  the M68k and X86 back ends.
- `ld_classic`. Build it with `scripts/build-ld-classic.sh`.
- Python 3 and the `unicorn` package, to run the tests.
- meson and ninja, to build picolibc.

## Build the linker

Do this step:

    PREFIX=$HOME/ld-classic scripts/build-ld-classic.sh

The script clones cctools-port (version 877.8), applies
`scripts/ld-classic-linux.patch` and builds `ld_classic`. The patch:

- Replaces the BSD `qsort_r` and `libuuid`, which a 32-bit Linux build
  does not have.
- Adds the line `PROJECT:ld_classic-877.8` to the output of `-v`, so that
  meson can identify the linker.
- Removes a warning about the macOS version, which has no meaning on
  Linux. The linker is a
32-bit program, because it keeps pointers in 32-bit fields of the symbol
table. On Debian and Ubuntu, install `g++-multilib` before you start.

Put `PREFIX/bin` on your `PATH`, or copy `ld_classic` next to clang.

The cctools source is under the Apple Public Source License 2.0. This
repository does not contain it. The script gets it when it runs.

## Build the sysroots

Do this step:

    BIN=.../bin LLVM_SRC=.../llvm PICOLIBC_SRC=.../picolibc \
      ./build-sysroot.sh OUT [m68k] [i386]

The script makes `OUT/m68k-next-nextstep` and `OUT/i386-next-nextstep`.
Each sysroot has:

- `usr/include`: the picolibc headers and the libsys headers.
- `usr/lib/crt0.o`: the start code.
- `usr/lib/libc.a`: picolibc and libsys (refer to [libsys.md](libsys.md)).
- `usr/lib/libm.a`: picolibc's mathematics library.
- `usr/lib/libmp.a`: the multiple-precision integers (`-lmp`).
- `usr/lib/libclang_rt.builtins.a`: the compiler-rt builtins.

If you also set `CONSOLEUI_SRC` to a clang-retro/consoleui checkout,
each sysroot also gets the curses, cwin and CXL libraries. Refer to
the curses section of [libsys.md](libsys.md).

To add the C++ libraries (libc++, libc++abi and libunwind), run
`build-libcxx.sh` on the same `OUT`. Refer to [cxx.md](cxx.md).

If `OUT` is the parent of the clang `bin` directory, clang finds the
sysroots. If not, give `--sysroot=OUT/ARCH-next-nextstep`.

## Compile and link

Use one of these targets:

| Target | Processor | Default CPU |
|---|---|---|
| `m68k-next-nextstep3` | 68k | 68030 (use `-mcpu=68040` for the 68040) |
| `i386-next-nextstep3` | i386 | i486 |

The names `openstep` and `nextstep` are the same operating system to
clang. The version in the target (for example `nextstep3`) sets the
`__NEXTSTEP__` macro. The default value is 3.

clang defines these macros: `NeXT`, `__NeXT__`, `__MACH__`,
`__NEXTSTEP__`, `__ARCHITECTURE__` and `__BIG_ENDIAN__` or
`__LITTLE_ENDIAN__`.

Example:

    clang --target=m68k-next-nextstep3 -O2 hello.c -o hello

clang runs `ld_classic -arch m68k -static -e start`. The linker gets
`crt0.o`, your objects, `-lc`, the builtins and `-lc` again.

### Objective-C

To compile Objective-C (`.m` files), add
`-fobjc-runtime=macosx-fragile-10.0`. This option selects the NeXT run
time, which libsys supplies. Without it, clang selects the GNU run time
and stops with an error.

    clang --target=m68k-next-nextstep3 -fobjc-runtime=macosx-fragile-10.0 -O2 prog.m -o prog

The root class is `Object` (`objc/Object.h`). clang shows a warning
when a method reads `isa` directly. Use `[self class]`, or add
`-Wno-deprecated-objc-isa-usage`.

### C++

Use `clang++`. C++ needs the libraries of `build-libcxx.sh`. Exceptions,
RTTI, threads and C++26 (`-std=c++2c`) are available. Refer to [cxx.md](cxx.md).

    clang++ --target=m68k-next-nextstep3 -std=c++2c -O2 prog.cpp -o prog

### NeXTSTEP 0.8

For NeXTSTEP 0.8, add `-Wl,-no_pagezero`. The 0.8 kernel does not run a
program that has a `__PAGEZERO` segment (the shell shows "syntax error"
because the kernel does not accept the file as a program). With this
option, the program starts at address 0x2000 and has no `__PAGEZERO`
segment, as the programs of NeXTSTEP 0.8 do. NeXTSTEP 0.9 and later
versions run programs with and without `__PAGEZERO`.

The programs ran correctly on these systems in the Previous emulator:

| System | 68030 (NeXT Computer) | 68040 (NeXTcube) |
|---|---|---|
| NeXTSTEP 0.8 | yes, with `-Wl,-no_pagezero` | not tested |
| NeXTSTEP 0.9, 1.0, 1.0a, 2.0, 2.1 | yes | not tested |
| NeXTSTEP 2.2 | yes | yes |
| NeXTSTEP 3.0, 3.2, 3.3 | 3.3: yes | yes |
| NeXTSTEP 3.1 | yes | not tested (Previous stops at boot) |
| OPENSTEP 4.0, 4.2 | not tested | yes |

## Program format

- The program is a Mach-O `MH_EXECUTE` file with no dynamic linker and no
  shared libraries.
- The entry point is `start` in `crt0.o`. It reads `argc`, `argv` and
  `envp` from the stack that the kernel makes.
- The compiler puts the static constructors in the `__TEXT,__constructor`
  section and the static destructors in `__TEXT,__destructor`, as NeXT's
  own compiler did. (ld_classic does not accept `__mod_init_func` in a
  static program.) The start code finds these sections in the program's
  own Mach-O header (`_mh_execute_header`). It calls the constructors
  before `main`. `exit` calls the destructors.
- Weak definitions go in coalesced sections, because ld_classic accepts
  them only there.
- The C library calls the 4.3BSD system calls of the Mach kernel
  directly:
  - On the 68k: `trap #4`. The call number is in `d0`. The arguments are
    in `d1` to `d6`.
  - On the i386: `lcall $0x2b,$0`. The call number is in `eax`. The
    arguments are on the stack.
  - If the call fails, the kernel sets the carry flag and puts the error
    number in `d0` or `eax`.
- libsys calls the Mach traps directly:
  - On the 68k: `trap #3`. The trap number is in `d0`. The arguments are
    in `d1` to `d7`.
  - On the i386: `lcall $0x33,$0`. The negative trap number is in `eax`.
    The arguments are on the stack.
  - The trap returns its result in `d0` or `eax`. Refer to
    [libsys.md](libsys.md).
- The heap is an 8 MB static area, because the NeXTSTEP kernel does not
  support `brk`.

## Libraries

Make libraries with `llvm-ar` from clang-retro/llvm. For big-endian
Mach-O objects (68k), it writes the archive index in big-endian byte
order, as ld_classic expects.

## Run the tests

Do this step:

    CC=.../bin/clang SYSROOT_DIR=OUT tests/run-tests.sh [TESTOUT]

The script compiles `examples/hello.c`, `examples/abitest.c` and
`examples/systest.c`, `examples/rpctest.c`, `examples/mptest.c`, `examples/kittest.c`,
`examples/machtest.c`, `examples/objctest.m` and the C++ test
`examples/cxxtest.cpp` for each processor and
runs them in `tools/nextstep-run.py`. If you set `CONSOLEUI_SRC`, it
also compiles and runs the curses and CXL tests of consoleui. This
tool emulates the CPU with unicorn and does the system calls on the
host.
`tools/nextstep_mach.py` does the Mach traps and some Mach kernel calls.
It examines the format of each request message. The emulated threads
run one at a time. The emulator changes to another thread when a
thread calls `swtch` or `swtch_pri`, when a thread stops, and when a
thread sleeps in `select` with no descriptors (for example in
`nanosleep`). Set `NEXTSTEP_RUN_TRACE=1` to show each system call.

## Run the tests on a real NeXTSTEP system

`tools/previous-test.py` runs programs on a real NeXTSTEP or OPENSTEP
system for the 68k, in the Previous emulator. It needs no user input.
You must supply the NeXT ROM and a NeXTSTEP boot disk image. These are
not redistributable, so do not use this tool in CI.

The tool does these steps:

1. It copies the programs into `/nstest` on the disk image.
2. It adds a hook to `/etc/rc.local`. At boot, the hook runs the
   programs one time, writes their output to `/nstest/out.txt` and halts
   the system.
3. It sets `/etc/hostconfig` for a system with no network (unless you
   give `--network`).
4. It starts Previous with no window, and reads `/nstest/out.txt` from
   the disk image when the run is complete.

The tool changes the disk image. Always give it a copy:

    cp NS33_2GB.dd test.dd
    PREVIOUS=.../previous tools/previous-test.py --machine cube040 \
        test.dd Rev_2.5_v66.BIN tests-out/hello-m68k tests-out/abitest-m68k-O2

Use `--machine cube030` with the Rev 1.0 ROM (`Rev_1.0_v41.BIN`) for a
68030 system, and `--machine cube040` with the Rev 2.5 ROM
(`Rev_2.5_v66.BIN`) for a 68040 system. A program built with
`-mcpu=68040` does not run on a 68030 system: the kernel stops it with
"cannot execute".

Sometimes Previous stops after the kernel mounts the root file system,
before `/etc/rc` runs. This also occurs with an unchanged disk image.
The tool then starts Previous again (`--attempts`, default 4).

To copy a program to a NeXTSTEP disk by hand, use `tools/nextufs.py put`
(see below), or an emulator with a shared folder, or NFS, or FTP.

## Tools for disk images

`tools/nextufs.py` reads and writes files on a NeXT disk image (a NeXT
disk label with a 4.3BSD file system). Use it to examine your own
NeXTSTEP media:

    tools/nextufs.py IMAGE ls /usr/lib
    tools/nextufs.py IMAGE get /usr/include/errno.h errno.h

It can also copy files into a copy of an image:

    tools/nextufs.py IMAGE mkdir /tests
    tools/nextufs.py IMAGE put hello /tests/hello
    tools/nextufs.py IMAGE check

The `put` and `mkdir` commands keep the free maps and the summary counts
correct. The `check` command compares them with the inodes, as fsck
does, and shows each difference. Do not change an image while an
emulator uses it.

Do not put files from NeXT media in this repository.

## Known limits

- The SDK makes only static programs. It does not link against NeXT's
  shared libraries (`libsys_s.B.shlib`). Thus NeXT's AppKit is not
  available. `libappkit.a` has the C functions, the global data and the
  core classes of AppKit, with no window server (refer to
  [appkit.md](appkit.md)).
  The Objective-C run time and the common classes are in libsys.
  Foundation is in `libFoundation.a` (refer to
  [foundation.md](foundation.md)). The Display PostScript client
  library is in `libdpsclient.a`, but there is no connection to a window
  server (refer to [dpsclient.md](dpsclient.md)).
- C++ programs that use the time zone database need the IANA files in
  `/usr/share/zoneinfo`. Refer to [cxx.md](cxx.md) for this and the
  other limits of C++.
- On the 68k, LLVM uses software floating point and returns `float` and
  `double` values in `d0` and `d1`. NeXT's gcc returns them in `fp0`.
  Thus you cannot mix floating-point functions with code from NeXT's
  compiler.
- Threads that wait for a lock do not sleep in the kernel. Refer to the
  limits in [libsys.md](libsys.md).
- The Mach calls were tested only in `nextstep-run.py`, not on a real
  NeXTSTEP system.
- SPARC and HP-PA are not supported. LLVM has no HP-PA back end.
- The i386 programs were not tested on a real NeXTSTEP system.
