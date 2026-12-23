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
| Code of the game | 0x10001000 to 0x10104c90 | 0x20001000 to 0x200e4fc6 |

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

The code that the compiler makes can also depend on the functions that come
before it in the file. `ObjectGroupMgr::AddGroup` (0x100dcad0) is near for
this cause: with other functions before it, the same text gives the retail
bytes. Write the functions of a file in the retail sequence.

## Open

- `ObjectCreate`'s constructors (0x100525d0, 0x10052780) call
  `ObjectCreateStruct::Clear` (0x1000a480). Our compiler expands it. The
  cause is not known.
- The project links with `/FORCE:UNRESOLVED` until all functions are written.
  The result is for the comparison only: **the DLL does not run**.
