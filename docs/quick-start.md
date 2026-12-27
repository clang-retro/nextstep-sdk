# Quick start

## Supported systems

| System | Processors | State |
|---|---|---|
| NeXTSTEP 0.9 to 3.3, OPENSTEP 4.0 and 4.2 | 68k | tested on the real system in Previous |
| NeXTSTEP 0.8 | 68k | link with `-Wl,-no_pagezero` |
| NeXTSTEP 3.1 to 3.3, OPENSTEP 4.x | i386 | works in nextstep-run.py; not tested on the real system |
| NeXTSTEP and OPENSTEP | SPARC, HP-PA | not supported |

## Build and run a program

Build the linker, the sysroot and the C++ library. Then compile a
program and run it in `nextstep-run.py`:

    scripts/build-ld-classic.sh
    BIN=.../bin LLVM_SRC=llvm PICOLIBC_SRC=picolibc ./build-sysroot.sh <bin>/..
    BIN=.../bin LLVM_SRC=llvm ./build-libcxx.sh <bin>/..
    clang --target=m68k-next-nextstep3 hello.c -o hello
    clang++ --target=m68k-next-nextstep3 -std=c++2c prog.cpp -o prog
    tools/nextstep-run.py ./hello

The result is a static command-line program. It runs without the shared
libraries of NeXT.

Refer to [The NeXTSTEP SDK](nextstep.md) for the full instructions, the
program format and the known limits.
