# C++ for NeXTSTEP

This document tells you how to build and run C++ programs for NeXTSTEP
and OPENSTEP. The C++ library is libc++ from LLVM, with libc++abi and
libunwind. C++ exceptions and RTTI are available. You can use C++26
(`-std=c++2c`).

## Build the C++ libraries

First, build the sysroots with `build-sysroot.sh` (refer to
[nextstep.md](nextstep.md)). Then do this step:

    BIN=.../bin LLVM_SRC=.../llvm ./build-libcxx.sh OUT [m68k] [i386]

`OUT` is the same directory that you gave to `build-sysroot.sh`. The
script adds these files to each sysroot:

- `usr/include/c++/v1`: the libc++ headers.
- `usr/lib/libc++.a`: libc++, libc++abi and libunwind in one archive.
- `usr/lib/libc++experimental.a`: the experimental library features
  (`-fexperimental-library`).

`ld_classic` reads each archive one time, in the order of the command
line. Thus the script puts the three libraries in one archive, so that
their references to each other resolve.

## Compile and link

Use `clang++` with the usual NeXTSTEP target:

    clang++ --target=m68k-next-nextstep3 -std=c++2c -O2 prog.cpp -o prog

`clang++` adds the libc++ headers and links `-lc++` before `-lc`. With
`-fexperimental-library`, it also links `-lc++experimental`, before
`-lc++`.

Exceptions are on by default, as on other systems. If a program does not
throw, `-fno-exceptions` makes it smaller. It uses the same libraries.

## What is available

The libraries have:

- The containers, the algorithms and the ranges.
- `std::format` and `std::print`.
- Coroutines (`<coroutine>`).
- Exceptions, `std::exception_ptr` and RTTI.
- Strings, wide characters, locales (only the "C" locale) and streams.
- The file system library (`<filesystem>`). Refer to the limits below.

The libraries do not have:

- Threads (`<thread>`, `<mutex>`, `<atomic>` waits). The libraries are
  for one thread. Static local variables are initialized without locks.
- The time zone database.
- The monotonic clock (`std::chrono::steady_clock`).
- `std::random_device`.

## How exceptions work

LLVM writes DWARF unwind tables for each function that can throw. On
NeXTSTEP, the compiler changes two things, because `ld_classic` does not
know the unwind sections of newer Mach-O files:

- `__TEXT,__eh_frame` is a regular section. It is not a coalesced
  section. `ld_classic` joins the sections of all objects, as it joins
  other sections. The offsets in each CIE and FDE are local to the
  object, so they stay correct.
- The pointers to the functions, the personality routine, the LSDA and
  the type information are absolute (`DW_EH_PE_absptr`). `ld_classic`
  relocates them. There are no non-lazy pointers, which a static program
  cannot have.

The compiler writes no compact unwind section.

At run time, libunwind finds `__TEXT,__eh_frame` in the load commands of
the program's own Mach-O header, `_mh_execute_header`. It does not need
symbols at the start and the end of the section, which `ld_classic` does
not make.

C functions in the C library have no unwind tables. An exception cannot
go through a C function (for example a `qsort` comparison function).

## Static objects

The constructors of static objects go in `__TEXT,__constructor`. The
start code calls them before `main`. Destructors are registered with
`__cxa_atexit` when the object is constructed. `exit` calls them in the
reverse order. `ld_classic` defines `__dso_handle`.

## The file system library

The NeXTSTEP kernel has no calls relative to a directory descriptor
(`openat` and the other `*at` calls). Thus:

- `std::filesystem::remove_all` walks the tree with a directory
  iterator.
- `fchmodat` in libsys works only with `AT_FDCWD` or an absolute path.
  It cannot change the mode of a symbolic link.
- `realpath`, `statvfs` and `fstatvfs` are in libsys. `statvfs` gets its
  values from `statfs`.

## The test

`examples/cxxtest.cpp` is a C++26 test. It does checks of exceptions,
RTTI, coroutines, ranges, `std::format`, `std::print`, containers,
streams, the file system paths and some C++26 language features (pack
indexing, `= delete("reason")`, placeholder variables and structured
bindings in conditions). `tests/run-tests.sh` builds it for each
processor at `-O0` and `-O2` and runs it in `tools/nextstep-run.py`.
