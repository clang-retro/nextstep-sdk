# Completeness

This document tells you how much of the NEXTSTEP developer API the SDK
supplies, and how to measure it again.

**Completeness: 70%** (2409 of 3433 symbols). The value is the same for
the 68k and the i386.

## Reference

The reference is the NEXTSTEP Developer 3.3 CD (`NEXTSTEP_Dev_3.3`). It
contains the headers in `/NextDeveloper/Headers` and the libraries in
`/lib` and `/usr/lib` for all processors.

A symbol is in the reference when these conditions are all true:

1. A library in `/lib` or `/usr/lib` defines the symbol. The tool reads
   the table of contents (`__.SYMDEF`) of each archive, in the slice for
   the processor. It does not read the profile libraries (`*_p.a`).
2. The symbol is one of these two types:
   - A C name. The C name must not start with an underscore, because
     these names are reserved for the implementation (ANSI C 4.1.2.1).
   - An Objective-C class (`.objc_class_name_NAME`).
3. A header in `/NextDeveloper/Headers` declares the name. For a class,
   the header must contain `@interface NAME`.

Each symbol has one area. The area is the directory in
`/NextDeveloper/Headers` that declares the name. If more than one
directory declares the name, the area is the first of `ansi`, `bsd`,
`mach`, `objc` and `streams`. If none of these declares it, the area is
the first directory in alphabetical order.

## Measurement

A symbol is supplied when an archive or an object in the sysroot's
`usr/lib` defines it as an external symbol. These are `crt0.o`,
`libc.a` (picolibc and libsys), `libm.a`, `libFoundation.a`,
`libdpsclient.a`, `libappkit.a` and `libclang_rt.builtins.a`.

The completeness is the number of supplied symbols divided by the number
of reference symbols, rounded to the nearest whole percent. Each symbol
has the same weight. An Objective-C class counts as one symbol. Its
methods do not count, because they are not linker symbols.

The tool examines only the names. It does not examine the behavior of a
function. A function that the SDK supplies can behave differently from
NeXT's function.

## Result

Measured on 3 December 2026 with clang-retro/llvm `f430c458e1ed`,
clang-retro/picolibc `bacb623466` and this repository's
`build-sysroot.sh` (with libsys, and with clang-retro/consoleui for
the curses library).

| Area | Symbols | Supplied | Coverage |
|---|---:|---:|---:|
| `dpsclient` | 976 | 976 | 100% |
| `bsd` | 572 | 559 | 98% |
| `ri` | 358 | 0 | 0% |
| `appkit` | 290 | 220 | 76% |
| `ansi` | 192 | 190 | 99% |
| `mach` | 159 | 159 | 100% |
| `objc` | 119 | 118 | 99% |
| `netinfo` | 116 | 0 | 0% |
| `sound` | 99 | 0 | 0% |
| `foundation` | 84 | 84 | 100% |
| `g++` | 68 | 14 | 21% |
| `mach-o` | 61 | 28 | 46% |
| `drivers` | 42 | 0 | 0% |
| `db` | 39 | 0 | 0% |
| `kernserv` | 35 | 3 | 9% |
| `indexing` | 28 | 0 | 0% |
| `streams` | 25 | 24 | 96% |
| `btree` | 24 | 16 | 67% |
| `driverkit` | 22 | 0 | 0% |
| `mididriver` | 22 | 0 | 0% |
| `3Dkit` | 18 | 1 | 6% |
| `dbkit` | 18 | 1 | 6% |
| `defaults` | 14 | 2 | 14% |
| `soundkit` | 13 | 0 | 0% |
| `servers` | 12 | 12 | 100% |
| `machkit` | 9 | 0 | 0% |
| `nikit` | 7 | 0 | 0% |
| `store` | 6 | 0 | 0% |
| `apps` | 2 | 2 | 100% |
| `netware` | 1 | 0 | 0% |
| `remote` | 1 | 0 | 0% |
| `video` | 1 | 0 | 0% |
| **Total** | **3433** | **2409** | **70%** |

These are the gaps:

- `ansi`: `alloca` is a compiler builtin, not a function. `va_end` is a
  macro.
