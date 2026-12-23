# Installing and playing

This file tells how to install and play the game that this project
builds. To build the game yourself, see [`BUILDING.md`](BUILDING.md).

## What to download

Nothing yet. There is no release, no archive and no install script
(`docs/PLAN.md`, package 10). The build makes the engine's binaries, but
they do not run the game yet (`docs/PLAN.md`, package 5).

**This repository contains no game data**, except the art and the sounds
that are part of the launcher itself (`docs/LICENSE_NOTES.md`). The build is to take the
game's data, and the third-party runtime (Miles, Smacker), from your own
image of the disc and your own copies of the two patches.

## What you need

- Your own image of the disc: redump's `KISS Psycho Circus - The
  Nightmare Child (Europe)`, as the redump `.zip`, a `.bin` with or
  without its `.cue`, or a `.iso` ([`BUILDING.md`](BUILDING.md), "What you
  need").
- The English patches `kpcptch_UK_to_112.exe` and
  `kpcptch_UK_112_to_113.exe`.
- Linux with Docker, for the build.
- Wine, to play on Linux.

## Install

1. Install the retail game: `make retail` ([`BUILDING.md`](BUILDING.md)).
   It installs the game from your disc image and the patches into
   `out/retail/kiss-eu-1.13/game/`, and checks each file.
2. That directory is the retail game: the retail binaries and the retail
   data. `make` is to make a game directory with our binaries in it
   (`docs/PLAN.md`, package 3). It does not exist yet.

## Linux

Not tested yet. "The command line of the engine" (below) tells how the
retail launcher starts the engine.

## Windows

Not tested yet.

## The command line of the engine

The launcher, `psycho.exe`, starts `CLIENT.EXE` with these arguments, in
this order (`LaunchGame`, `src/launcher/Launch.cpp`). `<path>` is the
registry value `InstallPath`. If the registry does not have it, `<path>` is
the current directory. `<cd>` is the letter of the CD-ROM drive that holds
`\Psycho\PSYCHO.EXE`.

| Argument | When |
|---|---|
| `-windowtitle "The Nightmare Child"` | always |
| `-exedir "<path>"` | always |
| `-rez "<cd>:\Psycho"` | the movies or the music are not installed |
| `-rez "<cd>:\Psycho\psycho.rez"` | `psycho.rez` is not installed |
| `-rez "<path>\psycho.rez"` | always |
| `-rez "<path>"` | always |
| `-rez "<path>\<PatchRez>"` | the registry value `PatchRez` is not empty. The 1.12 patch sets it to `KPCPatch.rez` |
| `++RenderDll <file> ++CardDesc <name> ++Renderer "<description>"` | the player chose OK in the Display dialog, in this run of the launcher |
| `++screenwidth <n> ++screenheight <n> ++screendepth <n>` | the same, and a resolution is selected |
| the text of the Command Line box | the player set "Use These Command Line Options" |
| `+<name> <value>` | for each option that is not the default ([`VARIABLES.md`](VARIABLES.md)) |
| `+connect`, `+name`, `+password`, `+ip`, `+team`, `+host`, each with its value | the launcher itself was started with `+connect` |

The working directory of the engine is `<path>`.

The launcher has three functions that no dialog shows:

- If you hold Shift when you click Play, the launcher shows the command
  line first. Cancel stops the start.
- The argument `-nocd` of `psycho.exe` stops the check for the disc. But the
  launcher still needs the disc if the movies, the music or `psycho.rez` are
  not installed.
- The argument `+connect` of `psycho.exe` starts the engine at once, without
  the main window.

If the launcher starts from the disc and the registry has no `InstallPath`,
it runs `setup.exe` of that drive.

## Where things are

The legacy build is to be the retail game: it keeps its files where
retail keeps them.

| File | What it holds |
|---|---|
| `default.cfg` | the retail defaults: 11 variables, the input actions and the key bindings ([`VARIABLES.md`](VARIABLES.md)) |
| `autoexec.cfg` | the variables and the key bindings that the engine saves (not installed: the engine writes it) |
| `server.cfg`, `server_bighead.cfg` | settings for the dedicated server `dedicated.exe`, which loads one with `-exec <file>` ([`VARIABLES.md`](VARIABLES.md); `dedicated.txt`) |
| `MapLists/default_map_list.txt` | the dedicated server's list of maps |

The retail launcher writes its settings to the registry, under
`HKEY_CURRENT_USER\Software\Third Law Interactive\Psycho Circus Launcher\1.0`.
From the same key it reads `InstallPath`, `RezInstalled`, `MoviesInstalled`,
`MusicInstalled` and `PatchRez`, but it does not write them. For the three
`...Installed` values, it only looks if the value is there, not what it is.
The 1.12 patch writes `PatchRez`. The setup program probably writes the
others (not examined yet). The launcher reads the current display settings
from `autoexec.cfg`. The modern
build is to keep all settings and saved games in the game directory
([`MODERN.md`](MODERN.md)).

## Console and cheats

[`CONSOLE.md`](CONSOLE.md) lists the console commands that the retail
binaries have. [`VARIABLES.md`](VARIABLES.md) lists the console
variables.

## Multiplayer

Not tested yet. Internet games used GameSpy's master server
(`master.gamespy.com` in `dedicated.exe`), which no longer exists. The
modern build is to use a service such as OpenSpy ([`MODERN.md`](MODERN.md)).
