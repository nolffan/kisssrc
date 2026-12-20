#!/usr/bin/env python3
"""Read and apply RTPatch (Pocket Soft) patch files, as the KISS Psycho
Circus patches are (build/discs.py).

The official KISS patches (kpcptch_UK_to_112.exe, kpcptch_UK_112_to_113.exe)
are EZPatch programs: a small Win32 program with an RTPatch 5.21 patch file
(".rtp", magic "K*", format 2.09) attached after its last PE section. This
module finds that patch file, reads its records and applies them. It does
not run the program.

Pocket Soft did not document the format. This module is a Python port of
rtptool (https://github.com/bwrsandman/rtptool: its SPEC.md and its Rust
record parser, adaptive Huffman + LZSS codec and opcode interpreter), with
these additions, found on the KISS patches:

  - the "locate" block after the header (header flag 0x0080): the registry
    key and value that tell EZPatch where the game is installed;
  - NEW records: a compressed stream, as for a MODIFY record, follows the
    entries. It makes the file from no source.

rtptool has the MIT licence:

  Copyright (c) 2026 Sandy Carter

  Permission is hereby granted, free of charge, to any person obtaining a
  copy of this software and associated documentation files (the
  "Software"), to deal in the Software without restriction, including
  without limitation the rights to use, copy, modify, merge, publish,
  distribute, sublicense, and/or sell copies of the Software, and to permit
  persons to whom the Software is furnished to do so, subject to the
  following conditions:

  The above copyright notice and this permission notice shall be included
  in all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
  OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
  NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
  DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
  OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
  USE OR OTHER DEALINGS IN THE SOFTWARE.

Usage (to look at a patch):  python3 build/rtpatch.py list <patch.exe|.rtp>
"""
import struct
import sys

# Record types. rtptool calls type 2 RENAME; in the KISS patches it is a
# whole new file, its contents compressed as a MODIFY record's opcodes are.
EOF, ADD, NEW, MODIFY, MKDIR, DELETE = 1, 2, 3, 4, 5, 6
TYPE_NAMES = {1: "EOF", 2: "ADD", 3: "NEW", 4: "MODIFY", 5: "MKDIR", 6: "DELETE"}


class RtpError(Exception):
    pass


def rtp_from_exe(data):
    """The RTPatch file in an EZPatch program: the bytes after the last PE
    section (or `data` itself, if it is a bare .rtp file)."""
    if data[:2] == b"K*":
        return data
    if data[:2] != b"MZ":
        raise RtpError("neither an EZPatch program nor an RTPatch file")
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\0\0":
        raise RtpError("not a PE program")
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    opt = struct.unpack_from("<H", data, pe + 20)[0]
    end = 0
    for i in range(nsec):
        rsize, roff = struct.unpack_from("<II", data, pe + 24 + opt + 40 * i + 16)
        end = max(end, roff + rsize)
    if data[end:end + 2] != b"K*":
        raise RtpError("no RTPatch file after the program's sections")
    return data[end:]


class _Reader:
    def __init__(self, data, pos=0):
        self.data = data
        self.pos = pos

    def take(self, n):
        if self.pos + n > len(self.data):
            raise RtpError(f"data ends at {self.pos:#x}")
        b = self.data[self.pos:self.pos + n]
        self.pos += n
        return b

    def u8(self):
        if self.pos >= len(self.data):
            raise RtpError(f"data ends at {self.pos:#x}")
        self.pos += 1
        return self.data[self.pos - 1]

    def u16(self):
        return struct.unpack("<H", self.take(2))[0]

    def u32(self):
        return struct.unpack("<I", self.take(4))[0]

    def lp(self):
        n = self.u8()
        if n == 0xFF:
            n = self.u16()
        if n == 0:
            return ""
        raw = self.take(n)
        if raw[-1:] == b"\0":
            raw = raw[:-1]
        return raw.decode("latin-1")

    def dlp(self):
        """A string with its length twice and no terminator (the registry
        strings of the locate block)."""
        n = self.u8()
        if self.u8() != n:
            raise RtpError(f"bad registry string at {self.pos - 2:#x}")
        return self.take(n).decode("latin-1")

    def vli(self):
        b = self.u8()
        count = 0
        mask = 0x40
        while mask and b & mask:
            count += 1
            mask >>= 1
        if count == 0:
            v = b & 0x3F
        else:
            v = b & ((0x40 >> count) - 1)
            tail = 0
            for i in range(count):
                tail |= self.u8() << (8 * i)
            v = (v << (8 * count)) | tail
        return -v if b & 0x80 else v


