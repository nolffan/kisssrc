# Bugs in the retail game

Bugs in *KISS Psycho Circus: The Nightmare Child* (Europe, 1.13) as it
shipped, found while it is rebuilt. Each one is a mistake in the code that
a change to the source would fix. This is a living list: add a bug when
you find it, in the format below, whether or not it is fixed yet.

The legacy build reproduces each of them, on purpose: to compile to the
retail machine code, it must compile its mistakes too. The **modern
build** fixes them (the `KISSSRC_MODERN` define; `MODERN.md`). Each fix
goes behind `#ifdef KISSSRC_MODERN`, and the retail code stays in the
`#else`. Thus the legacy build does not change and still matches
(`make progress`).

An entry that is fixed says so under its heading, with the file of the fix
and its `MODERN.md` id. An entry that is not fixed says why, or which part
of the tree it waits for.

No source of this game was ever released. Each binary here is a
reconstruction (`docs/PLAN.md`). Thus list an entry only where our function
is byte-identical to the retail one at the address that the entry gives
(`ext/tools/exematch.py`; for a string, the string is in the retail image
too). The entry tells what the retail code does, not a guess. Addresses
are as in the retail images (`build/reference.sh` copies them into
`out/reference/`).

Some bugs of the LithTech 1.x engine (Shogo, Blood II) and of NOLF's later
engine (nolfsrc's `docs/RETAIL_BUGS.md`) can be in this engine too. Check
each one against the retail binary before you list it.

The 1.12 and 1.13 patches fixed some bugs of 1.0 (`changes.txt` in the
game directory: for example, a crash of the server with the jack-in-the-box
weapon). Those are not retail bugs of 1.13.

**Fixed so far** (in the modern build): all but four. The four entries that
are not fixed give the reason.

## Format

```
### <What goes wrong, as a player or a programmer would put it>

**Fixed in the modern build**: <MODERN.md id>.

<binary> <address> (<function>, <source file>). What the code does, and
what it should do; how it shows in the game, if it does.

(If it is not fixed:) Not fixed, because ...
```

## The bugs

### The server stops with an access violation when a model cannot be loaded

**Fixed in the modern build**: M-B100 (`MODERN.md`).

`server.dll` 0x10029fe0 (`CServerMgr::ProcessLoaderMessage`,
`src/engine/shared/servermgr.cpp`). The loader thread loads a model and
sends an answer to the server. If the load fails, the answer has no model.
The function then tells the server shell the name of the file, but it reads
the name from the model, which is a null pointer. It must read the name from
the file record in the same message. The game shows it when a model file is
missing or damaged and the server loads it in the thread.

### A model animation index that is one too large is accepted

**Fixed in the modern build**: M-B100 (`MODERN.md`).

`server.dll` 0x10011c90 (`ci_GetAnimTime`,
`src/engine/shared/impl_common.cpp`). The function gets the length of an
animation. It refuses an index that is larger than the number of
animations, but it accepts an index that is equal to it. Then it reads the
pointer after the end of the array. The test must be "larger than or equal
to". It is not known if the game code gives such an index.

### The console prints a file name that has no value

**Fixed in the modern build**: M-B100 (`MODERN.md`).

`server.dll` 0x100054cf (`cc_RunConfigFile2`,
`src/engine/shared/concommand.cpp`). After the function runs `default.cfg`
or `autoexec.cfg`, it prints "Executed" and the full path. It makes the
path in a local buffer, but only if there is a local directory and the name
has no drive letter. In the other two cases, the buffer has no value, and
the console shows the bytes that are on the stack. It must print the name
that it opened.

### A change of the second object flags tests the wrong flags

**Fixed in the modern build**: M-B100 (`MODERN.md`).

`server.dll` 0x1002820e (`si_SetObjectFlags2`,
`src/engine/shared/serverde_impl.cpp`). If a world model loses its box
physics, the server must transform it again. This function compares the old
value of the second flags with the new value of the first flags. The box
physics bit is in the first flags only. Thus the test has no meaning: the
server transforms the world model again if the same bit of the second flags
was set and the object has no box physics.

### The client does not free a texture that the server unloads

**Fixed in the modern build**: M-B100 (`MODERN.md`).

`client.exe` 0x1d0ddd0 (`OnUnloadPacket`, `src/engine/client/shellnet.cpp`;
the name is ours). The server sends this packet when it does not need a
model or a texture any more. The client looks for the file with a type
code. The code of a model is 1 and the code of a texture is 3, but the
function uses 1 for the two types. Thus it does not find the record of the
texture, and the texture stays in the memory of the video card. If the
packet has an incorrect file type, the error message also gives the name
of a different function (`OnThreadLoadPacket`).

### The radius of a light needs a valid object

**Fixed in the modern build**: M-B100 (`MODERN.md`).

`client.exe` 0x1caf260 (`ci_GetLightRadius`,
`src/engine/client/clientde_impl.cpp`). The functions near it test the
object for NULL. This function does not: it reads the type of the object at
once. If the game code gives NULL, the game stops with an access violation.
It is not known if the game code gives NULL. `ClientDE::GetLightRadius` must
return 1.0, as it does for an object that is not a light.

### Darkness does not hide a far object better from a monster

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x1006c190 (`CBaseAI::CanSeeObject`,
`src/game/ObjectDLL/BaseAI.cpp`). In the dark, a monster is to see less of
an object that is far away. The function calculates a factor from 1.0 (near)
to 0.5 (at the end of the range of its sight). The test of the distance is
the opposite of what is necessary: the factor is 1.0 for each object that is
farther than 1/8 of the range, and the calculation is only for the near
objects, where the result is larger than 1.0. Thus the distance has almost no
effect.

### The music writes after the end of the list of motifs

**Fixed in the modern build**: M-B109 (`MODERN.md`).

`cshell.dll` 0x200d015b (`MusicPlayer::LoadMotifs`,
`src/game/ClientShellDLL/MusicPlayer.cpp`). The loop increments the pointer
to the list for each motif, but it increments the count only if DirectMusic
gives the motif. If `EnumMotif` finds a motif and `GetMotif` does not give it,
the loop tries the same motif again and again. Each time it makes a segment.
When there are no more segments, the loop continues and writes -1 after the
end of the list, until the game stops with an access violation at the write.

A player had this crash with our build. The probable cause is the DirectMusic
of Wine: its `GetMotif` gives `S_FALSE`. The crash did not occur in our tests
with Wine 9.0. With Microsoft's DirectMusic the music of the menu plays.

The game directories have Microsoft's DirectMusic
(`build/directmusic/README.md`).

### The list of the key bindings loses memory

**Fixed in the modern build**: M-B30 (`MODERN.md`).

`client.exe` 0x1cd6250 (`input_GetDeviceBindings`,
`src/engine/client/input.cpp`). The function makes a list of the bindings of
a device. If there is no memory for an action, it frees the list and returns
NULL. The binding that it makes at that time is not in the list yet, so the
function does not free that binding or its actions.

### The CD music can skip a track

**Fixed in the modern build**: M-B77 (`MODERN.md`).

`cdaudio.dll` 0x100014b0 (`cdaudio_WndProc`,
`src/engine/cdaudio/cdaudio.cpp`). Windows sends a message when a CD track
is done, but also when a new play replaces it or when it stops. The message
tells which of these occurred, but the function does not read that. It
always starts the next track. Thus a new play list can start with its
second track.

### The music drivers use a play list that was deleted

**Fixed in the modern build**: M-B75 (`MODERN.md`).

`cdaudio.dll` 0x10001840 (`cdaudio_RemoveList`) and `ima.dll` 0x10001de0
(`ima_RemoveList`). If the list that plays is deleted, the driver keeps its
address as the current list. The driver reads the freed memory when the
track or the song ends. It must clear the current list.

### The music drivers never give a song of a play list

**Fixed in the modern build**: M-B76 (`MODERN.md`).

`cdaudio.dll` 0x10001830 (`cdaudio_GetSongFromList`) and `ima.dll`
0x10001dc0 (`ima_GetSongFromList`). The functions return NULL for each list
and each index.

### An unknown motif gives a different motif

**Fixed in the modern build**: M-B80 (`MODERN.md`).

`ima.dll` 0x10002ca0 (`CIMAMgr::GetMotif`,
`src/engine/lib/IMAMgr/imamgr.cpp`). If the music style has no motif with
the given name, the function must return NULL. It returns the last motif of
its list, so a different motif plays. If the list is empty, it returns a
value that is not defined.

### A motif never repeats

`ima.dll` 0x10002de0 (`CIMAMgr::PlayMotif`,
`src/engine/lib/IMAMgr/imamgr.cpp`). The game can ask for a motif that
repeats, but the function does not use that parameter.

Not fixed. The game has no music for `ima.dll`, and it is not known which
parameter of the runtime repeats a motif.

### A music style with eight personalities damages the music manager

**Fixed in the modern build**: M-B79 (`MODERN.md`).

`ima.dll` 0x100029f0 (`CIMAMgr::InitInstruments`,
`src/engine/lib/IMAMgr/imamgr.cpp`). The manager has space for eight
personalities. After it loads the eighth, it writes the result for the
ninth after the end of the array. That location is the function to call
when a song ends. With eight personalities, the function is cleared. With
more, it becomes the address of an object, and the game can stop when a
song ends. It is not known if the game has such a style.

### The console shows no time for a client shell without a time stamp

**Fixed in the modern build**: M-B100 (`MODERN.md`).

`client.exe` 0x1cc8330 (`dsi_InitClientShellDE`,
`src/engine/shared/dsys_interface.cpp`). The console shows the build and
the time stamp of `cshell.dll`. If the DLL does not export
`GetClientTimeStamp`, the engine must write "Unkown" (the spelling is
retail's) as the time stamp. It writes it as the build, and the time stamp
stays empty. The same code for `object.lto` is correct.

### The two passes of the solid canvases use the wrong lists

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x100268d0 (`d3d_DrawSolidCanvases`,
`src/engine/d3d/draw_canvas.cpp`). The renderer has two lists of solid
canvases: one for the usual canvases, and one for the canvases that are
very near to the camera. The function selects the list with the wrong
test. The pass for the very near objects draws the usual canvases, and the
usual pass draws the very near canvases. The two passes use different near
planes. It is not known if the game has a solid canvas that shows the
error.

### The launcher shows an error text in place of its help

**Fixed in the modern build**: M-B101 (`MODERN.md`).

`psycho.exe` 0x00407040 (`CTextDlg::LoadFile`, `src/launcher/TextDlg.cpp`).
The Help buttons load `Help.txt` or `ReadMe.txt` from the current directory.
If the function returns `FALSE`, the caller tries the directory `psycho`
(the layout of the disc). But the function returns `TRUE` when the file does
not open. Thus the second try never occurs, and the dialog shows "Could not
open help text file". It must return `FALSE`.

### The launcher does not realize its palette

**Fixed in the modern build**: M-B101 (`MODERN.md`).

`psycho.exe` 0x00405e90 (`CPsychoDlg::OnPaletteChanged`,
`src/launcher/PsychoDlg.cpp`). The code is `if (dc.RealizePalette)`, without
the parentheses of a call. It tests the address of the function, which is
always true. Thus the window draws again but the palette is not realized: on
a 256-colour display, its colours can be wrong after another program changes
the palette.

### The Enter key on the launcher's Quit button does not quit

**Fixed in the modern build**: M-B101 (`MODERN.md`).

`psycho.exe` 0x00405460 (`CPsychoDlg::OnOK`, `src/launcher/PsychoDlg.cpp`).
The function finds the button that has the focus and does what a click does.
For Quit, it calls the function of the Get Latest button
(0x00405840), which plays a horn. It must call `OnQuit` (0x00405850).

### The launcher can give the engine a patch archive with a garbage name

**Fixed in the modern build**: M-B101 (`MODERN.md`).

`psycho.exe` 0x00403c70 (`LaunchGame`, `src/launcher/Launch.cpp`). The
buffer for the registry value `PatchRez` is cleared only if the launcher's
registry key opens. If the key does not open, the function reads the buffer
with no value in it. If its first byte is not zero, the command line gets a
`-rez` argument with garbage. The buffer must be cleared first. The game
shows it only when the key does not exist; the launcher makes the key when
it stops.

### The launcher repeats an argument that a delimiter follows

**Fixed in the modern build**: M-B101 (`MODERN.md`).

`psycho.exe` 0x004072e0 (`CCmdLineArgs::Parse`,
`src/launcher/CmdLineArgs.cpp`). After an argument, the function does not
clear the pointer to its start. Thus a second space after an argument, or a
space at the end of the command line, adds the text from the old start
again, as one more argument. The array holds 32 arguments, and the
function does not check for more. It must clear the pointer and check the
number.

### The dedicated server ignores the variables on its command line

**Fixed in the modern build**: M-B102 (`MODERN.md`).

`dedicated.exe` 0x401920 (`Console_ParseCommandLine`,
`src/server/console.cpp`). `dedicated.txt` tells the user to set a variable
with a `+` before its name: `+hostname LV-426`. For each argument, the
function makes the string `+<name>` for each variable of the table, but it
does not compare the argument with the string. Thus only `-exec` and
`+gamespy_port` operate (and the switches of 0x401870). The function must
compare the two, and set the variable to the next argument.

### The dedicated server's commands get too many arguments

**Fixed in the modern build**: M-B102 (`MODERN.md`).

`dedicated.exe` 0x404180 (`CCmdLine::Parse`, `src/server/cmdline.cpp`).
The function keeps the start of an argument after it adds the argument.
Thus a second space, a space at the end of the line, or the end of a quoted
argument adds one more argument, which starts at the start of the last one.
The function must clear the start each time it adds an argument.

`CCmdLine::AddArg` (0x404130) also does not examine the number of arguments
before it writes to the array of pointers. A long line writes after the end
of the array.

### A long line in a map list writes after the end of a buffer

**Fixed in the modern build**: M-B102 (`MODERN.md`).

`dedicated.exe` 0x402c40 (`CMapList::ReadLine`, `src/server/dedserver.cpp`).
The function gets the maximum length of the line, but it does not decrease
the length when it writes a character. Thus the limit has no effect, and a
line that is longer than the buffer of the caller writes on the stack. The
function must stop at the maximum length.

### The gamma control is not released

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x1001f0e0 (`d3d_UpdateGammaRamp`, `src/engine/d3d/d3d_gamma.cpp`).
When the "Gamma" console variable changes, the renderer gets the gamma
control of the primary surface with `QueryInterface`, but it does not release
it. Thus the primary surface has one reference too many for each change.

### The small screen picture does not use the order of the blue colors

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x10015a80 (`CompareColors`, `src/engine/d3d/quantize.cpp`). The
renderer can write a small picture of the screen with 256 colors. To find the
colors, it sorts the colors of the picture by their red, green or blue part.
For blue, the function compares the second color with itself. Thus the colors
are not sorted, and the palette is not as good as it can be.

### Many objects in one node write after the end of the object list

**Fixed in the modern build**: M-B67 (`MODERN.md`).

`d3d.ren` 0x100376d0 (`wt_AddNodeObjects`, `src/engine/d3d/worldtree.cpp`).
The renderer puts the objects that it can see in a list of 5000 entries.
Before it adds an object, it compares the start of the list with the end,
not the next free entry. Thus the test is always correct, and the function
does not stop when the list is full. The list is on the stack, thus the
other data on the stack is damaged.

### A canvas removes the texture of the wrong stage

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x100264a0 (`CanvasDraw::SetTexture`,
`src/engine/d3d/draw_canvas.cpp`). To draw without a texture, the function
sets the record of the current texture stage to zero, but it calls the
`SetTexture` function of the device for stage 0. If the current stage is not
0, the device keeps the texture of that stage. The function that disables
the texture of a stage does the same (it is expanded in `d3d.ren` 0x10001180).

### The radius of a light on a model changes for each node

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x10014fb0 (`d3d_TransformModelLights`,
`src/engine/d3d/modellight.cpp`). For each node of a model that has a
deformation, the function multiplies the radius of the light by the scale of
the node. It writes the result to the light, not to a value for that node.
Thus the next node starts with a radius that already has a scale. A model
with more than one of these nodes gets incorrect light.

### The warble of the models is wrong for a scale outside its limits

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x100114a0 (`d3d_RebuildWarbleTable`,
`src/engine/d3d/drawmodel.cpp`). The function limits the value of the console
variable to the range 0 to 1 to calculate the size of the wave. But it adds
the value without the limit as the base of the wave. Thus the table is not
correct if the value is less than 0 or more than 1.

### Some vertices of a polygon do not get dynamic light

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x1000a8d0 (`d3d_LightPoly`, `src/engine/d3d/drawoverlays.cpp`).
With the console variable `FixTJunc`, a polygon uses a second list of
vertices, which can have a different length. The caller gives the length of
the list to the function, but the function uses the length of the usual
list. Thus the vertices after that number do not get light.

### The queue of the polygons does not test for a memory error

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x1000a720 (`d3d_QueuePolyGroup`, `src/engine/d3d/polyqueue.h`).
The function gets two structures from a structure bank and does not test the
results. If there is no more memory, it writes to address 0 and the game
stops.

### A new page of lightmaps is not used again

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x10031bc0 (`d3d_FindLMSpace`, `src/engine/d3d/lmpaging.cpp`). To
find space for a lightmap, the function does not examine a page if the number
of the pixels in use is less than the size of the lightmap. It must compare
the number of the free pixels. Thus a page that is nearly empty is ignored,
and the renderer makes more pages than necessary.

### The reflection of a polygon grid follows its height

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x1002d7a0 (`d3d_SetupEnvMapCoords`,
`src/engine/d3d/drawpolygrid.cpp`). The texture coordinates of the reflection
must come from the slope of the grid, which is the difference between two
adjacent heights. The function uses the sum of the two heights. If both sums
are zero, it also divides by zero.

### The fog value of a position out of the fog grid is not correct

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x100165b0 (`d3d_GetFogColor`, `src/engine/d3d/objlight.cpp`). The
function changes a position into a cell of the fog grid of the world. It does
not make sure that the cell is in the grid. An object out of the grid gets a
fog value from other memory.

### The detail textures do not turn

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x10025010 (`d3d_CreateRTexture`, `src/engine/d3d/d3d_texture.cpp`).
A texture can give a scale and an angle for its detail texture. The
renderer calculates a cosine where it must calculate the sine. Thus the
matrix is not a rotation: with an angle that is not zero, the detail
texture is a line pattern. The angle is also used as radians, but its type
is a whole number.

### The renderer counts 32-bit textures as 16-bit textures

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x10025010 (`d3d_CreateRTexture`, `src/engine/d3d/d3d_texture.cpp`).
The function calculates the memory that a texture uses. It uses two bytes
for each pixel if the format does not have a palette. This is not correct
for the 32-bit formats, which use four. Only the texture memory in the
statistics is wrong.

### The renderer makes too many system-memory lightmap textures

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x10022cd0 (`d3d_CreateLMTextures`,
`src/engine/d3d/d3d_texture.cpp`). For each size of lightmap, the renderer
needs one texture in system memory. The function makes one for each
texture in video memory (125, 72, 24 and 10) and keeps only the last. The
others stay in memory until the program ends.

### A palette that cannot be made stays in the list

**Fixed in the modern build**: M-B103 (`MODERN.md`).

`d3d.ren` 0x100227d0 (`d3d_GetPaletteData`,
`src/engine/d3d/d3d_texture.cpp`). If DirectDraw cannot make the palette, the
function returns an error, but the palette data stays on the texture. Also,
0x100237d0 (`d3d_FreePaletteData`) does not decrease the number of
palettes. Nothing reads that number.

### A console command with an incorrect index reads past the command table

**Fixed in the modern build**: M-B104 (`MODERN.md`).

`object.lto` 0x100fb910 (`HandleConsoleCommand`,
`src/game/ObjectDLL/Commands.cpp`). The command table has 59 entries. The
function refuses an index larger than 59, but it accepts 59. For that index
it uses data after the end of the two tables as flags and as a function
address. A client that sends the index 59 can stop the server.

### The velocity commands print an unknown number for an incorrect value

**Fixed in the modern build**: M-B104 (`MODERN.md`).

`object.lto` 0x100f9760, 0x100f9850, 0x100f9940, 0x100f9a30, 0x100f9b20 and
0x100f9c10 (`CommandElderJump` and the five similar functions,
`src/game/ObjectDLL/Commands.cpp`). For a value of zero or less they print
"%.2f is not a valid jump velocity." (or run, or walk), but they do not give
the value to the print function. The text shows data from the stack.

### The Force command prints an incorrect health

**Fixed in the modern build**: M-B104 (`MODERN.md`).

`object.lto` 0x100facf0 (`CommandForce`,
`src/game/ObjectDLL/Commands.cpp`). When the command increases the health,
it gives a floating-point number to a "%i" format. The health is correct, but
the printed number is not.

### The ListItems command does not show the last items

**Fixed in the modern build**: M-B104 (`MODERN.md`).

`object.lto` 0x100fae90 (`CommandListItems`,
`src/game/ObjectDLL/Commands.cpp`). The function prints the items in lines of
five. After the last item it prints the line only if the line is full. But a
full line is always printed before that, so an incomplete last line is lost.

### The GameType command does not change the type of the game

`object.lto` 0x100f9f00 (`CommandGameType`,
`src/game/ObjectDLL/Commands.cpp`). The command prints that the new type will
take effect when the next level starts, but it does not store the type.

Not fixed. The type of the game is used at once in many places. To store it
during a level changes the rules of that level.

### Some commands print the value that they refused

**Fixed in the modern build**: M-B104 (`MODERN.md`).

`object.lto` 0x100f9eb0, 0x100f9f40, 0x100f9f90, 0x100fa0e0 and 0x100fa130
(`CommandTeamplay`, `CommandRespawnMode`, `CommandRespawnType`,
`CommandCharacterSelection` and `CommandCharacterChange`,
`src/game/ObjectDLL/Commands.cpp`). If the value is too large, they store
zero, but they print the value that the player gave.

### A new player brightness does not go to the other players

**Fixed in the modern build**: M-B104 (`MODERN.md`).

`object.lto` 0x100fa260 (`CommandPlayerBrightness`,
`src/game/ObjectDLL/Commands.cpp`). The command changes the color of the
object, but it does not mark the color as changed, as
`CommandPlayerColor` (0x100fa180) does. The other clients get the new color
only after a different change of the color.

### A player with the Draco stands with the animation of the Zero Cannon

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x100ead30 (`PlayerAnimTable::Load`,
`src/game/ObjectDLL/PlayerAnims.cpp`). The table of the animations gives the
name "StandAttackZeroCannon" also for the attack with the Draco. All other
Draco animations have their own name. The table also gives "Jump" for the
landing.

### A number of the level can be stored as a text

**Fixed in the modern build**: M-B107 (`MODERN.md`).

`object.lto` 0x10104530 (`WorldProperties::PreCreate`,
`src/game/ObjectDLL/WorldProperties.cpp`). A break is missing after the case
for a float. The function stores the number in the console variable, and
then it does the case for a string: it reads the same property as a text and
stores that in the same variable.

### A saved monster loses the time of its path

**Fixed in the modern build**: M-B106 (`MODERN.md`).

`object.lto` 0x10076760 (`CBaseMonster::SaveObject`,
`src/game/ObjectDLL/BaseMonster.cpp`). The function does not save
m_fPathRetryTime and m_fGibDamage. After a load they have the values of a
new monster.

### The spawners do not save all of their values

**Fixed in the modern build**: M-B106 (`MODERN.md`).

`object.lto` 0x10093f50 and 0x10094040 (`CMonsterSpawner::SaveObject` and
`CMonsterSpawner::LoadObject`, `src/game/ObjectDLL/MonsterSpawner.cpp`). The
functions save m_bUseMonsterProps two times. The second one is in the place
of m_bInstantPathing, which is not saved.

### A pin of the Meanie Beanie stays after a late update

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x10093060 (`CMeaniePin::Update`,
`src/game/ObjectDLL/MeaniePin.cpp`). The test of the end time is reversed.
The pin goes away if the update comes before the end time, but not if it
comes after it.

### The Meanie Beanie can hit with one foot

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x100906e0 (`CMeanieBeanie::DamageLimb`,
`src/game/ObjectDLL/MeanieBeanie.cpp`). The function reads the state of
"l_foot" for the two feet. A monster that lost only its right foot can still
kick.

### The Meanie Beanie does not save the end of its strafe

**Fixed in the modern build**: M-B106 (`MODERN.md`).

`object.lto` 0x10092b00 and 0x10092be0 (`CMeanieBeanie::SaveObject` and
`CMeanieBeanie::LoadObject`, `src/game/ObjectDLL/MeanieBeanie.cpp`). The
functions save m_fNextStrafe two times, and m_fStrafeEnd never.

### The Tickler charges when the chance says no

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x100acee0 (`CTickler::CanCharge`,
`src/game/ObjectDLL/Tickler.cpp`). The test of the chance is reversed: if
the random number is below the chance to charge, the monster does not
charge.

### A cinematic script that does not load leaks memory

**Fixed in the modern build**: M-B107 (`MODERN.md`).

`object.lto` 0x100c50c0 (`LoadScript`,
`src/game/ObjectDLL/CinematicScript.cpp`). If the file of a cinematic script
does not load, the function does not delete the new script object.

### A script in a saved game that is not found stops the game

**Fixed in the modern build**: M-B107 (`MODERN.md`).

`object.lto` 0x1009a250 (`ScriptState::OnLoaded`,
`src/game/ObjectDLL/ScriptState.cpp`). The function looks for the script by
its name and uses the result without a test. If the script is not there, it
reads address zero.

### The generic trigger does not save its state

**Fixed in the modern build**: M-B106 (`MODERN.md`).

`object.lto` 0x10030190 and 0x10030260 (`CTriggerBrush_Generic::SaveObject`
and `CTriggerBrush_Generic::LoadObject`,
`src/game/ObjectDLL/TriggerBrushGeneric.cpp`). The functions save m_bOnEnter
and m_bOnExit two times. m_bEntered and m_bExited are not saved, so a
trigger that works one time can work again after a load.

### The start point of an exit has two names

`object.lto` 0x1002d1d0 (`CExitTrigger::PreCreate`,
`src/game/ObjectDLL/ExitTrigger.cpp`). The class has the property
"StartPointName", but the function reads "StartPoint". The value from the
level editor is not used.

Not fixed. No function reads the start point after an exit stores it, thus a
correct name has no effect. All the levels were tested without it.

### A damage volume does not save one of its properties

**Fixed in the modern build**: M-B106 (`MODERN.md`).

`object.lto` 0x1002f310 (`CTriggerBrushDamage::SaveObject`,
`src/game/ObjectDLL/TriggerBrushDamage.cpp`). The function does not save
m_bKillInvulnerable. After a load, the volume does not hurt a player that is
invulnerable.

### One deleted camera point removes all points

**Fixed in the modern build**: M-B107 (`MODERN.md`).

`object.lto` 0x100c35c0 (`CCinematicPoint::~CCinematicPoint`,
`src/game/ObjectDLL/CinematicPoint.cpp`). The destructor clears the full
list of the points of the level, not only its own entry.

### The lock of a script object has two names

`object.lto` 0x10041c30 (`CScriptObject::PreCreate`,
`src/game/ObjectDLL/ScriptObject.cpp`). The class has the property
"lock_name", but the function reads "lock_var".

Not fixed, on purpose. About 80 script objects in `PSYCHO.REZ` have a lock
name, and the levels were tested when these locks had no effect. If the locks
operate, a script that a level needs can stay locked.

### A recharge station has one end of its beam

**Fixed in the modern build**: M-B107 (`MODERN.md`).

`object.lto` 0x10001550 (`CRechargeStation::PreCreate`,
`src/game/ObjectDLL/RechargeStation.cpp`). The function reads the property
"Emitter1" for the two ends of the beam, and "Emitter2" never.

### The parts of Stargrave turn around one axis

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x10006570 (`CStargraveGib::Update`,
`src/game/ObjectDLL/StargraveGib.cpp`). The function uses the X axis for the
three parts of the spin.

### The Galaxion keeps a wrong place for its targets

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x10057c00 (`galaxionProjectile_t::RemoveTarget`,
`src/game/ObjectDLL/Galaxion.cpp`). When a target goes out of the list, the
function moves the object and the type of each target after it, but not the
direction of the swirl.

### The errors of a script runner give wrong names

**Fixed in the modern build**: M-B107 (`MODERN.md`).

`object.lto` 0x100975a0 (`CScriptRunner::PreCreate`,
`src/game/ObjectDLL/ScriptMgr.cpp`). The error for a long monster name says
"TargetGroup". The error for a script name says that the limit is 127, but
the limit is 64.

### A size range of a Strutter is reversed

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x100a0dd0 (`CStrutterFire::InitialUpdate`,
`src/game/ObjectDLL/StrutterFire.cpp`). The function asks for a random
number from 1.1 to 1.0: the larger limit is the first one.

### The air realm on the world map keeps its background

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x20036ff0 (`IntermissionMenu::LoadPictures`,
`src/game/ClientShellDLL/IntermissionMenu.cpp`). The function loads the glow
picture of each realm and tells the engine which color is transparent. After
it loads the glow of the air realm, it gives the engine the glow of the fire
realm, which is not loaded yet. Thus the glow of the air realm gets no
transparent color.

### The main menu measures the wrong picture

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x20021320 (`MainMenu::Load`,
`src/game/ClientShellDLL/MainMenu.cpp`). The menu has two pictures of a
bracket, on and off. If the second picture is there, the function reads the
size of the first one again. If only the second picture is there, it reads
the size of a null surface.

### An axis without an action stops the joystick menu

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x2001b530 (`JoystickMenu::SelectAxisAction`,
`src/game/ClientShellDLL/JoystickMenu.cpp`). The function looks for the
action of an axis in the list of the bindings. If the binding has no
applicable action, the pointer is null, and the function reads the name of
the action through it.

### The display menu forgets the new mode

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x20032000 (`OnMode`,
`src/game/ClientShellDLL/DisplayMenu.cpp`). When the player selects a
different resolution, the function sets the color depth for the new mode,
but it does not store the mode in the menu (`m_nMode`).

### The display menu uses a mode that does not exist

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x200341e0 (`DisplayMenu::SelectDepth`,
`src/game/ClientShellDLL/DisplayMenu.cpp`). The function tests if the
renderer and the device exist, but not the mode. If the device does not have
the mode, it reads the color depth through a null pointer.

### Each search for servers loses memory

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x20018730 (`JoinTcpMenu::StartQuery`,
`src/game/ClientShellDLL/JoinTcpMenu.cpp`). The function allocates the text
of the query and does not free it. If the menu has no address list, the text
also has no value when the function reads it.

### The lists of files are not released

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x200ae840 (`SaveFolder::DeleteGame`,
`src/game/Shared/SaveFile.cpp`). The engine gives a list of the files in a
folder, and the game must release it with `FreeFileList`. This function does
not. The menus that load and save a game (0x20020d60, 0x20020e60,
0x2002e100, 0x2002e200) and `MusicMgr::CreateSong` (0x200d9050) have the
same mistake. Thus the game loses memory each time the player opens these
menus.

### A long text on the screen writes past the end of a table

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x200d6150 (`ScreenText::DrawLineUp`,
`src/game/ClientShellDLL/ScreenText.cpp`). The function divides a text into
lines and keeps the starts and the ends of the first 24 lines. It then draws
all of the lines of the text, and reads past the end of the two tables if
there are more than 24.

### A font without a picture stops the game

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x200d4f70 (`ScreenText::Init`,
`src/game/ClientShellDLL/ScreenText.cpp`). The function divides the height
of the area by the height of the first font. If the picture of the font is
not found, the height is zero.

### The music is not closed correctly

**Fixed in the modern build**: M-B109 (`MODERN.md`).

`cshell.dll` 0x200ce469 (`MusicPlayer::Term`,
`src/game/ClientShellDLL/MusicPlayer.cpp`). The function stops the
DirectMusic performance and sets its pointer to null. Later it tests the
same pointer before it removes the port, closes the performance and releases
it. Thus it never does these three steps.

### A sound card without DLS gets no music

**Fixed in the modern build**: M-B109 (`MODERN.md`).

`cshell.dll` 0x200ce869 (`MusicPlayer::CreatePort`,
`src/game/ClientShellDLL/MusicPlayer.cpp`). If the default port of
DirectMusic does not have DLS, the function looks for a different port. It
clears the parameters for that port and does not set `dwSize` again.
DirectMusic refuses a structure with the size zero.

### A motif that does not load damages the table of the motifs

**Fixed in the modern build**: M-B109 (`MODERN.md`).

`cshell.dll` 0x200d015b (`MusicPlayer::LoadMotifs`,
`src/game/ClientShellDLL/MusicPlayer.cpp`). The function goes to the next
entry of the table after each motif, but it counts only the motifs that
load. If one does not load, the function tries the same motif again with the
next entry, until it writes past the end of the table.

### The size of a wide text is in bytes

**Fixed in the modern build**: M-B109 (`MODERN.md`).

`cshell.dll` 0x200d09ee (`MusicPlayer::ToWide`,
`src/game/ClientShellDLL/MusicPlayer.cpp`). `MultiByteToWideChar` needs the
size of the buffer in characters. The function gives the size in bytes,
which is two times too large. It also gives a constant for the length of the
source, and thus reads past the end of a short name.

### The music loader does not release its objects

**Fixed in the modern build**: M-B109 (`MODERN.md`).

`cshell.dll` 0x200d19b0 (`MusicLoader::~MusicLoader`,
`src/game/ClientShellDLL/MusicLoader.cpp`). The destructor is empty. The
objects in the cache of the loader and its critical section stay in use.

### A failed seek in a music file shows no error

**Fixed in the modern build**: M-B109 (`MODERN.md`).

`cshell.dll` 0x200d2150 (`MusicFileStream::Seek`,
`src/game/ClientShellDLL/MusicLoader.cpp`). The function returns `S_OK` also
when the engine cannot go to the position. DirectMusic then reads data from
the wrong place.

### The offset of the sky in Z is the offset in X

**Fixed in the modern build**: M-B110 (`MODERN.md`).

`cshell.dll` 0x200c8290 (`CClientShell::ReadLevelVars`,
`src/game/ClientShellDLL/ClientShell.cpp`). The function reads the console
variable `PanSkyOffsetX` for the two offsets of the moving sky. It never
reads `PanSkyOffsetZ`.

### The LeakFile command does not test its argument

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x200c3be0 (`LeakFile`,
`src/game/ClientShellDLL/ConsoleCommands.cpp`). The function shows its help
if the number of arguments is less than zero, which cannot occur. Without an
argument, it copies the file name from an entry that is not there.

### A muzzle flash uses its model as its skin

**Fixed in the modern build**: M-B110 (`MODERN.md`).

`cshell.dll` 0x200956c0 (`ClientWeapon::CreateFlash`,
`src/game/ClientShellDLL/ClientWeapon.cpp`). For a flash that is a model,
the function copies the file name of the model to the name of the skin.

### A shot of the Zero Cannon can play a sound without a name

**Fixed in the modern build**: M-B110 (`MODERN.md`).

`cshell.dll` 0x2009a4e0 (`ZeroCannonShot::Start`,
`src/game/ClientShellDLL/ZeroCannonShot.cpp`). The function makes the name
of the sound for metal and for a shot that bounces. For the other surfaces
the buffer has no value, but the function plays the sound with it.

### The lines of the Tickler go to an unknown position

**Fixed in the modern build**: M-B110 (`MODERN.md`).

`cshell.dll` 0x200453c0 (`TicklerShot::Update`,
`src/game/ClientShellDLL/TicklerShot.cpp`). The function moves the object of
the lines to a position that nothing sets.

### The light of the unicycle fire changes in each frame

**Fixed in the modern build**: M-B110 (`MODERN.md`).

`cshell.dll` 0x20045790 (`FireLight::Update`,
`src/game/ClientShellDLL/UnicycleFire.cpp`). The light must change its
brightness after 0.01 to 0.1 seconds. The function does not add the current
time to this interval, so the next time is always in the past.

### The time counter of the blood does not stop

**Fixed in the modern build**: M-B110 (`MODERN.md`).

`cshell.dll` 0x2005e3d0 (`BloodSplatCreator::Create`,
`src/game/ClientShellDLL/BloodSplat.cpp`). The function starts a time
counter. If the player sets the game to no blood, it returns and does not
stop the counter. `GibCloudCreator::CreateCloud` (0x20060540) has the same
mistake. Only the measurements of the developers are wrong.

### A loaded game does not read the timer of the flash

**Fixed in the modern build**: M-B110 (`MODERN.md`).

`cshell.dll` 0x200b7ca0 (`CameraSway::Load`,
`src/game/ClientShellDLL/CameraSway.cpp`). The function calls `Save` for the
timer of the camera flash, not `Load`. It thus writes to the message that it
reads, and the value after the timer comes from the wrong position.

### The claws of the Beast use the wrong ribbon

**Fixed in the modern build**: M-B110 (`MODERN.md`).

`cshell.dll` 0x200e08d0 (`BeastClawsEffect::GetEdge`,
`src/game/ClientShellDLL/WeaponEffects.cpp`). The function calculates the
number of a ribbon from its address, but it uses the size of the base class,
which is smaller. For the last ribbons the number is too large: the ribbon
goes to the wrong node, and the number of the last one is not in the table.

### A test of the joystick writes past a variable

**Fixed in the modern build**: M-B108 (`MODERN.md`).

`cshell.dll` 0x200d4500 (`Joystick::IsOn`,
`src/game/ClientShellDLL/Joystick.cpp`). The engine writes a value of four
bytes. The function gives it the address of a variable of one byte.

### The list of jumps frees only its last node

**Fixed in the modern build**: M-B105 (`MODERN.md`).

`object.lto` 0x1007bcf0 (`JumpList::Clear`, `src/game/ObjectDLL/JumpList.h`).
The loop goes from the last node to its next node, and not to the node before
it. The next node of the last node is always 0, thus the loop stops after one
node. The effect is small: the list exists only while the Blade Master
selects a jump.

### A game that a player hosts has no name in the list of games

**Fixed in the modern build**: M-B111 (`MODERN.md`).

`object.lto` 0x100ffd40 (`ServerShell::PostStartWorld`) and 0x101009a0
(`ServerShell::UpdateSessionName`), `src/game/ObjectDLL/GameShell.cpp`. The
server makes the name of the session when the first level starts. At that
time a game that starts from the menu does not have its settings yet: they
come with the message "GAMEINIT", after the level. Thus the list of games
shows the level "Unknown" and a wrong number of players, until something
changes the name again.
