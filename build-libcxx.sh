#!/bin/sh
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
#
# Build the C++ libraries of the NeXTSTEP sysroots: libc++, libc++abi and
# libunwind, with exceptions and RTTI, for the 68k and the i386.
#
#   BIN=... LLVM_SRC=... ./build-libcxx.sh OUT [ARCH...]
#
#   ARCH      m68k, i386 or both (the default)
#   BIN       directory with clang, clang++, llvm-ar and the other tools
#             (clang-retro/llvm, with the M68k and X86 back ends)
#   LLVM_SRC  clang-retro/llvm checkout (runtimes, libcxx, libcxxabi,
#             libunwind)
#   WORK      build directory (default: ./build)
#
# OUT must already have the sysroots of build-sysroot.sh. Each sysroot
# gets:
#
#   OUT/ARCH-next-nextstep/usr/include/c++/v1/  the libc++ headers
#   OUT/ARCH-next-nextstep/usr/lib/libc++.a     libc++, libc++abi and
#                                               libunwind in one archive
#   OUT/ARCH-next-nextstep/usr/lib/libc++experimental.a
#                                               the experimental features
#                                               (-fexperimental-library)
#
# ld_classic reads each archive one time, in the order of the command
# line. One archive for the three libraries lets their references to each
# other resolve. clang++ links it with -lc++.
#
# The libraries have no threads, no time zone database, no monotonic clock
# and no random device. Programs that do not throw can use
# -fno-exceptions with the same libraries.
set -e
out=${1:?usage: build-libcxx.sh OUT [ARCH...]}
shift
: "${BIN:?set BIN}" "${LLVM_SRC:?set LLVM_SRC}"
WORK=${WORK:-$PWD/build}
mkdir -p "$WORK"
out=$(cd "$out" && pwd) WORK=$(cd "$WORK" && pwd)
[ $# -gt 0 ] || set -- m68k i386

for arch in "$@"; do
  case $arch in
  m68k) flags=-mcpu=68030 ;;
  i386) flags=-march=i486 ;;
  *) echo "unknown processor $arch (m68k or i386)" >&2; exit 1 ;;
  esac
  triple=$arch-next-nextstep3
  root=$out/$arch-next-nextstep
  [ -f "$root/usr/lib/libc.a" ] || { echo "no sysroot in $root (run build-sysroot.sh)" >&2; exit 1; }
  w=$WORK/$arch/libcxx
  inst=$WORK/$arch/libcxx-install
  rm -rf "$w" "$inst"
  # libunwind finds the unwind tables in the program's own Mach-O header
  # (_LIBUNWIND_IS_BAREMETAL with __NeXT__). libc++abi uses the
  # LLVM unwinder, which goes into libc++abi.a, and libc++abi goes into
  # libc++.a.
  cmake -G Ninja -S "$LLVM_SRC/runtimes" -B "$w" \
    -DLLVM_ENABLE_RUNTIMES="libunwind;libcxxabi;libcxx" \
    -DCMAKE_SYSTEM_NAME=Generic -DCMAKE_BUILD_TYPE=MinSizeRel \
    -DCMAKE_C_COMPILER="$BIN/clang" -DCMAKE_CXX_COMPILER="$BIN/clang++" \
    -DCMAKE_ASM_COMPILER="$BIN/clang" \
    -DCMAKE_C_COMPILER_TARGET=$triple -DCMAKE_CXX_COMPILER_TARGET=$triple \
    -DCMAKE_ASM_COMPILER_TARGET=$triple \
    -DCMAKE_C_FLAGS="$flags --sysroot=$root -fexceptions" \
    -DCMAKE_CXX_FLAGS="$flags --sysroot=$root -fexceptions -frtti -D_GNU_SOURCE" \
    -DCMAKE_ASM_FLAGS="$flags --sysroot=$root" \
    -DCMAKE_AR="$BIN/llvm-ar" -DCMAKE_RANLIB="$BIN/llvm-ranlib" \
    -DCMAKE_NM="$BIN/llvm-nm" \
    -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
    -DCMAKE_INSTALL_PREFIX="$inst" \
    -DLIBUNWIND_ENABLE_SHARED=OFF -DLIBUNWIND_ENABLE_THREADS=OFF \
    -DLIBUNWIND_IS_BAREMETAL=ON -DLIBUNWIND_INCLUDE_TESTS=OFF \
    -DLIBUNWIND_USE_COMPILER_RT=ON \
    -DLIBCXX_ENABLE_SHARED=OFF -DLIBCXX_ENABLE_EXCEPTIONS=ON \
    -DLIBCXX_ENABLE_RTTI=ON -DLIBCXX_ENABLE_THREADS=OFF \
    -DLIBCXX_ENABLE_MONOTONIC_CLOCK=OFF -DLIBCXX_ENABLE_LOCALIZATION=ON \
    -DLIBCXX_ENABLE_WIDE_CHARACTERS=ON -DLIBCXX_ENABLE_UNICODE=ON \
    -DLIBCXX_ENABLE_FILESYSTEM=ON -DLIBCXX_ENABLE_RANDOM_DEVICE=OFF \
    -DLIBCXX_ENABLE_TIME_ZONE_DATABASE=OFF -DLIBCXX_INCLUDE_BENCHMARKS=OFF \
    -DLIBCXX_INCLUDE_TESTS=OFF -DLIBCXX_USE_COMPILER_RT=ON \
    -DLIBCXX_CXX_ABI=libcxxabi -DRUNTIMES_USE_LIBC=picolibc \
    -DLIBCXX_ENABLE_STATIC_ABI_LIBRARY=ON \
    -DLIBCXXABI_ENABLE_SHARED=OFF -DLIBCXXABI_ENABLE_EXCEPTIONS=ON \
    -DLIBCXXABI_ENABLE_THREADS=OFF -DLIBCXXABI_BAREMETAL=ON \
    -DLIBCXXABI_NON_DEMANGLING_TERMINATE=ON \
    -DLIBCXXABI_USE_LLVM_UNWINDER=ON -DLIBCXXABI_ENABLE_STATIC_UNWINDER=ON \
    -DLIBCXXABI_USE_COMPILER_RT=ON -DLIBCXXABI_INCLUDE_TESTS=OFF \
    >"$w.log" 2>&1 || { tail -20 "$w.log"; exit 1; }
  ninja -C "$w" install-cxx install-cxxabi install-unwind >>"$w.log" 2>&1 ||
    { grep -E 'error|FAILED' "$w.log" | head -20; exit 1; }
  rm -rf "$root/usr/include/c++/v1"
  mkdir -p "$root/usr/include/c++"
  cp -R "$inst/include/c++/v1" "$root/usr/include/c++/v1"
  # __config_site is in the include directory of the target.
  [ -d "$inst/include/$triple/c++/v1" ] &&
    cp -R "$inst/include/$triple/c++/v1/." "$root/usr/include/c++/v1/"
  cp "$inst/lib/libc++.a" "$root/usr/lib/libc++.a"
  [ -f "$inst/lib/libc++experimental.a" ] &&
    cp "$inst/lib/libc++experimental.a" "$root/usr/lib/"
  echo "C++ libraries written to $root"
done
