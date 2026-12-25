# The modern build

`KISSSRC_MODERN` is the project's define for everything that is different
from the retail game: bug fixes (`RETAIL_BUGS.md`), new features, and
open-source libraries in place of the proprietary ones. Only the modern
build sets it. The legacy build never sets it: it stays the retail game, as
near as it can be rebuilt, and it is the only build that `make progress`
scores. Each change goes behind `#ifdef KISSSRC_MODERN`, and the retail
code stays, unchanged, in the `#else`. (`KISSSRC_DEBUG` is for the logging
and the checks of the debug builds. It is independent of
`KISSSRC_MODERN`.)

This file is the inventory: what the modern build changes, what it can
change next, and what was examined and not changed, and why. It follows
the rules of the other LithTech projects' modern builds (nolfsrc's
`NOLFSRC_MODERN`). *KISS Psycho Circus* runs on LithTech 1.5, an older
engine than NOLF's. Thus few of nolfsrc's changes apply without work, but
many of the ideas do.

## Rules for this work

* **Reimplement, never copy.** Fan fixes and patches are a good source for
  *what* is wrong and *why*. Do not copy their code. The same rule applies
  to the fixes of the other LithTech projects: make each change here and
  check it here.
* **The original compilers.** The modern build uses the toolchains of the
  legacy build (the VC6 revisions of `progress/COMPILERS.md`).
* **No disc check.** The modern build does not have the disc check of the
  European engine (the `icd1` and `icd2` sections of the 1.0 `client.exe`)
  or any other disc check. (The 1.12 and 1.13 `client.exe` no longer have
  these sections.)
* **Portable settings.** The modern launcher and game write no setting to
  the registry or to `APPDATA`. They keep settings and saved games beside
  the executables. The retail launcher writes to
  `HKEY_CURRENT_USER\Software\Third Law Interactive\Psycho Circus Launcher\1.0`,
  and the 1.12 patch writes `PatchRez`.

## Planned

To add when the game runs (examine KISS's code for each one first;
`docs/PLAN.md`, package 9):

* widescreen: menus, HUD and field of view at modern resolutions and
  aspect ratios, with an option to keep the cinematics at 4:3;
* borderless windowed full screen;
* frame rates above 60, with limits of 60, 120, 144, 240 and no limit,
  with no change to physics, animation or multiplayer;
* a field-of-view setting;
* up to 16x anisotropic filtering and up to 8x antialiasing, through a new
  renderer (`d3d9.ren`, the default, and an OpenGL one, as in nolfsrc);
* raw mouse input;
* controllers through XInput, in place of DirectInput joysticks;
* 32-bit colour by default, in place of 16-bit;
* open-source libraries in place of the proprietary ones: OpenMiles (or a
  replacement of the same kind) for Miles (`mss32.dll` and its
  providers), and an open Smacker player (for example on FFmpeg) for
  `smackw32.dll`. Examine also the music driver `ima.dll`, which uses the
  IMA music engine (`IMUSIC25.DLL`, `MSYNTH25.DLL`) that the game does not
  install;
* multiplayer again, through 333networks (`master.333networks.com`, which has
  the game as `kiss`) in place of GameSpy's master server
  (`master.gamespy.com` in `dedicated.exe`);
* the launcher as `PsychoLauncher.exe`. Then `psycho.exe` starts the game
  directly, as if Play had been clicked in the launcher. The launcher does
  not stop after it starts the game, so that the Steam overlay and Remote
  Play continue to operate.

## Done

(nothing yet)
