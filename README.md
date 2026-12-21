# nextstep-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)

Completeness: [70%](docs/completeness.md) of the NEXTSTEP 3.3 developer API.

Sysroots, examples and tests for NeXTSTEP and OPENSTEP on the 68k and the
i386. You compile with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm) and link with
Apple's classic linker, `ld_classic`, which this repository builds from
source. The C library is [picolibc](https://github.com/clang-retro/picolibc)
with its NeXTSTEP layer, and [libsys](docs/libsys.md) adds the BSD calls,
sockets, NeXT's C library additions and the NeXT C kits (zones, exceptions, hash tables, streams and Mach-O functions) the Mach kernel calls, the C and POSIX threads and the Objective-C run time with its common classes and typed streams. [Foundation](docs/foundation.md) is in `libFoundation.a`, the [Display PostScript client library](docs/dpsclient.md) is in `libdpsclient.a`, and the [Application Kit functions and core classes](docs/appkit.md) are in `libappkit.a`. [C++](docs/cxx.md) uses libc++ with exceptions, RTTI, threads and C++26. The result is a static command-line program that
runs without NeXT's shared libraries.

Nothing from NeXT or Apple is in this repository or in the sysroots.

| System | Processors | State |
|---|---|---|
| NeXTSTEP 0.9 to 3.3, OPENSTEP 4.0 and 4.2 | 68k | tested on the real system in Previous |
| NeXTSTEP 0.8 | 68k | link with `-Wl,-no_pagezero` |
| NeXTSTEP 3.1 to 3.3, OPENSTEP 4.x | i386 | works in nextstep-run.py; not tested on the real system |
| NeXTSTEP and OPENSTEP | SPARC, HP-PA | not supported |

## In short

    scripts/build-ld-classic.sh
    BIN=.../bin LLVM_SRC=llvm PICOLIBC_SRC=picolibc ./build-sysroot.sh <bin>/..
    BIN=.../bin LLVM_SRC=llvm ./build-libcxx.sh <bin>/..
    clang --target=m68k-next-nextstep3 hello.c -o hello
    clang++ --target=m68k-next-nextstep3 -std=c++2c prog.cpp -o prog
    tools/nextstep-run.py ./hello

Read [docs/nextstep.md](docs/nextstep.md) for the full instructions, the
program format and the known limits.

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. Refer to [LICENSE](LICENSE) and
[docs/license.md](docs/license.md).
