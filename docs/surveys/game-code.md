# The game code: what it is, and how to write it

This survey is about `cshell.dll` and `object.lto`, the two DLLs of the game
(`docs/PLAN.md`, package 4). Date: 2026-12-23.

## Result

- **The game code is Third Law's own.** It does not come from the game code
  of *Shogo* or *Blood II*. We compared each function, with its relocations
  masked, against the binaries of the two games: 3.5% of the code of
  `object.lto` (36 KB) and 1% of the code of `cshell.dll` is the same, and
  most of that is the C runtime. Thus there is no source to start from.
  Write each function from the disassembly.
- **The interface to the engine is known.** The headers in `src/AppHeaders/`
  have all the functions that the retail server gives to the game
  (`si_SetupServerDE`, 0x10025861).
- **The compiler is known.** Both DLLs are VC6 SP4 (8799), `/MT /O2 /GX`.
  The first files compile to the retail bytes.
- **The two DLLs share source.** About 75 KB of code is identical in the two.
  Write such a file one time, and add it to the two projects.

| | `object.lto` | `cshell.dll` |
|---|---|---|
| Functions, code | 6,909; 1,016 KB | 5,666; 892 KB |
| C++ files (Rich header) | about 287 | about 266 |
| Code of the game | 0x10001000 to 0x10104c40 | 0x20001000 to 0x200e4f30 |

## The map of `object.lto`

The linker puts the static initializers in one table (0x10129004, 820
entries), in the sequence of the object files. The table thus shows where
one source file ends and the next one starts.

| Address | Contents |
|---|---|
| 0x10001000 | the bosses (`CBaseStargrave`, the Nightmare Child) |
| 0x10013010 | the controllers of the bosses |
| 0x10028a60 | brushes, doors, triggers and volumes |
| 0x10036fe0 | other objects of the levels |
| 0x1004e9f0 | the SDK's engine objects (`src/AppHeaders/engineobjects.c`) |
| 0x100523f0 | the weapons and their projectiles |
| 0x10063f20 | the monsters and their AI |
| 0x100c2e30 | the cinematics |
| 0x100c7550 | the items (`pickupItem_t`) |
| 0x100d35d0 | the base classes, the player, and the code that `cshell.dll` shares |
| 0x100fcbd0 | the server shell and the exports |
| 0x10104c90 | the C runtime |

`progress/gameclasses.py` prints the 241 classes of the DLL with their
properties, as source that you can put in a file. Each class has its
addresses and its size.

## How to work on the game code

1. Read the retail code: `python3 progress/gamedis.py object 0xFROM 0xTO`.
   `-c 0xADDR` shows who calls a function or uses a global.
2. Get the data of a class: `python3 progress/gameclasses.py CLASS` gives the
   property list as source. `python3 progress/gamevt.py CLASS` gives the
   vtable and shows which functions the class replaces.
3. Write the file in `src/game/ObjectDLL/`, with the functions in the retail
   sequence. Add it to `ObjectDLL.dsp`.
4. `python3 progress/gametry.py object [REGEX]` compiles the DLL, scores only
   this DLL, and lists the functions that are not identical (8 seconds).
5. `python3 progress/gamediff.py object REGEX` shows retail and ours side by
   side. For an `unlinked` function, give the symbol and the retail address.
6. Do a check of each near function for mistakes. Three tools help:
   - `python3 progress/nearaudit.py object [REGEX]` compares the calls, the
     strings and the offsets.
   - `python3 progress/constaudit.py object` compares the constants, and the
     initial data of the globals.
   - `python3 progress/emudiff.py object [REGEX]` runs the two functions in an
     emulator with the same input. Then it compares the calls to the engine,
     the result and the memory. It finds a wrong condition, which the other
     two tools do not see.

   `argaudit.py KIND` compares the constant arguments of the calls in the
   near functions of all five binaries; some of its rows are wrong.
   `argaudit.py`, `constaudit.py` and `emudiff.py` use the Python packages `unicorn` and
   `capstone`. They read the linked DLL: run `gametry.py` first. An emulator
   difference is a lead, not a proof. A random pointer or a random index can
   cause it. `cover` tells how much of the retail function did run.

