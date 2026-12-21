#!/bin/sh
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
#
# Build the NeXTSTEP sysroots for static command-line programs: picolibc
# with its NeXTSTEP layer and the compiler-rt builtins, for the 68k and the
# i386.
#
#   BIN=... LLVM_SRC=... PICOLIBC_SRC=... ./build-sysroot.sh OUT [ARCH...]
#
#   ARCH          m68k, i386 or both (the default)
#   BIN           directory with clang, llvm-ar and the other LLVM tools
#                 (clang-retro/llvm, with the M68k and X86 back ends)
#   LLVM_SRC      clang-retro/llvm checkout (compiler-rt)
#   PICOLIBC_SRC  clang-retro/picolibc checkout
#   WORK          build directory (default: ./build)
#   CONSOLEUI_SRC clang-retro/consoleui checkout (optional). When it is
#                 set, the sysroots also get its terminal libraries:
#                 PDCurses (libcurses.a, curses.h), cwin and CXL.
#
# OUT gets one sysroot for each processor, as clang's NeXTSTEP driver
# expects (put them next to clang's bin directory, or pass --sysroot):
#
#   OUT/ARCH-next-nextstep/usr/include/  picolibc's headers and the
#                                        headers of libsys
#   OUT/ARCH-next-nextstep/usr/lib/      crt0.o, libc.a (picolibc and
#                                        libsys), libm.a, libmp.a,
#                                        libFoundation.a, libdpsclient.a,
#                                        libappkit.a and
#                                        libclang_rt.builtins.a
#
# libsys (libsys/ in this repository) is the NeXTSTEP system layer: the
# BSD calls that picolibc does not make, the Mach calls and NeXT's own
# C interfaces. Its objects go into libc.a.
#
# Everything in them can be redistributed. Nothing from NeXT is used.
set -e
out=${1:?usage: build-sysroot.sh OUT [ARCH...]}
shift
: "${BIN:?set BIN}" "${LLVM_SRC:?set LLVM_SRC}" "${PICOLIBC_SRC:?set PICOLIBC_SRC}"
WORK=${WORK:-$PWD/build}
mkdir -p "$out" "$WORK"
out=$(cd "$out" && pwd) WORK=$(cd "$WORK" && pwd)
PATH=$BIN:$PATH
export PATH
[ $# -gt 0 ] || set -- m68k i386
# The picolibc objects that get unwind tables (refer to the loop below).
UNWIND_OBJS="libc_search_qsort.c.o libc_search_qsort_r.c.o
  libc_search_bsd_qsort_r.c.o libc_search_bsearch.c.o libc_search_lsearch.c.o
  libc_search_tsearch.c.o libc_search_tfind.c.o libc_search_tdelete.c.o
  libc_search_twalk.c.o libc_search_tdestroy.c.o libc_stdlib_call_once.c.o"

for arch in "$@"; do
  case $arch in
  m68k) flags=-mcpu=68030 ;;
  i386) flags=-march=i486 ;;
  *) echo "unknown processor $arch (m68k or i386)" >&2; exit 1 ;;
  esac
  triple=$arch-next-nextstep3
  root=$out/$arch-next-nextstep
  w=$WORK/$arch
  mkdir -p "$root/usr/include" "$root/usr/lib" "$w"

  # picolibc, with its malloc on top of the NeXTSTEP layer's sbrk. It is
  # built for threads: libsys gives its locks (on C threads) and the errno
  # of each thread (__nx_errno). mb-capable adds the UTF-8 locales (for
  # example "C.UTF-8"); it adds approximately 128 bytes to a program.
  pb=$w/picolibc pi=$w/picolibc-install
  rm -rf "$pb" "$pi"
  meson setup "$pb" "$PICOLIBC_SRC" \
    --cross-file "$PICOLIBC_SRC/scripts/cross-clang-$arch-next-nextstep.txt" \
    -Dos-nextstep=true -Dmultilib=false -Dpicocrt=false \
    -Dsemihost=false -Dtests=false -Dposix-console=true -Dsingle-thread=false \
    -Derrno-function=__nx_errno -Dmb-capable=true \
    -Dthread-local-storage=false -Dspecsdir=none -Dinitfini-array=false -Ddebug=false \
    --prefix="$pi" >"$w/picolibc.log" 2>&1 ||
    { tail -20 "$w/picolibc.log"; exit 1; }
  ninja -C "$pb" install >>"$w/picolibc.log" 2>&1 ||
    { grep -E 'error|FAILED' "$w/picolibc.log" | head -20; exit 1; }
  # A C++ exception can go through a C function only if the C function has
  # unwind tables. Compile again, with unwind tables, the functions that call
  # a function of the program (qsort, bsearch, the search trees and
  # call_once), and put them in libc.a. Unwind tables in all of picolibc
  # would make each C program approximately 8 KB larger.
  ub=$w/picolibc-unwind
  rm -rf "$ub"
  mkdir -p "$ub"
  for o in $UNWIND_OBJS; do
    cmd=$(ninja -C "$pb" -t commands "libc.a.p/$o" | tail -1 |
      sed "s| -o libc.a.p/$o | -o $ub/$o |")
    (cd "$pb" && eval "$cmd -funwind-tables") >>"$w/picolibc.log" 2>&1 ||
      { echo "cannot compile $o with unwind tables" >&2; exit 1; }
  done
  "$BIN/llvm-ar" r "$pi/lib/libc.a" "$ub"/*.o
  cp -R "$pi/include/." "$root/usr/include/"
  for f in libc.a libm.a crt0.o; do
    cp "$pi/lib/$f" "$root/usr/lib/"
  done

  # libsys: its headers go over picolibc's, and its objects go into
  # libc.a. The Objective-C files (*.m) use the NeXT run time: clang
  # must have -fobjc-runtime=macosx-fragile-10.0 for NeXTSTEP targets.
  here=$(cd "$(dirname "$0")" && pwd)
  cp -R "$here/libsys/include/." "$root/usr/include/"
  lb=$w/libsys
  rm -rf "$lb"
  mkdir -p "$lb"
  for src in $(cd "$here/libsys/src" && find . -name '*.c' -o -name '*.S' -o -name '*.m' | sort); do
    obj=$lb/$(echo "$src" | sed 's|^\./||; s|/|_|g').o
    case $src in
    ./bsd/dirent.c | ./mach/pthread.c) unwind=-funwind-tables ;;  # scandir, pthread_once
    *) unwind= ;;
    esac
    "$BIN/clang" --target=$triple $flags --sysroot="$root" -O2 -Wall -Werror \
      -fobjc-runtime=macosx-fragile-10.0 $unwind -c "$here/libsys/src/$src" -o "$obj"
  done
  # libsys gives signal, raise and sigprocmask with the kernel signals,
  # and random with initstate and setstate. Remove picolibc's versions.
  # libsys also gives the locks of picolibc, in place of picolibc's lock
  # functions, which do nothing.
  "$BIN/llvm-ar" d "$root/usr/lib/libc.a" libos_fallback_signal.c.o \
    libos_fallback_raise.c.o libos_fallback_sigprocmask.c.o \
    libc_stdlib_random.c.o libc_stdlib_srandom.c.o libc_misc_lock.c.o
  "$BIN/llvm-ar" rs "$root/usr/lib/libc.a" "$lb"/*.o
  # Each directory libsys/lib/NAME is a separate library, libNAME.a (for
  # example libmp.a, libFoundation.a, libdpsclient.a and libappkit.a).
  # The Objective-C files make NeXT constant strings (class
  # NXConstantString).
  objcflags="-fobjc-runtime=macosx-fragile-10.0 -fno-constant-cfstrings
    -fconstant-string-class=NXConstantString -Wno-deprecated-objc-isa-usage
    -Wno-objc-protocol-method-implementation -Wno-objc-missing-super-calls
    -Wno-protocol -Wno-incomplete-implementation"
  for d in "$here"/libsys/lib/*/; do
    name=$(basename "$d")
    rm -rf "$lb-$name"
    mkdir -p "$lb-$name"
    for src in "$d"*.c "$d"*.m; do
      [ -f "$src" ] || continue
      "$BIN/clang" --target=$triple $flags --sysroot="$root" -O2 -Wall -Werror $objcflags \
        -c "$src" -o "$lb-$name/$(basename "$src").o"
    done
    rm -f "$root/usr/lib/lib$name.a"
    "$BIN/llvm-ar" rcs "$root/usr/lib/lib$name.a" "$lb-$name"/*.o
  done
  # A name that both picolibc and libsys define would stop the link.
  dups=$("$BIN/llvm-nm" -g --defined-only "$root/usr/lib/libc.a" 2>/dev/null |
    awk 'NF == 3 { print $3 }' | sort | uniq -d)
  if [ -n "$dups" ]; then
    echo "libc.a defines these names more than one time:" $dups >&2
    exit 1
  fi

  # compiler-rt builtins: soft floating point on the 68k, 64-bit division.
  bb=$w/builtins
  rm -rf "$bb"
  cmake -G Ninja -S "$LLVM_SRC/compiler-rt/lib/builtins" -B "$bb" \
    -DCMAKE_SYSTEM_NAME=Generic -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER="$BIN/clang" -DCMAKE_ASM_COMPILER="$BIN/clang" \
    -DCMAKE_CXX_COMPILER="$BIN/clang++" \
    -DCMAKE_C_COMPILER_TARGET=$triple \
    -DCMAKE_CXX_COMPILER_TARGET=$triple \
    -DCMAKE_ASM_COMPILER_TARGET=$triple \
    -DCMAKE_C_FLAGS="$flags --sysroot=$root" -DCMAKE_ASM_FLAGS="$flags --sysroot=$root" \
    -DCMAKE_AR="$BIN/llvm-ar" -DCMAKE_RANLIB="$BIN/llvm-ranlib" \
    -DCMAKE_NM="$BIN/llvm-nm" \
    -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
    -DCOMPILER_RT_DEFAULT_TARGET_ONLY=ON -DCOMPILER_RT_BAREMETAL_BUILD=ON \
    -DCOMPILER_RT_OS_DIR=nextstep -DLLVM_CMAKE_DIR="$BIN/../lib/cmake/llvm" \
    >"$w/builtins.log" 2>&1 ||
    { tail -20 "$w/builtins.log"; exit 1; }
  ninja -C "$bb" >>"$w/builtins.log" 2>&1 ||
    { grep -E 'error|FAILED' "$w/builtins.log" | head -20; exit 1; }
  lib=$(ls "$bb"/lib/nextstep/libclang_rt.builtins*.a)
  if [ "$arch" = i386 ]; then
    # compiler-rt's x86 assembly for these conversions uses SSE2, which a
    # 486 or Pentium has not got. Put the C versions in their place.
    for f in floatdidf floatdisf floatdixf floatundidf floatundisf floatundixf; do
      "$BIN/clang" --target=$triple $flags --sysroot="$root" -O2 -c \
        "$LLVM_SRC/compiler-rt/lib/builtins/$f.c" -o "$bb/$f.o"
      "$BIN/llvm-ar" d "$lib" $("$BIN/llvm-ar" t "$lib" | grep "^$f\.S\.") || true
      "$BIN/llvm-ar" r "$lib" "$bb/$f.o"
    done
  fi
  # A bare-metal build of the builtins leaves out two files that need
  # threads. Compile them here with the POSIX threads of libsys:
  # - emutls.c: the thread-local variables of C and C++ (clang uses
  #   -femulated-tls on NeXTSTEP).
  # - atomic.c: the atomic operations that are not lock-free (__atomic_*
  #   for 64-bit values, for objects that are not aligned to their size,
  #   and for all sizes on the 68000), with a table of mutexes.
  # On the 68k, pointers are aligned to 2 bytes. Thus some atomic
  # operations of emutls.c go to atomic.c; -Wno-atomic-alignment.
  "$BIN/clang" --target=$triple $flags --sysroot="$root" -O2 -c -Wno-atomic-alignment \
    "$LLVM_SRC/compiler-rt/lib/builtins/emutls.c" -o "$bb/emutls.o"
  "$BIN/clang" --target=$triple $flags --sysroot="$root" -O2 -c \
    -D_LIBATOMIC_USE_PTHREAD -Wno-atomic-alignment \
    "$LLVM_SRC/compiler-rt/lib/builtins/atomic.c" -o "$bb/atomic.o"
  "$BIN/llvm-ar" r "$lib" "$bb/emutls.o" "$bb/atomic.o"
  cp "$lib" "$root/usr/lib/libclang_rt.builtins.a"

  # consoleui's libraries for POSIX terminals: PDCurses (with the BSD
  # curses names), cwin and CXL. They are in the public domain or under
  # the license of consoleui.
  if [ -n "$CONSOLEUI_SRC" ]; then
    CC="$BIN/clang --target=$triple $flags --sysroot=$root" AR="$BIN/llvm-ar" \
      CFLAGS=-O2 NO_CXX=1 WORK="$w/consoleui" \
      sh "$CONSOLEUI_SRC/scripts/build-posix.sh" "$root/usr" >"$w/consoleui.log" 2>&1 ||
      { tail -20 "$w/consoleui.log"; exit 1; }
    mkdir -p "$root/usr/share/consoleui"
    cp "$CONSOLEUI_SRC/LICENSE" "$root/usr/share/consoleui/LICENSE"
  fi
  echo "sysroot written to $root"
done
