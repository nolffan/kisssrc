# Installing and playing

This file tells how to install and play the game that this project
builds. To build the game yourself, see [`BUILDING.md`](BUILDING.md).

## What to download

Nothing yet. There is no release, no archive and no install script
(`docs/PLAN.md`, package 10). You can build the game and play it.

**This repository contains no game data**, except the art and the sounds
that are part of the launcher itself (`docs/LICENSE_NOTES.md`). The build takes the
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

1. Put the disc image and the two patches in `isos/`
   ([`BUILDING.md`](BUILDING.md)).
2. Run `make`. It installs the retail game into `out/retail/`, compiles our
   binaries, and makes the game directory `out/kiss-legacy-release/`.

The files of that directory are hard links to `out/retail/`, or copies. You
can move the directory, or copy it to a different computer.

## Linux

```sh
cd out/kiss-legacy-release
./linux-run.sh                        # the game, in a 640x480 window
./linux-run.sh --res 1024x768         # a different resolution
./linux-run.sh --fullscreen           # full screen
./linux-run.sh --launcher             # the launcher
./linux-run.sh --help                 # all options
```

The script uses its own Wine prefix (`~/.wine-kiss`). The window is a virtual
desktop of Wine. Do not use the window mode of the engine (`++windowed 1`):
on a 32-bit desktop it draws the menus incorrectly, and the retail engine does
the same.

Tested in the build container (Wine 9.0, no sound card, no graphics card):
the menus, levels, save and load, the movies, the launcher, and a network game
with the dedicated server. The music of the menu is tested with a virtual sound
device. Not tested yet: `--fullscreen`, and a complete game.

The game directory contains Microsoft's DirectMusic for the music
(`ms_*.dll` and `client.exe.manifest`; `build/directmusic/README.md`). To play
without music, add `+c_DisableMusic 1`.

## If the game crashes

1. Run `make debug`. It makes `out/kiss-legacy-debug/`.
2. Start the game from that directory, in the same way.
3. Do the same steps in the game again.
4. Read `kisssrc.log` in that directory. After a crash it gives the place
   (`CRASH`) and the functions that called it. The file also has the console
   output.

`kisssrc.log` can contain the path of the game directory. Examine it before
you publish it.

## Windows

`windows-run.bat` starts the game. Not tested yet.

## The dedicated server

```sh
./linux-server.sh                     # -nogamespy -exec server.cfg
```

Press a key when the script asks for it, then type commands:
`port 27888`, `start`, `nextlevel`, `quit` (`dedicated.txt` lists them). The
server needs a terminal, but no display. A player joins with
`./linux-run.sh +connect <address>:27888`. The default UDP port is 42972.

The retail server ignores a variable on the command line (`+hostname ...`),
although `dedicated.txt` tells that you can use it. Put the variables in
`server.cfg`.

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

A game with the dedicated server works on one computer (above). Internet games used GameSpy's master server
(`master.gamespy.com` in `dedicated.exe`), which no longer exists. The
modern build is to use 333networks ([`MODERN.md`](MODERN.md)).