Before a merge, run `make compile`, `make progress` and `make progress-ci`.

### The shared files

Use these. Do not write the same code again.

| File | Contents |
|---|---|
| `BaseClass.h` | `CBaseClass` and its virtual functions, `ObjectRef`, the macros |
| `ObjectCreate.h` | the data of a new object, for `PreCreate` |
| `PropReader.h` | the properties of the level's object |
| `ObjectMessage.h` | a message to the clients, with `SetSFXMessage` and `SendToAll` |
| `Print.h` | text for the console and the clients; `DebugPrintf` does nothing |
| `Sound.h` | `SoundInfo` (one sound) and `SoundPlayer` (a sound with an owner) |
| `Timer.h`, `Random.h`, `Rotation.h` | a timer, random numbers, rotations |
| `SafeRef.h` | a handle that follows an object |
| `CharMgr.h` | the lists of the players and of the monsters |
| `ExternalData.h` | the numbers of `external_data.txt` |
| `IndexFile.h` | the lists of models, skins, sprites and sounds |
| `CacheList.h` | the files to load before the level starts |
| `AnimState.h` | a looping animation with a one-time animation on top |
| `SaveLoad.h` | `SaveFloat`, for the save messages |
| `ObjectGroup.h` | object groups, and the arrays that grow |

## `cshell.dll`

The client shell has 5,666 functions (892,498 bytes). It uses much of the same
source as `object.lto`. That source is in `src/game/Shared/`: the project
`ClientShellDLL` compiles it with `CLIENTSHELL`, and `GameEngine.h` then gives
the interfaces of the client. A shared function has two addresses in its
comment: `// 0x100fd670, 0x200c6a50`. If a shared file has only the address of
`object.lto`, add the address of `cshell.dll` when you find it.

| Range | Contents | Class family (slots in the vtable) |
|---|---|---|
| `0x20001000`-`0x2003a000` | the menus | screens (13; some have 16 to 19) |
| `0x2003a000`-`0x20082000` | the special effects and the particles | effects (5), particles (2, 3), weapon states (6, 7) |
| `0x20082000`-`0x200a9000` | the weapons and the HUD | weapons (25), shots (10), HUD items (9) |
| `0x200a9000`-`0x200d7400` | the shell, the player, the screens, the saved games | states (6, 7) |
| `0x200d7400`-`0x200e5000` | the message window, the music, the settings, the display, the menu controls | controls (11) |

There are no class definers in this DLL. `progress/gamecsvt.py` finds the
classes from the vtables: the constructor, the destructor and the size.
`gamedis.py cshell`, `gametry.py cshell` and `gamediff.py cshell` do the same
as for `object`.

These headers of `src/game/ClientShellDLL/` are for all the parts:

| File | Contents |
|---|---|
| `ClientGlobals.h` | the global variables, the tick counters, `CreateObject` with its counter |
| `ClientShell.h` | `CClientShell`, its members and the managers that it owns |
| `ClientUtil.h`, `Print.h` | small functions, text for the console |
| `Settings.h` | the settings that the player can change |
| `BitmapFont.h` | the fonts |
| `DisplayMgr.h` | the size of the screen and the main surface |

### The link

Retail keeps functions of `cshell.dll` that nothing calls: its link had a
debug directory. The project thus has `/OPT:NOREF`.

## How to find different behaviour in a near function

The score does not show if a near function does the same work as the retail
one. These tools in `progress/` compare the behaviour. Start `gametry.py`
first, because they read its pairs. Each argument `K` is `object` or `cshell`.

