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

**Fixed so far** (in the modern build): none yet.

## Format

```
### <What goes wrong, as a player or a programmer would put it>

<binary> <address> (<function>, <source file>). What the code does, and
what it should do; how it shows in the game, if it does.

Fixed in the modern build: <file>, MODERN.md <id>. (Or: not fixed, because ...)
```

## The bugs

### The server stops with an access violation when a model cannot be loaded

`server.dll` 0x10029fe0 (`CServerMgr::ProcessLoaderMessage`,
`src/engine/shared/servermgr.cpp`). The loader thread loads a model and
sends an answer to the server. If the load fails, the answer has no model.
The function then tells the server shell the name of the file, but it reads
the name from the model, which is a null pointer. It must read the name from
the file record in the same message. The game shows it when a model file is
missing or damaged and the server loads it in the thread.

Not fixed, because there is no modern build yet.

### A model animation index that is one too large is accepted

`server.dll` 0x10011c90 (`ci_GetAnimTime`,
`src/engine/shared/impl_common.cpp`). The function gets the length of an
animation. It refuses an index that is larger than the number of
animations, but it accepts an index that is equal to it. Then it reads the
pointer after the end of the array. The test must be "larger than or equal
to". It is not known if the game code gives such an index.

Not fixed, because there is no modern build yet.

### The console prints a file name that has no value

`server.dll` 0x100054cf (`cc_RunConfigFile2`,
`src/engine/shared/concommand.cpp`). After the function runs `default.cfg`
or `autoexec.cfg`, it prints "Executed" and the full path. It makes the
path in a local buffer, but only if there is a local directory and the name
has no drive letter. In the other two cases, the buffer has no value, and
the console shows the bytes that are on the stack. It must print the name
that it opened.

Not fixed, because there is no modern build yet.

### A change of the second object flags tests the wrong flags

`server.dll` 0x1002820e (`si_SetObjectFlags2`,
`src/engine/shared/serverde_impl.cpp`). If a world model loses its box
physics, the server must transform it again. This function compares the old
value of the second flags with the new value of the first flags. The box
physics bit is in the first flags only. Thus the test has no meaning: the
server transforms the world model again if the same bit of the second flags
was set and the object has no box physics.

Not fixed, because there is no modern build yet.

### The client does not free a texture that the server unloads

`client.exe` 0x1d0ddd0 (`OnUnloadPacket`, `src/engine/client/shellnet.cpp`;
the name is ours). The server sends this packet when it does not need a
model or a texture any more. The client looks for the file with a type
code. The code of a model is 1 and the code of a texture is 3, but the
function uses 1 for the two types. Thus it does not find the record of the
texture, and the texture stays in the memory of the video card. If the
packet has an incorrect file type, the error message also gives the name
of a different function (`OnThreadLoadPacket`).

Not fixed, because there is no modern build yet.

### The radius of a light needs a valid object

`client.exe` 0x1caf260 (`ci_GetLightRadius`,
`src/engine/client/clientde_impl.cpp`). The functions near it test the
object for NULL. This function does not: it reads the type of the object at
once. If the game code gives NULL, the game stops with an access violation.
It is not known if the game code gives NULL. `ClientDE::GetLightRadius` must
return 1.0, as it does for an object that is not a light.

Not fixed, because there is no modern build yet.

### The list of the key bindings loses memory

`client.exe` 0x1cd6250 (`input_GetDeviceBindings`,
`src/engine/client/input.cpp`). The function makes a list of the bindings of
a device. If there is no memory for an action, it frees the list and returns
NULL. The binding that it makes at that time is not in the list yet, so the
function does not free that binding or its actions.

Not fixed, because there is no modern build yet.

### The CD music can skip a track

`cdaudio.dll` 0x100014b0 (`cdaudio_WndProc`,
`src/engine/cdaudio/cdaudio.cpp`). Windows sends a message when a CD track
is done, but also when a new play replaces it or when it stops. The message
tells which of these occurred, but the function does not read that. It
always starts the next track. Thus a new play list can start with its
second track.

Not fixed, because there is no modern build yet.

### The music drivers use a play list that was deleted

`cdaudio.dll` 0x10001840 (`cdaudio_RemoveList`) and `ima.dll` 0x10001de0
(`ima_RemoveList`). If the list that plays is deleted, the driver keeps its
address as the current list. The driver reads the freed memory when the
track or the song ends. It must clear the current list.

Not fixed, because there is no modern build yet.

### The music drivers never give a song of a play list

`cdaudio.dll` 0x10001830 (`cdaudio_GetSongFromList`) and `ima.dll`
0x10001dc0 (`ima_GetSongFromList`). The functions return NULL for each list
and each index.

