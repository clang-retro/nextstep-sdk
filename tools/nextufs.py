#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-only
"""Read files from a NeXTSTEP or OPENSTEP disk image (a 4.3BSD fast file
system in a partition after a NeXT disk label).

Usage:
  nextufs.py IMAGE ls PATH          list a directory
  nextufs.py IMAGE cat PATH         write a file to standard output
  nextufs.py IMAGE get PATH DEST    copy a file or a directory tree out

The image is a raw disk (a Previous .dd file or a NEXTSTEP CD image). The
file system is found by its superblock magic, in the byte order of the
image (big-endian on 68k, SPARC and HP-PA disks, little-endian on Intel).
It is read only.
"""

import os
import stat as S
import struct
import sys

FS_MAGIC = 0x011954


class UFS:
    """A read-only 4.3BSD fast file system in a disk image."""

    def __init__(self, path, part=None):
        """Open the image and find the file system in it."""
        self.f = open(path, "rb")
        self.base = self.find(part)
        sb = self.read_abs(self.base + 8192, 1376)
        e = self.e
        g = lambda o: struct.unpack_from(e + "i", sb, o)[0]
        self.iblkno = g(16)
        self.cgoffset = g(24)
        self.cgmask = g(28)
        self.ncg = g(44)
        self.bsize = g(48)
        self.fsize = g(52)
        self.frag = g(56)
        self.nindir = g(116)
        self.inopb = g(120)
        self.ipg = g(184)
        self.fpg = g(188)

    def find(self, part):
        """Return the byte offset of the first (or given) file system."""
        found = []
        chunk = 1 << 20
        off = 0
        while off < 256 << 20:
            self.f.seek(off)
            data = self.f.read(chunk + 2048)
            if not data:
                break
            for o in range(0, min(chunk, len(data) - 1376), 512):
                m = data[o + 1372:o + 1376]
                if m == b"\x00\x01\x19\x54":
                    self.e = ">"
                    found.append(off + o - 8192)
                elif m == b"\x54\x19\x01\x00":
                    self.e = "<"
                    found.append(off + o - 8192)
            if found and part is None:
                return found[0]
            off += chunk
        if not found:
            raise SystemExit("no 4.3BSD file system found")
        return found[part or 0]

    def read_abs(self, off, n):
        """Read size bytes at absolute byte offset off in the image."""
        self.f.seek(off)
        return self.f.read(n)

    def frag_read(self, fragno, n):
        """Read fragments of the file system."""
        return self.read_abs(self.base + fragno * self.fsize, n)

    def inode(self, ino):
        """Return (mode, size, direct, indirect) of inode ino."""
        cg = ino // self.ipg
        cgstart = self.fpg * cg + self.cgoffset * (cg & ~self.cgmask)
        blk = cgstart + self.iblkno + ((ino % self.ipg) // self.inopb) * self.frag
        raw = self.frag_read(blk, self.bsize)
        o = (ino % self.inopb) * 128
        d = raw[o:o + 128]
        mode = struct.unpack_from(self.e + "H", d, 0)[0]
        if self.e == ">":
            size = struct.unpack_from(">Q", d, 8)[0]
        else:
            size = struct.unpack_from("<Q", d, 8)[0]
        db = list(struct.unpack_from(self.e + "12i", d, 40))
        ib = list(struct.unpack_from(self.e + "3i", d, 88))
        blocks = struct.unpack_from(self.e + "i", d, 104)[0]
        return mode, size, db, ib, blocks, d

    def blocks(self, db, ib):
        """Yield the fragment addresses of a file's blocks, in order."""
        for b in db:
            yield b
        for level, b in enumerate(ib):
            yield from self.indirect(b, level)

    def indirect(self, b, level):
        """Return the block numbers in an indirect block."""
        if b == 0:
            for _ in range(self.nindir ** (level + 1)):
                yield 0
            return
        ptrs = struct.unpack(self.e + f"{self.nindir}i", self.frag_read(b, self.bsize))
        for p in ptrs:
            if level == 0:
                yield p
            else:
                yield from self.indirect(p, level - 1)

    def data(self, ino):
        """Return the contents of inode ino."""
        mode, size, db, ib, blocks, raw = self.inode(ino)
        if S.S_ISLNK(mode) and blocks == 0:
            return raw[40:40 + size]
        out = bytearray()
        for b in self.blocks(db, ib):
            if len(out) >= size:
                break
            n = min(self.bsize, size - len(out))
            out += self.frag_read(b, n) if b else bytes(n)
        return bytes(out[:size])

    def readdir(self, ino):
        """Return {name: inode} of a directory."""
        d = self.data(ino)
        out = {}
        o = 0
        while o < len(d):
            i, reclen, namlen = struct.unpack_from(self.e + "IHH", d, o)
            if reclen == 0:
                o = (o // 512 + 1) * 512
                continue
            if i:
                out[d[o + 8:o + 8 + namlen].decode("latin-1")] = i
            o += reclen
        return out

    def lookup(self, path, follow=True, depth=0):
        """Return the inode of path."""
        ino = 2
        parts = [p for p in path.split("/") if p]
        for idx, p in enumerate(parts):
            ents = self.readdir(ino)
            if p not in ents:
                raise FileNotFoundError(path)
            ino = ents[p]
            mode = self.inode(ino)[0]
            last = idx == len(parts) - 1
            if S.S_ISLNK(mode) and (follow or not last) and depth < 16:
                target = self.data(ino).decode("latin-1")
                if not target.startswith("/"):
                    target = "/".join(parts[:idx]) + "/" + target
                rest = "/".join(parts[idx + 1:])
                return self.lookup(target + "/" + rest, follow, depth + 1)
        return ino

    def get(self, ino, dest):
        """Copy inode ino (a file, link or directory tree) to dest."""
        mode = self.inode(ino)[0]
        if S.S_ISDIR(mode):
            os.makedirs(dest, exist_ok=True)
            for name, i in self.readdir(ino).items():
                if name not in (".", ".."):
                    self.get(i, os.path.join(dest, name))
        elif S.S_ISLNK(mode):
            if os.path.lexists(dest):
                os.unlink(dest)
            os.symlink(self.data(ino).decode("latin-1"), dest)
        elif S.S_ISREG(mode):
            with open(dest, "wb") as f:
                f.write(self.data(ino))
            os.chmod(dest, mode & 0o755 | 0o600)


def main():
    """Run the command on the command line."""
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    fs = UFS(sys.argv[1])
    cmd, path = sys.argv[2], sys.argv[3]
    if cmd == "ls":
        ino = fs.lookup(path)
        for name, i in sorted(fs.readdir(ino).items()):
            mode, size = fs.inode(i)[:2]
            print(f"{S.filemode(mode)} {size:10d} {name}")
    elif cmd == "cat":
        sys.stdout.buffer.write(fs.data(fs.lookup(path)))
    elif cmd == "get":
        fs.get(fs.lookup(path, follow=False), sys.argv[4])
    else:
        raise SystemExit(__doc__)


if __name__ == "__main__":
    main()
