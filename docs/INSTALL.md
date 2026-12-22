# Installing and playing

This file tells how to install and play the game that this project
builds. To build the game yourself, see [`BUILDING.md`](BUILDING.md).

## What to download

Nothing yet. There is no release, no archive and no install script
(`docs/PLAN.md`, package 10). The build makes the engine's binaries, but
they do not run the game yet (`docs/PLAN.md`, package 5).

**This repository contains no game data.** The build is to take the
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

Not tested yet. The retail launcher, `psycho.exe`, starts the engine with
`CLIENT.EXE -windowtitle "The Nightmare Child"`, the resource file
`psycho.rez`, and its settings as `++screenwidth`, `++screenheight`,
`++screendepth`, `++Renderer` and `++CardDesc` (the strings of
`psycho.exe`). The 1.12 patch writes the registry value `PatchRez`
(`KPCPatch.rez`), which the launcher probably adds to the command line.
The full command line is not examined yet (`docs/PLAN.md`, package 6, and
"Open questions").

## Windows

Not tested yet.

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
`HKEY_CURRENT_USER\Software\Third Law Interactive\Psycho Circus Launcher\1.0`
(its strings also name `InstallPath`, `RezInstalled`, `MoviesInstalled`
and `MusicInstalled`, and the key `Software\Third Law Interactive`; which
program writes these values is not examined yet). The modern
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
