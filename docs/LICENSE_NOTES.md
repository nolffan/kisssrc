# What is whose

This repository contains code from different origins, under different
terms. This file tells which is which. It is not legal advice and it
grants nothing.

## In this repository

| Path | Origin | Terms |
|---|---|---|
| `build/`, `docker/`, `progress/`, `isos/SHA256SUMS`, `Makefile`, the documentation | written for this project | no licence is declared |
| `src/AppHeaders/`, `src/engine/inc/server_interface.h` | the engine's SDK headers, from Monolith Productions' source release of *Shogo* 2.2, changed where KISS's engine is different | Monolith's licence for that release: `src/MONOLITH-EULA.txt` (and `src/MONOLITH-README.txt`) |
| `src/engine/`, `src/lithshared/` (the rest) | a reconstruction of LithTech 1.0 from the binaries of *Shogo* 2.2, imported from shogosrc (`src/engine/README.md`), changed to match KISS's binaries. Some files follow published LithTech source; the comments at their start say which | no licence is declared; the original engine is Monolith Productions' |
| `src/engine/client/libs/mss32.def`, `src/engine/ima/libs/*.def` | lists of the exported names of the retail `mss32.dll` and of IMA's DLLs, to make import libraries | facts of an interface; no code |
| `src/server/` (all but `gamespy/`) | a reconstruction of `dedicated.exe` from the retail binary. No source of it was released | no licence is declared; the original is Third Law Interactive's |
| `src/server/gamespy/` | GameSpy's Query & Reporting SDK (2000), as Monolith's `WONAPI` has it (from avp2src's `src/LT2/lithshared/wonapi/WONGameSpy`), changed to match the retail binary | the copyright notice of GameSpy Industries at the start of the files |
| `src/launcher/` | a reconstruction of `psycho.exe` from the retail binary. No source of it was released. `CRegKey` follows the class of that name in Microsoft's ATL | no licence is declared; the original is Third Law Interactive's |
| `assets/art/launcher/` | the retail art and sounds that `psycho.exe` is compiled with, as the resources of the retail binary hold them: bitmaps, a palette, an icon and four sounds. About 1.7 MB, not changed. They are committed so that each build makes a complete binary | Third Law Interactive's: the end-user licence of the game |
| `assets/art/client/` | the icon and the font of the console (a PCX image) that `client.exe` is compiled with, as the retail binary holds them. About 11 kB, not changed | Third Law Interactive's and Monolith Productions': the end-user licence of the game |
| `assets/update/` | the data files that Third Law's free patches 1.12 and 1.13 install: `KPCPatch.rez`, settings, map lists and texts. No program | Third Law Interactive's: the end-user licence of the game |
| `src/engine/d3d9/`, `src/engine/client/m*.h`, `src/engine/d3d/d3d_modern.*`, `src/modern/` | written for the modern build; most of it is from our shogosrc | no licence is declared |
| `ext/openmiles` (submodule) | OpenMiles, a free implementation of the Miles interface | its own licence, in the submodule |
| `ext/ffmpeg` (submodule) | FFmpeg. `smackw32.dll` of the modern build contains its Smacker demuxer and decoders | LGPL 2.1 or later. The archives have the text of the licence |
| `build/rtpatch.py` | a port of `rtptool` (github.com/bwrsandman/rtptool), with more of the RTPatch format | MIT, as `rtptool` |
| `src/game/ObjectDLL/` | a reconstruction of `object.lto` from the retail binary, started. No source of it was released | no licence is declared; the original is Third Law Interactive's |

## Not in this repository, taken from the retail game at build time

`make retail` installs *KISS Psycho Circus: The Nightmare Child* (Europe)
with the English 1.12 and 1.13 patches from your own image of the disc
and your own copies of the patches (`docs/BUILDING.md`). The build is to
take these from it:

| What | Origin | Where it goes |
|---|---|---|
| the game data: `PSYCHO.REZ`, `KPCPatch.rez`, `Movies/`, `Music/`, `default.cfg`, `server.cfg` | Third Law Interactive | the game directories in `out/` |
| `smackw32.dll` | Smacker, RAD Game Tools | the legacy game directories |
| `mss32.dll`, `MSS16.DLL`, `MSSB16.TSK` and the 3D providers (`*.M3D`) | Miles Sound System, RAD Game Tools | the legacy game directories |

The build also puts Microsoft's DirectMusic (`ms_*.dll`) in the game
directories and in the public archives. It comes from
`ext/toolchains/directmusic-5.3.1.904/`, under Microsoft's terms.

## In the public archives

The archives have no file from the disc and no program of Third Law's. They
have our binaries, `assets/update/`, Microsoft's DirectMusic, and in the
modern build OpenMiles and our `smackw32.dll`. `licenses/` in the archive has
this file and the licences of FFmpeg and OpenMiles.

`make reference` copies the retail binaries into `out/reference/` to
compare our build with them. They are never run and they never go into a
game directory.

## Not in this repository, provided by you

- Your image of the disc and the two patches, in `isos/` (not committed).
- The compilers and SDKs in `ext/toolchains/` (Microsoft Visual C++ 6.0 in
  the revisions of `progress/COMPILERS.md`, the DirectX 6.0 and 8.0 SDKs;
  `ext/toolchains/README.md`), under their own licences.