- `bsd`: libsys supplies the BSD system calls, sockets, the network
  data base, the directory functions, the system files, the kernel
  signals (`sigvec`, `sigaction` and the others), the terminal
  calls (`tcgetattr` and the others), the resolver, `crypt` and DES,
  the remote shell functions (`rcmd` and the others), Sun RPC (the
  clients, the servers, the port mapper and the XDR functions of the
  services), the YP client, the profiling functions (`monstartup`
  and the others), `vlimit` and the export, mail alias and printer
  data bases. The sysroot also has curses
  (PDCurses from clang-retro/consoleui) when `build-sysroot.sh` gets
  `CONSOLEUI_SRC`. `libmp.a` has the multiple-precision functions.
  The SDK does not supply `add_profil`, `convert_ts_to_tv`,
  `dbm_forder`, `getcap`, the disk data base (`getdiskbyname`,
  `getdiskbydev`), `putpwpasswd`, `quota`, `rpause`, the NeXT
  `regex.h` functions (`re_compile`, `re_match`, `recmp`) and
  `dummy`. Refer to [libsys.md](libsys.md).
- `objc`: libsys supplies all the names except `table`, which is
  private: the zones, the exceptions, the hash tables, the unique
  strings, the Objective-C run time, the typed streams, the localized
  string functions and the classes `Object`, `Protocol`, `List`,
  `Storage`, `HashTable`, `NXStringTable`, `StreamTable` and
  `NXBundle`.
- `defaults`: libsys supplies `NXArgc` and `NXArgv`. It does not supply
  the defaults data base functions.
- `mach-o`: libsys supplies the byte swap functions, the architecture
  table, `getsect*`, `getsegbyname` and `nlist`. It does not supply the
  run-time loader (`rld_*`).
- `mach`: libsys supplies all the names: the Mach traps, the message
  calls, the kernel calls of the `mach` and `mach_host` interfaces,
  `mach_init`, the MIG support functions, the error messages, the C
  threads and the exception messages.
- `streams`: libsys supplies all the stream functions except
  `NXOpenPort`, which needs Mach messages.
- `btree`: libsys supplies the comparators except
  `IXFormatComparator`, `IXCompareStringAndUnsigneds` and
  `IXCompareUnsignedAndStrings`. It does not supply the btree
  classes.
- `foundation`: `libFoundation.a` supplies all the names: the zones,
  `NSObject`, the autorelease pools, the exceptions, the strings, the
  arrays, the dictionaries, the data, the numbers, the character sets,
  the scanner, `NSLog`, the property lists, the paths, the dates, the
  time zones, the archivers, the notifications and `NSBundle`. Refer to
  [foundation.md](foundation.md).
- `dpsclient`: `libdpsclient.a` supplies all the names: the PS and DPS
  wraps of all the operators, the contexts, the stream contexts, the
  binary object sequences, the user names, the user objects, the user
  paths and the event loop. There is no window server: the functions
  that connect to a window server report `dps_err_cantConnect`. Refer to
  [dpsclient.md](dpsclient.md).
- `appkit`: `libappkit.a` supplies the C functions of `graphics.h`,
  `color.h`, `chunk.h`, `NXCType.h`, `errors.h`, `nextstd.h`, `timer.h`
  and `publicWraps.h`, and the C functions and the global data of the
  class headers: the named objects, the user, the pasteboard and file
  types, the alert panels, the file name completion, the paper sizes,
  the remote message functions, the Services menu functions, the link
  outline, the word tables, the character filters, the string order,
  the TIFF functions, the colors on a pasteboard and the cursors
  `NXArrow` and `NXIBeam`. It supplies the core classes `Responder`,
  `View`, `Window`, `Panel`, `Application`, `Pasteboard` and
  `NXCursor`. It does not supply the other classes and the functions
  that need them (`NXGetAlertPanel`, the pop-up lists, the text layout
  functions and `NXJournalMouse`). Refer to [appkit.md](appkit.md).
- `servers` and `apps`: libsys supplies all the names: the client calls
  of the bootstrap server and of the network name server.
- All other areas are 0%, or almost 0%. These areas need NeXT's shared
  libraries (the other kits). The SDK does not supply them. Refer to the
  known limits in [nextstep.md](nextstep.md).

## Measure again

You must supply the NEXTSTEP Developer 3.3 CD image. It is not
redistributable. The reference list that the tool makes contains names
from the CD. Do not put the reference list in this repository.

1. Make the reference list for each processor:

       tools/completeness.py reference "NEXTSTEP Developer 3.3.iso" m68k > ref-m68k.txt
       tools/completeness.py reference "NEXTSTEP Developer 3.3.iso" i386 > ref-i386.txt

2. Build the sysroots. Refer to [nextstep.md](nextstep.md).

3. Measure each sysroot. Set `NM` to the `llvm-nm` of clang-retro/llvm:

       NM=.../bin/llvm-nm tools/completeness.py measure ref-m68k.txt OUT/m68k-next-nextstep --markdown
       NM=.../bin/llvm-nm tools/completeness.py measure ref-i386.txt OUT/i386-next-nextstep --markdown

4. Put the new table and the new total in this document, and the new
   total in `README.md`.
