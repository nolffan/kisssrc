# Building

This file tells what the build needs and what `make retail` does.

## What you need

* **Linux with Docker.** Each step runs in a container (`docker/Dockerfile`).
  The host needs nothing else.
* **The submodules**: `git submodule update --init`.
  * `ext/toolchains/`, the compilers (`progress/COMPILERS.md` tells which).
  * `ext/tools/`, the reconstruction tools.
* **Your own image of the European disc, and the two English patches.**
  This repository does not supply them. Put them in `isos/` at the root of
  the checkout, or set `KISSSRC_ISOS=<directory>` (make mounts that
  directory read-only in the container). The directory must hold the
  files, not symbolic links to files outside it: the container cannot
  follow those. A hard link is good and uses no more disk:
  `ln <image> isos/`.

  The disc image must be the redump dump
  `KISS Psycho Circus - The Nightmare Child (Europe)`. It can be:

  * the redump `.zip` (it is read in place; nothing is unpacked to the disk);
  * its `.bin` (2352-byte MODE1 sectors), with or without its `.cue`;
  * a `.iso` made from the `.bin` (2048-byte sectors).

  The patches are Third Law's self-applying patch programs for the UK
  English release. `make retail` does not run them. It reads the patch
  data in them (`build/rtpatch.py`):

  * `kpcptch_UK_to_112.exe` (12,610,085 bytes): 1.0 to 1.12;
  * `kpcptch_UK_112_to_113.exe` (754,743 bytes): 1.12 to 1.13.

  Third Law's site (`www.thirdlaw.com/patches/KPC/112/` and `.../113/`)
  is gone. The Wayback Machine keeps the two files.

  `isos/SHA256SUMS` gives the SHA-256 of each of these files. `make retail`
  hashes the disc image and the patches that it uses and stops if one is
  not in that list. `KISSSRC_IMAGE_CHECK=0` accepts a different disc
  image; then the install is correct only if each installed file is
  correct, which is always checked. To check your files yourself:

  ```sh
  cd isos && sha256sum -c --ignore-missing SHA256SUMS
  ```

* **About 5 GB of disk**: 2.6 GB for the docker image, 0.6 GB for the disc
  image in `isos/` (none if it is a hard link), and 0.7 GB for the
  installed game in `out/retail/`.

## `make retail`

`make retail` installs the retail game into
`out/retail/kiss-eu-1.13/game/`. It does this one time; later runs only
check the files.

`build/discs.py` does the install. It does not run the setup or the
patches. It reads the bytes of each file from the disc image, as
`build/retail-files.txt` gives them, applies the patch records to them,
and checks the size and SHA-256 of each file. `build/retail-files.txt`
holds no game data. `make retail-list` (`build/discs.py scan`) writes it
again from the disc and the patches: it reads the ISO 9660 file system
(with the Joliet names), the InstallShield 6 header (`data1.hdr`) of the
setup, and the patch records.

### What the setup installs

Setup type "Complete": the components "Program Files", "Game Content",
"Movies", "Music", "StrategyGuide", "Direct X" and "Disk<1>", 142 files
into the game directory. None of them is compressed on the disc.

### What the patches change

The two patches are RTPatch 5.21 ("EZPatch") programs by Pocket Soft. The
patch data is attached after the program. `build/rtpatch.py` reads it.
It is a port of `rtptool` (MIT licence), with two more parts of the
format that these patches use (`build/rtpatch.py` tells which).

* **1.12** changes 13 files of the install (`client.exe`, `server.dll`,
  `d3d.ren`, `ima.dll`, `psycho.exe`, `cshell.dll`, `object.lto`,
  `cres.dll`, `sres.dll`, `mss32.dll`, `default.cfg`, `Help.txt`,
  `ReadMe.txt`) and adds 16: the dedicated server `dedicated.exe`,
  `KPCPatch.rez` (data that loads after `PSYCHO.REZ`), `MSS16.DLL`,
  `MSSB16.TSK` and the Miles 3D providers (`*.M3D`) in the game directory,
  `server.cfg`, `server_bighead.cfg`, `dedicated.txt`, `changes.txt`,
  `MapLists/default_map_list.txt` and `AphexInstallFull10b5.EXE`. The
  patch program also writes the registry value `PatchRez`
  (`KPCPatch.rez`) and runs the Aphex installer. `make retail` does
  neither.
* **1.13** changes `client.exe`, `cshell.dll`, `object.lto` and
  `changes.txt`.

Each patch record has checksums of the file before and after. Before it
changes a file, `build/rtpatch.py` makes sure that the file is the one
that the patch expects, and after, that the result is correct.

The patches write their files with names in lower case (`client.exe`);
the disc has names in mixed case. The install keeps the name from the
disc when a patch changes a file, and the name from the patch for a file
that the patch adds.

## The scoreboard

`make progress` scores our build against the retail binaries
(`progress/README.md`). It copies the binaries into `out/reference/` the
first time (`build/reference.sh`).