| Tool | What it compares |
|---|---|
| `nearaudit.py K` | the calls, the constants and the members that each function uses |
| `constaudit.py K` | the constants, with the data that the operands point to |
| `flagaudit.py K` | the bits that a function tests, sets and clears |
| `inlineaudit.py K` | the functions that our compiler expands in their callers: it makes a copy of each one, and compares the copy with retail |
| `immaudit.py K` | the numbers in the tests and the masks: a wrong flag, limit or return code |
| `jumpaudit.py K` | the conditions of the jumps: a condition that is the opposite |
| `switchaudit.py K` | the block of each case of a `switch` |
| `closeaudit.py K` | the constants, the texts and the engine calls of a function together with the functions that it calls |
| `todoaudit.py K` | the retail functions without a pair ("todo"): what our build has at the same place |
| `stackaudit.py K -create` | the fields that a function sets in each new object |
| `emudiff.py K` | the result of the two functions in an emulator, with the same input |
| `datadiff.py K` | the initial data of the global variables |
| `textaudit.py BINARY` | the texts and the constants of each pair of functions |
| `enginedata.py BINARY` | the initial data of the globals of the engine |
| `globalmap.py K` | the globals: one of retail that is two of ours, or one that our code never writes |

Two tools read all of the images (`client`, `server`, `d3d`, `cshell`,
`object`, `dedicated`). Start `make progress-update` before them.

| Tool | What it does |
|---|---|
| `nearclass.py [IMAGE ...] [-o CLASS]` | puts the near functions in classes: the same but for the stack (`slots`), the registers (`regs`) or the sequence (`order`), or a `small` or `large` difference |
| `effectaudit.py [IMAGE ...] [-n]` | the effects that only one of the two functions has: reads and writes of members, calls, parameters, tests. `-n` compares only the numbers and the texts, and has the fewest false lines |

A line of `effectaudit.py` is not a proof. The compiler can calculate a
number before the program runs, and it can use an offset from another start.
Read the retail code before you change the source.

The tools with the argument `K` are for the game code. `textaudit.py` and `globalmap.py`
also read the engine binaries. `nearaudit.py`, `immaudit.py`, `switchaudit.py`
and `closeaudit.py` also accept `client`, `server`, `d3d`, `ima` and `dedicated`.

These tools found mistakes in functions that the score calls identical. For
example, `client.exe` had two copies of the list of the resource directories.
The functions were identical, but the game did not read `default.cfg`, and no
key had a function.

All the near functions of all the binaries were examined with these tools. This
found ten mistakes in the source, for example:

- The server did not tell the clients that the model file of an object is
  different (`si_SetObjectFilenames`, a wrong flag).
- A sprite with the name `&` and a texture did not load
  (`cfm_GetFileIdentifier`).
- The glow sprites had a wrong limit of the alpha, and a wrong rotation
  (`d3d_DrawViewSprite`, `d3d_DrawFlatSprite`).
- The mark of the spirit lance stayed for 1 to 2 seconds, not 14 to 20
  (`SpiritLanceShot::Start`).

Two comments in the source said "RETAIL BUG" about such a mistake. Thus, when a
near function seems to have a retail bug, compare the constants again.

`emudiff.py`, `flagaudit.py` and `datadiff.py` found mistakes that the other tools did not show, for
example a wrong bit of a surface flag. Read each row that a tool prints: most
of them are only a different form of the same code.

## Patterns of the source

These are proved: the code that uses them compiles to the retail bytes.

- **`DECLARE_GAMECLASS`, `IMPLEMENT_GAMECLASS`** (`BaseClass.h`). The classes
  have two static functions: `FromHandle` (the object of a handle, or NULL if
  it is not of the class) and `Create`.
- **The engine messages.** `CBaseClass::EngineMessageFn` (0x100d3870) calls
  one virtual function for each message. A class replaces these functions,
  and gives NULL for the two message functions in its `END_CLASS`.
- **`GrowArray`** (`ObjectGroup.h`). `Add` calls an inline `Grow`, and the
  two return `bool`. If `Add` has all of the code, the compiler uses other
  registers.
