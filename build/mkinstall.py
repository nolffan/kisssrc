#!/usr/bin/env python3
"""The install scripts of a game directory's public archive.

  build/mkinstall.py <gamedir> <outdir> [--write-doc]
  build/mkinstall.py --scan-usa <the USA disc's .iso>

The public archive (build/package.sh) has no file of the retail discs. The
player puts them in the game directory with one script for each platform:

  linux-install.sh       bash, coreutils and python3
  windows-install.bat    PowerShell 5.1, which Windows 10 and 11 have
  mac-install.command    the Perl of macOS, for CrossOver or another Wine

  (no option)  the full install, from an image of the Europe disc or of the
               USA disc (.iso, .bin/.cue, or a .zip of them); then
               --prepare; then --verify
  --prepare    gives the retail files that the player copied from an
               installed game the names (capitals and small letters) that
               the game needs, and makes Save/
  --verify     checks each retail file against RETAIL.sha256

The code of the scripts is in build/install/, and comes from shogosrc's.
This program puts a list of the files at the end of each one:

  KISSINSTALL 3
  D <id> <size> <SHA-256> <name>      the .iso of a disc
  R <id> <size>                       the size of its raw .bin
  S <name> <id>...                    a set of discs: one set is sufficient
  V <n> <size> <SHA-256> <path>       a retail file
  W copy <id>:<offset>:<length>       where it is on a disc (2048-byte sectors)
  F <path> <size> <SHA-256> - <n>     a file of the game directory, from V n
  C <length>                          its bytes
  E                                   its end

The data files on the two discs are the same. Only client.exe and d3d.ren
are different, and the game directory has our own. The files of Third Law's
patches are in the archive (assets/update/), thus a script asks only for a
disc.

This program needs no disc and no retail game. It reads the game
directory's MANIFEST.txt, build/retail-files.txt (the Europe disc) and
build/disc-usa.txt (the USA disc; --scan-usa writes it). If the retail files
are in the game directory, it checks them.

It writes the three scripts to <outdir>; disc-files.txt, the files that the
archive must not have; and RETAIL.sha256. The tables in docs/INSTALL.md come
from the same data: if they are not correct, the program stops, and
--write-doc writes them.
"""
import hashlib
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "build"))
import discs  # noqa: E402

SCRIPTS = os.path.join(REPO, "build", "install")
DOC = os.path.join(REPO, "docs", "INSTALL.md")
USA = os.path.join(REPO, "build", "disc-usa.txt")
MARKER = "__KISS_INSTALL_DATA__"
SECTOR, RAW_SECTOR = discs.SECTOR, discs.RAW_SECTOR
# Miles and Smacker: only the legacy build needs them
LEGACY = re.compile(r"(mss.*|smackw32\.dll)$", re.I)


def disc_sources():
    """{SHA-256: (path, size, offset on the Europe disc)}"""
    out = {}
    for f in discs.List().files:
        if f.kind == "copy" and len(f.ranges) == 1:
            out.setdefault(f.sha, (f.path[len("game/"):], f.size, f.ranges[0][1]))
    return out


def read_usa():
    disc, offsets = None, {}
    for line in open(USA, encoding="utf-8"):
        f = line.rstrip("\n").split("\t")
        if f[0] == "D":
            disc = (int(f[1]), f[2], f[3])
        elif f[0] == "U":
            offsets[f[1]] = int(f[2])
    return disc, offsets


def scan_usa(path):
    img = discs.Image(path)
    if img.raw or not img.volume() or img.volume()[0] != "KPC":
        sys.exit("mkinstall: give the .iso of the USA disc")
    iso = discs.Iso(img)
    lines = ["# The files of the USA disc (redump 57571), for the install scripts\n"
             "# (build/mkinstall.py --scan-usa writes this list). Each is the same as the\n"
             "# file of the Europe disc: the same SHA-256.\n"
             "# D <image size> <SHA-256 of the .iso> <redump name>\n"
             "# U <path> <offset in the .iso>\n",
             f"D\t{img.length}\t{discs.sha256_file(path)}\tKISS Psycho Circus - The Nightmare Child (USA)\n"]
    other = []
    for sha, (rel, size, _off) in sorted(disc_sources().items(), key=lambda i: i[1][0].lower()):
        for ext, sz in [v for k, v in iso.files.items() if ("/" + k).lower().endswith("/" + rel.lower())]:
            h = hashlib.sha256()
            for b in img.chunks(ext * SECTOR, sz):
                h.update(b)
            if (sz, h.hexdigest()) == (size, sha):
                lines.append(f"U\t{rel}\t{ext * SECTOR}\n")
                break
        else:
            other.append(rel)
    with open(USA, "w", encoding="utf-8") as f:
        f.writelines(lines)
    print(f"   {len(lines) - 2} files -> build/disc-usa.txt; different on the two discs: {other or 'none'}")


