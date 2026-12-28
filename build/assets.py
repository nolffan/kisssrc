#!/usr/bin/env python3
"""The files of Third Law's patches in assets/update/.

  build/assets.py list                 the files
  build/assets.py write <retail dir>   write assets/update/ from the retail game
  build/assets.py check <retail dir>   check assets/update/ against it

Third Law published the 1.12 and 1.13 patches free of charge. assets/update/
holds the data files that the patches change or add: KPCPatch.rez, the
default settings, the settings of the server, and the text files. They have
no binaries, and there is no code in KPCPatch.rez. Thus a player needs only
the disc (build/mkinstall.py), and a build without the retail game has them
too. Each file is at its path in the game directory, and each byte is the
patch's.

build/retail-files.txt says which files the patches write (`rtp`).
build/gamedir.py copies them to the game directory. <retail dir> is
out/retail/kiss-eu-1.13 (build/retail.sh). Each build with the retail game
does the check.
"""
import os
import shutil
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "build"))
import discs  # noqa: E402

UPDATE = os.path.join(REPO, "assets", "update")
PREFIX = "game/"


def wanted():
    """{path in the game directory: (size, SHA-256)}"""
    import gamedir
    out = {}
    for f in discs.List().files:
        rel = f.path[len(PREFIX):]
        low = rel.lower()
        if (f.kind != "copy" and low not in gamedir.BUILT and low not in gamedir.THIRD_PARTY
                and not low.startswith(gamedir.NOT_USED)):
            out[rel] = (f.size, f.sha)
    return out


def listing():
    out = set()
    for d, _dirs, files in os.walk(UPDATE):
        out |= {os.path.relpath(os.path.join(d, f), UPDATE) for f in files}
    return out


def main():
    a = sys.argv[1:]
    if a == ["list"]:
        print("\n".join(wanted()))
        return 0
    if len(a) != 2 or a[0] not in ("write", "check"):
        sys.exit(__doc__)
    want, have, bad = wanted(), listing(), []
    if a[0] == "write":
        for rel in want:
            to = os.path.join(UPDATE, rel)
            os.makedirs(os.path.dirname(to), exist_ok=True)
            shutil.copyfile(os.path.join(a[1], PREFIX, rel), to)
        have = listing()
    bad += [f"missing  {r}" for r in sorted(set(want) - have)]
    bad += [f"extra    {r}" for r in sorted(have - set(want))]
    for rel in sorted(set(want) & have):
        path = os.path.join(UPDATE, rel)
        if (os.path.getsize(path), discs.sha256_file(path)) != want[rel]:
            bad.append(f"differs  {rel}")
    if bad:
        sys.exit("assets.py: assets/update/ is not the data of the patches:\n   " + "\n   ".join(bad))
    print(f"   assets/update/: the {len(want)} data files of the patches")
    return 0


if __name__ == "__main__":
    sys.exit(main())
