#!/usr/bin/env python3
"""gamedir.py -- the retail game's part of a game directory (build/all.sh).

    build/gamedir.py data <retail dir>|- <game dir>
    build/gamedir.py built <game dir> <variant> <src>=<name>...

`data` puts the data and the third-party runtime of the retail game
(out/retail/kiss-eu-1.13, build/retail.sh) into <game dir>. It reads the
list of files from <retail dir>/.retail-files and sorts each file:

  built here    the binaries in BUILT: not copied
  not used      NOT_USED: not copied
  third-party   THIRD_PARTY (Miles, Smacker: no source): copied
  settings      SETTINGS: copied one time. The player can edit them, thus an
                existing one is kept
  patches       the data files of the patches, from assets/update/
                (build/assets.py)
  music         copied: the music system writes into the directory of the
                music that it plays
  other data    a hard link to the retail file, or a copy on a different
                file system. The game only reads these files

With - in place of the retail directory (NODISCS=1), it writes the same rows
to MANIFEST.txt from build/retail-files.txt, but it copies only the files of
the patches: build/package.py makes the same public archive from it.

In the modern build (KISSSRC_CFLAGS has KISSSRC_MODERN), the Miles files and
smackw32.dll of the retail game are not copied. `built` puts the open ones
there in their place (OPEN, from out/ext/: build/ext.sh).

`built` also puts Microsoft's DirectMusic there (build/directmusic/README.md).

A binary that is in none of these lists is an error. `built` copies our
binaries. The two write <game dir>/MANIFEST.txt, which
`ext/tools/retailextract.py audit` reads.
"""
import hashlib
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "ext" / "tools"))
import assets  # noqa: E402
import discs  # noqa: E402
from retailextract import Manifest, Retail  # noqa: E402

BUILT = {"client.exe", "server.dll", "d3d.ren", "cshell.dll", "object.lto", "cdaudio.dll",
         "ima.dll", "de_msg.dll", "cres.dll", "sres.dll", "psycho.exe", "dedicated.exe"}
THIRD_PARTY = {"mss32.dll", "mss16.dll", "mssb16.tsk", "mssa3d.m3d", "mssds3dh.m3d",
               "mssds3ds.m3d", "msseax.m3d", "mssfast.m3d", "mssrsx.m3d", "smackw32.dll"}
OPEN = {"mss32.dll": "OpenMiles (ext/openmiles)",
        "smackw32.dll": "src/modern/smackw32/ on FFmpeg (ext/ffmpeg)"}
MODERN = "KISSSRC_MODERN" in os.environ.get("KISSSRC_CFLAGS", "")
if MODERN:
    BUILT.add("psycholauncher.exe")
SETTINGS = {"default.cfg", "server.cfg", "server_bighead.cfg", "maplists/default_map_list.txt"}
# Miles/ is a second copy of the Miles files, which nothing reads. The
# other is the installer of GameSpy Arcade, a service that is gone.
NOT_USED = ("miles/", "aphexinstallfull10b5.exe")
PREFIX = "game/"
REPO = Path(__file__).resolve().parent.parent
DIRECTMUSIC = REPO / "ext" / "toolchains" / "directmusic-5.3.1.904"


def directmusic(gamedir, man):
    """Microsoft's DirectMusic as ms_<name>.dll, and the manifest that makes
    client.exe use it. The music does not work with Wine's DirectMusic."""
    for line in (DIRECTMUSIC / "SHA256SUMS").read_text().splitlines():
        if not line.strip():
            continue
        want, name = line.split()
        new = (DIRECTMUSIC / name).read_bytes()
        if hashlib.sha256(new).hexdigest() != want:
            sys.exit(f"gamedir.py: {name} is not the file in SHA256SUMS")
        (gamedir / f"ms_{name}").write_bytes(new)
        man.add(f"ms_{name}", f"THIRD-PARTY Microsoft DirectMusic: ext/toolchains/{DIRECTMUSIC.name}/{name}")
    m = "client.exe.manifest"
    (gamedir / m).write_bytes((REPO / "build" / "directmusic" / m).read_bytes())
    man.add(m, f"ours build/directmusic/{m}")