def doc_blocks(text):
    return {m.group(1): (m.start(2), m.end(2)) for m in re.finditer(
        r"^<!-- retail-files (\S+) -->\n(.*?)^<!-- end retail-files \1 -->", text, re.M | re.S)}


def check_doc(blocks, write):
    text = open(DOC, encoding="utf-8").read()
    for name, want in blocks.items():
        have = doc_blocks(text).get(name)
        if not have:
            sys.exit(f"mkinstall: docs/INSTALL.md has no block {name}")
        if text[have[0]:have[1]] == want:
            continue
        if not write:
            sys.exit(f"mkinstall: the block {name} of docs/INSTALL.md is not correct: "
                     "use build/mkinstall.py <gamedir> <outdir> --write-doc")
        text = text[:have[0]] + want + text[have[1]:]
    if write:
        with open(DOC, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)


def table(rows):
    """A table of files; the files of a directory are one row."""
    count = {}
    for rel in rows:
        d = rel.rsplit("/", 1)[0] + "/" if "/" in rel else rel
        count.setdefault(d, []).append(rel)
    out = ["| File or directory | Files |\n", "|---|---|\n"]
    return "".join(out + [f"| `{d}` | {len(v)} |\n" for d, v in count.items()])


def main():
    args = [a for a in sys.argv[1:] if a != "--write-doc"]
    if len(args) == 2 and args[0] == "--scan-usa":
        return scan_usa(args[1])
    if len(args) != 2:
        sys.exit(__doc__)
    game, outdir = args
    sources = disc_sources()
    retail = {f.path[len("game/"):]: f for f in discs.List().files}
    usa_disc, usa = read_usa()
    eu = discs.List().discs["eu"]

    records, sums, rows, vlines = [], [], {"game": [], "legacy": []}, []
    wanted = []
    for line in open(os.path.join(game, "MANIFEST.txt"), encoding="utf-8"):
        m = re.match(rf"(data|THIRD-PARTY) {re.escape(discs.RELEASE)}:([^\t]+)\t([^\n]+)$", line)
        if m:
            wanted.append((m.group(3), retail[m.group(2)]))
    if not wanted:
        sys.exit("mkinstall: MANIFEST.txt has no file of the retail game")
    for n, (rel, f) in enumerate(sorted(wanted, key=lambda w: w[0].lower()), 1):
        if f.sha not in sources or sources[f.sha][0] not in usa:
            sys.exit(f"mkinstall: {rel} is not the same on the two discs")
        if re.search(r"[\s\"'`$\\%!|]", rel):
            sys.exit(f"mkinstall: {rel}: a name that the scripts do not quote")
        path, size, off = sources[f.sha]
        vlines += [f"V {n} {size} {f.sha} {path}", f"W copy eu:{off}:{size}", f"W copy us:{usa[path]}:{size}"]
        records += [f"F {rel} {size} {f.sha} - {n}", f"C {size}", "E"]
        sums.append(f"{f.sha}  {rel}\n")
        rows["legacy" if LEGACY.match(rel) else "game"].append(rel)
        here = os.path.join(game, rel)
        if not os.path.isfile(os.path.join(game, "NOT-PLAYABLE.txt")) and discs.sha256_file(here) != f.sha:
            sys.exit(f"mkinstall: {here} is not the retail file")
    check_doc({n: table(r) for n, r in rows.items() if r}, "--write-doc" in sys.argv)

    data = ["KISSINSTALL 3"]
    for ident, (size, sha, name) in (("eu", (eu.size, eu.sha, eu.name)), ("us", usa_disc)):
        data += [f"D {ident} {size} {sha} {name}", f"R {ident} {size // SECTOR * RAW_SECTOR}"]
    data += ["S Europe eu", "S USA us"] + vlines + records
    tail = MARKER + "\n" + "\n".join(data) + "\n"

    os.makedirs(outdir, exist_ok=True)

    def read(name):
        return open(os.path.join(SCRIPTS, name), encoding="ascii").read()

    def write(name, text, newline="\n"):
        path = os.path.join(outdir, name)
        with open(path, "w", encoding="ascii", newline=newline) as f:
            f.write(text)
        os.chmod(path, 0o755 if "install" in name else 0o644)
    write("linux-install.sh", read("linux-install.sh") + tail)
    perl = read("mac-install.command")
    if not perl.endswith("\n__END__\n"):
        sys.exit("mkinstall: mac-install.command must end with __END__")
    write("mac-install.command", perl + tail)
    psm = "#__KISS_PS__\n"
    write("windows-install.bat", read("windows-install.head.bat") + psm + read("windows-install.ps1")
          + psm + tail, "\r\n")
    write("disc-files.txt", "".join(s[66:] for s in sums))
    write("RETAIL.sha256", "".join(sums))
    print(f"   install scripts: {len(sums)} files of the disc")


if __name__ == "__main__":
    main()
