# Building

This file tells what the build needs, what `make` does, and how to play
what it builds.

## What you need

* **Linux with Docker.** Each step runs in a container (`docker/Dockerfile`).
  The host needs nothing else.
* **The submodules**: `git submodule update --init`.
  * `ext/toolchains/`, the compilers (`progress/COMPILERS.md` tells which).
  * `ext/tools/`, the reconstruction tools.
  * `ext/openmiles/` and `ext/ffmpeg/`, for the modern builds only.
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

## What `make` does

`make` runs `make retail`, then `build/all.sh`, which compiles each binary and
makes the game directory `out/kiss-legacy-release/`.

### The retail game: `make retail`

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

#### What the setup installs

Setup type "Complete": the components "Program Files", "Game Content",
"Movies", "Music", "StrategyGuide", "Direct X" and "Disk<1>", 142 files
into the game directory. None of them is compressed on the disc.

#### What the patches change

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

### The binaries: `make compile`

`make compile` compiles and links each binary of the game: the engine's
`client.exe`, `server.dll`, `d3d.ren`, `cdaudio.dll`, `ima.dll` and
`DE_Msg.dll`, the game's `cshell.dll`, `object.lto`, `cres.dll` and
`sres.dll`, the launcher `psycho.exe`, and the dedicated server
`dedicated.exe`. Each output goes into the `Release/` directory of its project
(`src/engine/client/Release/client.exe`), where `make progress` finds it.

- `make compile TARGETS=server` builds one project of the workspace
  `build/Kiss.dsw`.
- A second run builds only what changed.
- `KISSSRC_JOBS` sets the number of parallel jobs, inside the container.

`build/compile.sh` runs `build/build.mk` in the container, under Wine.
`build/build.mk` reads the workspace and its project files
(`ext/tools/dsp2mk.py`), and gives each project its compiler and SDK. It
builds in `out/release-tree/`, a copy of `src/` without the
`KISSSRC_MODERN` and `KISSSRC_DEBUG` code.

The compilers are Visual C++ 6.0 in the revision that each binary's Rich
header names (`progress/COMPILERS.md`). The linkers run from
`out/linkbin/` of that tree, with Microsoft's `msvcrt.dll` and not Wine's
(`docs/PLAN.md`, "3. build").

### The game directory: `build/all.sh`

`build/all.sh` makes the game directory `out/kiss-legacy-release/`:

1. **Data.** `build/gamedir.py` takes the data and the third-party runtime
   (Miles, Smacker) from the retail game. The archives, the movies and the
   text files are hard links to the retail files, thus they use no more disk.
   The music and the settings files are copies, because the game or the
   player can change them. Two things are not copied: the directory `Miles/`,
   a second copy of the Miles files that nothing reads, and the installer of
   GameSpy Arcade.
2. **Compile.** Each binary (`build/compile.sh`).
3. **Assemble.** Our 12 binaries, and the scripts of `build/game-scripts/`.
4. **Audit.** `ext/tools/retailextract.py audit` lists each PE file with its
   origin (`MANIFEST.txt`). A PE file that we did not build and that is not
   third-party runtime is an error. No retail binary of the game is in the
   directory.

A second run keeps the files of the player: `autoexec.cfg`, `Save/`, and the
server configurations. `KISSSRC_GAME_OUT=<directory>` (in the container)
sets a different directory.

## Other targets

```sh
make compile      # compile and link what has source (TARGETS=<project> for one)
make retail       # install the retail game from your disc image and the patches (once), and check it
make retail-list  # build/retail-files.txt again, from the disc image and the patches
make reference    # the retail binaries and their function tables, in out/reference/
make progress     # score the build against the retail binaries, function by
                  #   function; fails if a function recorded as byte-identical
                  #   in progress/identical.txt no longer is
make progress-update   # record the score in progress/ (the table in
                  #   progress/README.md), and the hashes that make
                  #   progress-ci checks in progress/hashes/
make progress-ci  # the check without the retail game, against progress/hashes/
make              # the retail game (once), then the game directory (build/all.sh)
make test         # start the game under Wine with the binaries of our build
                  #   (build/playtest.sh); screenshots in out/play/
make shell        # a shell in the build container, at /repo
make image        # (re)build the docker image
make modern       # the modern build, and its archive
make modern-debug # the modern build with debug information
make mptest       # the multiplayer test of the modern build
make package      # the public archives again
make ci           # the CI build of the legacy release, without the retail game
make clean        # remove out/ (and with it the installed retail game)
make distclean    # clean, and remove the docker image
```