class Entry:
    """One source or destination version of a file: a 24-byte descriptor
    (8.3 name, size), a 10-byte checksum block, and in extra mode a time
    stamp and a path."""

    def __init__(self, r, extra):
        d = r.take(24)
        c = r.take(10)
        self.name = d[:13].split(b"\0")[0].decode("latin-1")
        self.size = struct.unpack_from("<I", d, 16)[0]
        self.w1 = struct.unpack_from("<I", c, 2)[0] & 0x7FFFFFFF
        self.w2 = struct.unpack_from("<I", c, 6)[0] & 0x3FFFFFFF
        self.stamp = r.take(8) if extra else b""
        self.path = r.lp() if extra else ""


class Record:
    pass


class Patch:
    """A parsed RTPatch file: header, directory table, locate block and
    file records."""

    def __init__(self, data):
        self.raw = data = rtp_from_exe(data)
        r = _Reader(data)
        if r.take(2) != b"K*":
            raise RtpError("bad RTPatch magic")
        self.version = r.u16()
        if self.version > 0x0209:
            raise RtpError(f"RTPatch format {self.version:#x} is newer than 2.09")
        self.flags = r.u16()
        ext = r.u32() if self.flags & 0x8000 else 0
        if ext & 7:
            raise RtpError(f"unknown extended flags {ext:#x}")
        self.extra = bool((ext >> 16) & 1)
        self.option_flags = r.u16()
        self.total_size = r.u32()
        r.u32()
        self.default_attrs = r.u16()
        r.u16()
        cmd = r.u16()
        if cmd & 4:
            r.u32()
        r.u32()
        # The locate block (flag 0x0080): how EZPatch finds the directory
        # to patch (registry root, key and value).
        self.locate = []
        self.registry = []
        self.run = ""
        if self.flags & 0x0080:
            for _ in range(r.u16()):
                kind = r.u8()
                root = r.u16()
                self.locate.append((kind, root, r.lp(), r.lp()))
            # registry values to set: flags, root, key, name, type, data
            for _ in range(r.u8()):
                flags = r.u16()
                root = r.u8()
                key, name = r.dlp(), r.dlp()
                vtype = r.u8()
                self.registry.append((flags, root, key, name, vtype, r.dlp()))
            # a program to run after the patch
            self.run = r.lp()
        self.dirs = []
        if self.flags & 0x0200:
            self.dirs = [r.lp() for _ in range(r.u16())]
        self.records = []
        while True:
            hdr = r.u16()
            typ = hdr >> 12
            if typ == EOF:
                break
            if typ not in TYPE_NAMES:
                raise RtpError(f"unknown record type {typ} at {r.pos - 2:#x}")
            rec = Record()
            rec.type, rec.flags = typ, hdr
            opt = r.u16() if hdr & 0x0002 else self.option_flags
            rec.name = r.lp() if hdr & 0x0004 else ""
            if opt & 0x00C0:
                r.vli()
                if self.extra:
                    r.vli()
            if hdr & 0x0080:
                r.vli()
            if hdr & 0x0100:
                r.u16()
            rec.src_path = rec.dst_path = None
            if hdr & 0x0200 and typ != MKDIR:
                rec.src_path, rec.dst_path = r.lp(), r.lp()
            if typ == MKDIR:
                r.u32()
                r.u16()
            r.take(10)
            rec.src, rec.dst = [], []
            rec.offset = rec.length = rec.size = 0
            if typ == MODIFY:
                r.u16()
                nsrc = r.vli()
                ndst = r.vli()
                r.u32()
                rec.length = r.u32()
                rec.src = [Entry(r, self.extra) for _ in range(nsrc)]
                rec.dst = [Entry(r, self.extra) for _ in range(ndst)]
                rec.size = rec.dst[0].size if rec.dst else 0
                rec.offset = r.pos
                r.take(rec.length)
            elif typ == NEW:
                nsrc = r.vli()
                rec.src = [Entry(r, self.extra) for _ in range(nsrc)]
                rec.size = rec.src[0].size if rec.src else 0
                rec.offset = r.pos
                if rec.size:
                    _, end = decompress(data, rec.offset, 0, rec.size * 4 + 0x10000)
                    rec.length = end - rec.offset
                    r.pos = end
            elif typ != MKDIR:
                ndst = r.vli()
                r.u32()
                rec.length = r.u32()
                rec.dst = [Entry(r, self.extra) for _ in range(ndst)]
                rec.size = rec.dst[0].size if rec.dst else 0
                rec.offset = r.pos
                r.take(rec.length)
            self.records.append(rec)
        self.end = r.pos


