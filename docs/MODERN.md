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

* **shogosrc is the pattern.** shogosrc is our own reconstruction of the
  previous generation of this engine. Its modern code is the start of most
  of the engine items here. Each change was adapted to KISS's code and
  checked here. The item numbers (M-1, M-B23) are those of shogosrc where the
  item is the same. The items from M-B100 are KISS's own.
* **Only `#ifdef` and `#ifndef`** test the define, one name in each line, so
  that `build/variant.sh` can remove the code for the legacy build.

| Build | `make` | Game directory | Defines |
|---|---|---|---|
| legacy release | `make` | `out/kiss-legacy-release/` | none |
| legacy debug | `make debug` | `out/kiss-legacy-debug/` | `KISSSRC_DEBUG` |
| modern release | `make modern` | `out/kiss-modern-release/` | `KISSSRC_MODERN` |
| modern debug | `make modern-debug` | `out/kiss-modern-debug/` | the two |

## Features

"Checked" tells what was tested. All tests ran under Wine in the build
container, with a software renderer. **Nobody has tested the modern build on
Windows, on a Mac, with Steam or Proton, or with a real controller yet.**

Each of the 53 levels ran for a short time with random keys and no crash
(`make sweep SWEEP_GAME=out/kiss-modern-debug`, 28 December 2026).