- **`ObjectRef`** (`BaseClass.h`), a handle that functions take by value. Its
  constructors are inline.
- **A float that goes to a save message.** Retail uses `fld` and `fstp`. Our
  compiler does this only if the value is a copy: use `SaveFloat`
  (`SaveLoad.h`).
- **A string copy with a limit.** `if(p && p[0]) {strncpy(d, p, n); d[n] = 0;}
  else d[0] = 0;`, in an inline function. It is in nearly all of the files.
- **`(state & flag)` and `bool`.** `b ? true : false` and `b != 0` give
  different registers. Try the two.

The code that the compiler makes can also depend on the functions that come
before it in the file. `ObjectGroupMgr::AddGroup` (0x100dcad0) is near for
this cause: with other functions before it, the same text gives the retail
bytes. Write the functions of a file in the retail sequence.

- **The sequence in a test.** `if(!p) a; else b;` and `if(p) b; else a;` give
  different code. `(int)` before an enum value in a loop limit gives `jl`.
- **`DBOOL` is a `char`**, and a function that gives a `bool` often has the
  form `bool b = (...); return b;`.
- **A virtual function that only calls another function.** The vtable has a
  `jmp` of five bytes. Write the body in a second function
  (`CArachniClown::Unknown53`).
- **The destructor.** An empty destructor in the source (`~X() {}`) writes the
  vtable pointer again. If the source has no destructor, the one that the
  compiler makes does not. The retail code shows which of the two it was.
- **A list that a creator owns.** A creator of effects has the list as a
  member with its own class. The destructor of that class deletes the items.
- **The vector class of the game** (`Vector3`, `VectorNorm.h`). It has its own
  constructor and its own `operator=`. A class with such a member is copied
  one member at a time, and an array of it has a constructor loop.
- **The type of an object.** The default constructor of a class gives the
  object type to `CBaseClass`. The class table of `object.lto` names the
  constructor of each class (`class_functions` in `progress/targets.py`).
- **A test of a handle before an inline function.** If the test is in the
  inline function, the compiler keeps the handle in a register. If it is in
  the caller, the code reads the handle again (`ObjectEffect::DeleteObject`).
- **The sequence of the global variables.** The addresses go down in the
  sequence of the declarations. For `static` variables, the names give the
  sequence: `s_pFont` (`MonsterHealth.cpp`) comes after `s_Bars`, as in retail.
- **A table that no function uses.** The compiler removes it if it is static.
  If retail has it, it is not static (`InputCommands.h`).
- **One function, not two.** Two functions of ours with almost the same text
  are frequently one function in retail. `IndexFile::FindFile` replaced a copy
  that gave a `char`: an index of more than 127 was then incorrect.
  `TraceInfo` (`Trace.h`) replaced a copy with the name `RayHit`.
- **The last character of a name in an array.** `*(a[i] + LEN-1) = 0` and
  `a[i][LEN-1] = 0` give different code (`MonsterAnims.h`).
- **A `bool` that starts as true.** `bool b = true; if(x != 1) b = false;`
  gives a jump. `b = (x == 1)` gives `sete` (`Settings.cpp`).
- **A function that retail calls.** If the body is in the class, our compiler
  can expand it. Write the body in the `.cpp` file (`NodeSprite::NodeSprite`,
  `Direction::Sub`).

## Open

- All of the functions of the two DLLs are written, and the DLLs link. About
  680 functions of `object.lto` and 740 of `cshell.dll` are near: the
  compiler makes different code for them. We examined them with the tools
  above, but only a test of the game can prove their logic.
- Retail has functions that our compiler expands in the function that calls
  them (for example `TickCounterMgr::Take`). The cause is not known: the
  compiler has a limit for this, and the limit depends on the full file.
  `inlineaudit.py` proves such a function with a copy. If the copy is equal to
  retail, the function has the status `inlined` (`progress/inlined.csv`).
