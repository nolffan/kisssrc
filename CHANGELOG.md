# Changelog

What the modern build changes from the retail game: _KISS Psycho Circus:
The Nightmare Child_ (Europe) with the English 1.12 and 1.13 patches.

The legacy build is the retail game rebuilt from source, unchanged, bugs
included; none of this applies to it. [`docs/MODERN.md`](docs/MODERN.md)
keeps the inventory of the modern build. [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md)
describes the retail bugs.

## Unreleased

The first modern build. It is for testing: it was tested only under Wine,
in the build container.

### Launcher and settings

- `psycho.exe` starts the game at once. The launcher is
  `PsychoLauncher.exe`. It stays open until the game stops, for Steam's
  overlay and Remote Play.
- No registry and no `APPDATA`: settings and saved games are in the game
  directory.
- No disc is necessary.
- Install scripts for Linux, Windows and a Mac. They use your image of the
  European or the USA disc, or the files that you copy from an installed
  game.

### Display

- All modern resolutions, in 32-bit colour. The first start uses a borderless
  window with the size of the desktop.
- Widescreen: a wide screen shows more at the sides. The menus and the HUD
  keep their shape and become larger with the screen.
- A field-of-view setting, and an option for 4:3 cinematics.
- Direct3D 9, with antialiasing up to 8x and anisotropic filtering up to 16x.
- A new video menu with all these settings.

### Frame rate

- A limit of 60, 120, 144, 240 or none. The speed of the game does not change
  with the frame rate.

### Input

- Raw mouse input.
- W, A, S and D move. E uses. If you did not change these keys, your settings
  and profiles get the new keys one time.
- A key that you clear stays clear after a restart.
- XInput controllers, in the game and in the menus.

### Sound and movies

- OpenMiles in place of Miles, and a player on FFmpeg in place of Smacker.

### Multiplayer

- The dedicated server and the join menu use a master server that you can
  select. No public master server has the game yet. The local network and
  addresses operate.

### Bug fixes

- All the bugs of [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md) but four, and
  many faults of the engine that shogosrc found.
