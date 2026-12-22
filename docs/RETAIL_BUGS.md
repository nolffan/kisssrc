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