def checksum_w2(data):
    """The 30-bit rolling checksum of a source entry (w2)."""
    w = 0
    for c in data:
        t = w ^ c
        w = ((t << 8) | (t >> 22)) & 0x3FFFFFFF
    return w


# --- the adaptive Huffman + LZSS codec (rtptool's codec.rs) ---------------

class _Bits:
    __slots__ = ("buf", "pos", "end", "bl")

    def __init__(self, buf, pos, end):
        self.buf, self.pos, self.end, self.bl = buf, pos, end, 8

    def bit(self):
        if self.pos >= self.end:
            raise RtpError("bit stream ends early")
        v = (self.buf[self.pos] >> (self.bl - 1)) & 1
        self.bl -= 1
        if self.bl == 0:
            self.pos += 1
            self.bl = 8
        return v

    def bits(self, n):
        v = 0
        for _ in range(n):
            v = (v << 1) | self.bit()
        return v


class _Huff:
    """The adaptive Huffman model of the decoder: a flat little-endian
    memory image with the field offsets of the patch DLL, as rtptool keeps
    it."""

    def __init__(self, esc_bits, num_levels, init_period, upd_period):
        alpha = 1 << esc_bits
        o_gc = 0x34
        o_st = num_levels * 2 + 0x34
        o_slot = num_levels * 6 + 0x38
        o_w = num_levels * 6 + 0x40 + alpha * 4
        o_lim = o_w + 4 + alpha * 2
        self.m = bytearray(o_lim + 0xC0 + 0x100)
        w16, w32 = self.w16, self.w32
        for off in (0x32, 0x02, 0x00):
            w16(off, init_period)
        for off in (0x30, 0x2E, 0x2C):
            w16(off, upd_period)
        w16(0x06, esc_bits)
        w16(0x04, num_levels)
        w32(0x0C, o_gc)
        w32(0x20, o_st)
        w32(0x1C, o_slot)
        w32(0x18, o_w)
        w32(0x14, o_lim)
        w32(0x10, o_lim)
        w16(0x0A, 1)
        w16(0x08, 1)
        w16(o_gc, 2)
        w32(o_st, o_slot)
        for i in range(1, num_levels + 1):
            w32(o_st + i * 4, o_slot + 8)
        wbase = o_w + alpha * 2
        w32(o_slot, wbase)
        for i in range(1, alpha + 2):
            w32(o_slot + i * 4, wbase + 2)
        for j in range(alpha):
            w16(o_w + j * 2, 0x8000)
        w16(0x24, alpha)
        self.build_limits(0)

    def r16u(self, off):
        m = self.m
        return m[off] | (m[off + 1] << 8)

    def r16s(self, off):
        v = self.r16u(off)
        return v - 0x10000 if v & 0x8000 else v

    def w16(self, off, val):
        val &= 0xFFFF
        self.m[off] = val & 0xFF
        self.m[off + 1] = val >> 8

    def r32(self, off):
        m = self.m
        return m[off] | (m[off + 1] << 8) | (m[off + 2] << 16) | (m[off + 3] << 24)

    def w32(self, off, val):
        self.m[off:off + 4] = (val & 0xFFFFFFFF).to_bytes(4, "little")

    def build_limits(self, start):
        gc, lim, num = self.r32(0x0C), self.r32(0x10), self.r16u(0x04)
        s3 = 2 if start == 0 else self.r16s(lim + (start - 1) * 8) * 2
        for level in range(start, num):
            s4 = s3 - self.r16s(gc + level * 2)
            self.w16(lim + level * 8, s4)
            s3 = s4 * 2
            self.w16(lim + level * 8 + 2, s3)
            self.w16(lim + level * 8 + 4, s4 * 4)
            self.w16(lim + level * 8 + 6, s4 * 16)

    def update_freq(self, sym):
        w = self.r32(0x18)
        self.w16(w + sym * 2, self.r16u(w + sym * 2) + 1)
        cnt = self.r16s(0x00) - 1
        self.w16(0x00, cnt)
        return (cnt & 0xFFFF) == 0

    def add_symbol(self, newsym):
        w, slot, gc, st = self.r32(0x18), self.r32(0x1C), self.r32(0x0C), self.r32(0x20)
        iv = newsym * 2
        self.w16(w + iv, 1)
        n_slots = self.r16u(0x08)
        self.w32(slot + n_slots * 4, w + iv)
        n_slots += 1
        self.w16(0x08, n_slots)
        if n_slots == 2:
            return 0
        n_groups, num = self.r16u(0x0A), self.r16u(0x04)
        if n_groups < num:
            u6 = (n_groups - 1) & 0xFFFF
            self.w16(0x0A, n_groups + 1)
        else:
            u6 = (n_groups - 2) & 0xFFFF
            while self.r16s(gc + u6 * 2) == 0:
                u6 = (u6 - 1) & 0xFFFF
        self.w16(gc + u6 * 2, self.r16s(gc + u6 * 2) - 1)
        self.w16(gc + 2 + u6 * 2, self.r16s(gc + 2 + u6 * 2) + 2)
        self.w32(st + (u6 + 1) * 4, self.r32(st + (u6 + 1) * 4) - 4)
        for u in range(u6 + 2, num + 1):
            self.w32(st + u * 4, self.r32(st + u * 4) + 4)
        return u6

    def rebuild(self):
        r16u, r16s, r32, w16, w32 = self.r16u, self.r16s, self.r32, self.w16, self.w32
        slot, symt, gc = r32(0x1C), r32(0x20), r32(0x0C)
        n_slots, upd, num = r16u(0x08), r16s(0x2C), r16u(0x04)
        maxw = 0
        w16(0x2C, upd - 1)
        # A: now and then halve the weights; find the largest
        for i in range(n_slots):
            p = r32(slot + i * 4)
            wv = r16u(p)
            if ((upd - 1) & 0xFFFF) == 0:
                wv >>= 1
                w16(p, wv)
            if maxw < wv:
                maxw = wv
        # B: partition the slots by weight, high bits first
        if maxw:
            mask = 0x8000
            while (maxw & mask) == 0:
                mask = (mask >> 1) | 0x8000
            la = 0
            while la < n_slots:
                pcur = r32(slot + la * 4)
                if (r16u(pcur) & mask) == 0:
                    u17 = la + 1
                    ins = la
                    if n_slots <= u17:
                        break
                    u5 = ins
                    while u17 < n_slots:
                        pp = slot + u17 * 4
                        p9 = r32(pp)
                        u5 = ins
                        if r16u(p9) & mask:
                            u5 = ins + 1
                            pv = r32(slot + ins * 4)
                            w32(slot + ins * 4, p9)
                            w32(pp, pv)
                        u17 += 1
                        ins = u5
                    if u5 != la:
                        la = u5 - 1
                    nm = mask >> 1
                    mask = nm | 0x8000
                    if nm & 1:
                        break
                else:
                    la += 1
        # C: rebalance the groups
        la = 0
        n_groups = r16u(0x0A)
        ustk = (n_groups - 1) & 0xFFFF
        moved = 0
        if n_groups:
            while True:
                pgc = gc + la * 2
                p2 = symt + la * 4
                g = r16u(pgc)
                if g == 0:
                    la += 1
                else:
                    p1 = r32(p2 + 4)
                    w_first = r16u(r32(r32(p2)))
                    w_last = r16u(r32(p1 - 4))
                    w_last2 = r16u(r32(p1 - 8))
                    if g < 3 or ((num - 1) & 0xFFFF) == la or w_first < w_last + w_last2:
                        p16 = p2 + 4
                        found = False
                        acc = r16u(r32(p1 - 4))
                        u17 = la + 2
                        while u17 < n_groups:
                            p4 = symt + u17 * 4
                            acc = (acc - r16s(r32(r32(p4)))) & 0xFFFF
                            gcnt17 = r16u(gc + u17 * 2)
                            wn = r16u(r32(r32(p4) + 4))
                            if gcnt17 > 1 and ((acc & 0x8000) or acc < wn):
                                found = True
                                break
                            u17 += 1
                        if not found:
                            la += 1
                        else:
                            w16(pgc, r16s(pgc) - 1)
                            moved += 1
                            la += 1
                            w32(p16, r32(p16) - 4)
                            w16(gc + la * 2, r16s(gc + la * 2) + 2)
                            w32(p2 + 8, r32(p2 + 8) + 4)
                            if la < ((u17 - 1) & 0xFFFF):
                                span = u17 - 1 - la
                                la += span
                                for _ in range(span):
                                    w32(p16 + 8, r32(p16 + 8) + 4)
                                    p16 += 4
                            w16(gc + la * 2, r16s(gc + la * 2) + 1)
                            w32(p16 + 4, r32(p16 + 4) + 4)
                            w16(gc + 2 + la * 2, r16s(gc + 2 + la * 2) - 2)
                            if r16s(gc + ustk * 2) == 0:
                                n_groups -= 1
                                w16(0x0A, n_groups)
                                ustk = (ustk - 1) & 0xFFFF
                            la = 0
                    else:
                        moved += 1
                        w16(pgc - 2, r16s(pgc - 2) + 1)
                        w16(pgc, r16s(pgc) - 3)
                        w16(gc + 2 + la * 2, r16s(gc + 2 + la * 2) + 2)
                        w32(p2, r32(p2) + 4)
                        w32(p2 + 4, r32(p2 + 4) - 8)
                        if ustk == la:
                            n_groups += 1
                            w16(0x0A, n_groups)
                            ustk = (ustk + 1) & 0xFFFF
                        la = 0
                if la >= n_groups:
                    break
        # the periods
        if moved < 0x10:
            if moved < 8 and r16u(0x2E) != 1:
                w16(0x02, r16u(0x02) << 1)
                w16(0x2C, r16u(0x2C) >> 1)
                w16(0x2E, r16u(0x2E) >> 1)
        else:
            w16(0x02, r16u(0x32))
            w16(0x2E, r16u(0x30))
        w16(0x00, r16u(0x02))
        if r16u(0x2C) == 0:
            w16(0x2C, r16u(0x2E))

    def decode(self, bi):
        buf = bi.buf
        if bi.pos >= bi.end:
            raise RtpError("bit stream ends early")
        r16u = self.r16u
        bl = bi.bl
        val = ((1 << bl) - 1) & buf[bi.pos]
        idx = bl - 1
        tot = bl
        lim = self.r32(0x10)
        if val < r16u(lim + idx * 8):
            while True:
                bi.pos += 1
                if bi.pos >= bi.end:
                    raise RtpError("bit stream ends early")
                idx += 8
                tot += 8
                val = (((val & 0xFF) << 8) | buf[bi.pos]) & 0xFFFF
                if val >= r16u(lim + idx * 8):
                    break
        idx -= 1
        cnt = (tot - 1) & 0xFF
        shifted = 0
        mlen = len(self.m)
        if cnt:
            while True:
                lo = lim + 2 + idx * 8
                threshold = r16u(lo) if 0 <= lo < mlen - 1 else 0
                if val < threshold:
                    break
                idx -= 1
                cnt -= 1
                val >>= 1
                shifted += 1
                if cnt == 0:
                    break
        level = (idx + 1) & 0xFFFF
        slot_arr = self.r32(self.r32(0x20) + level * 4)
        k = (val - self.r16s(lim + level * 8)) & 0xFFFF
        p = self.r32(slot_arr + k * 4)
        sym = ((p - self.r32(0x18)) >> 1) & 0xFFFF
        if shifted == 0:
            shifted = 8
            bi.pos += 1
        bi.bl = shifted
        if self.update_freq(sym):
            self.rebuild()
            self.build_limits(0)
        if sym == r16u(0x24):
            raw = bi.bits(r16u(0x06))
            self.build_limits(self.add_symbol(raw))
            return raw
        return sym


