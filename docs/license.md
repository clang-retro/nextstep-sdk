# License

Copyright (C) clang-retro contributors.

The clang-retro NeXTSTEP SDK is free software under the Apache License v2.0 with LLVM
Exceptions (`Apache-2.0 WITH LLVM-exception`), the license of the LLVM
Project. The full text is in [LICENSE](../LICENSE). If you compile a
program with it and parts of it go into the program, the LLVM exception
lets you distribute the program without the notices that sections 4(a),
4(b) and 4(d) of the license ask for.

`scripts/ld-classic-linux.patch` changes the `ld` of Apple's cctools.
The changes apply to cctools, so the patch keeps the license of cctools,
the Apple Public Source License 2.0 (`APSL-2.0`).
`scripts/build-ld-classic.sh` downloads cctools when it operates. No file
of cctools is in this repository.

NeXTSTEP and OPENSTEP are not part of the SDK.

Each contributor keeps the copyright in their own work and contributes
it under the same license; refer to [CONTRIBUTING.md](../CONTRIBUTING.md).
