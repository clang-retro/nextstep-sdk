# C++ for NeXTSTEP

This document tells you how to build and run C++ programs for NeXTSTEP
and OPENSTEP. The C++ library is libc++ from LLVM, with libc++abi and
libunwind. You can use C++26 (`-std=c++2c`), exceptions, RTTI and
threads. For the internal design, refer to
[cxx-details.md](cxx-details.md).

## Build the C++ libraries

First, build the sysroots with `build-sysroot.sh` (refer to
[nextstep.md](nextstep.md)). Then do this step:

    BIN=.../bin LLVM_SRC=.../llvm ./build-libcxx.sh OUT [m68k] [i386]

`OUT` is the same directory that you gave to `build-sysroot.sh`. The
script adds these files to each sysroot:

- `usr/include/c++/v1`: the libc++ headers.
- `usr/lib/libc++.a`: libc++, libc++abi and libunwind in one archive.
- `usr/lib/libc++experimental.a`: the experimental library features
  (`-fexperimental-library`), with the time zone database.
- `usr/share/zoneinfo/tzdata.zi` and `leap-seconds.list`: the IANA time
  zone data. The script copies them from `TZDATA` (default:
  `/usr/share/zoneinfo` on the build computer). The data is in the
  public domain.

`ld_classic` reads each archive one time, in the order of the command
line. Thus the script puts the three libraries in one archive, so that
their references to each other resolve.

## Compile and link

Use `clang++` with the usual NeXTSTEP target:

    clang++ --target=m68k-next-nextstep3 -std=c++2c -O2 prog.cpp -o prog

`clang++` adds the libc++ headers and links `-lc++` before `-lc`. With
`-fexperimental-library`, it also links `-lc++experimental`, before
`-lc++`. The time zone database needs `-fexperimental-library`.

Exceptions are on by default, as on other systems. If a program does not
throw, `-fno-exceptions` makes it smaller. It uses the same libraries.

## What is available

- The containers, the algorithms and the ranges.
- `std::format` and `std::print`.
- Coroutines (`<coroutine>`).
- Exceptions, `std::exception_ptr` and RTTI. An exception can go
  through the C functions that call a function of the program: `qsort`,
  `bsearch`, `lsearch`, `tsearch` and the other search functions,
  `call_once`, `scandir` and `pthread_once`.
- Threads: `std::thread`, `std::jthread`, the mutexes, the condition
  variables, `std::latch`, `std::barrier`, the semaphores,
  `std::async` and `std::future`. Static local variables are
  initialized with a lock.
- `thread_local` variables.
- `std::atomic` for all sizes. The operations on objects of 1, 2 and 4
  bytes are lock-free on the 68020 and later, and on the i486.
- `std::chrono::steady_clock` (a monotonic clock) and the time zone
  database (`std::chrono::tzdb` and `std::chrono::zoned_time`).
- `std::random_device`.
- Strings, wide characters and streams. The locales are "C", "POSIX"
  and the UTF-8 locales (for example "C.UTF-8" and "en_US.UTF-8").
- The file system library (`<filesystem>`).

## Install on a NeXTSTEP computer

The programs are static. Copy only the program to the NeXTSTEP
computer. A program that uses the time zone database also needs the
files in `usr/share/zoneinfo` of the sysroot. Copy them to
`/usr/share/zoneinfo` on the NeXTSTEP computer.

## Limits

These limits come from NeXTSTEP. The SDK cannot remove them:

- The SDK makes only static programs. It does not link against the
  shared libraries of NeXTSTEP.
- The kernel has no calls relative to a directory descriptor (`openat`
  and the other `*at` calls). Thus `fchmodat` cannot change the mode of
  a symbolic link.
- The kernel has no wait queue for user threads. A thread that waits
  for a mutex or a condition variable gives the processor to the other
  threads with `swtch_pri`, and then tries again.
- A C++ exception must not go through an `NX_DURING` block. NeXT's
  exception handlers use `setjmp` and `longjmp`, which do not run C++
  destructors.
- libc++ cannot read the time zone files of NeXTSTEP. It reads only the
  IANA source format (`tzdata.zi`).
- The kernel has no source of random data. `std::random_device` mixes
  values that change from one run to the next (the clock, the process
  numbers and the memory statistics). Do not use it for keys or
  passwords.
