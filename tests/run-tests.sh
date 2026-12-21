#!/bin/sh
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
#
# Build the examples for NeXTSTEP on m68k and i386 (hello, abitest,
# systest, rpctest, mptest, kittest, machtest, objctest, foundationtest,
# dpstest, appkittest, appservtest, appclasstest and cxxtest) and run them in nextstep-run.py (a
# unicorn emulator for static NeXTSTEP programs).
#
#   CC=.../bin/clang SYSROOT_DIR=... tests/run-tests.sh [OUT]
#
# CC is clang from clang-retro/llvm, with ld_classic beside it or on PATH.
# CXX (default: clang++ beside CC) compiles the C++ test, cxxtest, when the
# sysroot has libc++ (made by build-libcxx.sh).
# SYSROOT_DIR is the directory that holds m68k-next-nextstep and
# i386-next-nextstep (made by build-sysroot.sh). ARCHS (default
# "m68k i386") selects the architectures. OUT (default ./tests-out) gets
# the programs and their output. When CONSOLEUI_SRC is the consoleui
# checkout that build-sysroot.sh used, the script also runs its curses
# and CXL tests.
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
CC=${CC:-clang}
case $CC in
  */*) CXX=${CXX:-$(dirname "$CC")/clang++} ;;
  *) CXX=${CXX:-clang++} ;;
esac
: "${SYSROOT_DIR:?set SYSROOT_DIR}"
ARCHS=${ARCHS:-m68k i386}
PYTHON=${PYTHON:-python3}
out=${1:-$PWD/tests-out}
mkdir -p "$out"
out=$(cd "$out" && pwd)
fail=0

# Print a pass line.
ok() { echo "ok   $*"; }
# Print a fail line and record the failure.
bad() { echo "FAIL $*"; fail=1; }

# Run one program and check its exit status and output.
# Arguments: name expected-status expected-text program args...
check() {
  name=$1 status=$2 text=$3 prog=$4
  shift 4
  set +e
  (cd "$out" && ABITEST=yes "$PYTHON" "$here/tools/nextstep-run.py" "$prog" "$@") \
    <"/dev/null" >"$out/$name.log" 2>&1
  got=$?
  set -e
  if [ $got -ne "$status" ]; then
    bad "$name (exit status $got, not $status)"; tail -5 "$out/$name.log"
  elif grep -q FAIL "$out/$name.log"; then
    bad "$name"; grep FAIL "$out/$name.log"
  elif [ -n "$text" ] && ! grep -qF "$text" "$out/$name.log"; then
    bad "$name (no \"$text\")"; tail -5 "$out/$name.log"
  else
    ok "$name"
  fi
}

for arch in $ARCHS; do
  case $arch in
    m68k) cpus="68030 68040" ;;
    i386) cpus="i486 pentium" ;;
  esac
  flags="--target=$arch-next-nextstep3 --sysroot=$SYSROOT_DIR/$arch-next-nextstep -Wall -Werror"
  if $CC $flags -O2 "$here/examples/hello.c" -o "$out/hello-$arch"; then
    ok "build hello-$arch"
    check "hello-$arch" 0 "Hello from NeXTSTEP!" "./hello-$arch"
  else
    bad "build hello-$arch"
  fi
  for o in -O0 -O2 -Os; do
    n=$arch$o
    if $CC $flags $o "$here/examples/abitest.c" -o "$out/abitest-$n"; then
      ok "build abitest-$n"
      check "abitest-$n" 0 "abitest: destructor ran" "./abitest-$n" one "two words"
    else
      bad "build abitest-$n"
    fi
  done
  if $CC $flags -O2 "$here/examples/systest.c" -o "$out/systest-$arch"; then
    ok "build systest-$arch"
    check "systest-$arch" 0 "systest: " "./systest-$arch"
  else
    bad "build systest-$arch"
  fi
  if $CC $flags -O2 "$here/examples/rpctest.c" -o "$out/rpctest-$arch"; then
    ok "build rpctest-$arch"
    check "rpctest-$arch" 0 "rpctest: " "./rpctest-$arch"
  else
    bad "build rpctest-$arch"
  fi
  if $CC $flags -O2 "$here/examples/mptest.c" -lmp -o "$out/mptest-$arch"; then
    ok "build mptest-$arch"
    check "mptest-$arch" 0 "mptest: " "./mptest-$arch"
  else
    bad "build mptest-$arch"
  fi
  if $CC $flags -O2 "$here/examples/kittest.c" -o "$out/kittest-$arch"; then
    ok "build kittest-$arch"
    check "kittest-$arch" 0 "kittest: " "./kittest-$arch"
  else
    bad "build kittest-$arch"
  fi
  if $CC $flags -O2 "$here/examples/machtest.c" -o "$out/machtest-$arch"; then
    ok "build machtest-$arch"
    check "machtest-$arch" 0 "machtest: " "./machtest-$arch"
  else
    bad "build machtest-$arch"
  fi
  if $CC $flags -fobjc-runtime=macosx-fragile-10.0 -O2 "$here/examples/objctest.m" \
    -o "$out/objctest-$arch"; then
    ok "build objctest-$arch"
    check "objctest-$arch" 0 "objctest: " "./objctest-$arch"
  else
    bad "build objctest-$arch"
  fi
  # Foundation uses NeXT constant strings (class NXConstantString).
  if $CC $flags -fobjc-runtime=macosx-fragile-10.0 -fno-constant-cfstrings \
    -fconstant-string-class=NXConstantString -O2 "$here/examples/foundationtest.m" \
    -lFoundation -o "$out/foundationtest-$arch"; then
    ok "build foundationtest-$arch"
    check "foundationtest-$arch" 0 "foundationtest: " "./foundationtest-$arch"
  else
    bad "build foundationtest-$arch"
  fi
  if $CC $flags -O2 "$here/examples/dpstest.c" -ldpsclient -o "$out/dpstest-$arch"; then
    ok "build dpstest-$arch"
    check "dpstest-$arch" 0 "dpstest: " "./dpstest-$arch"
  else
    bad "build dpstest-$arch"
  fi
  if $CC $flags -O2 "$here/examples/appkittest.c" -lappkit -ldpsclient \
    -o "$out/appkittest-$arch"; then
    ok "build appkittest-$arch"
    check "appkittest-$arch" 0 "appkittest: " "./appkittest-$arch"
  else
    bad "build appkittest-$arch"
  fi
  if $CC $flags -fobjc-runtime=macosx-fragile-10.0 -O2 "$here/examples/appservtest.m" \
    -lappkit -ldpsclient -o "$out/appservtest-$arch"; then
    ok "build appservtest-$arch"
    check "appservtest-$arch" 0 "appservtest: " "./appservtest-$arch"
  else
    bad "build appservtest-$arch"
  fi
  if $CC $flags -fobjc-runtime=macosx-fragile-10.0 -O2 "$here/examples/appclasstest.m" \
    -lappkit -ldpsclient -o "$out/appclasstest-$arch"; then
    ok "build appclasstest-$arch"
    check "appclasstest-$arch" 0 "appclasstest: " "./appclasstest-$arch"
  else
    bad "build appclasstest-$arch"
  fi
  # The C++26 test: libc++, exceptions, RTTI, coroutines, threads and time
  # zones (-fexperimental-library links the time zone database).
  if [ -f "$SYSROOT_DIR/$arch-next-nextstep/usr/lib/libc++.a" ]; then
    for o in -O0 -O2; do
      n=$arch$o
      if $CXX $flags -std=c++2c -fexperimental-library $o "$here/examples/cxxtest.cpp" -o "$out/cxxtest-$n"; then
        ok "build cxxtest-$n"
        check "cxxtest-$n" 0 "cxxtest: global destructor ran" "./cxxtest-$n"
      else
        bad "build cxxtest-$n"
      fi
    done
  fi
  if [ -n "$CONSOLEUI_SRC" ]; then
    # The consoleui terminal tests, with the libraries in the sysroot.
    for t in curses:ALL cxl:CXL; do
      n=${t%%:*}
      if $CC $flags -Wno-error -O2 -I"$CONSOLEUI_SRC/term" "$CONSOLEUI_SRC/tests/$n.c" -l"$n" \
        -o "$out/$n-$arch"; then
        ok "build $n-$arch"
        check "$n-$arch" 0 "${t#*:} PASSED" "./$n-$arch"
      else
        bad "build $n-$arch"
      fi
    done
  fi
  for c in $cpus; do
    case $arch in m68k) cf=-mcpu=$c ;; *) cf=-march=$c ;; esac
    if $CC $flags $cf -O2 "$here/examples/abitest.c" -o "$out/abitest-$arch-$c"; then
      ok "build abitest-$arch-$c"
      check "abitest-$arch-$c" 0 "abitest: destructor ran" "./abitest-$arch-$c" one "two words"
    else
      bad "build abitest-$arch-$c"
    fi
  done
done
exit $fail
