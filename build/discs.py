#!/usr/bin/env python3
"""Install the retail game from your own disc image and patches, and check it.

  build/discs.py install <outdir> [file ...]
  build/discs.py verify  <outdir>
  build/discs.py find    [file ...]
  build/discs.py scan    [file ...]

The retail game is KISS Psycho Circus: The Nightmare Child (Europe) at
1.13: the redump dump of the European disc, as its setup installs it
(setup type "Complete"), with Third Law's two English (UK) patches over
it, 1.12 (kpcptch_UK_to_112.exe) and then 1.13
(kpcptch_UK_112_to_113.exe). No part of it is in this repository.
build/retail-files.txt is the list of its files: for each file, its size,
its SHA-256, and where its bytes are: on the disc, or in a patch. This
script uses that list and nothing else to install the game, as the setup
and the two patches do. It runs nothing from the disc or the patches.

The files are the ones you give on the command line. If you give no files,
the script looks in $KISSSRC_ISOS, or else in isos/ at the root of the
repository. The disc image can be:

  .zip   the redump archive, which holds the .bin and the .cue (it is read
         in place; nothing is unpacked to the disk)
  .cue   a cue sheet: the .bin it names is used
  .bin   a raw image, 2352-byte MODE1 sectors (the redump dump)
  .iso   a plain image, 2048-byte sectors

The disc is recognised by the volume label and the volume size of its file
system. The image must also be one of the known-good dumps in
isos/SHA256SUMS (the .zip, the .bin and the .cue, or the .iso made from the
.bin): `install` hashes it and stops if it is not. KISSSRC_IMAGE_CHECK=0
skips that check; then the install is correct only if every file matches
the list, which is always checked. The patches are the two programs as
Third Law released them (.exe). They are recognised by their SHA-256 (the
P lines of the list), always.

The setup ("Complete": the components Program Files, Game Content, Music,
Movies and StrategyGuide) copies every file of its groups from the disc:
none is in a cabinet. The list gives the byte ranges of the disc image ("W
copy" lines), so `install` reads no file system and no setup header.

The patches are EZPatch programs (Pocket Soft's RTPatch 5.21). An RTPatch
file follows the program's last section. build/rtpatch.py reads it and
applies its records: a MODIFY record rebuilds a file from the old one, an
ADD record holds a new file whole (compressed). Each record has the size
and two checksums of the file before and after; rtpatch.py checks them.
The list gives, for each patched file, the disc bytes of the old file (if
any) and the records that make the new one ("W rtp" lines). What the
patches do:

  1.12  replaces client.exe (the engine, without the European disc's
        icd1/icd2 sections), cres.dll, cshell.dll, d3d.ren, default.cfg,
        Help.txt, ima.dll, mss32.dll, object.lto, psycho.exe, ReadMe.txt,
        server.dll, sres.dll and MapLists/default_map_list.txt; adds the
        dedicated server (dedicated.exe, dedicated.txt, server.cfg,
        server_bighead.cfg), KPCPatch.rez, changes.txt, the Miles
        providers beside mss32.dll (MSS16.DLL, MSSA3D.M3D, ...) and
        AphexInstallFull10b5.EXE. It also sets the registry value
        PatchRez=KPCPatch.rez under HKCU\\Software\\Third Law
        Interactive\\Psycho Circus Launcher\\1.0, and runs
        AphexInstallFull10b5.EXE when it is done. This script does
        neither: the build does not use the registry, and the program is
        an installer of its own.
  1.13  replaces client.exe, cshell.dll, object.lto and changes.txt.

A file the patches replace keeps the name it has on the disc (Windows does
not see the difference in case: the patches name Help.txt help.txt, for
example). A new file gets the name the patch gives it.

`install` writes the game into <outdir>/game/ (the build uses
out/retail/kiss-eu-1.13/). A file that is already correct stays. Each file
is written to <name>.part, checked, and then renamed. At the end the script
writes <outdir>/MANIFEST.txt (each file and where it came from) and
<outdir>/.retail-files, a copy of the list that it installed. `verify`
checks every file of <outdir> against the list: all the files must be
there, with the correct size and SHA-256. Exit status 0 if they are, 1 if
not. `find` shows which file is the disc and which are the patches.

Exit status 3 if the disc image or a patch is missing or is not a
known-good file: the message tells you what to supply.
"""
import hashlib
import os
import re
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rtpatch  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIST = os.path.join(REPO, "build", "retail-files.txt")
SUMS = os.path.join(REPO, "isos", "SHA256SUMS")
SECTOR = 2048
RAW_SECTOR = 2352
RAW_HEAD = 16                               # sync (12) + header (4), MODE1
SYNC = b"\x00" + b"\xff" * 10 + b"\x00"
CHUNK = 1 << 20
EXTS = (".zip", ".cue", ".bin", ".iso")     # the order they are looked at in
DISCS = ("eu",)
RELEASE = "kiss-eu-1.13"
ENV = "KISSSRC"


