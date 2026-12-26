# The plan

*KISS Psycho Circus: The Nightmare Child* from source, in packages. You
can stop each package and start it again later. The first aim is **a game
that runs**, with each binary built here. The second aim is
**byte-identity** with the retail game (the legacy build), held by
`make progress`. The modern build (`KISSSRC_MODERN`) comes after.

Third Law Interactive made the game on LithTech 1.5, Monolith's engine of
*Shogo* (1998) and *Blood II* (1998), developed further, before LithTech
2.0 and NOLF's "Talon". No source of the game or of this engine was ever
released (none was found, 2026-12). Thus all of it is a reconstruction
from the retail binaries. What there is, and what it is good for:

| Source | What it is | For |
|---|---|---|
| The retail binaries (`make reference`) | the engine, the game DLLs, the launcher and the dedicated server at 1.13, with no symbols | the only witness of the code: each function is written from their disassembly |
| The European disc (1.0) and the 1.12 install | the 1.0 `client.exe`, `cshell.dll`, `object.lto` (VC6 SP3, 2000-07), and the 1.12 ones, which `build/discs.py` makes on the way to 1.13 | a second witness for each function of the binaries that 1.13 replaced; what the patches changed |
| The other releases (`../rez`'s `kiss-usa`, `kiss-de`, `kiss-it`) | the USA release (its `client.exe` and `d3d.ren` differ from Europe's; no `icd1`/`icd2` sections), and the German and Italian ones (their own launcher, engine and game code) | more witnesses; the USA path (1.0, then `kpcptch11.exe`, then `kpcptch_US_110_to_113.exe`) as a check of the 1.13 engine |
| The Shogo source release (`../shogo`) | Monolith's game code of *Shogo* (LithTech 1.0): ClientShellDLL, ObjectDLL, ClientRes, ServerRes, ShogoServ, Shared, AppHeaders (the engine SDK headers of that time) | the shape of the LithTech 1.x interfaces (`ClientDE`, `ServerDE`, `CommonLT`: `client_de.h`, `server_de.h`, `common_de.h`), the SDK's base class of the game objects, and the dedicated server. Not the game code: that is Third Law's own (`docs/surveys/game-code.md`) |
| shogosrc and blood2src (`../shogosrc`, `../blood2src`) | the reconstructions of the *Shogo* and *Blood II* engines and games, started | the LithTech 1.0 engine, the nearest relative of this one; share what carries over (`client.exe`, `server.dll`, `d3d.ren`, `cdaudio.dll`, `ima.dll` have the same names and roles) |
| nolfsrc (`../nolfsrc`) | NOLF's engine ("Talon", 2000), reconstructed to compile to NOLF GOTY's bytes | the later generation of the engine; many subsystems (the REZ manager, the model and world formats, the console) began in 1.x |
| The LithTech 1.x SDK (`../rez`'s `lithtech-ftp-dump`: `ltsdk242`, `os_ltdev`) | a 1998 SDK from LithTech's FTP site: the engine (`Client.exe`, `soft.ren`, `ima.dll`, `cdaudio.dll`, `d3dRender.dll`), the tools (DEdit, ModelEdit, Processor, LithRez), a sample game with its source (87 `.cpp`, 137 `.h`), the API headers | the engine's API and the sample game's code as a pattern; the older engine binaries as witnesses |
| KISS's own tools (`KPCTools.zip`, ModDB, MD5 `0f0cafbe18e98a8e1d4e8f7bd733246a`: DEdit, LithRez, ModelEdit, Processor, `Psycho.dep`) | the editing tools that Third Law released, binaries only | not examined yet (not in `../rez`). The tools share code with the engine (the world and model formats, the preprocessor), and possibly have the 1.5 SDK's headers |
| `../lithtools/downloads/kiss-psycho-circus/PSYCHO.REZ` | a `PSYCHO.REZ` of 468,069,524 bytes: not the one on the European or the USA disc (458,316,731 bytes) | not examined yet; possibly a later or an earlier build of the game data |
| `rtptool` (github.com/bwrsandman/rtptool, MIT) | a reader of Pocket Soft's RTPatch format | `build/rtpatch.py`, which applies the two patches, is a port of it |

There is no source, PDB or map file of this game or of LithTech 1.5 that
could be found (2026-12).

## The retail game

`out/retail/kiss-eu-1.13/game/` (`build/retail.sh`, `docs/BUILDING.md`):
the European disc, setup type "Complete", with Third Law's English patches
over it: `kpcptch_UK_to_112.exe` (1.12, for the British, German, French
and Italian releases only; it fixed a crash of the server with the
jack-in-the-box) and `kpcptch_UK_112_to_113.exe` (1.13, the last patch:
USB joysticks, UDP packet length, the dedicated server's log and debug
information, more console variables). The game had no GOTY edition.
Europe is preferred; its disc is the English one. Each record of the 1.12
patch expects the European files exactly (its checksums), so the European
disc is the "UK" release that the patch names.

`build/discs.py` installs it without running the setup or the patch
programs: it reads the disc image and the patch data (`build/rtpatch.py`).
The patches are in `isos/` as their own executables. Third Law's site is
gone; the Wayback Machine keeps both
(`www.thirdlaw.com/patches/KPC/112/kpcptch_UK_to_112.exe`,
`.../113/kpcptch_UK_112_to_113.exe`).

| Binary | What | From | Size | Functions (own code, enumerated) |
|---|---|---|---|---|
| `client.exe` | the engine; Miles (`mss32.dll`), DirectInput, DirectPlay and Winsock | 1.13 | 704 KB | 2,991 |
| `server.dll` | the engine's server | 1.12 | 316 KB | 1,612 |
| `d3d.ren` | the Direct3D renderer | 1.12 | 320 KB | 481 |
| `cdaudio.dll` | the engine's CD-audio music driver (MFC, static) | disc | 84 KB | 64 |
| `ima.dll` | the engine's music driver for the IMA music engine (`IMUSIC25.DLL`, `MSYNTH25.DLL`) | 1.12 | 108 KB | 110 |
| `DE_Msg.dll` | the engine's message strings | disc | 32 KB | resources (8) |
| `psycho.exe` | the launcher (MFC, static) | 1.12 | 1.8 MB, nearly all resources | 193 |
| `dedicated.exe` | the dedicated server (GameSpy master server) | 1.12 | 68 KB | 160 |
| `cshell.dll` | the game: client | 1.13 | 1.3 MB | 5,666 |
| `object.lto` | the game: server objects | 1.13 | 1.5 MB | 6,911 |
| `cres.dll`, `sres.dll` | the game's resources | 1.12 | 64 KB, 32 KB | resources (42, 3) |

18,213 functions in all, 2,881,641 bytes of counted code (the baseline;
`enumfuncs.py` finds the functions, so the count changes as the
reconstruction places them). Each binary is VC6, in three revisions:
`progress/COMPILERS.md`. Each one is a loose file in the game directory;
the REZ archives (`PSYCHO.REZ`, `KPCPatch.rez`) hold no code. Nothing in
the 1.13 binaries is protected or encrypted. (The 1.0 European
`client.exe` has two extra sections, `icd1` and `icd2`, a disc check; the
1.12 patch removed them.) Third-party, and not built here: Miles
(`mss32.dll`, `MSS16.DLL`, the providers), Smacker (`smackw32.dll`) and
the Aphex installer that the 1.12 patch adds.

## The tree

* `build/` -- the build scripts (`build/discs.py`, `build/rtpatch.py`:
  the retail install; `build/retail.sh`: the retail layout;
  `build/reference.sh`, `build/progress.sh`: the scoreboard;
  `build/Kiss.dsw`, `build/build.mk`, `build/compile.sh`: the build;
  `build/one.sh`: compile one source and compare a function).
* `progress/` -- the scoreboard's baseline and evidence
  (`progress/README.md`; `progress/targets.py`: what is scored;
  `progress/COMPILERS.md`: what built each binary).
* `src/` -- the source: `engine/` (`src/engine/README.md`), `AppHeaders/`
  (the engine's SDK headers), `lithshared/`.
* `docs/` -- `BUILDING.md`, `INSTALL.md`, `PLAN.md`, `MODERN.md`,
  `RETAIL_BUGS.md`, `CONSOLE.md`, `VARIABLES.md`, `LICENSE_NOTES.md`.
* `ext/tools/`, `ext/toolchains/` -- the reconstruction tools and the
  compilers (submodules).
* `isos/` -- your disc image and the two patches (not committed;
  `isos/SHA256SUMS` is).

## Ground rules (every package)

- **Source.** Each function is written from the retail disassembly, and
  cites the retail address (`0x...`) where it is not yet identical. Where
  the Shogo release, the 1998 SDK or a relative's reconstruction has the
  same code, start from it, and say so.
- **Compiler.** The revision that each binary's Rich header names: 8799
  (SP4) for the 1.13 binaries (`client.exe`, `cshell.dll`, `object.lto`),
  8447 (SP3) for the 1.12 ones, 8168 for `cdaudio.dll` and `ima.dll`'s own
  code. Prove the flags per binary, as nolfsrc did.
- **Project files.** VC6 `.dsw`/`.dsp` files, written to match the Rich
  headers and the link order (`ext/tools/dsp2mk.py`).
- **Legacy and modern.** `KISSSRC_MODERN` gates each fix and feature, and
  `KISSSRC_DEBUG` the logging of the debug build. The legacy build must
  continue to compile to the retail bytes.
- **Retail bugs.** Each bug that you find goes into `RETAIL_BUGS.md`. It is
  fixed (if it is fixed) only behind `KISSSRC_MODERN`.
- **Variables.** Each setting of the build is `KISSSRC_<NAME>`
  (`KISSSRC_ISOS`, `KISSSRC_RETAIL`, `KISSSRC_IMAGE_CHECK`,
  `KISSSRC_SKIP_RETAIL_CHECK`).
- **Commits.** Small commits. Each one leaves the tree in a condition that
  builds.

## Packages

| # | Package | Depends on | Status |
|---|---|---|---|
| 1 | `scaffold`: submodules (`ext/toolchains`, `ext/tools`), the install from the disc image and the patches (`build/discs.py`, `build/rtpatch.py`), the build image, `make retail`/`reference`/`progress`, `targets.py` | -- | done (below) |
| 2 | `import`: the SDK headers of LithTech 1.5, reconstructed from the binaries (exports, the interface tables of `ClientDE`/`ServerDE`, the message IDs), from the Shogo release's `AppHeaders` and the 1998 SDK as a start; `docs/LICENSE_NOTES.md` for what comes from those releases | 1 | done: `src/AppHeaders/` (below) |
| 3 | `build`: `build/env.sh`, `build/build.mk` and `build/compile.sh` (nolfsrc's, with each binary's revision), `build/all.sh` to assemble a game directory, `build/variant.sh` (debug, modern) | 2 | `make compile` and the game directory (`build/all.sh`) done; no variants yet (below) |
| 4 | `game`: `cshell.dll` and `object.lto` (8799), `cres.dll` and `sres.dll` (resource scripts from the retail resources; `ext/tools/rsrcdiff.py`), from the disassembly (`docs/surveys/game-code.md`: the Shogo game code is not a pattern for it) | 3 | written; it runs (package 7, below) |
| 5 | `engine`: `client.exe` (8799), `server.dll` and `d3d.ren` (8447), `cdaudio.dll`, `ima.dll` and `DE_Msg.dll`, with shogosrc's and blood2src's LithTech 1.0 engine | 3 | started: shogosrc's engine is imported (below) |
| 6 | `launcher`: `psycho.exe` (MFC) and the dedicated server `dedicated.exe` | 3 | `psycho.exe` is written (`src/launcher/`); `dedicated.exe` is written (below) |
| 7 | `boot`: the built binaries in the game under Wine, to the menu, a level, saving and loading (`make test`, `build/playtest.sh`) | 4-6 | done for the main parts: the menus, three levels, quick save and load, the movies, the launcher and a network game run as retail does (`make test`); the sound, Windows and a complete game are not tested yet |
| 8 | `match`: byte-matching, module by module, held by `make progress` | 4-6 | |
| 9 | `modern`: the modern build (`KISSSRC_MODERN`, `MODERN.md`) | 7 | |
| 10 | `release`: `-private`/`-public` archives, install scripts from the player's own disc and patches (`ext/tools/mkinstall.py`), and the workflow that builds the public archives with `make progress` on the legacy release | 7, 9 | |

## Notes per package

### 1. scaffold

Done.

- `build/discs.py` installs `kiss-eu-1.13` from the European disc image
  (the redump `.zip`, `.bin`/`.cue` or `.iso`) and the two patch programs,
  all in `isos/` (`isos/SHA256SUMS`). It applies 33 patch records (29 of
  1.12, 4 of 1.13); each one is checked against the patch's own
  checksums. 158 files in `build/retail-files.txt`.
- `build/rtpatch.py` reads and applies RTPatch 5.21 ("EZPatch") data: a
  port of rtptool, with two parts of the format that rtptool does not
  read (the "locate" block with the registry values, and the records that
  add a file whole).
- `ext/toolchains/` has each revision that the headers name:
  `msvc-6.00-8168`, `-8447`, `-8799`.
- `make reference` copies the 12 retail binaries and enumerates them;
  `make progress` scores 18,213 functions, all unwritten.
- The `app` boundaries in `targets.py` are provisional (the first member
  of the C runtime, or of MFC, that `libscan.py` finds). Pin each one from
  our own `.map` when the binary links, as nolfsrc did.

### 2. import

The headers are those of Shogo 2.2 (LithTech 1.0), with the changes of
LithTech 1.5 that the binaries show:

- `DStream` has one more virtual function, slot 8 of its vtable, which
  reads a line of text (`ReadTextLine`; the name is ours).
- The object (`LTObject`, 0x140 bytes) has more flags and a minimum box
  and a maximum box (+0xc4, +0xd0). In Shogo it has one symmetric size.
- The world: surfaces, polygons and `MainWorld` have new layouts. The
  world file has version 127, or 57 for the older format.
- The server and the client each have a thread that loads models
  (`SLoaderThread`, `CLoaderThread`). A model that is not
  ready is shown as a default model.
- The engine does not have the server's demo recording or the packet
  compression of Shogo.
- `client.exe` also has functions that change a model: they remove nodes,
  key frames and levels of detail, add an animation, and copy texture
  coordinates (`model.cpp`). No code calls them. They are for the tools that
  use the same library.
- The interfaces for the game (`ServerDE`, `PhysicsLT`, `CommonLT`) have
  new functions, and the console-variable functions moved from `ServerDE`
  to `CommonLT`. The three are changed, and have
  all the functions that the retail server gives to the game.
- The box of an object has two corners (`m_MinDims`, `m_MaxDims`), and
  clip flags select the objects and the polygons that stop it. The
  collision code is changed for this.

### 3. build

`make compile` builds the engine binaries and the three resource DLLs
(`docs/BUILDING.md`).
`build/all.sh` makes the game directory, and `build/variant.sh debug` the
debug game. Still to do: the modern variants.

- **Run `link.exe` and `lib.exe` with Microsoft's `msvcrt.dll`, not
  Wine's.** With `/OPT:ICF`, `link.exe` uses the `qsort` of `MSVCRT.dll`
  to sort the COMDATs that it folds. The `qsort` of Wine's builtin
  `msvcrt.dll` puts equal elements in a different order. Thus, under Wine
  with the builtin, a folded function goes to a different address, and
  all of the code after it moves. To prevent this, run `link.exe` and
  `lib.exe` from a directory that holds Microsoft's `msvcrt.dll`, with
  `WINEDLLOVERRIDES='msvcrt=n'`. shogosrc (`build/build.mk`,
  `out/linkbin/`) and avp2src (`build/build.mk`, `nlink`) do this.

### 5. engine

The source is shogosrc's reconstruction of Shogo's engine, imported one
time (`src/engine/README.md`). `docs/surveys/engine-pilot.md` gives the
measurement that led to this. Next:

- **The structures.** One correct structure fixes many functions.
  Done: the server (`CServerMgr`, `LTObject`, `Model`, `WorldBsp`,
  `CPacket`, `ServerDE`, `CommonLT`, the console variables and their
  owners, the loader thread), and the client manager (`CClientMgr`, its
  loader thread, the shared textures, `RenderStruct`, and the video
  manager in `client/videomgr.cpp`, which replaces Shogo's
  `de_smacker.cpp`), `ClientDE` (the order of its functions, the video
  interface `LVideoMgr`, the canvas objects), the console, the bindings of
  the input, the polygrid objects, and the pause of the client.
  The client shell and its packet handlers (`clientshell.cpp`,
  `shellnet.cpp`) are byte-identical but for four functions:
  `CloseWorlds`, `ReadObjectSubPacket`, `OnLightGridPacket` and
  `RelightWorld`. Each has a small difference in the registers or in the
  order of the instructions.
  Next: the rest of the renderer.
- **The packet functions.** In `client.exe`, the form of the bodies of
  `CPacket::DoReadType` and `DoWriteType` (`packet.h`) sets which calls the
  compiler expands. Some functions that write packets are still near, for
  example `sm_NewVar`, `CNetMgr::WriteAck` and `sm_BroadcastPrint`. In many
  of the functions that are now correct, the packet reference is declared
  at the top and gets its value later.
- **`/GX`.** `client.exe` is compiled with `/GX`: retail has exception
  frames in the engine's own functions. In `server.dll` and `d3d.ren`
  only the libraries and the C runtime have them, thus those projects do
  not use it.
- **`cdaudio.dll` and `ima.dll`** are written. All of the functions of
  `cdaudio.dll` are byte-identical. In `ima.dll`, two functions are near:
  `ima_OnSongEnd` (0x100013c0) and `ima_GetPlayList` (0x10001ba0). The
  first has three instructions less than retail, and the second uses a
  different register for one value.
  The link of our images does not put the functions at the retail
  addresses yet.
- **`d3d.ren`** is the furthest from Shogo's. The renderer now uses the
  engine's own structures (`de_world.h`, `de_objects.h`, `render.h`), and
  the object queues of Shogo are replaced by the visible sets of KISS
  (`visibleset.h`, `tagnodes.cpp`). The canvases are written
  (`draw_canvas.cpp`), and also the textures, the portals, the scene, the
  models, the lightmaps, the sprites and the effects. 379 of 481 functions
  are byte-identical. 82 are near, and these are the largest: they hold
  more than half of the bytes. We did not start the renderer yet.
  `src/engine/d3d/SPLIT.md` gives the files.
- `DE_Msg.dll` (`src/engine/DE_Msg/`) is complete: refer to "Resource
  DLLs" below.

### Resource DLLs

`cres.dll` (`src/game/ClientRes/`), `sres.dll` (`src/game/ServerRes/`) and
`DE_Msg.dll` (`src/engine/DE_Msg/`) are complete. All 53 resources are
identical. Each file is the same as the retail file, but for the four bytes
of the link time in the PE header.

- The three DLLs contain only strings, and `DE_Msg.dll` also has three
  dialogs. There are no bitmaps, icons or version resources.
- `cres.dll` and `sres.dll` have one function of their own, a `DllMain`
  that returns 1. `DE_Msg.dll` has none: the C runtime supplies it.
- The sequence of the string tables in the scripts is the sequence of the
  data in the retail file. If you add a string, do not change this
  sequence.
- The names of the string ids are ours, but for those that Shogo also has.
  `cshell.dll` and `object.lto` do not use these names (`resource.h`,
  `ServerRes.h`) in all places yet. Correct a name if the code shows a
  different use.

**The game DLLs**: `docs/surveys/game-code.md` gives the map of the code, the
patterns of the source, and the open questions.

- `src/game/ObjectDLL/` is the project of `object.lto`. Each function and
  each class is written, and the DLL links. 57% of its code is
  byte-identical. The other functions come from the disassembly too, but the
  comparison does not prove them, and no test has run them: we did not start
  the game with this DLL yet.
- `src/game/Shared/` has the source that the two DLLs use.
- `progress/gameclasses.py` prints the properties of each class.

### 6. launcher

- **`psycho.exe`** (`src/launcher/`): complete. 180 of 193 functions are
  byte-identical, and the other 13 are too short (1 to 12 bytes) for the
  tool to compare them. All of the resources are identical. We did not
  start our launcher yet.
- **`dedicated.exe`** (`src/server/`): each function is written, and one
  is not byte-identical: `CConInput::Update` (0x402530, the keys of the
  console). It has the same size as retail, but it uses a different
  register for the argument of one call. The names of the files and of the
  classes are ours: the binary has no names of its source.
- GameSpy's Query & Reporting SDK (0x4043f0 to 0x405455) is third-party
  code in that range. All of its functions are byte-identical. It is
  counted for now (`progress/targets.py`).

### 9. modern

What the modern build is to have, in addition to the fixes in
`RETAIL_BUGS.md` (`MODERN.md` keeps the list as items are done):

- widescreen with modern resolutions, with an option to keep the
  cinematics at 4:3; a field-of-view setting;
- borderless windowed full screen;
- frame rates above 60, with limits of 60, 120, 144, 240 and no limit,
  with no effect on physics, animation or multiplayer;
- up to 16x anisotropic filtering and up to 8x antialiasing (a new
  renderer, as nolfsrc's);
- raw mouse input; XInput for controllers, in place of DirectInput
  joysticks;
- 32-bit colour by default;
- open-source replacements for Miles and Smacker;
- multiplayer through 333networks in place of GameSpy;
- the launcher as `PsychoLauncher.exe`, which does not stop after it
  starts the game, and `psycho.exe` that starts the game directly, as if
  Play had been clicked;
- settings and saved games beside the executables, not in the registry or
  `APPDATA`.

## Open questions

- **The other compilers in `client.exe`.** The objects of cl 13.00.8830
  and of tool 0x25 build 8755 are from the DirectX 8.0 SDK's `dinput.lib`,
  `dxguid.lib` and `dplayx.lib` (`ext/toolchains/dxsdk-8.0`,
  `progress/COMPILERS.md`). The objects without a `@comp.id` in most
  binaries are not identified yet.
- **Third-party code inside `app`.** GameSpy's SDK is in
  `dedicated.exe` (0x4043f0 to 0x405455). Other candidates: the same SDK
  in `cshell.dll` (possibly), the
  DirectX 8.0 SDK's `dinput.lib` and `dxguid.lib` data in `client.exe`,
  the Smacker and Miles import thunks.
- **The layout of `psycho.exe`.** Our image has the same size as the
  retail image, the same import order, and the same resource section. But
  some functions are at other addresses. The linker keeps one copy of
  functions that have the same code, and for four groups of functions (for
  example `GetSelected`) it keeps a different copy than in the retail link.
  The choice changes when an unreferenced function is added to an object or
  removed. Retail had functions that the linker removed (its Rich header
  counts three more imports than ours), and we do not know
  all of them.
- **The Aphex installer.** The 1.12 patch adds `AphexInstallFull10b5.EXE`
  and runs it. `make retail` does not run it. What it installs (probably
  the Aphex Aural Exciter, an audio enhancer for Miles) and whether the
  game needs it is not known.
- **`PatchRez`.** The 1.12 patch writes the registry value `PatchRez`
  (`KPCPatch.rez`). The launcher reads it and adds `KPCPatch.rez` to the
  command line as the last `-rez` ([`INSTALL.md`](INSTALL.md), "The command
  line of the engine"). The modern launcher must do this without the
  registry.
- **File names.** The patches write names in lower case. On a
  case-sensitive file system, it is not known yet whether the game opens
  each file by the name the disc gives or by the name the patch gives.
- **`ima.dll`.** It imports `IMUSIC25.DLL` and `MSYNTH25.DLL`, which the
  game does not install (the 1998 SDK has them). Does the game use it?
- **The other PSYCHO.REZ** (in lithtools' downloads): what release is it?
