# Installing and playing

This guide is for players. It tells how to go from the archive of a build to
a game that runs. To build the game from source, see
[`BUILDING.md`](BUILDING.md).

## What to download

CI publishes the modern build (`.github/workflows/ci.yml`):

| Release | What it is |
|---|---|
| `kisssrc-nightly-<commit>.tar.gz` | the "nightly" pre-release: the latest `master`, built at each change. It had no other testing. |
| `kisssrc-<tag>.tar.gz` | a tagged release, for example `v0.1.0-alpha` |
| `kisssrc-debug-...tar.gz` | the same build with debug information. Use it to report bugs. |

Each is *KISS Psycho Circus: The Nightmare Child* 1.13, built from source.
The modern build fixes bugs and adds features ([`MODERN.md`](MODERN.md)). The
legacy build is the game as it was in 2000, with its bugs. You can build it
yourself.

**The archive contains no game data from the disc.** An install script for
each platform copies the data from your own disc image, and checks each file
that it writes. It reads the image. It does not run a program from it.

**Each archive is the full game, not a patch.** For a first installation,
unpack it into a new, empty directory. Then run the install script.

**To upgrade, unpack the new archive over your installed game:**

```sh
tar xzf kisssrc-nightly-1234567.tar.gz --strip-components=1 -C /path/to/installed/game
```

On Windows or a Mac, unpack the archive, and copy the files in its directory
into the folder of the game. The files from your disc, your saved games
(`Save/`), your profiles (`profiles/`) and your settings (`autoexec.cfg`,
`launcher.ini`) stay. But the archive replaces the settings of the dedicated
server (`server.cfg`, `server_bighead.cfg`, `MapLists/default_map_list.txt`)
and `default.cfg`. If you changed one of these files, make a copy first.

