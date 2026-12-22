# The engine pilot: Shogo's engine source, compiled for KISS

This survey measures how much of the KISS engine the LithTech 1.0 engine
source of shogosrc and blood2src gives, before the project imports it
(`docs/PLAN.md`, packages 3 and 5). Date: 2026-12-22.

## The method

1. Clone shogosrc (`9866e44`) and blood2src (`bc6aad2`) into `out/pilot/`.
   Do not change the source, except one cast (below).
2. In the clone's `build/build.mk`, replace the compilers with the
   compilers of KISS (`progress/COMPILERS.md`), with the headers and
   libraries of the same tree:
   * `server.dll`, `d3d.ren`: `msvc-6.00-8447`;
   * `client.exe`: `msvc-6.00-8799`;
   * `cdaudio.dll`, `ima.dll` and their libraries: `msvc-6.00-8168`.

   The link is the link of the same tree, with Wine's `msvcrt.dll` (the
   VC6 trees have no `msvcrt.dll`). This can change which copy of a
   folded function the link keeps. It does not change the score of a
   function.
3. Build each project with the clone's `build/compile.sh`, in the
   `kisssrc-build` image.
4. Score the outputs against the KISS retail binaries with kisssrc's
   `ext/tools/progress.py` (a temporary `src` link to the clone). Do not
   record the result (`make progress-update` was not run).

`d3d.ren` needs one change: `src/engine/d3d/lmworld.cpp` line 770 assigns
an `LMTexture *` to an `RTexture *`. Intel C/C++ accepts this; VC6 does
not. The pilot adds a cast.

## The result

Shogo's source, compiled with the KISS compilers:

| Binary | Identical | Near | Small | Unwritten | Functions | Identical bytes |
|---|--:|--:|--:|--:|--:|--:|
| `client.exe` (8799) | 1,163 | 1,033 | 150 | 636 | 2,982 | 110,134 / 499,265 (22.1%) |
| `server.dll` (8447) | 810 | 580 | 73 | 148 | 1,611 | 63,646 / 200,099 (31.8%) |
| `d3d.ren` (8447) | 53 | 239 | 24 | 177 | 493 | 3,954 / 221,638 (1.8%) |
| `cdaudio.dll` (8168) | 47 | 2 | 5 | 7 | 61 | 3,767 / 4,427 (85.1%) |
| `ima.dll` (8168) | 64 | 4 | 18 | 13 | 99 | 5,727 / 6,922 (82.7%) |

The controls:

| Build | Binary | Identical | Identical bytes |
|---|---|--:|--:|
| shogosrc, its own compiler (`msvc-6.00-8168-c1xx7307`) | `server.dll` | 798 | 61,886 |
| blood2src, `msvc-6.00-8447` | `server.dll` | 811 | 63,675 |
| blood2src, `msvc-6.00-8799` | `client.exe` | 1,163 | 110,738 |

## What the result tells

* **The engine source carries over.** Without a change, Shogo's source
  gives a counterpart for 79% of the functions of `client.exe` and 91%
  of `server.dll`, and half of them are identical at once.
* **The near functions are mostly structure changes.** Of the 580 near
  functions of `server.dll`, 347 have the retail length, and 426 are
  within 8 bytes of it (`client.exe`: 556 of 1,033 have the retail
  length). This is the sign of different structure offsets: LithTech 1.5
  added members to the engine's structures (`LTObject` and others). Thus
  a correction to a shared header can make many functions identical at
  one time. The objects with the most near functions in `server.dll` are
  `serverde_impl` (125), `servermgr` (47), `objectmgr` (39) and
  `impl_common` (36): the interface to the game DLLs changed most.
* **The compiler is not the problem.** Shogo's own compiler gives 798
  identical functions in `server.dll`; KISS's 8447 gives 810. The
  difference is in the source.
* **shogosrc and blood2src are equal for KISS.** blood2src's engine is
  shogosrc's engine with Blood II's additions, and it gives the same
  score (811 and 810; 1,163 and 1,163). shogosrc is the upstream: import
  from it.
* **The renderer was rewritten.** `d3d.ren` gives 1.8% of its bytes. It
  uses the same DirectX 6 interfaces as Shogo's (`IDirectDraw4`,
  `IDirect3D3`, `IDirect3DDevice2`), but has new code (for example the
  variables `UseDX6Commands` and `UseDX7Commands`). Use Shogo's renderer
  as a pattern only. Write most of it from the disassembly.
* **`cdaudio.dll` and `ima.dll` are almost done.** 85% and 83% of their
  bytes are identical with Shogo's source and VC6 RTM.

## What to do next

1. **Import shogosrc's engine one time** (`src/engine/`, with its
   libraries `StdLith`, `RezMgr` and `Lith`), at a recorded revision.
   Do not synchronize again: KISS's engine is a later version and has
   other compilers. Give each binary the compiler of its Rich header.
2. **Correct the shared structures first** (the start of package 2):
   find the structure offsets that the near functions of `server.dll`
   use, and change the headers. Then score again.
3. **`cdaudio.dll` and `ima.dll`** are the fastest wins.
4. **`d3d.ren`**: from the disassembly, with Shogo's renderer as a
   pattern.

The pilot clones were deleted after the survey, to save disk space. To do
the survey again, follow "The method" with the revisions that it gives.
