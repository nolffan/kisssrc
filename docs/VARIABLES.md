# Console variables

This file lists the console variables of *KISS Psycho Circus: The
Nightmare Child* (Europe, 1.13). Commands and the cheat codes are in
[`CONSOLE.md`](CONSOLE.md).

There is no build that runs the game yet. The source of this file is the retail game: the
`default.cfg` of the game directory (11 variables, with their retail
values), the `server.cfg` and `server_bighead.cfg` of the dedicated
server (26 variables), the strings of the launcher, and the strings of
the retail binaries. "Name in" gives the binaries that hold the
variable's name as a string. That is not proof that the binary reads the
variable (a short name can be a part of other text), and the reverse is
true too: a binary can make a name at run time. What each variable does
is not examined yet.

## How variables work

This is how Blood II's engine handles variables (blood2src's
`docs/CONSOLE.md` and `docs/VARIABLES.md`). This engine is a later
version of it (`docs/PLAN.md`). These points are not checked in this
engine yet.

- **Setting one.** Type `Name value` in the console, put the line
  `"Name" "value"` in `autoexec.cfg` (in the game directory), or give
  `+Name value` on the command line. `++Name value` also keeps the
  variable in `autoexec.cfg`. `Set` shows all the client's variables.
- **Names are not case-sensitive.** `ScreenWidth` and `screenwidth` are
  the same variable.
- **Any name makes a variable.** The console makes a new variable for each
  name that it does not know. Thus a spelling error makes a new variable,
  and there is no error message.
- **Values are text.** The engine keeps each value as text and as a
  number. A program that reads the variable as a number gets 0 for text.
- **Saving.** When the game stops, the engine writes `autoexec.cfg` again,
  with each variable that has the save mark, the key bindings, and
  `ModelAdd` and `ModelDirAdd`.
- **`default.cfg`.** `client.exe` names both `autoexec.cfg` and
  `default.cfg`. The game installs only `default.cfg`. How the engine
  uses the two files is not examined yet.
- **Server variables.** The server has its own variables. In single
  player or as the host, type `serv Name value`. `serv ShowGameVars`
  shows them.

## The variables of the retail `default.cfg`

`default.cfg` also has commands after the variables: the input actions
(`AddAction`), the key bindings (`rangebind`, `scale`, `rangescale`) and
`enabledevice` ([`CONSOLE.md`](CONSOLE.md)). A comment marks `Developer`
"for dev purposes only!! remove before release!!".

| Variable | Retail default | Name in |
|---|---|---|
| `Developer` | `0` | `client.exe`, `cshell.dll` |
| `OptimizeSurfaces` | `1` | `d3d.ren`, `cshell.dll` |
| `numruns` | `0` | `cshell.dll` |
| `numconsolelines` | `0` | `client.exe`, `server.dll` |
| `prediction` | `1` | `client.exe`, `server.dll`, `cshell.dll` |
| `updaterate` | `30` | `client.exe`, `server.dll`, `cshell.dll` |
| `c_ShowMapErrors` | `0` | `cshell.dll` |
| `CanvasParticles` | `1` | `cshell.dll` |
| `Gamma` | `1.0` | `client.exe`, `server.dll`, `d3d.ren`, `dedicated.exe`, `cshell.dll`, `object.lto` |
| `DrawPortals` | `1` | `d3d.ren` |
| `c_DrawPortals` | `1` | `cshell.dll` |

## The variables that the launcher gives

`psycho.exe` keeps its settings in the registry
(`HKEY_CURRENT_USER\Software\Third Law Interactive\Psycho Circus Launcher\1.0`)
and gives them to the engine on its command line
([`INSTALL.md`](INSTALL.md), "The command line of the engine").

**The display.** `++RenderDll`, `++CardDesc`, `++Renderer`,
`++screenwidth`, `++screenheight` and `++screendepth`, only when the player
chose OK in the Display dialog in this run of the launcher. The engine keeps
them in `autoexec.cfg`, where the launcher reads them the next time. The
dialog lists only the modes of 640x480 and more, with 16 bits or less.

