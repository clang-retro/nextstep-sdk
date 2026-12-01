#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
"""Measure how much of the NEXTSTEP 3.3 developer API the SDK supplies.

Usage:
  completeness.py reference IMAGE [ARCH] > ref.txt
  completeness.py measure REF SYSROOT [--markdown]

reference  Reads the NEXTSTEP Developer 3.3 CD image (a NeXT disk) and
           writes the reference list: one line "AREA SYMBOL" for each
           public symbol. ARCH is m68k (the default) or i386.
measure    Compares the reference list with the archives and objects in
           SYSROOT/usr/lib, and writes the coverage for each area and the
           total.

The reference list contains names from NeXT media. Do not put it in this
repository. Refer to docs/completeness.md for the method.
"""

import os
import re
import struct
import subprocess
import sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

CPU = {"m68k": 6, "i386": 7}
HEADERS = "/NextDeveloper/Headers"
LIBDIRS = ("/lib", "/usr/lib")
# Areas in the order that sets the owner of a name that more than one
# area declares. The other areas follow in alphabetical order.
FIRST = ("ansi", "bsd", "mach", "objc", "streams")
OBJC = ".objc_class_name_"


def slices(data):
    """Yield (cputype, bytes) for each processor slice of a Mach-O file.
    A thin file gives one slice with cputype None."""
    if data[:4] == b"\xca\xfe\xba\xbe":
        n = struct.unpack(">I", data[4:8])[0]
        for i in range(n):
            ct, _, off, size, _ = struct.unpack(">5I", data[8 + 20 * i:28 + 20 * i])
            yield ct, data[off:off + size]
    else:
        yield None, data


def members(ar):
    """Yield (offset, name, body) for each member of a BSD archive."""
    if ar[:8] != b"!<arch>\n":
        return
    p = 8
    while p + 60 <= len(ar):
        h = ar[p:p + 60]
        name = h[:16].decode("latin-1").strip()
        size = int(h[48:58])
        body = ar[p + 60:p + 60 + size]
        if name.startswith("#1/"):
            n = int(name[3:])
            name = body[:n].rstrip(b"\0").decode("latin-1")
            body = body[n:]
        yield p, name, body
        p += 60 + size + (size & 1)


def symdef(ar):
    """Return the names in the table of contents (__.SYMDEF) of a
    big-endian or little-endian BSD archive."""
    for _, name, body in members(ar):
        if not name.startswith("__.SYMDEF"):
            continue
        for e in (">", "<"):
            n = struct.unpack(e + "I", body[:4])[0]
            if 4 + n + 4 <= len(body) and n % 8 == 0:
                break
        strs = body[4 + n + 4:]
        out = set()
        for i in range(n // 8):
            sx = struct.unpack(e + "I", body[4 + 8 * i:8 + 8 * i])[0]
            out.add(strs[sx:strs.index(b"\0", sx)].decode("latin-1"))
        return out
    return set()


def header_index(fs):
    """Return two maps from an identifier to the set of header areas:
    the areas that declare it, and the areas that only use it. Also
    return the map from an Objective-C class name to its area."""
    decl = defaultdict(set)
    used = defaultdict(set)
    classes = {}
    top = fs.lookup(HEADERS)
    for area, ino in sorted(fs.readdir(top).items()):
        if area.startswith("."):
            continue
        for text in header_texts(fs, ino):
            text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
            text = re.sub(r"//[^\n]*", " ", text)
            for m in re.finditer(r"@interface\s+(\w+)", text):
                classes.setdefault(m.group(1), area)
            for line in text.split("\n"):
                if line.lstrip().startswith("#define"):
                    for w in re.findall(r"[A-Za-z_]\w*", line):
                        used[w].add(area)
                    continue
                for m in re.finditer(r"([A-Za-z_]\w*)\s*\(", line):
                    decl[m.group(1)].add(area)
                if re.match(r"\s*(extern|const|volatile)\b", line):
                    for w in re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^]]*\]\s*)?[;,=]", line):
                        decl[w].add(area)
                for w in re.findall(r"[A-Za-z_]\w*", line):
                    used[w].add(area)
    return decl, used, classes


