#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Read and write files on a NeXTSTEP or OPENSTEP disk image (a 4.3BSD
fast file system in a partition after a NeXT disk label).

Usage:
  nextufs.py IMAGE ls PATH          list a directory
  nextufs.py IMAGE cat PATH         write a file to standard output
  nextufs.py IMAGE get PATH DEST    copy a file or a directory tree out
  nextufs.py IMAGE put SRC PATH     copy a host file in (makes or replaces)
  nextufs.py IMAGE mkdir PATH       make a directory
  nextufs.py IMAGE check            compare the allocation maps and the
                                    summary counts with the inodes

The image is a raw disk (a Previous .dd file or a NEXTSTEP CD image). The
file system is found by its superblock magic, in the byte order of the
image (big-endian on 68k, SPARC and HP-PA disks, little-endian on Intel).

The put and mkdir commands change the image. Use them only on a copy of
the image, and only when no emulator uses the image. They keep the free
maps, the rotational tables and the summary counts correct, so that fsck
finds no errors. A file can have at most 12 direct blocks and one single
indirect block (16 MB with 8 KB blocks). The parent directory must have
space for the new entry in its current blocks.
"""

import os
import stat as S
import struct
import sys
import time

FS_MAGIC = 0x011954
CG_MAGIC = 0x090255
NDADDR = 12
NRPOS = 8
DIRBLKSIZ = 1024  # DEV_BSIZE on NeXT

# Offsets in the 4.3BSD (Tahoe) cylinder group header that NeXT uses.
CG_CS = 24
CG_FRSUM = 52
CG_BTOT = 84
CG_B = 212
CG_IUSED = 724
CG_MAGIC_OFF = 980
CG_FREE = 984


class UFS:
    """A read-only 4.3BSD fast file system in a disk image."""

    def __init__(self, path, part=None, write=False):
        """Open the image and find the file system in it."""
        self.f = open(path, "r+b" if write else "rb")
        self.base = self.find(part)
        sb = self.read_abs(self.base + 8192, 1376)
        self.sb = bytearray(sb)
        e = self.e
        g = lambda o: struct.unpack_from(e + "i", sb, o)[0]
        self.sblkno = g(8)
        self.cblkno = g(12)
        self.dblkno = g(20)
        self.size = g(36)
        self.fsbtodb = g(100)
        self.nspf = g(124)
        self.csaddr = g(152)
        self.cssize = g(156)
        self.cgsize = g(160)
        self.nsect = g(168)
        self.spc = g(172)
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
                o = (o // DIRBLKSIZ + 1) * DIRBLKSIZ
                continue
            if i:
                out[d[o + 8:o + 8 + namlen].decode("latin-1")] = i
            o += reclen
        return out

    def lookup(self, path, follow=True):
        """Return the inode of path."""
        return self.resolve(path, follow)[0]

    def resolve(self, path, follow=True, depth=0):
        """Return (inode, path with no symbolic links) of path. With
        follow false, a link at the end of the path is not followed."""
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
                return self.resolve(target + "/" + rest, follow, depth + 1)
        return ino, "/" + "/".join(parts)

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

    # ------------------------------------------------------------------
    # Writing. The methods below change the image.
    # ------------------------------------------------------------------

    def write_abs(self, off, data):
        """Write bytes at absolute byte offset off in the image."""
        self.f.seek(off)
        self.f.write(data)

    def frag_write(self, fragno, data):
        """Write bytes at the start of a fragment of the file system."""
        self.write_abs(self.base + fragno * self.fsize, data)

    def cgbase(self, c):
        """Return the first fragment of cylinder group c."""
        return self.fpg * c

    def cgstart(self, c):
        """Return the fragment where the metadata of group c starts."""
        return self.cgbase(c) + self.cgoffset * (c & ~self.cgmask)

    def cg_read(self, c):
        """Return the header of cylinder group c as a bytearray."""
        cg = bytearray(self.frag_read(self.cgstart(c) + self.cblkno, self.cgsize))
        if struct.unpack_from(self.e + "I", cg, CG_MAGIC_OFF)[0] != CG_MAGIC:
            raise SystemExit(f"cylinder group {c}: bad magic number")
        return cg

    def cg_write(self, c, cg):
        """Write the header of cylinder group c."""
        self.frag_write(self.cgstart(c) + self.cblkno, bytes(cg))

    def cg_get(self, cg, off, fmt="i"):
        """Read one field of a cylinder group header."""
        return struct.unpack_from(self.e + fmt, cg, off)[0]

    def cg_add(self, cg, off, delta, fmt="i"):
        """Add delta to one field of a cylinder group header."""
        struct.pack_into(self.e + fmt, cg, off, self.cg_get(cg, off, fmt) + delta)

    def summary_add(self, c, cg, field, delta):
        """Add delta to a summary count in group c, the summary table and
        the superblock total. The field is 0 (directories), 1 (free
        blocks), 2 (free inodes) or 3 (free fragments)."""
        self.cg_add(cg, CG_CS + 4 * field, delta)
        off = self.base + self.csaddr * self.fsize + 16 * c + 4 * field
        old = struct.unpack(self.e + "i", self.read_abs(off, 4))[0]
        self.write_abs(off, struct.pack(self.e + "i", old + delta))
        self.cg_add(self.sb, 192 + 4 * field, delta)

    def flush_sb(self):
        """Write the changed superblock summary back to the image."""
        self.write_abs(self.base + 8192 + 192, bytes(self.sb[192:208]))

    @staticmethod
    def bit(m, i):
        """Return bit i of bitmap m."""
        return (m[i >> 3] >> (i & 7)) & 1

    @staticmethod
    def setbit(m, i, v):
        """Set bit i of bitmap m to v."""
        if v:
            m[i >> 3] |= 1 << (i & 7)
        else:
            m[i >> 3] &= ~(1 << (i & 7)) & 0xFF

    def block_account(self, c, cg, bno, sign):
        """Count the free space of the block at fragment bno (relative to
        the group) into the group's tables, with the sign given. Call with
        -1 before a change to the block and with +1 after it."""
        free = cg[CG_FREE:]
        bits = [self.bit(free, bno + i) for i in range(self.frag)]
        if all(bits):
            cyl = bno * self.nspf // self.spc
            rpos = (bno * self.nspf % self.spc % self.nsect) * NRPOS // self.nsect
            self.summary_add(c, cg, 1, sign)
            self.cg_add(cg, CG_BTOT + 4 * cyl, sign)
            self.cg_add(cg, CG_B + 2 * (cyl * NRPOS + rpos), sign, "h")
            return
        run = 0
        for b in bits + [0]:
            if b:
                run += 1
            elif run:
                self.cg_add(cg, CG_FRSUM + 4 * run, sign)
                self.summary_add(c, cg, 3, sign * run)
                run = 0

    def frags_set(self, frag, count, free):
        """Mark count fragments from absolute fragment frag as free or used.
        The fragments must be in one block."""
        c = frag // self.fpg
        bno = (frag - self.cgbase(c)) & ~(self.frag - 1)
        cg = self.cg_read(c)
        self.block_account(c, cg, bno, -1)
        mapping = bytearray(cg[CG_FREE:CG_FREE + self.fpg // 8])
        rel = frag - self.cgbase(c)
        for i in range(count):
            if self.bit(mapping, rel + i) == int(free):
                raise SystemExit(f"fragment {frag + i} is already "
                                 f"{'free' if free else 'in use'}")
            self.setbit(mapping, rel + i, free)
        cg[CG_FREE:CG_FREE + len(mapping)] = mapping
        self.block_account(c, cg, bno, +1)
        self.cg_write(c, cg)

    def alloc_block(self, pref_cg, nfrags=None):
        """Allocate a free block, in group pref_cg if possible, and return
        its first fragment. With nfrags, keep only that many fragments
        and give the rest of the block back."""
        nfrags = nfrags or self.frag
        for k in range(self.ncg):
            c = (pref_cg + k) % self.ncg
            cg = self.cg_read(c)
            if self.cg_get(cg, CG_CS + 4) <= 0:
                continue
            free = cg[CG_FREE:]
            ndblk = self.cg_get(cg, 20)
            for bno in range(0, ndblk - self.frag + 1, self.frag):
                if all(self.bit(free, bno + i) for i in range(self.frag)):
                    frag = self.cgbase(c) + bno
                    self.frags_set(frag, nfrags, False)
                    return frag
        raise SystemExit("file system full")

    def free_frags(self, frag, count):
        """Free count fragments from absolute fragment frag."""
        self.frags_set(frag, count, True)

    def alloc_inode(self, pref_cg, isdir):
        """Allocate a free inode, in group pref_cg if possible."""
        for k in range(self.ncg):
            c = (pref_cg + k) % self.ncg
            cg = self.cg_read(c)
            if self.cg_get(cg, CG_CS + 8) <= 0:
                continue
            used = cg[CG_IUSED:]
            for i in range(self.ipg):
                if c == 0 and i < 3:
                    continue
                if not self.bit(used, i):
                    self.setbit(used, i, 1)
                    cg[CG_IUSED:] = used
                    self.summary_add(c, cg, 2, -1)
                    if isdir:
                        self.summary_add(c, cg, 0, 1)
                    self.cg_write(c, cg)
                    return c * self.ipg + i
        raise SystemExit("no free inodes")

    def inode_addr(self, ino):
        """Return the absolute byte offset of inode ino in the image."""
        c = ino // self.ipg
        blk = (self.cgstart(c) + self.iblkno
               + ((ino % self.ipg) // self.inopb) * self.frag)
        return self.base + blk * self.fsize + (ino % self.inopb) * 128

    def inode_write(self, ino, raw):
        """Write the 128-byte on-disk inode ino."""
        self.write_abs(self.inode_addr(ino), bytes(raw))

    def file_extents(self, size, db, ib):
        """Return the (fragment, count) runs a file of size bytes uses,
        including its indirect block."""
        out = []
        nblk = -(-size // self.bsize)
        for lbn in range(min(nblk, NDADDR)):
            if db[lbn] == 0:
                continue
            if lbn == nblk - 1:
                rest = size - lbn * self.bsize
                out.append((db[lbn], -(-rest // self.fsize)))
            else:
                out.append((db[lbn], self.frag))
        if nblk > NDADDR:
            if ib[1] or ib[2]:
                raise SystemExit("files with double indirect blocks are "
                                 "not supported")
            out.append((ib[0], self.frag))
            ptrs = struct.unpack(self.e + f"{self.nindir}i",
                                 self.frag_read(ib[0], self.bsize))
            for p in ptrs[:nblk - NDADDR]:
                if p:
                    out.append((p, self.frag))
        return out

    def write_data(self, ino, data):
        """Allocate blocks for data, write it, and return (db, ib, frags)."""
        pref = ino // self.ipg
        nblk = -(-len(data) // self.bsize)
        if nblk > NDADDR + self.nindir:
            raise SystemExit("file too large")
        db = [0] * NDADDR
        ib = [0, 0, 0]
        ind = []
        frags = 0
        for lbn in range(nblk):
            chunk = data[lbn * self.bsize:(lbn + 1) * self.bsize]
            n = self.frag
            if lbn == nblk - 1 and lbn < NDADDR:
                n = -(-len(chunk) // self.fsize)
            frag = self.alloc_block(pref, n)
            pad = n * self.fsize - len(chunk)
            self.frag_write(frag, chunk + bytes(pad))
            frags += n
            if lbn < NDADDR:
                db[lbn] = frag
            else:
                ind.append(frag)
        if ind:
            ib[0] = self.alloc_block(pref)
            ptrs = ind + [0] * (self.nindir - len(ind))
            self.frag_write(ib[0], struct.pack(self.e + f"{self.nindir}i", *ptrs))
            frags += self.frag
        return db, ib, frags

    def make_inode(self, mode, nlink, data, ino):
        """Write the data of inode ino and its new on-disk inode."""
        db, ib, frags = self.write_data(ino, data)
        now = int(time.time())
        e = self.e
        raw = bytearray(128)
        struct.pack_into(e + "HhHH", raw, 0, mode, nlink, 0, 0)
        struct.pack_into(e + "Q", raw, 8, len(data))
        struct.pack_into(e + "i", raw, 16, now)
        struct.pack_into(e + "i", raw, 24, now)
        struct.pack_into(e + "i", raw, 32, now)
        struct.pack_into(e + "12i", raw, 40, *db)
        struct.pack_into(e + "3i", raw, 88, *ib)
        struct.pack_into(e + "i", raw, 104, frags << self.fsbtodb)
        struct.pack_into(e + "i", raw, 108, now & 0x7FFFFFFF)
        self.inode_write(ino, raw)

    def dir_add(self, dino, name, ino):
        """Add the entry name -> ino to directory dino."""
        mode, size, db, ib, blocks, raw = self.inode(dino)
        d = bytearray(self.data(dino))
        nb = name.encode("latin-1")
        need = 8 + ((len(nb) + 4) & ~3)
        o = 0
        while o < len(d):
            i, reclen, namlen = struct.unpack_from(self.e + "IHH", d, o)
            used = 8 + ((namlen + 4) & ~3) if i else 0
            if reclen - used >= need:
                if i:
                    struct.pack_into(self.e + "H", d, o + 4, used)
                    o += used
                    reclen -= used
                struct.pack_into(self.e + "IHH", d, o, ino, reclen, len(nb))
                d[o + 8:o + need] = nb + bytes(need - 8 - len(nb))
                lbn = o // self.bsize
                start = lbn * self.bsize
                if lbn >= NDADDR:
                    raise SystemExit("directories with indirect blocks are "
                                     "not supported")
                frag = db[lbn]
                self.frag_write(frag, bytes(d[start:min(start + self.bsize, size)]))
                return
            o += reclen
        raise SystemExit("no space in the directory for a new entry")

    def inode_set(self, ino, fmt, off, value):
        """Change one field of the on-disk inode ino."""
        raw = bytearray(self.inode(ino)[5])
        struct.pack_into(self.e + fmt, raw, off, value)
        self.inode_write(ino, raw)

    def split(self, path):
        """Return (parent directory inode, last name) of path."""
        parts = [p for p in path.split("/") if p]
        if not parts:
            raise SystemExit("bad path")
        return self.lookup("/".join(parts[:-1]) or "/"), parts[-1]

    def put(self, data, path, perm=0o755):
        """Make or replace the regular file path with data."""
        dino, name = self.split(path)
        ents = self.readdir(dino)
        if name in ents:
            ino = ents[name]
            mode, size, db, ib, blocks, raw = self.inode(ino)
            if not S.S_ISREG(mode):
                raise SystemExit(f"{path} exists and is not a regular file")
            for frag, n in self.file_extents(size, db, ib):
                self.free_frags(frag, n)
            nlink = struct.unpack_from(self.e + "h", raw, 2)[0]
            self.make_inode(mode, nlink, data, ino)
        else:
            ino = self.alloc_inode(dino // self.ipg, False)
            self.make_inode(S.S_IFREG | perm, 1, data, ino)
            self.dir_add(dino, name, ino)
        self.flush_sb()
        return ino

    def mkdir(self, path, perm=0o755):
        """Make the directory path. Do nothing if it already exists."""
        dino, name = self.split(path)
        if name in self.readdir(dino):
            return self.readdir(dino)[name]
        ino = self.alloc_inode(dino // self.ipg, True)
        e = self.e
        d = bytearray(DIRBLKSIZ)
        struct.pack_into(e + "IHH", d, 0, ino, 12, 1)
        d[8:9] = b"."
        struct.pack_into(e + "IHH", d, 12, dino, DIRBLKSIZ - 12, 2)
        d[20:22] = b".."
        self.make_inode(S.S_IFDIR | perm, 2, bytes(d), ino)
        self.dir_add(dino, name, ino)
        nlink = struct.unpack_from(e + "h", self.inode(dino)[5], 2)[0]
        self.inode_set(dino, "h", 2, nlink + 1)
        self.flush_sb()
        return ino

    def check(self):
        """Compare the free maps, the rotational tables and the summary
        counts with what the inodes use, as fsck pass 5 does. Return a
        list of the differences."""
        used = bytearray(self.size // 8 + 1)
        cgd0 = self.cgstart(0) + self.dblkno
        for c in range(self.ncg):
            start = self.cgbase(c) if c == 0 else self.cgstart(c) + self.sblkno
            end = self.cgstart(c) + self.dblkno
            if c == 0:
                end += -(-self.cssize // self.fsize)
            for d in range(start, end):
                self.setbit(used, d, 1)
        iused = {}
        ndir = {}
        errs = []
        for c in range(self.ncg):
            iblk = self.frag_read(self.cgstart(c) + self.iblkno,
                                  self.ipg * 128)
            for i in range(self.ipg):
                raw = iblk[i * 128:(i + 1) * 128]
                mode = struct.unpack_from(self.e + "H", raw, 0)[0]
                ino = c * self.ipg + i
                if mode == 0 and ino >= 3:
                    continue
                if mode == 0:
                    continue
                iused[ino] = True
                if S.S_ISDIR(mode):
                    ndir[c] = ndir.get(c, 0) + 1
                if not (S.S_ISDIR(mode) or S.S_ISREG(mode) or S.S_ISLNK(mode)):
                    continue
                size = struct.unpack_from(self.e + "Q", raw, 8)[0]
                blocks = struct.unpack_from(self.e + "i", raw, 104)[0]
                if S.S_ISLNK(mode) and blocks == 0:
                    continue
                db = list(struct.unpack_from(self.e + "12i", raw, 40))
                ib = list(struct.unpack_from(self.e + "3i", raw, 88))
                try:
                    ext = self.file_extents(size, db, ib)
                except SystemExit:
                    ext = self.full_extents(size, db, ib)
                total = 0
                for frag, n in ext:
                    total += n
                    for k in range(n):
                        if self.bit(used, frag + k):
                            errs.append(f"inode {ino}: fragment {frag + k} "
                                        "used twice")
                        self.setbit(used, frag + k, 1)
                if total << self.fsbtodb != blocks:
                    errs.append(f"inode {ino}: block count {blocks}, "
                                f"expected {total << self.fsbtodb}")
        tot = [0, 0, 0, 0]
        for c in range(self.ncg):
            cg = self.cg_read(c)
            free = cg[CG_FREE:]
            ndblk = self.cg_get(cg, 20)
            base = self.cgbase(c)
            nbfree = nffree = 0
            frsum = [0] * 9
            btot = [0] * 32
            b = [0] * (32 * NRPOS)
            for bno in range(0, ndblk, self.frag):
                bits = []
                for k in range(self.frag):
                    want = 1 - self.bit(used, base + bno + k)
                    have = self.bit(free, bno + k)
                    if want != have:
                        errs.append(f"fragment {base + bno + k}: map says "
                                    f"{'free' if have else 'used'}")
                    bits.append(have)
                if all(bits):
                    cyl = bno * self.nspf // self.spc
                    rpos = (bno * self.nspf % self.spc % self.nsect) * NRPOS // self.nsect
                    nbfree += 1
                    btot[cyl] += 1
                    b[cyl * NRPOS + rpos] += 1
                    continue
                run = 0
                for x in bits + [0]:
                    if x:
                        run += 1
                    elif run:
                        frsum[run] += 1
                        nffree += run
                        run = 0
            nifree = sum(1 for i in range(self.ipg)
                         if not self.bit(cg[CG_IUSED:], i))
            for i in range(self.ipg):
                if self.bit(cg[CG_IUSED:], i) != (c * self.ipg + i in iused):
                    if c == 0 and i < 2:
                        continue
                    errs.append(f"inode {c * self.ipg + i}: used map wrong")
            cs = [ndir.get(c, 0), nbfree, nifree, nffree]
            have = list(struct.unpack_from(self.e + "4i", cg, CG_CS))
            if have != cs:
                errs.append(f"group {c}: summary {have}, expected {cs}")
            off = self.base + self.csaddr * self.fsize + 16 * c
            table = list(struct.unpack(self.e + "4i", self.read_abs(off, 16)))
            if table != cs:
                errs.append(f"group {c}: summary table {table}, expected {cs}")
            if list(struct.unpack_from(self.e + "8i", cg, CG_FRSUM))[1:] != frsum[1:8]:
                errs.append(f"group {c}: fragment run counts wrong")
            if list(struct.unpack_from(self.e + "32i", cg, CG_BTOT)) != btot:
                errs.append(f"group {c}: block totals wrong")
            if list(struct.unpack_from(self.e + f"{32 * NRPOS}h", cg, CG_B)) != b:
                errs.append(f"group {c}: rotational table wrong")
            tot = [t + x for t, x in zip(tot, cs)]
        have = list(struct.unpack_from(self.e + "4i", self.sb, 192))
        if have != tot:
            errs.append(f"superblock: total {have}, expected {tot}")
        return errs

    def full_extents(self, size, db, ib):
        """Return the runs of a file that has double or triple indirect
        blocks, for check()."""
        out = []
        nblk = -(-size // self.bsize)
        lbn = 0
        for i, frag in enumerate(db):
            if i >= nblk:
                break
            if frag:
                n = self.frag
                if i == nblk - 1:
                    n = -(-(size - i * self.bsize) // self.fsize)
                out.append((frag, n))
        left = max(0, nblk - NDADDR)

        def walk(blk, level):
            """Add an indirect block and the blocks under it."""
            nonlocal left
            if blk == 0 or left <= 0:
                return
            out.append((blk, self.frag))
            ptrs = struct.unpack(self.e + f"{self.nindir}i",
                                 self.frag_read(blk, self.bsize))
            for p in ptrs:
                if left <= 0:
                    break
                if level == 0:
                    if p:
                        out.append((p, self.frag))
                    left -= 1
                else:
                    walk(p, level - 1)
        for level, blk in enumerate(ib):
            walk(blk, level)
        return out


def main():
    """Run the command on the command line."""
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    cmd = sys.argv[2]
    fs = UFS(sys.argv[1], write=cmd in ("put", "mkdir"))
    if cmd == "check":
        errs = fs.check()
        for err in errs:
            print(err)
        sys.exit(1 if errs else 0)
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    path = sys.argv[3]
    if cmd == "put":
        with open(path, "rb") as f:
            fs.put(f.read(), sys.argv[4])
    elif cmd == "mkdir":
        fs.mkdir(path)
    elif cmd == "ls":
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
