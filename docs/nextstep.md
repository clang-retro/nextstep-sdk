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

- `usr/include`: the picolibc headers.
- `usr/lib/crt0.o`: the start code.
- `usr/lib/libc.a` and `usr/lib/libm.a`: picolibc.
- `usr/lib/libclang_rt.builtins.a`: the compiler-rt builtins.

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
- The heap is an 8 MB static area, because the NeXTSTEP kernel does not
  support `brk`.

## Libraries

Make libraries with `llvm-ar` from clang-retro/llvm. For big-endian
Mach-O objects (68k), it writes the archive index in big-endian byte
order, as ld_classic expects.

## Run the tests

Do this step:

    CC=.../bin/clang SYSROOT_DIR=OUT tests/run-tests.sh [TESTOUT]

The script compiles `examples/hello.c` and `examples/abitest.c` for each
processor and runs them in `tools/nextstep-run.py`. This tool emulates the
CPU with unicorn and does the system calls on the host. Set
`NEXTSTEP_RUN_TRACE=1` to show each system call.

To copy a program to a NeXTSTEP disk, use an emulator such as Previous
with a shared folder, or NFS, or FTP.

## Tools for disk images

`tools/nextufs.py` reads files from a NeXT disk image (a NeXT disk label
with a 4.3BSD file system). Use it to examine your own NeXTSTEP media:

    tools/nextufs.py IMAGE ls /usr/lib
    tools/nextufs.py IMAGE get /usr/include/errno.h errno.h

Do not put files from NeXT media in this repository.

## Known limits

- The SDK makes only static programs. It does not link against NeXT's
  shared libraries (`libsys_s.B.shlib`). Thus AppKit, Foundation and
  Objective-C are not available.
- Unwind tables (`-funwind-tables`, `-fexceptions`) do not link, because
  ld_classic cannot read the `__eh_frame` section that LLVM makes. C++
  exceptions are thus not available.
- On the 68k, LLVM uses software floating point and returns `float` and
  `double` values in `d0` and `d1`. NeXT's gcc returns them in `fp0`.
  Thus you cannot mix floating-point functions with code from NeXT's
  compiler.
- The C library uses only the BSD system calls. It does not use Mach
  calls.
- SPARC and HP-PA are not supported. LLVM has no HP-PA back end.
- The programs were not tested on a real NeXTSTEP system.
