# nextstep-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)

Sysroots, examples and tests for NeXTSTEP and OPENSTEP on the 68k and the
i386. You compile with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm) and link with
Apple's classic linker, `ld_classic`, which this repository builds from
source. The C library is [picolibc](https://github.com/clang-retro/picolibc)
with its NeXTSTEP layer. The result is a static command-line program that
runs without NeXT's shared libraries.

Nothing from NeXT or Apple is in this repository or in the sysroots.

| System | Processors | State |
|---|---|---|
| NeXTSTEP 3.3 | 68k, i386 | static programs work in nextstep-run.py |
| NeXTSTEP 3.0 to 3.2, OPENSTEP 4.x | 68k, i386 | assumed to work; not checked |
| NeXTSTEP and OPENSTEP | SPARC, HP-PA | not supported |

## In short

    scripts/build-ld-classic.sh
    BIN=.../bin LLVM_SRC=llvm PICOLIBC_SRC=picolibc ./build-sysroot.sh <bin>/..
    clang --target=m68k-next-nextstep3 hello.c -o hello
    tools/nextstep-run.py ./hello

Read [docs/nextstep.md](docs/nextstep.md) for the full instructions, the
program format and the known limits.

## License

AGPL-3.0-only. See [LICENSE](LICENSE) and [CONTRIBUTING.md](CONTRIBUTING.md).
