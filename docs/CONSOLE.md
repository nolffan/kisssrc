# Console commands

This file lists the console commands of *KISS Psycho Circus: The Nightmare
Child* (Europe, 1.13): the engine's commands, the game's, and the cheat
codes. Variables (`Name value`) are listed in [`VARIABLES.md`](VARIABLES.md).
The modern build's changes are described in [`MODERN.md`](MODERN.md).

There is no build that runs the game yet. The names in this file come from the retail
binaries: the engine's command tables in `client.exe` (0x1d40980, 30
entries of 12 bytes) and `server.dll` (0x100464c0, 8 entries of 12
bytes), and the 64 console programs that `cshell.dll` registers
(0x200c50f0). The engine is LithTech 1.5, a later version of the engine of
*Shogo* and *Blood II* (`docs/PLAN.md`). 28 of its 30 client commands and
all 8 server commands have the names of Blood II's engine. For those,
"What it does" is what the command does in Blood II's engine (blood2src's
`docs/CONSOLE.md`). It is not checked in this engine yet. "Not examined
yet" means that only the name is known.

In Blood II's engine, command names and variable names are not
case-sensitive. Spaces separate the arguments. Put quotes around an
argument that has spaces.

## Opening the console

| Build | How |
|---|---|
| Retail | Not examined yet. In Blood II's engine, the key to the left of `1` opens and closes the console. Commands also run from the command line (`CLIENT.EXE +Name value ...`) and from `autoexec.cfg`. |
| Modern | Not made yet ([`MODERN.md`](MODERN.md)). |

## 1. Engine client commands

The table in `client.exe` at 0x1d40980 has 30 entries. `RenderCommand`
and `RCom` are the same command.

| Command | Arguments | What it does |
|---|---|---|
| `BlastServer` |  | Does nothing. |
| `ListInputDevices` |  | Lists the input devices. |
| `quit` |  | Stops the game. |
| `serv` | `<command ...>` | Sends the rest of the line to the server's console (section 2). |
| `ModelAdd` | `<r> <g> <b>` | Light that the engine adds to each model, each value 0 to 250. |
| `ModelDirAdd` | `<r> <g> <b>` | Directional light that the engine adds to each model, each value 0 to 250. |
| `World` | `<name>` | Starts a world through the engine, without the game's menus. |
| `TimeDemo` | `<name>` | Plays a demo file and measures the time. |
| `EnableDevice` | `<device>` | Starts an input device, e.g. `##mouse`. |
| `RangeBind` | `<device> <trigger> <low> <high> <action> [...]` | Binds ranges of an axis to actions. `default.cfg` binds the keys with it. |
| `Bind` | `<device> <trigger> <action> [...]` | Binds a key or a button to one or more actions. |
| `Scale` | `<device> <trigger> <scale>` | Sets the scale of an axis. |
| `RangeScale` | `<device> <trigger> <scale> <min> <max> <precenter>` | Sets the scale and the range of an axis. (In Blood II's engine, a retail bug: it reads the sixth argument also when you give only five. Not checked here; `default.cfg` gives it three numbers.) |
| `AddAction` | `<name> <number>` | Makes an input action. `default.cfg` makes the game's actions with it. |
| `SSFile` | `<name>` | The first part of the screenshots' file names. |
| `UpdateServer` | `0\|1` | `0` stops the update of the local server: the game world stops. |
| `RenderCommand`, `RCom` | `<args ...>` | Gives a command to the renderer. `RCom` is the same command. |
| `Set` |  | Shows each console variable of the client and its value. |
| `ListCommands` |  | Shows the engine's own commands. It does not show the game's commands. |
| `RestartConsole` |  | Starts the console again. |
| `RestartRender` | `[renderer]` | Starts the renderer again. |
| `ResizeScreen` | `<width> <height>` | Changes the resolution. If the new resolution fails, the engine goes back to the old one. |
| `EnvMap` | `<texture>` | Sets the texture of the environment map. |
| `RebindTextures` |  | Releases the textures. The engine loads them again. |
| `MasterPalette` | `[file]` | Sets the master palette. Without an argument, it clears it. |
| `SoftSky` | `[name]` | Sets the six sky textures of the software renderer. Without an argument, it clears them. |
| `HeapCompact` |  | Compacts the memory heap. |

These 2 commands are not in Blood II's engine. Not examined yet:

| Command | Arguments | What it does |
|---|---|---|
| `SkyBox` | | Not examined yet. |
| `ShadowTexture` | | Not examined yet. |

Blood II's engine also has `ShowInputDevices` and `ShowDeviceObjects`.
This engine does not have them.

## 2. Engine server commands

These run on the server. Run them from the client with `serv`, e.g.
`serv objectinfo`. The table in `server.dll` at 0x100464c0 has 8 entries.

| Command | Arguments | What it does |
|---|---|---|
| `world` | `<name> [0]` | Starts a world on the server. |
| `SpawnObject` | `<class> ["props"]` | Makes an object of the class above the first player. |
| `objectinfo` | | Counts the objects of each class, the active objects, and their memory. |
| `ShowGameVars` | | Shows each console variable of the server. |
| `ShowUsedFiles` | | Lists each file that the server opened. |
| `Portal` | `<name> <flags>` | Sets the flags of a named portal. |
| `DisableWMPhysics` | | Gives box physics to each object. |
| `ExhaustMemory` | | Does nothing. |

Blood II's engine also has `PlayDemo` and `timedemo` on the server. This
engine does not have them.

## 3. Game commands

`cshell.dll` registers these 64 console programs, in one function
(0x200c50f0), with the engine's `RegisterConsoleProgram`. Not examined
yet: only the names are known. The groups below are made from the names
only.

**Movement and the camera**: `noclip`, `spectator`, `ChaseCam`, `ch_angle`, `ejump`, `erun`, `ewalk`, `ajump`, `arun`, `awalk`, `fallmin`, `fallmax`.

**Music**: `music`, `musiclist`, `musicunload`, `musicintensity`, `musictransition`.

**Demos**: `record`, `playdemo`.

**The armour pieces and items**: `gaunt`, `boots`, `Belt`, `Breastplate`, `Shoulders`, `Mask`, `NextArmor`, `PrevArmor`, `FreeAmmo`, `Gimme`, `Give`, `Force`, `ListItems`, `KeepItems`.

**Multiplayer rules**: `AutoRespawn`, `TimeLimit`, `FragLimit`, `Teamplay`, `Hand2Hand`, `GameType`, `RespawnMode`, `RespawnType`, `SuicidePenalty`, `FriendlyKillPenalty`, `AllowFOVChange`, `CharacterSelection`, `CharacterChange`.

**The player**: `PlayerColor`, `PlayerBrightness`, `PlayerName`, `PlayerTitle`, `PlayerTeam`, `NextPlayerClass`, `Kill`.

**Levels and the game**: `ExitLevel`, `ExitQuest`, `Skill`, `LevelVar`.

**Development**: `leakfile`, `weapon_attach`, `weapon_scale`, `NextMonster`, `PrevMonster`, `AIDebug`, `particles`.

## 4. Modern-build commands

None yet ([`MODERN.md`](MODERN.md)).

## 5. Cheat codes

Not known yet. Neither `cshell.dll` nor `object.lto` keeps a cheat code
as plain text. Some of the game commands of section 3 (`noclip`,
`FreeAmmo`, `Gimme`, `Give`, `Force`) can be the cheats, and the
variable `Developer` (`VARIABLES.md`) can control them. Find this in
the code (`docs/PLAN.md`, package 4).
