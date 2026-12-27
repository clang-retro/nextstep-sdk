# nextstep-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)

The NeXTSTEP SDK lets you make programs for NeXTSTEP and OPENSTEP on the
68k and the i386, with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It has a C
library, the BSD and Mach calls, the Objective-C run time, Foundation,
the Display PostScript client library, the Application Kit and the C++
library. Nothing from NeXT or Apple is in this repository or in the
sysroots.

Completeness: 70% of the NEXTSTEP 3.3 developer API ([how we measure it](docs/completeness.md))

## Get started

- [Quick start and supported systems](docs/quick-start.md)
- [Full instructions](docs/nextstep.md)

## Documentation

- [libsys: the system calls and the Objective-C run time](docs/libsys.md)
- [Foundation](docs/foundation.md)
- [Display PostScript client library](docs/dpsclient.md)
- [Application Kit](docs/appkit.md)
- [C++](docs/cxx.md)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. Refer to [LICENSE](LICENSE) and [docs/license.md](docs/license.md).
