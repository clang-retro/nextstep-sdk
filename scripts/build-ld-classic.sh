#!/bin/sh
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
#
# Build Apple's classic linker (ld_classic, from cctools-877.8 in
# tpoechtrager's cctools-port) for Linux. It is the last Apple linker that
# writes 68k, i386, SPARC and HP-PA Mach-O files for NeXTSTEP and reads
# NeXTSTEP 3's fixed-address shared libraries. Installs PREFIX/bin/ld_classic.
#
#   PREFIX  install prefix (default: $PWD/ld-classic)
#   SRC     cctools-port checkout (default: cloned into $PWD/cctools-port)
#
# Needs: git, clang, autoconf, automake, libtool and the 32-bit C and C++
# libraries (Debian and Ubuntu: g++-multilib). ld_classic keeps pointers in
# 32-bit fields of the Mach-O symbol table, so it is a 32-bit program.
# ld-classic-linux.patch replaces BSD qsort_r and libuuid, which a 32-bit
# Linux build does not have. It also adds the -no_pagezero option, which
# makes a program with no __PAGEZERO segment for NeXTSTEP 0.8.
set -e
patch=$(cd "$(dirname "$0")" && pwd)/ld-classic-linux.patch
PREFIX=${PREFIX:-$PWD/ld-classic}
SRC=${SRC:-$PWD/cctools-port}
if [ ! -d "$SRC" ]; then
  git clone -b 877.8-ld64-253.9-ppc https://github.com/tpoechtrager/cctools-port.git "$SRC"
fi
cd "$SRC"
if git apply --check "$patch" 2>/dev/null; then
  git apply "$patch"
fi
cd cctools
libtoolize --copy --install --force
./autogen.sh
./configure --target=i386-apple-darwin8 CC="clang -m32" CXX="clang++ -m32"
make -C libstuff -j"$(nproc)"
make -C ld -j"$(nproc)"
mkdir -p "$PREFIX/bin"
install -m 755 ld/ld_classic "$PREFIX/bin/ld_classic"