In the modern build, W, A, S and D move the player, and E uses. See
[the keys](MODERN.md#the-keys-m-19).

## What you need

- **Your image of the disc.** One of these two is sufficient:

  | Disc | redump ID | Volume label | Sectors | Mode |
  |---|---|---|---|---|
  | `KISS Psycho Circus - The Nightmare Child (Europe)` | [35908](http://redump.org/disc/35908/) | `KPC` | 311,635 | MODE1/2352 |
  | `KISS Psycho Circus - The Nightmare Child (USA)` | [57571](http://redump.org/disc/57571/) | `KPC` | 301,295 | MODE2/2352 |

  The hashes of the redump `.bin` of each disc:

  | Disc | Size (bytes) | CRC-32 | MD5 | SHA-1 |
  |---|---|---|---|---|
  | Europe | 732,965,520 | `27d689db` | `eac42b7da9351a64ca0c7a0fca07bbb4` | `ef41a90a10d216170456ed8e4e06ed4843bf7573` |
  | USA | 708,645,840 | `b4c7665e` | `bbe178d0ea0332e95c4352ca279809a3` | `a94a24186fd98decb41e29b5f19503832dd89f08` |

  [`isos/SHA256SUMS`](../isos/SHA256SUMS) gives the SHA-256 of each form of
  each image. The image can be:

  - a plain `.iso` (2048-byte sectors);
  - a raw `.bin` (2352-byte sectors), or its `.cue`;
  - a `.zip` that holds the `.bin` (for example the redump `.zip`).

  The script first converts a `.bin` or a `.zip` to a temporary `.iso` in the
  game directory. This needs 0.7 GB of free space, and the script removes the
  file at the end.

  The two discs have the same game data. Only `client.exe` (the European one
  has a copy protection) and `d3d.ren` are different, and the archive has our
  own. Thus the installed game is the same with the two discs.
- **No patch.** The archive has the data files of Third Law's English patches
  1.12 and 1.13.
- **On Linux:** Wine with 32-bit support. The script needs `bash`, `python3`,
  `sha256sum`, `stat` and `sed`.
- **On Windows:** nothing more. The script uses the PowerShell of Windows 10
  and 11.
- **On a Mac:** CrossOver, or a different Wine for macOS. The script needs
  nothing more (it uses the Perl of macOS).

### Other discs

redump also has these discs of the game. The script does not accept their
images. For some of them, the [manual install](#manual-install) is possible:

| Disc | redump ID | What we know |
|---|---|---|
| Germany | [56433](http://redump.org/disc/56433/) | 136 of its 156 files are the same as on the European disc. The others include translated data: `--verify` shows these files as `DIFFERENT` |
| Italy (covermount) | [63145](http://redump.org/disc/63145/) | a different `psycho.rez`, and no `ima.dll`: `--verify` shows `DIFFERENT` |
| USA (Collector's Edition) | [89961](http://redump.org/disc/89961/) | not examined. The label is `KPC_CE` |
| Japan | [122280](http://redump.org/disc/122280/) | not examined |
| Australia | [128981](http://redump.org/disc/128981/) | not examined |
| Bonus disc with *Heavy Metal: F.A.K.K. 2* (USA) | [66534](http://redump.org/disc/66534/) | not a disc of the full game |

## Linux

```sh
tar xzf kisssrc-<version>.tar.gz
cd kisssrc-<version>
./linux-install.sh "/path/to/KISS Psycho Circus - The Nightmare Child (Europe).zip"
./linux-run.sh
```

If the image is in the game directory or in the directory above it, the
script finds it without an argument. `linux-run.sh` uses its own Wine prefix
(`~/.wine-kiss`). Its options:

```sh
./linux-run.sh --windowed --res 1280x720   # a window
./linux-run.sh --borderless                # a window on all of the desktop
./linux-run.sh --fullscreen                # full screen
./linux-run.sh --launcher                  # the launcher
./linux-run.sh --help                      # all options
```

The first start uses a borderless window with the resolution of the desktop.
The game saves the settings of its menu Setup, Video.

In the legacy build, the window is a virtual desktop of Wine. Do not use the
window mode of the engine (`++windowed 1`) there: on a 32-bit desktop it draws
the menus incorrectly, and the retail engine does the same.

## Steam Deck and Proton

Install the game in desktop mode, as on Linux. Then add `psycho.exe` to Steam
as a non-Steam game, and select a Proton version for it. `psycho.exe` starts
the game directly. It runs until the game stops, thus the overlay and Remote
Play of Steam can operate. All settings and saved games are in the game
directory: a different Proton version does not lose them. Not tested yet.

## Windows

1. Unpack the archive.
2. Drop the disc image onto `windows-install.bat`.
3. Start `psycho.exe`. It starts the game directly. The launcher is
   `PsychoLauncher.exe`.

The modern build writes nothing in the registry. We tested the install script
with PowerShell on Linux. We did not test the game on Windows yet.

## Mac (CrossOver)

1. Unpack the archive, and put the disc image in its folder.
2. Double-click `mac-install.command`. macOS can refuse to open it, because it
   is not signed. Then allow it in System Settings > Privacy & Security, or
   run it in Terminal.
3. In a CrossOver bottle, use Run Command to run `psycho.exe`.

We tested the install script with Perl on Linux. We did not test the game on
a Mac.

## Manual install

Use the manual install if you do not have one of the two redump images. For
example:

- You have the game installed already.
- You have the disc, or an image of it that the script does not identify (a
  different dump, or a different edition).

You copy the retail files into the game directory yourself. Then the script
prepares them (`--prepare`) and checks them (`--verify`). The result is the
same game.

1. Unpack the archive into a new, empty directory.
2. Copy the files and the directories of the table below into it. Do not
   replace files of the archive: they are newer, or they are built from
   source. These are good sources:
   - **An installed game** (1.0, 1.12 or 1.13, from the European or the USA
     disc). It must be the full installation. A smaller one does not have the
     movies, the music or `PSYCHO.REZ`: copy these from the disc.
   - **The disc, or a mounted image of it.** The files are not compressed.
     They are in the directory `Psycho` of the disc, but `StrategyGuide/` is
     in the directory `StrategyGuide`.
3. Prepare the files. This gives the files the names that the game needs
   (capitals and small letters are different on Linux) and makes `Save/`. It
   changes no contents. You can do this step again.

   ```sh
   ./linux-install.sh --prepare          # Linux
   ./mac-install.command --prepare       # Mac, in Terminal
   windows-install.bat --prepare         # Windows, in a command prompt
   ```

4. Check the files:

   ```sh
   ./linux-install.sh --verify           # Linux
   ./mac-install.command --verify        # Mac, in Terminal
   windows-install.bat --verify          # Windows, in a command prompt
   ```

   `--verify` shows each file as `OK`, `MISSING` or `DIFFERENT`. If each file
   is `OK`, the installation is complete.

If a file is `MISSING`, copy it, and do steps 3 and 4 again. If a file is
`DIFFERENT`, it is damaged, or it is from an edition that we do not support
(for example a translated one). The game can operate with such a file, but we
did not test that.

The retail files:

<!-- retail-files game -->
| File or directory | Files |
|---|---|
| `console.pcx` | 1 |
| `Movies/` | 6 |
| `Music/boss1/` | 7 |
| `Music/boss2/` | 6 |
| `Music/boss3/` | 7 |
| `Music/boss4/` | 6 |
| `Music/menu/` | 4 |
| `Music/` | 1 |
| `Music/nightmare1/` | 6 |
| `Music/ravensong/` | 4 |
| `Music/song1/` | 8 |
| `Music/song2/` | 6 |
| `Music/song3/` | 6 |
| `Music/song4/` | 6 |
| `Music/song5/` | 8 |
| `Music/song6/` | 7 |
| `Music/tallyscreen/` | 5 |
| `Music/tutorial/` | 6 |
| `PSYCHO.REZ` | 1 |
| `StrategyGuide/` | 8 |
| `StrategyGuide/jpg/` | 8 |
<!-- end retail-files game -->

An archive of the legacy build also needs the retail sound and movie
libraries. The modern build has open-source ones. Copy these from an installed
game with the patch, or from the directories `Psycho` and `Psycho/Miles` of
the disc:

<!-- retail-files legacy -->
| File or directory | Files |
|---|---|
| `MSS16.DLL` | 1 |
| `mss32.dll` | 1 |
| `MSSA3D.M3D` | 1 |
| `MSSB16.TSK` | 1 |
| `MSSDS3DH.M3D` | 1 |
| `MSSDS3DS.M3D` | 1 |
| `MSSEAX.M3D` | 1 |
| `MSSFAST.M3D` | 1 |
| `MSSRSX.M3D` | 1 |
| `smackw32.dll` | 1 |
<!-- end retail-files legacy -->

`build/mkinstall.py` makes the tables.

## Checking the installation

- `sha256sum -c SHA256SUMS` checks the files of the archive, immediately after
  you unpack it (`shasum -a 256 -c SHA256SUMS` on a Mac).
- The option `--verify` of the install script checks the files of the disc
  against `RETAIL.sha256`.

## If the game crashes

1. Run `make debug`. It makes `out/kiss-legacy-debug/`.
2. Start the game from that directory, in the same way.
3. Do the same steps in the game again.
4. Read `kisssrc.log` in that directory. After a crash it gives the place
   (`CRASH`) and the functions that called it. The file also has the console
   output.

`kisssrc.log` can contain the path of the game directory. Examine it before
you publish it.

## The dedicated server

```sh
./linux-server.sh                     # -exec server.cfg
```

Press a key when the script asks for it, then type commands: `port 27888`,
`start`, `nextlevel`, `quit` (`dedicated.txt` lists them). The server needs a
terminal, but no display. On Windows, start `dedicated.exe -exec server.cfg`.
A player joins with `./linux-run.sh +connect <address>:27888`, or with the menu
Game, Multiplayer, Join. The default UDP port is 42972.

The retail server ignores a variable on the command line (`+hostname ...`),
although `dedicated.txt` tells that you can use it. In the legacy build, put
the variables in `server.cfg`.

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

The legacy build is the retail game: it keeps its files where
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
build keeps all settings and saved games in the game directory
([`MODERN.md`](MODERN.md)).

## Console and cheats

[`CONSOLE.md`](CONSOLE.md) lists the console commands that the retail
binaries have. [`VARIABLES.md`](VARIABLES.md) lists the console
variables.

## Multiplayer

- **Local network:** the join menu finds the servers.
- **An address:** type it in the join menu, and select Add. Or use
  `+connect <address>:<port>`.
- **The list of Internet servers:** the modern build asks a master server
  (the variable `MasterServer`, `master.333networks.com` by default) in place
  of GameSpy's, which no longer exists. **On 28 December 2026, no public
  master server that we tried had a list for this game.** Thus the list is
  empty, until one adds it (GameSpy name `kiss`). The client and the server are
  tested with a local master server (`make mptest`).

[`MODERN.md`](MODERN.md) (M-18) gives the details.