def decompress(buf, offset, size, max_output):
    """Unpack a record's compressed stream. Returns (bytes, the offset just
    past the stream)."""
    end = min(offset + size, len(buf)) if size else len(buf)
    bi = _Bits(buf, offset, end)
    magic = bi.bits(16)
    if magic != 0xB59C:
        raise RtpError(f"bad stream magic {magic:#06x} at {offset:#x}")
    use_raw = bi.bits(8)
    bi.bits(8)
    init_period = bi.bits(12)
    upd_period = bi.bits(12)
    dist_bits = 7 if bi.bits(4) == 8 else 6
    lit = None if use_raw else _Huff(8, 0x10, init_period, upd_period)
    lens = _Huff(6, 0x0C, init_period, upd_period)
    dists = _Huff(6, 0x0C, init_period, upd_period)
    out = bytearray()
    while len(out) < max_output:
        if bi.bit() == 0:
            out.append(lit.decode(bi) if lit else bi.bits(8))
            continue
        lo = bi.bits(dist_bits)
        dist = (dists.decode(bi) << dist_bits) | lo
        if dist == 0:
            break
        length = lens.decode(bi) & 0x7F
        back = dist + 1
        n = min(length, max_output - len(out))
        start = len(out) - back
        if start >= 0 and n <= back:
            out += out[start:start + n]
        else:
            for _ in range(n):
                pos = len(out)
                out.append(out[pos - back] if pos >= back else 0)
    return bytes(out), bi.pos + (0 if bi.bl == 8 else 1)