class Disc:
    """The disc image of the list ("D")."""
    def __init__(self, ident, label, blocks, size, sha, name):
        self.id, self.label, self.blocks = ident, label, blocks
        self.size, self.sha, self.name = size, sha, name


class PatchFile:
    """One patch program of the list ("P")."""
    def __init__(self, ident, size, sha, name):
        self.id, self.size, self.sha, self.name = ident, size, sha, name


class File:
    """One file of the install ("F"), and its way ("W": kind, disc ranges,
    patch records)."""
    def __init__(self, path, size, sha):
        self.path, self.size, self.sha = path, size, sha
        self.kind, self.ranges, self.steps = None, [], []


class List:
    def __init__(self, path=LIST):
        self.discs, self.patches, self.files = {}, {}, []
        for line in open(path, encoding="utf-8"):
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            f = line.split("\t")
            if f[0] == "D":
                self.discs[f[1]] = Disc(f[1], f[2], int(f[3]), int(f[4]), f[5], f[6])
            elif f[0] == "P":
                self.patches[f[1]] = PatchFile(f[1], int(f[2]), f[3], f[4])
            elif f[0] == "F":
                self.files.append(File(f[1], int(f[2]), f[3]))
            elif f[0] == "W":
                last = self.files[-1]
                last.kind = f[1]
                for r in f[2].split():
                    parts = r.split(":")
                    if len(parts) == 3:
                        last.ranges.append((parts[0], int(parts[1]), int(parts[2])))
                    else:
                        last.steps.append((parts[0], parts[1]))
            else:
                sys.exit(f"discs.py: {path}: an unknown line: {line[:60]}")


# --- disc images ------------------------------------------------------------

def cue_bin(path):
    """The .bin a cue sheet names (one MODE1 data track)."""
    text = open(path, encoding="latin-1").read()
    m = re.search(r'^\s*FILE\s+"([^"]+)"', text, re.M | re.I)
    if not m or not re.search(r"TRACK\s+01\s+MODE1/(2352|2048)", text, re.I):
        raise ValueError("not a cue sheet of one MODE1 data track")
    return os.path.join(os.path.dirname(path), m.group(1))


