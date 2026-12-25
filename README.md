# kisssrc

*KISS Psycho Circus: The Nightmare Child* (Third Law Interactive, 2000),
built from source, for preservation. The legacy build is to compile to
exactly the machine code of the retail game; the modern build is to make
it playable on modern machines.

The game runs on LithTech 1.5, Monolith's engine of *Shogo* and *Blood
II*, developed further. Third Law never released any source of the game,
and Monolith never released the source of this engine. Thus every binary
is reconstructed from the retail game, with the help of the *Shogo* source
release, the 1998 LithTech SDK, and the reconstructions of the LithTech
1.0 engine ([shogosrc](https://github.com/nolffan/shogosrc),
[blood2src](https://github.com/nolffan/blood2src); `docs/PLAN.md`). There
are two builds:

- **legacy**: *KISS Psycho Circus: The Nightmare Child* (Europe) with the
  English 1.12 and 1.13 patches, rebuilt so that it compiles back to the
  retail binaries byte for byte, as far as that can be done -- with the
  compilers that built it, Visual C++ 6.0 in the revisions each binary's
  Rich header names, under Wine;
- **modern**: the same source with fixes and new features
  (`KISSSRC_MODERN`, `docs/MODERN.md`).

To compile back to the retail bytes is to compile the retail game's bugs
as well. Their fixes go behind `KISSSRC_MODERN`, into the modern build
only (`docs/RETAIL_BUGS.md`), so the legacy build continues to match the
retail one.

The retail game is *KISS Psycho Circus: The Nightmare Child* (Europe) with
Third Law's English patches 1.12 and 1.13. This repository holds no part
of it: `make retail` installs it from your own image of the disc and the
two patch programs. [`docs/LICENSE_NOTES.md`](docs/LICENSE_NOTES.md)
tells which code is whose.

## Progress

How much of each binary compiles to exactly the bytes of the retail game,
function by function: the table, and how the scoring works and what it
leaves out, are in [`progress/README.md`](progress/README.md). Which
compiler built each binary, and the evidence, is `progress/COMPILERS.md`.

## Build

You need Linux with Docker, the submodules (`git submodule update
--init`), and your own image of the disc, *KISS Psycho Circus - The
Nightmare Child (Europe)*, and the two English patches,
`kpcptch_UK_to_112.exe` and `kpcptch_UK_112_to_113.exe`, in `isos/`. See
[`docs/BUILDING.md`](docs/BUILDING.md), "What you need".

```sh
git submodule update --init
ln <your disc image> <the two patches> isos/   # isos/SHA256SUMS
make            # the retail game, installed into out/retail/kiss-eu-1.13/game/, then the engine
make progress   # how much of the build matches the retail binaries
```

The build makes five engine binaries: `client.exe`, `server.dll`,
`d3d.ren`, `cdaudio.dll` and `ima.dll`. Most of their functions are written,
but many are not identical yet. It also makes the launcher, `psycho.exe`, the dedicated server, `dedicated.exe`, and the
resource DLLs. The two parts of the game code, the server part (`object.lto`)
and the client part (`cshell.dll`), are written. The game starts with these files, shows its menus and plays levels
under Wine (`make test`). `make help` lists the other targets. [`docs/BUILDING.md`](docs/BUILDING.md) explains the
build in detail.

## Play

There is no release to download, and no build that you can play yet. See
[`docs/INSTALL.md`](docs/INSTALL.md) for what there is now. What the
modern build is to change is listed in [`CHANGELOG.md`](CHANGELOG.md),
and in detail in [`docs/MODERN.md`](docs/MODERN.md). The retail bugs that
it is to fix are to go in [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md).
The console and its commands are in [`docs/CONSOLE.md`](docs/CONSOLE.md),
and the console variables in [`docs/VARIABLES.md`](docs/VARIABLES.md).

## Contributing

Most of the work is still to do: the engine is started, the game is not.
[`docs/PLAN.md`](docs/PLAN.md) gives the plan, package by package, the
sources, and the open questions. `ext/tools/guides/` explains the
method, from reading the retail machine code to the compiler quirks that
decide the last few bytes. `make progress` (after `make`) shows where
things stand, and it fails when a change breaks a function that matched
before. When a change makes more functions identical, run `make
progress-update` and commit `progress/` with the subject `progress: N ->
M identical`. There is no CI yet: `make progress-ci` checks a build
against the hashes that `make progress-update` records, but it finds no
new matches (`progress/README.md`).

## Credits

This project builds on the work of others:

- **Third Law Interactive**, for _KISS Psycho Circus: The Nightmare
  Child_.
- **Monolith Productions**, for LithTech, and for releasing the game
  code of _Shogo_ and the 1998 LithTech SDK.
- **rtptool** (bwrsandman), the reader of the RTPatch format that
  `build/rtpatch.py` is a port of.
- **Wine**, which runs the compilers on Linux.
- **redump.org**, for the verified disc image that the install checks
  against.
