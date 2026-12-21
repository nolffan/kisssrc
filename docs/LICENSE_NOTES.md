# What is whose

This repository contains code from different origins, under different
terms. This file tells which is which. It is not legal advice and it
grants nothing.

## In this repository

| Path | Origin | Terms |
|---|---|---|
| `build/`, `docker/`, `progress/`, `isos/SHA256SUMS`, `Makefile`, the documentation | written for this project | no licence is declared |
| `build/rtpatch.py` | a port of `rtptool` (github.com/bwrsandman/rtptool), with more of the RTPatch format | MIT, as `rtptool` |

There is no source code of the game here yet. Package 2 (`docs/PLAN.md`)
is to start the SDK headers of LithTech 1.5, from the headers of the
*Shogo* source release (`AppHeaders`) and of the 1998 LithTech SDK, and
the game code is to follow the *Shogo* game code as a pattern. This file
is to give each one, with its terms, when it comes in.

## Not in this repository, taken from the retail game at build time

`make retail` installs *KISS Psycho Circus: The Nightmare Child* (Europe)
with the English 1.12 and 1.13 patches from your own image of the disc
and your own copies of the patches (`docs/BUILDING.md`). The build is to
take these from it:

| What | Origin | Where it goes |
|---|---|---|
| the game data: `PSYCHO.REZ`, `KPCPatch.rez`, `Movies/`, `Music/`, `default.cfg`, `server.cfg` | Third Law Interactive | the game directories in `out/` |
| `smackw32.dll` | Smacker, RAD Game Tools | the game directories |
| `mss32.dll`, `MSS16.DLL`, `MSSB16.TSK` and the 3D providers (`*.M3D`) | Miles Sound System, RAD Game Tools | the game directories |

`make reference` copies the retail binaries into `out/reference/` to
compare our build with them. They are never run and they never go into a
game directory.

## Not in this repository, provided by you

- Your image of the disc and the two patches, in `isos/` (not committed).
- The compilers and SDKs in `ext/toolchains/` (Microsoft Visual C++ 6.0 in
  the revisions of `progress/COMPILERS.md`, the DirectX 8.0 SDK;
  `ext/toolchains/README.md`), under their own licences.