def header_texts(fs, ino):
    """Yield the text of each header file in the directory tree ino."""
    import stat as S
    for name, i in fs.readdir(ino).items():
        if name in (".", ".."):
            continue
        mode = fs.inode(i)[0]
        if S.S_ISDIR(mode):
            yield from header_texts(fs, i)
        elif S.S_ISREG(mode) and name.endswith(".h"):
            yield fs.data(i).decode("latin-1")


def owner(areas):
    """Return the area that owns a name that the given areas declare."""
    for a in FIRST:
        if a in areas:
            return a
    return sorted(areas)[0]


def reference(image, arch):
    """Write the reference list for ARCH from the developer CD image."""
    from nextufs import UFS
    import stat as S
    fs = UFS(image)
    decl, used, classes = header_index(fs)
    syms = set()
    for d in LIBDIRS:
        for name, i in sorted(fs.readdir(fs.lookup(d)).items()):
            if not name.endswith(".a") or name.endswith("_p.a"):
                continue
            if not S.S_ISREG(fs.inode(i)[0]):
                continue
            for ct, s in slices(fs.data(i)):
                if ct in (CPU[arch], None):
                    syms |= symdef(s)
    rows = set()
    for s in syms:
        if s.startswith(OBJC):
            c = s[len(OBJC):]
            if c in classes:
                rows.add((classes[c], s))
        elif s.startswith("_") and not s.startswith("__"):
            # A C name that starts with an underscore is reserved for the
            # implementation (ANSI C 4.1.2.1). It is not public.
            c = s[1:]
            areas = decl.get(c) or used.get(c)
            if areas:
                rows.add((owner(areas), s))
    for area, s in sorted(rows):
        print(area, s)


def provided(sysroot):
    """Return the external symbols that the archives and objects in
    SYSROOT/usr/lib define."""
    nm = os.environ.get("NM", "llvm-nm")
    lib = os.path.join(sysroot, "usr", "lib")
    files = [os.path.join(lib, f) for f in sorted(os.listdir(lib))
             if f.endswith((".a", ".o"))]
    out = subprocess.run([nm, "-g", "--defined-only", "-j"] + files,
                         check=True, capture_output=True, text=True).stdout
    return {l.strip() for l in out.splitlines()
            if l.strip() and not l.endswith(":")}


def measure(ref, sysroot, markdown):
    """Write the coverage of each area and the total."""
    have = provided(sysroot)
    total = defaultdict(int)
    done = defaultdict(int)
    with open(ref) as f:
        for line in f:
            area, sym = line.split()
            total[area] += 1
            done[area] += sym in have
    rows = sorted(total, key=lambda a: (-total[a], a))
    t, d = sum(total.values()), sum(done.values())
    pct = lambda a, b: f"{100 * a / b:.0f}%" if b else "-"
    if markdown:
        print("| Area | Symbols | Supplied | Coverage |")
        print("|---|---:|---:|---:|")
        for a in rows:
            print(f"| `{a}` | {total[a]} | {done[a]} | {pct(done[a], total[a])} |")
        print(f"| **Total** | **{t}** | **{d}** | **{pct(d, t)}** |")
    else:
        for a in rows:
            print(f"{a:14} {done[a]:5}/{total[a]:<5} {pct(done[a], total[a]):>4}")
        print(f"{'total':14} {d:5}/{t:<5} {pct(d, t):>4}")


def main():
    """Run the command on the command line."""
    a = sys.argv[1:]
    if len(a) >= 2 and a[0] == "reference":
        reference(a[1], a[2] if len(a) > 2 else "m68k")
    elif len(a) >= 3 and a[0] == "measure":
        measure(a[1], a[2], "--markdown" in a[3:])
    else:
        raise SystemExit(__doc__)


if __name__ == "__main__":
    main()