# --- the opcode interpreter (rtptool's apply.rs) ---------------------------

def run_opcodes(src, ops, dest_size, src_count):
    """Make the destination file from `src` with an opcode stream."""
    r = _Reader(ops)
    out = bytearray(dest_size)
    pos = poke = 0
    gaps = []
    templates = []

    def grow(n):
        if n > len(out):
            out.extend(bytes(n - len(out)))

    def copy(adv, off, cnt):
        nonlocal pos
        if adv:
            gaps.append((pos, adv))
            pos += adv
        grow(pos + cnt)
        chunk = src[off:off + cnt]
        out[pos:pos + len(chunk)] = chunk
        pos += cnt

    def fill(seek, pat, cnt):
        nonlocal pos
        if seek:
            gaps.append((pos, seek))
            pos += seek
        grow(pos + cnt)
        if pat and any(pat):
            out[pos:pos + cnt] = (pat * (cnt // len(pat) + 1))[:cnt]
        pos += cnt

    def add(at, width, delta):
        if at < 0:
            return
        grow(at + width)
        cur = int.from_bytes(out[at:at + width], "little")
        v = (cur + delta) & ((1 << (8 * width)) - 1)
        out[at:at + width] = v.to_bytes(width, "little")

    def s8(b):
        return b - 256 if b >= 128 else b

    while r.pos < len(ops):
        op = r.u8()
        if op == 0x01:
            break
        elif op == 0x02:
            r.vli()
            pos = poke = 0
        elif op in (0x03, 0x04):
            adv = r.vli() if op == 0x04 else 0
            if src_count >= 2:
                r.vli()
            off = r.vli()
            copy(adv, off, r.vli())
        elif op == 0x05:
            if dest_size > pos:
                gaps.append((pos, dest_size - pos))
            for off, ln in gaps:
                grow(off + ln)
                out[off:off + ln] = r.take(ln)
            gaps.clear()
        elif op == 0x06:
            poke += r.vli()
            add(poke, 1, s8(r.u8()))
        elif op in (0x07, 0x0E):
            poke = 0
            delta = s8(r.u8())
            for _ in range(r.vli()):
                poke += r.vli()
                add(poke, 1, delta)
        elif op == 0x08:
            if src_count >= 2:
                r.vli()
            off = r.vli()
            templates.append((off, r.vli()))
        elif op in (0x09, 0x0A):
            adv = r.vli() if op == 0x0A else 0
            idx = r.vli()
            if idx >= len(templates):
                raise RtpError(f"template {idx} out of range")
            copy(adv, *templates[idx])
        elif op in (0x0B, 0x0C):
            seek = r.vli() if op == 0x0C else 0
            fill(seek, b"", r.vli())
        elif op == 0x0D:
            poke = 0
            for _ in range(r.vli()):
                poke += r.vli()
                add(poke, 1, s8(r.u8()))
        elif op in (0x0F, 0x10):
            width = 2 if op == 0x0F else 4
            poke = 0
            delta = int.from_bytes(r.take(width), "little", signed=True)
            for _ in range(r.vli()):
                poke += r.vli()
                add(poke, width, delta)
        elif 0x11 <= op <= 0x16:
            seek = r.vli() if op >= 0x14 else 0
            pat = r.take((1, 2, 4)[(op - 0x11) % 3])
            fill(seek, pat, r.vli())
        else:
            raise RtpError(f"unknown opcode {op:#04x} at {r.pos - 1}")
    del out[dest_size:]
    return bytes(out)


def checksum_w1(data):
    """The 31-bit rolling checksum of an entry (w1)."""
    w = 0
    for c in data:
        t = w ^ c
        w = ((t << 8) | (t >> 23)) & 0x7FFFFFFF
    return w


def apply_record(patch, rec, src=b""):
    """The new contents of the file of `rec`, made from `src` (the old
    contents; nothing for a NEW record). Checks the source's checksum."""
    if rec.type == MODIFY and rec.src and rec.src[0].w2 and checksum_w2(src) != rec.src[0].w2:
        raise RtpError(f"{rec.name}: the old file is not the version the patch expects")
    if rec.type == MODIFY:
        ops, _ = decompress(patch.raw, rec.offset, rec.length, max(rec.size * 4, 0x400000))
        data = run_opcodes(src, ops, rec.size, len(rec.src))
    elif rec.type == ADD:
        # a whole file: the stream is the file itself
        data, _ = decompress(patch.raw, rec.offset, rec.length, rec.size)
    else:
        raise RtpError(f"{rec.name}: a {TYPE_NAMES[rec.type]} record, not supported")
    want = rec.dst[0]
    if len(data) != want.size or checksum_w2(data) != want.w2 or checksum_w1(data) != want.w1:
        raise RtpError(f"{rec.name}: the result does not have the size and checksums the patch gives")
    return data


def main(argv):
    if len(argv) != 3 or argv[1] != "list":
        print("usage: rtpatch.py list <patch.exe|.rtp>", file=sys.stderr)
        return 2
    with open(argv[2], "rb") as f:
        p = Patch(f.read())
    print(f"RTPatch format {p.version >> 8}.{p.version & 0xFF:02x}, flags {p.flags:#06x}, "
          f"{len(p.records)} records, end {p.end:#x} of {len(p.raw):#x}")
    for d in p.dirs:
        print(f"  dir    {d!r}")
    for loc in p.locate:
        print(f"  locate {loc!r}")
    for reg in p.registry:
        print(f"  reg    {reg!r}")
    if p.run:
        print(f"  run    {p.run!r}")
    for rec in p.records:
        print(f"  {TYPE_NAMES[rec.type]:7} {rec.size:10} {rec.length:9}  {rec.name}"
              + (f"  ({rec.src_path} -> {rec.dst_path})" if rec.src_path is not None else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