class Image:
    """The 2048-byte user data of one disc image, read from any of the
    accepted formats. Reads that go forward are cheap in all of them; a .zip
    starts to decompress again for a read that goes back."""

    def __init__(self, path):
        self.path, self.label = path, os.path.basename(path)
        self.archive = self.member = self.stream = self.f = None
        src = path
        if path.lower().endswith(".cue"):
            src = cue_bin(path)
        if path.lower().endswith(".zip"):
            self.archive = zipfile.ZipFile(path)
            members = [i for i in self.archive.infolist()
                       if i.filename.lower().endswith((".bin", ".iso"))]
            if len(members) != 1:
                raise ValueError("not one .bin or .iso in the archive")
            self.member = members[0]
            self.length = self.member.file_size
        else:
            self.f = open(src, "rb")
            self.length = os.path.getsize(src)
        self.pos, self.tail = 0, None
        self._rewind()
        head = self._read(len(SYNC))
        self.raw = head == SYNC and self.length % RAW_SECTOR == 0
        self._rewind()

    def _rewind(self):
        if self.archive:
            if self.stream:
                self.stream.close()
            self.stream = self.archive.open(self.member)
        else:
            self.f.seek(0)
        self.pos = 0

    def _seek(self, raw_off):
        if raw_off < self.pos:
            self._rewind()
        if self.archive:
            while self.pos < raw_off:      # forward: read and drop
                n = len(self.stream.read(min(CHUNK, raw_off - self.pos)))
                if not n:
                    raise EOFError
                self.pos += n
        else:
            self.f.seek(raw_off)
            self.pos = raw_off

    def _read(self, n):
        out = []
        while n:
            b = (self.stream if self.archive else self.f).read(n)
            if not b:
                break
            out.append(b)
            n -= len(b)
            self.pos += len(b)
        return b"".join(out)

    def chunks(self, off, n):
        """The user data bytes off .. off + n, in chunks."""
        if not self.raw:
            self._seek(off)
            while n:
                b = self._read(min(CHUNK, n))
                if not b:
                    raise EOFError
                n -= len(b)
                yield b
            return
        sec, within = divmod(off, SECTOR)
        per = CHUNK // SECTOR
        while n:
            if self.tail and self.tail[0] == sec:
                data = self.tail[1]         # the last sector read before
            else:
                count = min(per, (within + n + SECTOR - 1) // SECTOR)
                self._seek(sec * RAW_SECTOR)
                buf = self._read(RAW_SECTOR * count)
                if len(buf) < RAW_SECTOR:
                    raise EOFError
                buf = buf[:len(buf) - len(buf) % RAW_SECTOR]
                data = b"".join(buf[i + RAW_HEAD:i + RAW_HEAD + SECTOR]
                                for i in range(0, len(buf), RAW_SECTOR))
                self.tail = (sec + len(data) // SECTOR - 1, data[-SECTOR:])
            sec += len(data) // SECTOR
            piece = data[within:within + n]
            within = 0
            n -= len(piece)
            yield piece

    def read(self, off, n):
        return b"".join(self.chunks(off, n))

    def volume(self):
        """(volume label, volume size in blocks) of its ISO 9660 file system."""
        pvd = self.read(16 * SECTOR, SECTOR)
        if pvd[1:6] != b"CD001" or pvd[0] != 1:
            return None
        return pvd[40:72].decode("ascii", "replace").rstrip(), struct.unpack_from("<I", pvd, 80)[0]

    def sources(self):
        """The files the image is made of (the .cue and its .bin, or one file)."""
        if self.path.lower().endswith(".cue"):
            return [self.path, cue_bin(self.path)]
        return [self.path]


def read_ranges(images, ranges):
    for ident, off, n in ranges:
        yield from images[ident].chunks(off, n)


# --- finding the disc and the patches -----------------------------------------

def isos_dir():
    return os.environ.get(f"{ENV}_ISOS") or os.path.join(REPO, "isos")


def candidates(args):
    """The files to look at: the arguments, or the files in $KISSSRC_ISOS
    or isos/ (and the directories given)."""
    if args:
        out = []
        for a in args:
            out += candidates_in(a) if os.path.isdir(a) else [a]
        return out
    return candidates_in(isos_dir())


def candidates_in(d, exts=EXTS):
    if not os.path.isdir(d):
        return []
    order = {e: i for i, e in enumerate(exts)}
    names = [n for n in os.listdir(d) if os.path.splitext(n)[1].lower() in order]
    names.sort(key=lambda n: (order[os.path.splitext(n)[1].lower()], n))
    return [os.path.join(d, n) for n in names]


def sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(CHUNK), b""):
            h.update(b)
    return h.hexdigest()


def known_sums():
    """{SHA-256: name} of the known-good files (isos/SHA256SUMS)."""
    sums = {}
    if os.path.isfile(SUMS):
        for line in open(SUMS, encoding="utf-8"):
            m = re.match(r"([0-9a-f]{64}) [ *](.+)$", line.strip())
            if m:
                sums[m.group(1)] = m.group(2)
    return sums


def check_image(img, sums, say):
    """None if every file the image is made of is a known-good dump, or
    else the reason."""
    for p in img.sources():
        h = sha256_file(p)
        if h not in sums:
            return f"{os.path.basename(p)} (SHA-256 {h}) is not in isos/SHA256SUMS"
        say(f"      {os.path.basename(p)}: SHA-256 OK ({sums[h]})")
    return None


def identify(lst, paths, quiet=False, check=False):
    """({id: image} of the discs among `paths`, the first found for each;
    {id: reason} of the discs found that are not known-good dumps)."""
    say = (lambda s: None) if quiet else print
    found, bad, seen = {}, {}, set()
    sums = known_sums() if check else None
    for p in paths:
        if all(i in found for i in DISCS):
            break
        try:
            real = os.path.realpath(cue_bin(p) if p.lower().endswith(".cue") else p)
        except (OSError, ValueError):
            real = p
        if real in seen:
            continue
        seen.add(real)
        try:
            img = Image(p)
            vol = img.volume()
        except (OSError, ValueError, EOFError, KeyError, zipfile.BadZipFile) as e:
            say(f"   {os.path.basename(p)}: not read ({e})")
            continue
        for i in DISCS:
            d = lst.discs[i]
            if i not in found and vol == (d.label, d.blocks):
                say(f"   {os.path.basename(p)}: {d.name}")
                why = check_image(img, sums, say) if check else None
                if why:
                    bad[i] = why
                    say(f"      {why}")
                    break
                bad.pop(i, None)
                found[i] = img
                break
        else:
            say(f"   {os.path.basename(p)}: not the disc of this release")
    return found, bad


def find_patches(lst, args, quiet=False):
    """{id: path} of the patch programs of the list, found by SHA-256 among
    the .exe files given (or in $KISSSRC_ISOS or isos/)."""
    say = (lambda s: None) if quiet else print
    paths = []
    for a in (args or [isos_dir()]):
        if os.path.isdir(a):
            paths += candidates_in(a, (".exe",))
        elif a.lower().endswith(".exe"):
            paths.append(a)
    want = {p.sha: p for p in lst.patches.values()}
    found = {}
    for p in paths:
        if os.path.getsize(p) not in {w.size for w in want.values()}:
            continue
        h = sha256_file(p)
        if h in want and want[h].id not in found:
            found[want[h].id] = p
            say(f"   {os.path.basename(p)}: {want[h].name} (SHA-256 OK)")
    return found


def missing_message(lst, found, bad, patches):
    lines = ["error: the retail game's disc image or patches are missing or are not the known-good files."]
    for i in DISCS:
        d = lst.discs[i]
        if i in found:
            continue
        if i in bad:
            lines.append(f"  {d.name}: {bad[i]}")
        else:
            lines.append(f"  {d.name} (volume label \"{d.label}\", {d.blocks} blocks): not found")
    for p in lst.patches.values():
        if p.id not in patches:
            lines.append(f"  {p.name} ({p.size} bytes, SHA-256 {p.sha}): not found")
    lines += [
        "Put the redump dump of the disc and the two patch programs in isos/ at the",
        "root of the repository (a hard link is good: ln <file> isos/), or set",
        "KISSSRC_ISOS=<directory>. The disc can be the redump .zip, its .bin with its",
        ".cue, or a .iso of it; isos/SHA256SUMS lists the known-good files.",
        "KISSSRC_IMAGE_CHECK=0 accepts another image of the disc whose files are",
        "correct. See docs/BUILDING.md, \"What you need\".",
    ]
    return "\n".join(lines)


# --- install and verify -----------------------------------------------------

def correct(path, f):
    return os.path.isfile(path) and os.path.getsize(path) == f.size and \
        sha256_file(path) == f.sha


class Patches:
    """The patch programs, parsed when first used."""
    def __init__(self, lst, paths):
        self.lst, self.paths, self.parsed = lst, paths, {}

    def record(self, ident, name):
        if ident not in self.parsed:
            with open(self.paths[ident], "rb") as f:
                self.parsed[ident] = rtpatch.Patch(f.read())
        p = self.parsed[ident]
        for rec in p.records:
            if rec.name == name:
                return p, rec
        raise KeyError(f"{self.lst.patches[ident].name} has no record {name}")

    def apply(self, steps, data):
        for ident, name in steps:
            p, rec = self.record(ident, name)
            data = rtpatch.apply_record(p, rec, data)
        return data


def origin_of(lst, f):
    where = [f"{lst.discs[i].name}:{o}" for i, o, _n in f.ranges[:1]]
    where += [lst.patches[i].name for i, _n in f.steps]
    return ", ".join(dict.fromkeys(where))


def install(outdir, args):
    lst = List()
    check = os.environ.get(f"{ENV}_IMAGE_CHECK", "1") != "0"
    found, bad = identify(lst, candidates(args), check=check)
    patch_paths = find_patches(lst, args)
    if any(i not in found for i in DISCS) or len(patch_paths) != len(lst.patches):
        print(missing_message(lst, found, bad, patch_paths), file=sys.stderr)
        return 3
    game = os.path.join(outdir, "game")
    os.makedirs(game, exist_ok=True)
    stamp = os.path.join(outdir, ".retail-files")
    if os.path.exists(stamp):
        os.unlink(stamp)                   # not whole until the end
    patches = Patches(lst, patch_paths)
    written = kept = 0
    todo = [f for f in lst.files if not correct(os.path.join(outdir, f.path), f)]
    kept = len(lst.files) - len(todo)
    # the disc's bytes in the order of the image: one pass forward (a .zip
    # decompresses again for a read that goes back)
    todo.sort(key=lambda f: [o for _i, o, _n in f.ranges] or [-1])
    for f in todo:
        dest = os.path.join(outdir, f.path)
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        part = dest + ".part"
        try:
            if f.kind == "copy":
                chunks = read_ranges(found, f.ranges)
            else:
                old = b"".join(read_ranges(found, f.ranges))
                chunks = [patches.apply(f.steps, old)]
            h, size = hashlib.sha256(), 0
            with open(part, "wb") as out:
                for b in chunks:
                    h.update(b)
                    size += len(b)
                    out.write(b)
        except (EOFError, ValueError, zipfile.BadZipFile) as e:
            if os.path.exists(part):
                os.unlink(part)
            print(f"error: {f.path}: cannot read it from {origin_of(lst, f)} ({e or 'it ends too soon'}): "
                  f"the image is not a whole, correct copy", file=sys.stderr)
            return 1
        except rtpatch.RtpError as e:
            if os.path.exists(part):
                os.unlink(part)
            print(f"error: {f.path}: the patch does not apply ({e})", file=sys.stderr)
            return 1
        if size != f.size or h.hexdigest() != f.sha:
            os.unlink(part)
            print(f"error: {f.path} from {origin_of(lst, f)} is not the retail file "
                  f"(SHA-256 {h.hexdigest()}, the list has {f.sha})", file=sys.stderr)
            return 1
        os.replace(part, dest)
        written += 1
    with open(os.path.join(outdir, "MANIFEST.txt"), "w") as m:
        m.write(f"# {RELEASE}: where each file came from (build/discs.py)\n")
        for f in sorted(lst.files, key=lambda f: f.path.lower()):
            m.write(f"{f.path}\t{origin_of(lst, f)}\n")
    with open(LIST, "rb") as src, open(stamp, "wb") as out:
        out.write(src.read())
    print(f"   {written} files written, {kept} already correct -> {outdir}")
    return 0


def verify(outdir):
    lst = List()
    bad = []
    want = {f.path for f in lst.files} | {"MANIFEST.txt", ".retail-files"}
    for f in lst.files:
        p = os.path.join(outdir, f.path)
        if not os.path.isfile(p):
            bad.append(f"missing  {f.path}")
        elif os.path.getsize(p) != f.size or sha256_file(p) != f.sha:
            bad.append(f"changed  {f.path}")
    for top, _dirs, names in os.walk(outdir):
        for n in names:
            rel = os.path.relpath(os.path.join(top, n), outdir).replace(os.sep, "/")
            if rel not in want:
                bad.append(f"extra    {rel}")
    for line in bad:
        print(f"   {line}")
    if bad:
        return 1
    print(f"   all {len(lst.files)} files match build/retail-files.txt")
    return 0


# --- scan: the list, written again from the disc and the patches ---------------

class Iso:
    """The file system of an image, with the long names of its Joliet tree
    where it has one: {path: (extent, size)}."""
    def __init__(self, img):
        self.img, self.files = img, {}
        joliet = None
        for s in range(16, 32):
            vd = img.read(s * SECTOR, SECTOR)
            if vd[1:6] != b"CD001" or vd[0] == 255:
                break
            if vd[0] == 2 and vd[88:90] == b"%/" and vd[90:91] in b"@CE":
                joliet = vd
        pvd = joliet or img.read(16 * SECTOR, SECTOR)
        self.enc = "utf-16-be" if joliet else "latin-1"
        self._walk(*struct.unpack_from("<I4xI", pvd[156:190], 2), "")

    def _walk(self, extent, size, prefix):
        data = self.img.read(extent * SECTOR, size)
        p = 0
        while p < len(data):
            n = data[p]
            if n == 0:                      # the rest of the sector is empty
                p = (p // SECTOR + 1) * SECTOR
                continue
            ext, sz = struct.unpack_from("<I4xI", data, p + 2)
            flags, nl = data[p + 25], data[p + 32]
            name = data[p + 33:p + 33 + nl]
            p += n
            if name in (b"\0", b"\1"):
                continue
            name = name.decode(self.enc).split(";")[0]
            if flags & 2:
                self._walk(ext, sz, prefix + name + "/")
            else:
                self.files[prefix + name] = (ext, sz)

    def find(self, path):
        for k, v in self.files.items():
            if k.lower() == path.lower():
                return k, v
        raise KeyError(path)


class Cab:
    """What a setup installs, from its data1.hdr (InstallShield 6: the
    layout of unshield's version 6 and later headers, and rez's
    tools/ishdr.py for setup types, components and file groups)."""
    def __init__(self, data):
        self.d = data
        if data[:4] != b"ISc(":
            raise ValueError("not an InstallShield cabinet header")
        self.cd, = struct.unpack_from("<I", data, 12)
        (fto, _a, _b, _c, ndir, _d, _e, _nfile, fto2) = struct.unpack_from("<9I", data, self.cd + 0xc)
        self.fto, self.fto2 = fto, fto2
        table = [self.u32(fto + 4 * i) for i in range(ndir)]
        self.dirs = [self.str(fto + table[i]) for i in range(ndir)]
        self.groups = {}
        for desc in self.chain(0x3e):
            first, last = struct.unpack_from("<II", data, self.cd + desc + 0x16)
            self.groups[self.str(self.u32(desc))] = (first, last, self.opt(desc + 0x1e),
                                                     self.opt(desc + 0x3a))
        self.components = {}
        for desc in self.chain(0x3e + 4 * 71):
            n, = struct.unpack_from("<H", data, self.cd + desc + 4 + 0x6b)
            tab = self.u32(desc + 4 + 0x6b + 2)
            self.components[self.str(self.u32(desc))] = \
                [self.str(self.u32(tab + 4 * i)) for i in range(n)]
        self.setup_types = {}
        count, tab = self.u32(self.u32(0x276)), self.u32(self.u32(0x276) + 4)
        for i in range(count):
            desc = self.u32(tab + 4 * i)
            n, ctab = self.u32(desc + 12), self.u32(desc + 16)
            self.setup_types[self.str(self.u32(desc))] = \
                [self.str(self.u32(ctab + 4 * j)) for j in range(n)]

    def u32(self, off):
        return struct.unpack_from("<I", self.d, self.cd + off)[0]

    def str(self, off):
        o = self.cd + off
        return self.d[o:self.d.index(b"\0", o)].decode("latin-1")

    def opt(self, off):
        v = self.u32(off)
        return self.str(v) if v else ""

    def chain(self, base):
        out = []
        for i in range(71):
            node = self.u32(base + 4 * i)
            while node:
                _name, desc, node = struct.unpack_from("<III", self.d, self.cd + node)
                out.append(desc)
        return out

    def files(self, setup_type):
        """[(group, source folder on the disc, target, name, flags, size)] of
        the files the setup type installs into <TARGETDIR>."""
        out = []
        for comp in self.setup_types[setup_type]:
            for g in self.components[comp]:
                first, last, source, target = self.groups[g]
                if not target.startswith("<TARGETDIR>"):
                    continue                # setup's own files, DirectX
                for i in range(first, last + 1):
                    p = self.cd + self.fto + self.fto2 + i * 0x57
                    flags, size = struct.unpack_from("<HQ", self.d, p)
                    name_off, di = struct.unpack_from("<IH", self.d, p + 0x3a)
                    if flags & 8:           # invalid
                        continue
                    name = self.str(self.fto + name_off)
                    if self.dirs[di]:
                        name = self.dirs[di] + "\\" + name
                    out.append((g, source, target, name, flags, size))
        return out


DISC_NAME = "KISS Psycho Circus - The Nightmare Child (Europe)"
SETUP_TYPE = "Complete"
PATCHES = [                                 # (id, file name), in the order applied
    ("uk112", "kpcptch_UK_to_112.exe"),
    ("uk113", "kpcptch_UK_112_to_113.exe"),
]
HEAD = """\
## The retail game the build takes its data from: KISS Psycho Circus: The
## Nightmare Child (Europe), as its setup installs it ("Complete"), with
## Third Law's English (UK) patches 1.12 and 1.13 over it. This list holds
## no game data. It tells build/discs.py (`make retail`) which bytes of the
## disc image, and which records of which patch, make each file, and what
## each file must be (its size and SHA-256). `build/discs.py scan` writes it
## again from the disc and the patches.
##
## D <id> <volume label> <volume blocks> <image size> <image SHA-256> <redump name>
##   The disc image. It is recognised by its volume label and its volume
##   size (blocks of 2048 bytes). The image size and SHA-256 are those of
##   the .iso made from the redump .bin (2048-byte sectors).
## P <id> <size> <SHA-256> <file name>
##   A patch program, as Third Law released it, in the order applied.
## F <path> <size> <SHA-256>
##   One installed file: its path in the install (game/: the game
##   directory), its size and SHA-256.
## W copy <id>:<offset>:<length> ...
##   How to read the file before it: those byte ranges of the disc image
##   (of its 2048-byte-sector form), joined, are the file.
## W rtp [<id>:<offset>:<length> ...] <patch>:<record> ...
##   A file of the patches: the byte ranges (if any) are the file on the
##   disc, and each patch record, in turn, makes the next version of it
##   (build/rtpatch.py).
## The fields are separated by one TAB.
"""


def scan(args):
    """Write build/retail-files.txt again from the disc image and the
    patches."""
    found = None
    # a plain image first: the file system is read back and forth
    for p in sorted(candidates(args), key=lambda p: not p.lower().endswith(".iso")):
        try:
            img = Image(p)
            vol = img.volume()
        except (OSError, ValueError, EOFError, KeyError, zipfile.BadZipFile):
            continue
        if vol and vol[0] == "KPC":
            try:
                Iso(img).find("data1.hdr")
            except KeyError:
                continue
            found = (img, vol)
            print(f"   {os.path.basename(p)}: {DISC_NAME}")
            break
    if not found:
        sys.exit("discs.py scan: give the disc image")
    img, (label, blocks) = found
    paths = {}
    for a in (args or [isos_dir()]):
        for p in (candidates_in(a, (".exe",)) if os.path.isdir(a) else [a]):
            paths[os.path.basename(p).lower()] = p
    if any(name.lower() not in paths for _i, name in PATCHES):
        sys.exit("discs.py scan: give the two patch programs: "
                 + ", ".join(name for _i, name in PATCHES))
    lines = [HEAD]
    h, size = hashlib.sha256(), 0
    total = img.length // RAW_SECTOR * SECTOR if img.raw else img.length
    for b in img.chunks(0, total):          # the whole image, past the volume too
        h.update(b)
        size += len(b)
    lines.append(f"D\teu\t{label}\t{blocks}\t{size}\t{h.hexdigest()}\t{DISC_NAME}\n")
    iso = Iso(img)
    _, (hext, hsize) = iso.find("data1.hdr")
    cab = Cab(img.read(hext * SECTOR, hsize))
    # path (lower case) -> [path, ranges, steps, data]
    tree = {}
    for _g, source, target, name, flags, size in cab.files(SETUP_TYPE):
        if flags & 4:
            raise ValueError(f"{name}: in a cabinet (this setup copies every file from the disc)")
        sub = target[len("<TARGETDIR>"):].strip("\\")
        rel = "/".join(x for x in (sub, name) if x).replace("\\", "/")
        _, (ext, sz) = iso.find("/".join(x for x in (source, name) if x).replace("\\", "/"))
        if sz != size:
            raise ValueError(f"{name}: {sz} bytes on the disc, {size} in the header")
        tree[rel.lower()] = ["game/" + rel, [("eu", ext * SECTOR, size)], [], None]
    for ident, name in PATCHES:
        data = open(paths[name.lower()], "rb").read()
        lines.append(f"P\t{ident}\t{len(data)}\t{hashlib.sha256(data).hexdigest()}\t{name}\n")
        patch = rtpatch.Patch(data)
        for rec in patch.records:
            key = rec.name.replace("\\", "/").lower()
            if key not in tree:             # a new file: the patch's name
                tree[key] = ["game/" + rec.name.replace("\\", "/"), [], [], None]
            ent = tree[key]
            if rec.type == rtpatch.ADD:
                ent[1] = []                 # the disc's file, if any, is replaced whole
                ent[2] = []
                old = b""
            else:
                if ent[3] is None:
                    ent[3] = b"".join(read_ranges({"eu": img}, ent[1]))
                old = ent[3]
            ent[3] = rtpatch.apply_record(patch, rec, old)
            ent[2].append((ident, rec.name))
            print(f"   {ident}: {rtpatch.TYPE_NAMES[rec.type]:6} {rec.name}")
    for _k, (path, ranges, steps, data) in sorted(tree.items()):
        if steps:
            h, size = hashlib.sha256(data), len(data)
            way = " ".join([f"{i}:{o}:{n}" for i, o, n in ranges] + [f"{i}:{r}" for i, r in steps])
            kind = "rtp"
        else:
            h, size = hashlib.sha256(), 0
            for b in read_ranges({"eu": img}, ranges):
                h.update(b)
                size += len(b)
            way = " ".join(f"{i}:{o}:{n}" for i, o, n in ranges)
            kind = "copy"
        lines.append(f"F\t{path}\t{size}\t{h.hexdigest()}\n")
        lines.append(f"W\t{kind}\t{way}\n")
        print(f"   {size:11} {path}")
    with open(LIST, "w", encoding="utf-8") as out:
        out.writelines(lines)
    print(f"   {len(tree)} files -> {os.path.relpath(LIST, REPO)}")
    return 0


def main():
    a = sys.argv[1:]
    if a[:1] == ["install"] and len(a) >= 2:
        return install(a[1], a[2:])
    if a[:1] == ["verify"] and len(a) == 2:
        return verify(a[1])
    if a[:1] == ["scan"]:
        return scan(a[1:])
    if a[:1] == ["find"]:
        lst = List()
        found, bad = identify(lst, candidates(a[1:]), check=True)
        patches = find_patches(lst, a[1:])
        if any(i not in found for i in DISCS) or len(patches) != len(lst.patches):
            print(missing_message(lst, found, bad, patches), file=sys.stderr)
            return 3
        return 0
    sys.exit(__doc__)


if __name__ == "__main__":
    sys.exit(main())
