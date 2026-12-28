#!/usr/bin/env python3
"""The archives of a game directory.

  build/package.py <game dir> public|private...

  out/<name>-public.tar.gz    everything that did not come from the retail
                              game, with an install script for each platform
                              (build/mkinstall.py): the player's own disc
                              gives the rest. This is the one to give to
                              other people. SHA256SUMS lists its files, and
                              RETAIL.sha256 the files that the disc gives
  out/<name>-private.tar.gz   the full game directory, with the data of the
                              disc: only for your own machines

Each unpacks to the directory <name>/. MANIFEST.txt says what goes in, and
where each file came from: a file that is not in it (a saved game, a
profile, a log) never goes into an archive. The settings files are those of
assets/update/, not the ones that somebody edited in the game directory.

A game directory that was built without the retail game (out/<name>-nodiscs/,
NOT-PLAYABLE.txt) gives the same public archive, and it has no private one.
The same files always give the same archive (no times, no user names).
"""
import gzip
import hashlib
import os
import sys
import tarfile
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RETAIL = ("data ", "THIRD-PARTY kiss-eu-1.13:")
MTIME = 946684800       # 2000-01-01
# the terms of the libraries in the modern build
LICENSES = {"licenses/FFmpeg-LGPL-2.1.txt": "ext/ffmpeg/COPYING.LGPLv2.1",
            "licenses/OpenMiles.txt": "ext/openmiles/LICENSE"}


def rows(game):
    out = {}
    for line in open(os.path.join(game, "MANIFEST.txt"), encoding="utf-8"):
        if not line.startswith("#"):
            origin, path = line.rstrip("\n").split("\t")
            out[path] = origin
    return out


def write(path, name, files):
    """files: {path in the archive: the file on disk}"""
    with open(path + ".part", "wb") as raw, \
            gzip.GzipFile("", "wb", 6, raw, MTIME) as gz, \
            tarfile.open(fileobj=gz, mode="w", format=tarfile.GNU_FORMAT) as tar:
        def add(info, data=None):
            info.mtime = MTIME
            tar.addfile(info, data)
        for d in ("", "/Save"):
            info = tarfile.TarInfo(name + d)
            info.type, info.mode = tarfile.DIRTYPE, 0o755
            add(info)
        for rel in sorted(files, key=str.lower):
            info = tarfile.TarInfo(f"{name}/{rel}")
            info.size = os.path.getsize(files[rel])
            info.mode = 0o755 if rel.endswith((".sh", ".command")) else 0o644
            with open(files[rel], "rb") as f:
                add(info, f)
    os.replace(path + ".part", path)
    print(f"   {os.path.relpath(path, REPO)}: {os.path.getsize(path) / 1e6:.0f} MB, {len(files)} files")


def main():
    if len(sys.argv) < 3 or set(sys.argv[2:]) - {"public", "private"}:
        sys.exit(__doc__)
    game = os.path.abspath(sys.argv[1])
    name = os.path.basename(game).removesuffix("-nodiscs")
    out = os.path.join(os.path.dirname(game), name)
    manifest = rows(game)
    ours, retail = {"MANIFEST.txt": os.path.join(game, "MANIFEST.txt")}, {}
    for rel, origin in manifest.items():
        path = os.path.join(game, rel)
        if origin.startswith("asset "):
            path = os.path.join(REPO, origin.split(" ", 1)[1])
        (retail if origin.startswith(RETAIL) else ours)[rel] = path
    for rel, src in LICENSES.items():
        if any(o.startswith("EXT ") for o in manifest.values()):
            ours[rel] = os.path.join(REPO, src)
    ours["licenses/LICENSE_NOTES.md"] = os.path.join(REPO, "docs", "LICENSE_NOTES.md")
    if "private" in sys.argv[2:]:
        if os.path.exists(os.path.join(game, "NOT-PLAYABLE.txt")):
            sys.exit(f"package.py: {game} was built without the retail game: it has no private archive")
        write(out + "-private.tar.gz", name, {**ours, **retail})
    if "public" in sys.argv[2:]:
        with tempfile.TemporaryDirectory() as tmp:
            sys.stdout.flush()
            if os.spawnl(os.P_WAIT, sys.executable, "python3", os.path.join(REPO, "build", "mkinstall.py"), game, tmp):
                sys.exit(1)
            for f in ("linux-install.sh", "windows-install.bat", "mac-install.command", "RETAIL.sha256"):
                ours[f] = os.path.join(tmp, f)
            left = open(os.path.join(tmp, "disc-files.txt")).read().split("\n")[:-1]
            if sorted(left) != sorted(retail):
                sys.exit("package.py: the install scripts do not give all the retail files")
            for rel, path in ours.items():      # no copy of a disc file, whatever its name
                if os.path.getsize(path) > 10 << 20 and not manifest.get(rel, "").startswith("asset "):
                    sys.exit(f"package.py: {rel} is very large: is it from the disc?")
            sums = os.path.join(tmp, "SHA256SUMS")
            with open(sums, "w", encoding="utf-8") as f:
                for rel in sorted(ours, key=str.lower):
                    with open(ours[rel], "rb") as g:
                        f.write(f"{hashlib.file_digest(g, 'sha256').hexdigest()}  {rel}\n")
            ours["SHA256SUMS"] = sums
            write(out + "-public.tar.gz", name, ours)


if __name__ == "__main__":
    main()