**The Advanced Options.** `+<name> <value>`, only for an option that is not
the default (`CSettings`, `src/launcher/Settings.cpp`). The registry value
has the same name as the variable. All check boxes say "Disable ...". For a
variable `Enable...`, the registry holds the check box (`1` is "disable"),
and the engine gets the opposite value.

| Check box | Variable | Registry, default | The engine gets, if checked |
|---|---|---|---|
| Disable Sound | `DisableSound` | `0` | `1` |
| Disable Music | `DisableMusic` | `0` | `1` |
| Disable Movies | `DisableMovies` | `0` | `1` |
| Disable Light Maps | `EnableLightMap` | `0` | `0` |
| Disable Fog | `EnableFog` | `0` | `0` |
| Disable Beams | `EnableLines` | `0` | `0` |
| Disable Skin Fullbrights | `EnableModelFB` | `0` | `0` |
| Disable Joysticks | `DisableJoystick` | `0` | `1` |
| Disable Optimized Surfaces | `EnableOptSurf` | `0` | `0` |
| Disable Poly Gap Fixing | `EnableTJuncs` | `0` | `0` |
| Disable Triple Buffering | `EnableTripBuff` | `0` | `0` |
| Disable Multi Texturing | `EnableMultiTex` | `0` | `0` |
| Disable Environment Mapping | `EnableEnvMap` | `0` | `0` |
| Disable Direct X 7 Commands | `EnableDX7Cmds` | `0` | `0` |

**The launcher's own.** The registry also has `UseCommandLine` and
`CommandLine` (the player's own arguments), and `DisplayWarned` (`1` after
the player chose OK in the Display dialog; Play does not work before that).
The engine does not get these names.

## The variables of the dedicated server

`dedicated.exe` does not name these files. Its manual (`dedicated.txt`)
tells you to load one at the start with `-exec server.cfg` on the command
line; `exec` is one of its commands. The two files are the same, except
`gametype`: `1` (regular deathmatch) in `server.cfg`, `2` (conquer
deathmatch) in `server_bighead.cfg`. The manual describes each server
variable and its values; this table does not repeat it.
`server.cfg` sets `spawntype`, `startscourge` and `startmask` two times
each. Which value is used is not examined yet.

| Variable | Retail value (`server.cfg`) | Name in |
|---|---|---|
| `hostname` | `KPC Dedicated` | `dedicated.exe` |
| `location` | `Earth` | `dedicated.exe` |
| `motd` | `Welcome to Psycho Circus` | `dedicated.exe`, `object.lto` |
| `maplist` | `maplists\\default_map_list.txt` | `dedicated.exe` |
| `spawntype` | `2` then `0` | `dedicated.exe` |
| `startscourge` | `0` then `0` | `dedicated.exe` |
| `startmask` | `0` then `0` | `dedicated.exe` |
| `gibdetail` | `2` | `dedicated.exe`, `cshell.dll`, `object.lto` |
| `maxclients` | `8` | `dedicated.exe` |
| `fraglimit` | `20` | `dedicated.exe`, `cshell.dll` |
| `timelimit` | `30` | `dedicated.exe`, `cshell.dll` |
| `gametype` | `1` | `dedicated.exe`, `cshell.dll`, `object.lto` |
| `friendlykill` | `2.0` | `dedicated.exe` |
| `suicide` | `1.0` | `dedicated.exe` |
| `keepitems` | `0` | `dedicated.exe`, `cshell.dll` |
| `startgauntlets` | `1` | `dedicated.exe` |
| `startbelt` | `1` | `dedicated.exe` |
| `startboots` | `0` | `dedicated.exe` |
| `startshoulderplates` | `0` | `dedicated.exe` |
| `startbreastplate` | `0` | `dedicated.exe` |
| `startzero` | `0` | `dedicated.exe` |
| `startmagma` | `0` | `dedicated.exe` |
| `startwindblade` | `0` | `dedicated.exe` |
| `startultimate` | `0` | `dedicated.exe` |
| `fovchange` | `1` | `dedicated.exe` |
| `teamplay` | `0` | `dedicated.exe`, `cshell.dll` |