`make progress` scores what the last build left (it compiles nothing).
The first time, it copies the retail binaries that it compares against
into `out/reference/` (`build/reference.sh`). `progress/README.md`
describes the scoring.

`make test` starts the game under Wine, in the build container, with six
tests. Three run at the same time.

| Test | What it does |
|---|---|
| `menu` | the main menu, and one page of it |
| `level` | the tutorial level: moves and turns |
| `save` | a level: saves and loads the game |
| `movies` | the movies, then the title menu |
| `launcher` | `psycho.exe`: the display options, the advanced options, then Play |
| `server` | `dedicated.exe`: a client joins, the map changes, the server stops |

A script gives the input (`build/playtest-<test>.txt`). A test fails if the
game stops or has an exception. It does not compare the pictures: look at the
`shots/` directory of `out/play/<test>/`. The container has no sound card,
thus the tests do not examine the sound. `TESTS="menu level"` runs only
those tests. `TEST_OURS=` runs the retail game, and `TEST_OURS="client.exe"`
replaces only that binary. Use this to find the binary that has a fault.

## Variant builds: debug and modern

`make` builds the legacy release game, the only build that `make progress`
scores. The variants use the same source with more defines, each in a copy
of the source (`build/variant.sh`), so that the outputs of the release build
never change.

- `make debug` (`KISSSRC_DEBUG`) makes `out/kiss-legacy-debug/`. The
  optimisation is that of the release build, with frame pointers and debug
  information. Each binary has its `.pdb` and its `.map` beside it. The game
  writes `kisssrc.log` in its directory: all console output, and after a crash
  the place of the crash and the functions that called it, with file and line
  (`src/kisssrc/`).
- `make modern` (`KISSSRC_MODERN`: the fixes and features of
  [`MODERN.md`](MODERN.md)) makes `out/kiss-modern-release/`, and the archive
  for the player, `out/kiss-modern-release-public.tar.gz`.
- `make modern-debug` makes `out/kiss-modern-debug/` with the two defines.

The modern builds first build the open-source libraries (`build/ext.sh`):
OpenMiles from `ext/openmiles` and our `smackw32.dll` with FFmpeg from
`ext/ffmpeg`. The results are in `out/ext/`, and a later build uses them again.

Code for the debug build is only in `#ifdef KISSSRC_DEBUG` blocks.

`make sweep` starts each of the 53 levels with the debug build, sends random
keys to the game for a short time, and tells which levels crashed and where
(`build/sweep.sh`). It does not find other mistakes: compare those with the
retail game.

`make mptest` tests the multiplayer of the modern build: a local master
server, `dedicated.exe` and a client that joins.

## Playing your build

`linux-run.sh` in each game directory starts the game with Wine.
[`INSTALL.md`](INSTALL.md) tells the options, the launcher and the dedicated
server.

## Archives and install scripts

`make package` makes the public archives again from the game directories
(`build/package.py`). A public archive has no data from the disc. It has:

- our binaries, and for the modern build the open-source libraries;
- the data files of the patches 1.12 and 1.13 (`assets/update/`);
- Microsoft's DirectMusic;
- the install scripts, which `build/mkinstall.py` makes from
  `build/install/`. They contain the list of the disc's files: for each disc,
  the position in the image and the SHA-256;
- `SHA256SUMS` (the files of the archive), `RETAIL.sha256` (the files from the
  disc) and the licences.

`build/disc-usa.txt` gives the positions of the files on the USA disc.
`build/mkinstall.py --scan-usa <USA .iso>` writes it. The two discs have the
same game data. **`make retail` needs the European disc**: the English patches
change the European `client.exe`. With the USA disc only, use a public archive
and its install script.

## Without the retail game: the CI build

`NODISCS=1` builds without the retail game: `make NODISCS=1`,
`make debug NODISCS=1`, `make modern NODISCS=1`. The game directory
(`out/kiss-<variant>-nodiscs/`) has no data from the disc, and you cannot
play it. The public archive is the same as that of a build with the disc.

`make ci` does what the CI does for the legacy release: it builds with
`NODISCS=1`, then runs `make progress-ci`, which checks the build against the
hashes in `progress/hashes/` (`progress/README.md`, "The check without the
retail game").

`.github/workflows/ci.yml` builds the four variants for each push and each
pull request, and keeps the archives as artifacts:

- a push to `master` makes the `nightly` release again;
- a tag `v*` makes a release with the two modern archives.

The art of the launcher and the console, and the data files of the patches, are
in `assets/` ([`assets/README.md`](../assets/README.md)), because a build
without the retail game needs them.