| Id | What | Files | Checked |
|---|---|---|---|
| M-1 | `psycho.exe` starts the game directly, as if Play had been clicked, and gives its own arguments to the game. `PsychoLauncher.exe` is the launcher. The two programs stay until the game stops (Steam's overlay and Remote Play) | `src/modern/launcher/`, `src/launcher/Psycho.cpp`, `Launch.cpp` | the two programs start the game |
| M-2 | No disc is necessary | `src/launcher/Launch.cpp` | the same |
| M-3 | No registry and no `APPDATA`. The launcher's settings are in `launcher.ini`. `client.exe` makes its own directory the current directory: `autoexec.cfg`, `Save/` and the logs are there | `src/launcher/CRegKey.cpp`, `src/engine/client/client.cpp` | `psycho.exe` starts, and the settings and saved games are in the game directory |
| M-4, M-5 | 32-bit colour, and all the modes of the display from 640x480 up. At the first start (no `autoexec.cfg`), a borderless window with the size of the desktop | `src/launcher/DisplayMgr.cpp`, `src/engine/client/clientmgr.cpp`, `src/engine/d3d/d3d_modern.cpp` | first start at 1280x720; levels at 640x480, 1280x720 and 1920x1080 |
| M-6 | Full screen, a window, or a borderless window (`Windowed`, `WindowMode`) | `src/engine/d3d/d3d_modern.cpp`, `common_init.cpp` | each mode, and the change with Apply |
| M-7 | A 32-bit back buffer. The engine's 2D stays 5-6-5; the renderer changes it | `src/engine/d3d/d3d_modern.cpp`, `d3d_surface.cpp` | menus, movies, levels |
| M-8 | Anisotropic filter 2x to 16x (`Anisotropic`), trilinear filter | `src/engine/d3d/d3d_modern.cpp`, `d3d_init.cpp` | pictures with 0 and 16 |
| M-9 | Widescreen: a wide screen shows more at the sides, and the height stays (Hor+). Menus keep their shape | `src/game/ClientShellDLL/ViewSize.cpp`, `src/modern/cshell/space.h` | 1280x720 and 1920x1080 |
| M-10 | Frame rate: a limit of 60, 120, 144, 240 (the default) or none (`FramerateLimit`). The speed of the game, the physics and the animations do not change, also in multiplayer | `src/engine/client/clientmgr.cpp`, `c_util.cpp`, `src/engine/shared/servermgr.cpp`, `timemgr.cpp`, `src/modern/cshell/frametime.h` | measured (below) |
| M-11 | Field of view 75 to 120 in the video menu (`c_FOV`, which retail has), as on a 4:3 screen | `src/modern/cshell/displaymenu_impl.h` | pictures with 75 and 110 |
| M-12 | Cinematics at 4:3 as an option (`RestrictCinematicsTo4x3`) | `src/game/ClientShellDLL/ViewSize.cpp` | the first scene of a level, with the two values |
| M-13 | Our `smackw32.dll`, on FFmpeg's decoders, plays the movies in place of RAD's Smacker | `src/modern/smackw32/`, `ext/ffmpeg`, `build/ext.sh` | the movies (`make test`) |
| M-14 | OpenMiles (`mss32.dll`) plays the sound in place of RAD's Miles | `ext/openmiles`, `build/ext.sh` | the game starts with it; the container has no sound card, thus nobody has listened to it yet |
| M-16 | Raw mouse input. `OldMouseLook 1` gives the retail mouse | `src/engine/client/input.cpp`, `m16_rawmouse.h` | the level test turns with the mouse |
| M-17 | Controllers through XInput, as the device `##gamepad`. The DirectInput joysticks are not used | `src/engine/client/m17_gamepad.h`, `m17_padread.h`, `src/modern/cshell/pad.h` | a simulated controller: move, look, fire, menus |
| M-18 | A master server of the player's choice (`MasterServer`) in place of GameSpy's: `dedicated.exe` sends its heartbeat to it, and the join menu gets the list from it | `src/server/gamespymgr.cpp`, `src/modern/gamespy/` | `make mptest`, with a local master server (below) |
| M-19 | The mouse wheel comes from raw input. W, A, S and D move ([the keys](#the-keys-m-19)) | `src/engine/client/input.cpp`, `src/engine/client/clientmgr.cpp`, `src/modern/cshell/keys.h` | the wheel: compiled; the keys: a level, old settings, old profiles |
| M-20 | Faster 2D: only the necessary part of the screen is locked. `VSync` 0 or 1 | `src/engine/client/m20_screenlock.h`, `src/engine/d3d/d3d_modern.cpp` | levels |
| M-21 | `d3d.ren` draws with Direct3D 9. Its drawing code is the retail code. Our own DirectDraw 6 and Direct3D 6 objects are below it. Antialiasing 2x, 4x and 8x (`Antialiasing`) | `src/engine/d3d9/` | 8x; the levels of the play tests |
| M-22 | The menus and the HUD become larger with the screen. `HUDScale` 0 is automatic | `src/engine/client/m22_uiscale.h`, `src/modern/cshell/space.h` | 640x480 to 1920x1080 |
| M-25 | The left stick moves the player with the speed of its travel | `src/modern/cshell/pad_impl.h`, `src/game/ClientShellDLL/MoveMgr.cpp` | a simulated controller |
| M-26 | Brightness in all window modes. The desktop does not change | `src/engine/d3d9/d9_device.cpp` | the slider of the video menu |
| M-28 | The programs know the DPI of the display | `src/engine/inc/m28_dpi.h` | compiled |

The video menu of the game has all these settings
(`src/modern/cshell/displaymenu_impl.h`).

### M-10: the frame rate

Measured with the modern debug build (`+ShowFrameRate 1`, 640x480). The
menu was drawn, because the software renderer is not fast enough for more
than about 100 frames in a second in a level:

| `FramerateLimit` | Measured |
|---|---|
| 60 (in a level) | 60.0 to 60.1 |
| 120 | 120.0 |
| 144 | 144.0 |
| 240 | 240.0 |
| 0 (no limit) | 496 |

The player moves the same distance in the same time with a limit of 30 and
with no limit. Retail has some values for each frame, not for each second:
the look with an axis, the drag of a liquid, the chance of an effect, the
least move of a frame. `src/modern/cshell/frametime.h` changes them into
values for each second, with 30 frames in a second as the reference.

### M-17: the controller

| Control | Action |
|---|---|
| Left stick, right stick | move, look |
| Right trigger, left trigger | fire, use |
| A, B | jump, duck |
| X, Y | use the item, the Hawk Eyes |
| Bumpers | the previous and the next weapon |
| D-pad left and right | the previous and the next item |
| D-pad up and down | the Crystal Ball, the Jack-in-the-Box |
| Left stick click, right stick click | up, the Rage Orb |
| Back, Start | the score, the menu |

In the menus: the D-pad or the left stick selects, A accepts, B goes back.
The game sets this layout one time (`PadLayout`). `PadLookSpeed`,
`PadLookCurve`, `PadLookDeadZone` and `PadMoveDeadZone` change the sticks.

### The keys (M-19)

These default keys are different from retail:

| Key | Modern | Retail |
|---|---|---|
| W | forward | hawk eyes |
| S | backward | step left |
| A | step left | look up |
| D | step right | backward |
| E | use | forward |
| F | hawk eyes | step right |
| Page Up, Page Down | look up, look down | none |
| X, Z | none | use, look down |
| Up arrow, Down arrow | none | forward, backward |

All the other keys are those of retail. The left and right arrow keys turn
the player. A key is a position on the keyboard, not a letter.

`default.cfg` is a retail file and does not change. The game changes the keys
one time, and then sets the variable `KeyLayout` to 1. It also does this for
the settings and the profiles of retail or of an older build. But if you
changed one of these keys, all of them stay. To get the modern keys then, type
`+KeyLayout 0` in the console, and start the game again.

Retail runs `default.cfg` at each start, and it does not save a key that has
no action. Thus a key that you cleared gets its default action again. The
modern build keeps it clear.

### M-18: multiplayer

The protocol is GameSpy's (game name `kiss`, port 42972, query port 42973).
The default master server is `master.333networks.com`. On 28 December 2026
no public master server that we tried had this game: the list is empty until
one adds it. The local network and an address in the join menu operate
without a master server. `make mptest` starts a master server
(`build/gamespy.py`), `dedicated.exe` and a client. The server must be in the
list with its level, and the client must join.

### The saved games

The file format is that of retail. Some values that retail does not save are
in bits that retail does not use (M-B106). A game that retail saved loads in
the modern build. Do not load a game of the modern build in retail.

## Bug fixes

`RETAIL_BUGS.md` describes the retail bugs that are in functions which are
byte-identical. The other entries are from shogosrc: the code is the same in
this engine. "Compiled" means that the build and the play tests have the
change, but no test shows the fault and its correction.

| Id | What | Files | Checked |
|---|---|---|---|
| M-B01 | `RangeScale` needs the six arguments that it reads | `consolecommands.cpp` | compiled |
| M-B09 | A warp on a screen of more than 1000 lines does not write past its tables | `clientde_impl.cpp` | compiled |
| M-B10 | The clip of the sky polygons tests the number of vertices | `drawsky.cpp` | compiled |
| M-B23 to M-B26, M-B28, M-B29 | Client: too many arguments, NULL tests, the update of the commands, short sprite files, demo files | `src/engine/client/` | compiled |
| M-B30, M-B31, M-B34 | Input: leaks, an axis at a high frame rate, a long key binding | `input.cpp` | compiled |
| M-B32, M-B33 | A bad PCX file; the count of the palettes | `load_pcx.cpp`, `parse_world_info.cpp` | compiled |
| M-B35 to M-B41, M-B43, M-B53, M-B91 | Network: short, damaged and too large messages; file transfer; the driver errors | `packet.cpp`, `netmgr.cpp`, `huffman.cpp`, `lmessage.cpp`, `tcpdriver.cpp`, `dplaydriver.cpp`, `ftserv.cpp`, `s_net.cpp`, `s_client.cpp`, `shellnet.cpp` | a network game; not the damaged messages |
| M-B42, M-B45, M-B47 to M-B52 | Server and shared code: texts as format strings, NULL tests, the box intersection, positions at the side of the world, the time of saved animations, memory counts, LASM | `src/engine/shared/`, `src/engine/server/` | compiled |
| M-B44, M-B67 | Limits of loops and lists | `collision.cpp`, `moveobject.cpp`, `visit_pvs.cpp`, `worldtree.cpp` | compiled |
| M-B75 to M-B77, M-B79, M-B80 | The CD and IMA music drivers | `cdaudio.cpp`, `ima.cpp`, `imamgr.cpp` | compiled |
| M-B81, M-B87 to M-B89 | Sound: WAVE files with more chunks, the side of a sound with a camera, the reverb | `soundbuffer.cpp`, `sounddata.cpp`, `soundmgr.cpp` | compiled |
| M-B100 | Engine: a model that does not load, an animation index, the name of a configuration file, the second object flags, the unload of a texture, a light without an object, the time stamp of the client shell | `servermgr.cpp`, `impl_common.cpp`, `concommand.cpp`, `serverde_impl.cpp`, `shellnet.cpp`, `clientde_impl.cpp`, `dsys_interface.cpp` | compiled |
| M-B101 | Launcher: the help text, the palette, Enter on Quit, the patch archive, the arguments | `src/launcher/` | the launcher test |
| M-B102 | Dedicated server: `+variable value` on the command line, the arguments of a console command, a long line in a map list | `src/server/console.cpp`, `cmdline.cpp`, `dedserver.cpp` | `make mptest` runs the server |
| M-B103 | Renderer: canvases, fog cells, the reflection of polygon grids, detail textures, light map pages, memory errors, the light on models | `src/engine/d3d/` | levels drawn |
| M-B104 | The console commands of the server | `Commands.cpp` | compiled |
| M-B105 | Monsters and weapons: the sight in the dark, the charge of the Tickler, the feet of the Meanie Beanie, the targets of the Galaxion, the Draco animation, the gibs of Stargrave | `BaseAI.cpp`, `Tickler.cpp`, `MeanieBeanie.cpp`, `MeaniePin.cpp`, `Galaxion.cpp`, `PlayerAnims.cpp`, `StargraveGib.cpp`, `StrutterFire.cpp`, `JumpList.h` | compiled. The sight and the charge change the play a little |
| M-B106 | Saved games keep more of the state of the monsters, the spawners and the triggers | `BaseMonster.cpp`, `MonsterSpawner.cpp`, `MeanieBeanie.cpp`, `TriggerBrushGeneric.cpp`, `TriggerBrushDamage.cpp` | a quick save and a quick load |
| M-B107 | Level objects: world properties, cinematic scripts and points, the recharge station | `WorldProperties.cpp`, `CinematicScript.cpp`, `CinematicPoint.cpp`, `ScriptState.cpp`, `ScriptMgr.cpp`, `RechargeStation.cpp` | compiled |
| M-B108 | Menus: the world map, the bracket, the joystick menu, lists of files that were not released, long texts, the Return key without the mouse | `src/game/ClientShellDLL/`, `src/game/Shared/SaveFile.cpp` | the menus; the Return key in the join menu |
| M-B109 | Music: the end of the music system, motifs that do not load, a port without DLS, the loader | `MusicPlayer.cpp`, `MusicLoader.cpp` | the menu and levels; nobody has listened to it |
| M-B110 | Effects: the sky offset, muzzle flashes, the Zero Cannon sound, the Tickler lines, the unicycle light, the claws of the Beast, the flash after a load | `src/game/ClientShellDLL/` | compiled |
| M-B111 | A game that a player hosts has its level and its number of players in the list | `src/game/ObjectDLL/GameShell.cpp` | `make mptest` |

## Not changed

* **The music runtime.** The game uses Microsoft's DirectMusic, and the game
  directories have it (`build/directmusic/README.md`). There is no open
  replacement that plays these files correctly.
* **`ima.dll`.** The game does not install the IMA runtime that it needs, and
  it does not use this driver.
* **Four retail bugs** (`RETAIL_BUGS.md`, the entries that say "Not fixed").
* **An OpenGL renderer.** nolfsrc has one. Here, Direct3D 9 is sufficient.