Not fixed, because there is no modern build yet.

### An unknown motif gives a different motif

`ima.dll` 0x10002ca0 (`CIMAMgr::GetMotif`,
`src/engine/lib/IMAMgr/imamgr.cpp`). If the music style has no motif with
the given name, the function must return NULL. It returns the last motif of
its list, so a different motif plays. If the list is empty, it returns a
value that is not defined.

Not fixed, because there is no modern build yet.

### A motif never repeats

`ima.dll` 0x10002de0 (`CIMAMgr::PlayMotif`,
`src/engine/lib/IMAMgr/imamgr.cpp`). The game can ask for a motif that
repeats, but the function does not use that parameter.

Not fixed, because there is no modern build yet.

### A music style with eight personalities damages the music manager

`ima.dll` 0x100029f0 (`CIMAMgr::InitInstruments`,
`src/engine/lib/IMAMgr/imamgr.cpp`). The manager has space for eight
personalities. After it loads the eighth, it writes the result for the
ninth after the end of the array. That location is the function to call
when a song ends. With eight personalities, the function is cleared. With
more, it becomes the address of an object, and the game can stop when a
song ends. It is not known if the game has such a style.

Not fixed, because there is no modern build yet.

### The console shows no time for a client shell without a time stamp

`client.exe` 0x1cc8330 (`dsi_InitClientShellDE`,
`src/engine/shared/dsys_interface.cpp`). The console shows the build and
the time stamp of `cshell.dll`. If the DLL does not export
`GetClientTimeStamp`, the engine must write "Unkown" (the spelling is
retail's) as the time stamp. It writes it as the build, and the time stamp
stays empty. The same code for `object.lto` is correct.

Not fixed, because there is no modern build yet.

### The two passes of the solid canvases use the wrong lists

`d3d.ren` 0x100268d0 (`d3d_DrawSolidCanvases`,
`src/engine/d3d/draw_canvas.cpp`). The renderer has two lists of solid
canvases: one for the usual canvases, and one for the canvases that are
very near to the camera. The function selects the list with the wrong
test. The pass for the very near objects draws the usual canvases, and the
usual pass draws the very near canvases. The two passes use different near
planes. It is not known if the game has a solid canvas that shows the
error.

Not fixed, because there is no modern build yet.

### The launcher shows an error text in place of its help

`psycho.exe` 0x00407040 (`CTextDlg::LoadFile`, `src/launcher/TextDlg.cpp`).
The Help buttons load `Help.txt` or `ReadMe.txt` from the current directory.
If the function returns `FALSE`, the caller tries the directory `psycho`
(the layout of the disc). But the function returns `TRUE` when the file does
not open. Thus the second try never occurs, and the dialog shows "Could not
open help text file". It must return `FALSE`.

Not fixed, because there is no modern build yet.

### The launcher does not realize its palette

`psycho.exe` 0x00405e90 (`CPsychoDlg::OnPaletteChanged`,
`src/launcher/PsychoDlg.cpp`). The code is `if (dc.RealizePalette)`, without
the parentheses of a call. It tests the address of the function, which is
always true. Thus the window draws again but the palette is not realized: on
a 256-colour display, its colours can be wrong after another program changes
the palette.

Not fixed, because there is no modern build yet.

### The Enter key on the launcher's Quit button does not quit

`psycho.exe` 0x00405460 (`CPsychoDlg::OnOK`, `src/launcher/PsychoDlg.cpp`).
The function finds the button that has the focus and does what a click does.
For Quit, it calls the function of the Get Latest button
(0x00405840), which plays a horn. It must call `OnQuit` (0x00405850).

Not fixed, because there is no modern build yet.

### The launcher can give the engine a patch archive with a garbage name

`psycho.exe` 0x00403c70 (`LaunchGame`, `src/launcher/Launch.cpp`). The
buffer for the registry value `PatchRez` is cleared only if the launcher's
registry key opens. If the key does not open, the function reads the buffer
with no value in it. If its first byte is not zero, the command line gets a
`-rez` argument with garbage. The buffer must be cleared first. The game
shows it only when the key does not exist; the launcher makes the key when
it stops.

Not fixed, because there is no modern build yet.

### The launcher repeats an argument that a delimiter follows

`psycho.exe` 0x004072e0 (`CCmdLineArgs::Parse`,
`src/launcher/CmdLineArgs.cpp`). After an argument, the function does not
clear the pointer to its start. Thus a second space after an argument, or a
space at the end of the command line, adds the text from the old start
again, as one more argument. The array holds 32 arguments, and the
function does not check for more. It must clear the pointer and check the
number.

Not fixed, because there is no modern build yet.