- For a small number of these functions, the copy is not equal yet:
  `ObjectCreateStruct::Clear` (0x1000a480), `TraceInfo::Trace` (0x1000eb20,
  0x200cc690), `CalcThrow` (0x10006fb0), `DeadList::Add` (0x1007d6d0),
  `Pool<FlyingSprite>::AddFree` (0x20077550) and the constructor of the list
  of `ScreenText` (0x200d4bc0). They show as `todo`.
- `cshell.dll` has eight functions of 3 to 5 bytes that only return `false`
  or 0 (for example 0x20013220). Our linker keeps one copy for all of them.

## Possible retail bugs

These mistakes are in functions that are not byte-identical yet. Put an entry
in `docs/RETAIL_BUGS.md` when the function is identical.

- `cshell.dll` 0x20018270, 0x2001ff40, 0x20028ef0 (`JoinTcpMenu::OnKey`,
  `LoadGameMenu::OnKey`, `PlayerMenu::OnKey`). The Return key operates the
  selected item only if the mouse pointer is on an item. The other menus do
  not need the pointer. The modern build corrects this (M-B108).

- `d3d.ren`: the window mode (`++windowed 1`) on a 32-bit desktop draws the
  menus at half width and with incorrect colours. The 2D drawing probably
  uses 16-bit pixels on a 32-bit surface. The retail binaries do the same
  (seen under Wine).

- 0x1006e960, 0x1006e7c0 (`CBaseMonster::AlertNear`,
  `CBaseMonster::AlertGroup`). When a monster in a script ignores the alarm,
  the function goes to the next object two times. Thus the object after that
  monster does not get the alarm. AlertNear also tests if each monster sees
  its own position, not the position of the monster that gives the alarm.
- 0x10070d30 (`CBaseMonster::DropItem`). The game must remove an item that a
  monster drops after five seconds. The function adds the time of the game
  two times, so the item stays for much longer: for a level that runs for
  ten minutes, ten minutes and five seconds.
- 0x1006cc20, 0x100afbd0 (`CBaseAI::SetAnim`, `CUnipsycho::SetAnim`). A
  monster has 20 animations, 0 to 19. The two functions also accept 20, and
  read past the end of the table.
- 0x1007b570 (`CBladeMaster::FindJumps`). If the engine gives an empty list,
  the function releases it, but it does not return. It then reads the list
  and releases it again.
- 0x10086480 (`CGasbag::StartDeflate`). The last of the six cases sets three
  jets, but it gives the number two. The third jet never shows.
- 0x100953c0 (`CNodeVolume::FindLinks`). The function releases the list of
  all node links only if the list is empty. In all other cases the engine
  keeps it.
- 0x1007d260 (`CharMgr::GetNext`). The function looks for an object in the
  list and uses the node without a test. If the object is not in the list,
  it reads address zero.
- 0x10037660 (`CDebris::ThrowPieces`). The number of pieces is random from
  zero to the maximum. The minimum of the object is not used, so an object
  can break without debris.
- 0x10037b10 (`CDebris::ReadFlags`). The class has the property
  "BounceHigh", but the function reads "BounceHi".
- 0x1003aaf0 (`CBarrel::Explode`). The function removes the object, and then
  changes the physics flags of the same object.
- 0x10046620, 0x10046900 (`CLeveleffectTrain::InitialUpdate`,
  `CLeveleffectTrain::Update`). The first function uses the node "#back" of
  the model, and the second one uses "#rear". One of the two does not find
  its node.

In `cshell.dll`:

- 0x200c71d0 (`CClientShell::Connect`). The function returns false when the
  connection succeeds.
- 0x200c8910 (`CClientShell::PlayNextMovie`). Case 3 has no `break`.
- 0x200ab990 (`KeyFramePath::Load`). The function returns false when it
  loaded the file.
- 0x200bbb00 (`MoveMgr::ApplyFriction`). The function uses the
  friction as a factor two times.
- 0x200da290 (`FreeModels::Make`). The function makes a sprite, not a model.
