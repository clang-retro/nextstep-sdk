# C++ for NeXTSTEP: details

This document tells you how the C++ support works. For the use of the
libraries, refer to [cxx.md](cxx.md).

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

The compiler writes no compact unwind section and no data-in-code
load command.

At run time, libunwind finds `__TEXT,__eh_frame` in the load commands of
the program's own Mach-O header, `_mh_execute_header`. It does not need
symbols at the start and the end of the section, which `ld_classic` does
not make.

## Exceptions through C functions

An exception can go through a function only if the function has unwind
tables. `build-sysroot.sh` compiles again, with `-funwind-tables`, the
C functions that call a function of the program:

- picolibc: `qsort`, `qsort_r`, `bsearch`, `lsearch`, `lfind`,
  `tsearch`, `tfind`, `tdelete`, `twalk`, `tdestroy` and `call_once`.
- libsys: `scandir` (`bsd/dirent.c`) and the POSIX threads
  (`mach/pthread.c`, for `pthread_once`).

The other C functions have no unwind tables. Unwind tables in all of
picolibc would make each C program approximately 8 KB larger on the
68k.

## Static objects

The constructors of static objects go in `__TEXT,__constructor`. The
start code calls them before `main`. Destructors are registered with
`__cxa_atexit` when the object is constructed. `exit` calls them in the
reverse order. `ld_classic` defines `__dso_handle`.

## Threads

libc++ uses the POSIX threads of libsys (`<pthread.h>`). They are on
the C threads of libsys, which are on Mach threads. Refer to
[libsys.md](libsys.md) for the C threads.

- `pthread_create` starts a C thread with a stack of 128 KB.
- A mutex is a lock word with an owner and a count, for the normal, the
  error-check and the recursive types.
- A condition variable has a sequence number. A thread that waits gives
  the processor to the other threads until the number changes.
  `pthread_cond_signal` wakes all the threads that wait, which POSIX
  permits.
- `pthread_key_create` gives up to 128 keys. The values of each thread
  are in an array in the data field of its C thread.
- picolibc is built for threads. libsys gives its locks
  (`__retarget_lock_*`, recursive spin locks) and an `errno` for each
  thread (`__nx_errno`, the error field of the C thread).

## Thread-local variables

NeXTSTEP has no thread-local storage in the Mach-O format. clang uses
emulated thread-local storage (`-femulated-tls`) as the default for
NeXTSTEP. compiler-rt's `emutls.c`, in the builtins archive, keeps the
variables of each thread with `pthread_getspecific`.

## Atomic operations

On the 68020 and later, and on the i486, the operations on objects of
1, 2 and 4 bytes are lock-free (`cas` on the 68k, `lock cmpxchg` on the
i386). The 68000 and the 68010 have no `cas`. On these processors, and
for objects of 8 bytes, the compiler calls the `__atomic_*` functions.
compiler-rt's `atomic.c`, in the builtins archive, does them with a
table of mutexes.

## Clocks and random numbers

The kernel has only `gettimeofday`. `clock_gettime` reads the time of
day for all clocks. For the monotonic clocks, it never returns a time
that is earlier than the time it returned before, so
`std::chrono::steady_clock` never goes back.

`std::random_device` uses `arc4random`. picolibc's `arc4random` gets
its seed from `getentropy` in libsys. Refer to the limits in
[cxx.md](cxx.md).

## Time zones

`std::chrono::tzdb` reads `tzdata.zi` and `leap-seconds.list` in
`/usr/share/zoneinfo/`. libc++ gets the directory from
`__libcpp_tzdb_directory`. The current zone comes from the `TZ`
environment variable, then from the target of the symbolic link
`/etc/localtime`, then from `/etc/timezone`.

## Locales

picolibc is built with `mb-capable`. Thus `setlocale` and `std::locale`
accept the "C" locale, the "POSIX" locale and the UTF-8 locales. The
other locale data (for example the format of numbers and dates in a
language) is the data of the "C" locale.

## The file system library

The kernel has no calls relative to a directory descriptor. Thus:

- `std::filesystem::remove_all` walks the tree with a directory
  iterator.
- `fchmodat` in libsys works only with `AT_FDCWD` or an absolute path.
- `realpath`, `statvfs` and `fstatvfs` are in libsys. `statvfs` gets its
  values from `statfs`.

## The test

`examples/cxxtest.cpp` is a C++26 test. It does checks of:

- Exceptions (also through `qsort`), RTTI and `std::exception_ptr`.
- Coroutines, ranges, `std::format`, `std::print`, containers and
  streams.
- Some C++26 language features (pack indexing, `= delete("reason")`,
  placeholder variables and structured bindings in conditions).
- Threads: detached threads, mutexes, `thread_local`, condition
  variables, `std::jthread`, `std::latch`, `std::barrier`, semaphores,
  `std::shared_mutex`, `std::async` and 64-bit atomics.
- The clocks, `std::random_device`, the UTF-8 locales, the time zone
  database and the file system paths.

`tests/run-tests.sh` builds it for each processor at `-O0` and `-O2`,
with `-fexperimental-library`, and runs it in `tools/nextstep-run.py`.
The time zone checks use the files in `/usr/share/zoneinfo` of the
computer that runs the emulator. If `tzdata.zi` is not there, the test
does not do these checks.