def data(retaildir, gamedir):
    r = None if retaildir == "-" else Retail(retaildir)
    name = r.name if r else discs.RELEASE
    update = assets.wanted()
    gamedir = Path(gamedir)
    gamedir.mkdir(parents=True, exist_ok=True)
    man = Manifest(gamedir)
    man.rows = {}       # (written again by each build)
    count = {}
    for p in (r.files if r else [f.path for f in discs.List().files]):
        if not p.startswith(PREFIX):
            continue
        rel = p[len(PREFIX):]
        low = rel.lower()
        dest = gamedir / rel
        if low in BUILT or low.startswith(NOT_USED):
            continue
        if low in THIRD_PARTY and MODERN:
            continue
        if rel in update:
            if not (low in SETTINGS and dest.exists()):
                new = (Path(assets.UPDATE) / rel).read_bytes()
                dest.parent.mkdir(parents=True, exist_ok=True)
                if not dest.exists() or dest.read_bytes() != new:
                    tmp = dest.with_name(dest.name + ".part")
                    tmp.write_bytes(new)
                    tmp.replace(dest)
            count["asset"] = count.get("asset", 0) + 1
            man.add(rel, f"asset assets/update/{rel}")
            continue
        kind = "THIRD-PARTY" if low in THIRD_PARTY else "data"
        if not r:
            pass
        elif low in THIRD_PARTY:
            r.copy_if_changed(p, dest)
        elif r.head(p) == b"MZ":
            sys.exit(f"gamedir.py: {p} is a binary that no list has")
        elif low.startswith("music/"):
            r.copy_own(p, dest)
        else:
            r.link_if_changed(p, dest)
        count[kind] = count.get(kind, 0) + 1
        man.add(rel, f"{kind} {name}:{rel}")
    man.save()
    print(f"== {count.get('data', 0)} data files, {count.get('asset', 0)} of the patches, {count.get('THIRD-PARTY', 0)} third-party files")


def built(gamedir, variant, specs):
    gamedir = Path(gamedir)
    man = Manifest(gamedir)
    names = set()
    for spec in specs:
        src, name = spec.split("=", 1)
        new = Path(src).read_bytes()
        dest = gamedir / name
        if not dest.exists() or dest.read_bytes() != new:
            tmp = dest.with_name(dest.name + ".part")
            tmp.write_bytes(new)
            tmp.replace(dest)
        names.add(name.lower())
        man.add(name, f"built ({variant}) {src}")
        if "debug" in variant:      # the symbols, beside the binary
            for x in (".pdb", ".map"):
                sym = Path(src).with_suffix(x)
                if sym.exists():
                    out = Path(name).with_suffix(x).name
                    (gamedir / out).write_bytes(sym.read_bytes())
                    man.add(out, f"built ({variant}) {sym}")
    if names != BUILT:
        sys.exit(f"gamedir.py: the binaries are not those of BUILT: {sorted(names ^ BUILT)}")
    for f in sorted((Path(__file__).resolve().parent / "game-scripts").iterdir()):
        text = f.read_text()
        dest = gamedir / f.name
        dest.write_text(text, newline="\r\n" if f.suffix == ".bat" else "\n")
        if f.suffix == ".sh":
            dest.chmod(0o755)
        man.add(f.name, f"ours build/game-scripts/{f.name}")
    if MODERN:
        ext = Path(os.environ.get("KISSSRC_EXT_OUT", REPO / "out" / "ext"))
        for name, what in OPEN.items():
            (gamedir / name).write_bytes((ext / name).read_bytes())
            man.add(name, f"EXT {what} (build/ext.sh)")
    directmusic(gamedir, man)
    (gamedir / "Save").mkdir(exist_ok=True)
    man.save()
    print(f"== {len(specs)} binaries of our build")


if __name__ == "__main__":
    a = sys.argv[1:]
    if len(a) == 3 and a[0] == "data":
        data(a[1], a[2])
    elif len(a) > 3 and a[0] == "built":
        built(a[1], a[2], a[3:])
    else:
        sys.exit(__doc__)
