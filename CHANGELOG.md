# Changelog

What the modern build changes from the retail game: _KISS Psycho Circus:
The Nightmare Child_ (Europe) with the English 1.12 and 1.13 patches.

The legacy build is the retail game rebuilt from source, unchanged, bugs
included; none of this applies to it. [`docs/MODERN.md`](docs/MODERN.md)
keeps the inventory of the modern build. [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md)
describes the retail bugs.

## Unreleased

There is no release, no build and no modern build yet. No code is
behind `KISSSRC_MODERN`. The work is on the legacy build
(`docs/PLAN.md`, packages 2 to 8). The modern build is package 9.

## The modern build, compared with retail

This is the plan ([`docs/MODERN.md`](docs/MODERN.md), "Planned";
[`docs/PLAN.md`](docs/PLAN.md), package 9). None of it is done. Each
item is to be checked against the game's code before it is made.

### Launcher and settings

- **`psycho.exe` is to start the game at once**, as if the launcher's
  play button had been clicked. The launcher is to be
  `PsychoLauncher.exe`.
- **The launcher is to stay open until the game stops**, so that Steam's
  overlay and Remote Play continue to work.
- **No registry and no APPDATA.** The settings (the launcher's registry
  values under `Software\Third Law Interactive\Psycho Circus Launcher\1.0`,
  the 1.12 patch's `PatchRez`, `autoexec.cfg`) and the saved games are to
  go beside the executable.
- **32-bit colour by default**, in place of the 16-bit default.

### Display

- **Widescreen**, with modern resolutions: the menus, the HUD and the
  field of view at all aspect ratios.
- **A borderless window** at the desktop's resolution, in place of the
  full screen mode.
- **Field of view**: a setting.
- **4:3 cinematics**: an option to keep the cinematics at 4:3 on a wide
  screen.
- **Antialiasing up to 8x and anisotropic filtering up to 16x**, through a
  new renderer, as in nolfsrc.

### Frame rate

- **Frame rates above 60**, with a limit of 60, 120, 144, 240 or none,
  in single player and multiplayer.
- **Physics and animation are not to change with the frame rate.**

### Input

- **Raw mouse input**, with no pointer acceleration.
- **Controllers through XInput**, in place of the DirectInput joysticks.

### Sound, music and movies

- **Open-source middleware** in place of the proprietary libraries:
  Miles (`mss32.dll` and its providers; OpenMiles, as in nolfsrc) and
  Smacker (`smackw32.dll`; a player on FFmpeg). The music driver
  `ima.dll` and the IMA music engine that it needs are to be examined.

### Multiplayer

- **Internet play through a service such as OpenSpy**, in place of
  GameSpy's master server, which no longer exists.

### Bug fixes

- **The retail bugs are to be fixed.** [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md)
  lists none yet: an entry needs a function of ours that is
  byte-identical to the retail one.
