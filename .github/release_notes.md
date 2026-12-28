<!--
The release text (.github/workflows/ci.yml, the job "release").
The job fills in {{TAG}}, {{ARCHIVE}} and {{REPO}}, and removes this comment.
-->
## Download

| File | What it is |
|---|---|
| `kisssrc-{{ARCHIVE}}.tar.gz` | **This is what you want**: KISS Psycho Circus: The Nightmare Child (1.13), built from source. This is the modern build. |
| `kisssrc-debug-{{ARCHIVE}}.tar.gz` | The same build with debug information. Use it to report bugs. |

**Work in progress.** The reconstruction is not complete. The game is playable, but expect bugs. [`MODERN.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/MODERN.md) gives the status of the modern build.

**How to install and play:** [`INSTALL.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/INSTALL.md) is the player guide. It gives all the steps for Linux, the Steam Deck, Windows and a Mac, and the options of the scripts.

**No game data from the disc is included.** The archive includes an installer for each platform. The installer copies the data of the game from your own image of the disc. It reads the image, but it does not run it. The files of Third Law's patches 1.12 and 1.13, which were free to the public, are in the archive: you need no patch.

Supported images (the redump dumps; a plain `.iso`, a raw `.bin`/`.cue`, or a `.zip` that holds one). One of them is sufficient:

| Disc | Region | redump |
|---|---|---|
| `KISS Psycho Circus - The Nightmare Child (Europe)` | Europe | redump ID [35908](http://redump.org/disc/35908/) |
| `KISS Psycho Circus - The Nightmare Child (USA)` | USA | redump ID [57571](http://redump.org/disc/57571/) |

**No disc image?** You can copy the files from an installed game (1.0, 1.12 or 1.13), or from the disc itself. Then run the installer with `--prepare` and then with `--verify`. [Manual install](https://github.com/{{REPO}}/blob/{{TAG}}/docs/INSTALL.md#manual-install) gives the list of files.

**Checksums.** `SHA256SUMS` lists the files of the archive: `sha256sum -c SHA256SUMS` passes immediately after unpacking. `RETAIL.sha256` lists the files from your disc. The installer's `--verify` checks them.

## Install

**This is the full game, not a patch.** For a first installation, unpack it into a new, empty directory and run the installer. **To upgrade, unpack it over your installed game** (the same build, legacy or modern): put the files of its directory into your game's directory, e.g. `tar xzf <archive> --strip-components=1 -C <game directory>`. Do not run the installer with your disc image again: the files from your disc, your saved games, your profiles and your settings stay. The settings of the dedicated server (`server.cfg`) are replaced: make a copy if you changed them. Then run the installer with `--verify` (for example `./linux-install.sh --verify`) to check the files from your disc.

### Windows

1. Unpack the archive. To upgrade, copy the files in its folder over the installed game instead, and skip step 2.
2. Drop the disc image onto `windows-install.bat`.
3. Start `psycho.exe`. It starts the game directly. The launcher is `PsychoLauncher.exe`. `windows-run.bat` also starts the game.

### Linux

There is no native Linux build. The game is a Windows program, and it runs under Wine or Proton.

```sh
tar xzf kisssrc-{{ARCHIVE}}.tar.gz
cd kisssrc-{{ARCHIVE}}
./linux-install.sh "/path/to/KISS Psycho Circus - The Nightmare Child (Europe).zip"
./linux-run.sh
```

`./linux-run.sh --help` shows its options. The options include the launcher. The script uses its own Wine prefix, `~/.wine-kiss`. `./linux-server.sh` starts a dedicated server.

### Mac

The game runs in CrossOver (or in another Wine for macOS).

1. Unpack the archive.
2. Put the disc image in its folder.
3. Double-click `mac-install.command`.
4. In a CrossOver bottle, use Run Command to run `psycho.exe`.

macOS can refuse to open the script, because it is downloaded and it is not signed. If this occurs, allow it in System Settings > Privacy & Security ("Open Anyway"). Or run it in Terminal: `./mac-install.command kiss.zip`.

## What the modern build changes

[`MODERN.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/MODERN.md) gives each change from the retail game. [`RETAIL_BUGS.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/RETAIL_BUGS.md) gives the bugs of the retail game. [`LICENSE_NOTES.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/LICENSE_NOTES.md) tells who owns which part.

## Testing

The game is a 32-bit Windows program. We test it on Linux with Wine. Nobody tested it on Windows or on a Mac yet. Please report problems in the [issues](https://github.com/{{REPO}}/issues).
