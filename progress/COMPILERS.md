# Which compiler built what

Each retail PE has a Rich header. The linker writes in it the list of the
tool builds that made its objects (`python3 ext/tools/richhdr.py <image>`).
For *KISS Psycho Circus* 1.13, all of them are Visual C++ 6.0, in three
revisions of the compiler back end (`c2.dll`), which sets the code
generation:

* **8168** (VC6 RTM): the C runtime of the 1.12 binaries, and all of the
  disc's `cdaudio.dll` and `DE_Msg.dll`;
* **8447** (SP3): the own C++ code of the binaries that the 1.12 patch
  replaced, and their link;
* **8799** (SP4): the own C++ code of the binaries that the 1.13 patch
  replaced (`client.exe`, `cshell.dll`, `object.lto`), with SP4's C
  runtime (C objects of build 8797).

`ext/toolchains/` has the three of them: `msvc-6.00-8168`,
`msvc-6.00-8447` and `msvc-6.00-8799`. The engine's binaries are built
with them (`build/build.mk`), and the identical functions prove the
attribution. For the binaries that have no build here yet, it is only
what the headers say.

| Binary | From | Link date | Own objects (C++ unless said) | Also | Built here with |
|---|---|---|---|---|---|
| `client.exe` | 1.13 | 2001-02-08 | **8799** x129, 8168 x10 | `libcmt.lib` (C 8797 x154, C++ 8797 x8, masm 6.13 x38); one C and one C++ object of cl 13.00.8830 and 8 objects of tool 0x25 build 8755 (the DirectX 8.0 SDK's `dinput.lib`, `dxguid.lib` and import libraries); 4 without a `@comp.id`; import libraries of 5.12.8034; three objects of link 6.00.8168 (the Miles import library); cvtres 5.00.1735 | 8799, SP4's C runtime and link (8447); the libraries StdLith, RezMgr and Lith with 8168; DirectX 8.0 |
| `server.dll` | 1.12 | 2000-08-30 | **8447** x79, 8168 x20 | `libcmt.lib` (C 8168 x146, masm x43); 2 without a `@comp.id`; import libraries of 5.12.9049 and 8034; link 6.00.8447 | 8447 `/O1`; the same libraries with 8168; DirectX 6.0 |
| `d3d.ren` | 1.12 | 2000-08-23 | **8447** x52, 8168 x4 | `libcmt.lib` (C 8168 x120); one without a `@comp.id`; import libraries of 5.12.9049 and 8034; link 6.00.8447 | 8447 `/O2`; StdLith with 8168; DirectX 6.0 |
| `cdaudio.dll` | disc | 2000-04-22 | **8168** x50 | MFC (`nafxcw.lib`) and `libcmt.lib`, 8168's (C 8168 x74); 6 without a `@comp.id`; link 6.00.8168 | 8168, with RedMgr |
| `ima.dll` | 1.12 | 2000-08-16 | **8168** x11, 8447 x1 | `libcmt.lib` (C 8168 x78); 9 without a `@comp.id` (not identified; possibly the import libraries of `IMUSIC25.DLL` and `MSYNTH25.DLL`); link 6.00.8447 | `ima.cpp` with 8447, IMAMgr with 8168; link 8447 `/incremental:yes` |
| `DE_Msg.dll` | disc | 2000-06-09 | 8168 x1, 8447 x1 | resources; `libcmt.lib` (C 8168 x23) | 8447, link 8447; one object without code (`DE_Msg.cpp`) |
| `psycho.exe` | 1.12 | 2000-09-27 | **8447** x65, 8168 x10 | MFC (`nafxcw.lib`), `libcmt.lib` (C 8168 x135) and `ctl3d32s.lib`; 7 without a `@comp.id`; link 6.00.8447 | 8447 `/O2`, its MFC and link; the Rich header of our image has the same counts, but for the imports (403; retail 406) |
| `dedicated.exe` | 1.12 | 2000-09-08 | **8447** x12 (and C x2), 8168 x8 | `libc.lib` (C 8168 x86) | 8447 `/ML /GX /O2`; `libc.lib`; the C x2 is GameSpy's SDK |
| `cshell.dll` | 1.13 | 2001-02-10 | **8799** x266, 8797 x10 | `libcmt.lib` (C 8797 x139); 3 without a `@comp.id`; link 6.00.8447 | -- |
| `object.lto` | 1.13 | 2001-02-09 | **8799** x287, 8797 x10 | `libcmt.lib` (C 8797 x116); link 6.00.8447 | -- |
| `cres.dll`, `sres.dll` | 1.12 | 2000-09-01 | 8168 x1, 8447 x1 | resources; `libcmt.lib` (C 8168 x22) | 8447, link 8447; one object (`main.cpp`: `DllMain`) |

Not scored, third-party: `mss32.dll` (Miles 5, 1998-12-28), the Miles
providers, `smackw32.dll` (2000-04-06).

## Notes

* **1.0 was 8447.** On the European disc (1.0), `client.exe`,
  `cshell.dll` and `object.lto` are C++ 8447 with RTM's (8168's) C
  runtime, linked 2000-07-09. The 1.13 patch rebuilt the three with SP4.
  Thus the project must keep the 1.0 binaries' Rich headers in mind if it
  ever builds 1.0 too.
* **The SP4 C runtime is in `ext/toolchains/`.** `ext/tools/compid.py`
  gives the objects of `msvc-6.00-8799/LIB/libcmt.lib` build 8797 (C and
  C++), as the 1.13 headers count them. `ext/tools/libscan.py` finds 429
  of its functions at one address in `client.exe`, 348 in `cshell.dll` and
  260 in `object.lto`, each in one run. (`ext/toolchains/README.md` says
  this too, from toolchains `ccc7543`.)
* **The objects of cl 13.00.8830 and of tool 0x25 build 8755** in
  `client.exe` are from the DirectX 8.0 SDK (November 2000),
  `ext/toolchains/dxsdk-8.0/lib`. `ext/tools/compid.py` gives:
  * `dinput.lib`: one C object of cl 13.00.8830 (`0x1c`), and the import
    library header of tool `0x25` build 8755;
  * `dxguid.lib`: one C++ object of cl 13.00.8830 (`0x1d`);
  * `dplayx.lib` and `dsound.lib`: the import library header of tool
    `0x25` build 8755.

  `client.exe` imports `DINPUT.dll` and `DPLAYX.dll`, the two DirectX DLLs
  whose import libraries have the 8755 objects. `client.exe` has no D3DX
  code: `d3dx.lib` has the same two cl 13.00.8830 ids, but also an object
  of tool `0x06` build 2080, which the header of `client.exe` does not
  have. Thus `client.exe`
  links `dinput.lib`, `dxguid.lib` and `dplayx.lib` of the DirectX 8.0
  SDK. AvP2's `d3d.ren` has the same pair of tools.
* **The objects without a `@comp.id`** (`client.exe` 4, `server.dll` 2,
  `ima.dll` 9, `cdaudio.dll` 6, `psycho.exe` 7, ...) are from older tools
  or other compilers (an SDK's import library, or hand-written assembly).
  Find them when the links are made.
* **`dedicated.exe` has the single-threaded C runtime** (`/ML`,
  `libc.lib`). `getc` is inline in 0x402c40 (`CMapList::ReadLine`), and it
  calls `_filbuf`: with `/MT` the macro is a call of a function. The image
  does not import `InitializeCriticalSection` or `TlsAlloc`.
  `ext/tools/libscan.py` finds 166 functions of `libc.lib` at one address,
  and 108 of `libcmt.lib`. The two C 8447 objects are `gqueryreporting.c`
  and `nonport.c`. We have 11 of the 12 C++ objects: the last one is not
  identified.
* **The static libraries are 8168's.** The 8168 C++ objects in
  `client.exe`, `server.dll`, `d3d.ren` and `ima.dll` are those of the
  engine's libraries and of the C runtime. With the libraries compiled by
  8168, the Rich header of our `ima.dll` has the retail counts of C++
  objects (8168 x11, 8447 x1), and our `cdaudio.dll` has them too (8168
  x50).
* **`ima.dll` is linked with `/incremental:yes`.** The retail image starts
  with a table of jumps, and calls to external functions go through it.
  Calls to `static` functions do not: thus the image shows which functions
  of `ima.cpp` are `static`.
* **`d3d.ren` has `/Ob2`.** The start-up table of retail goes directly to
  each initializer. Without `/Ob2`, the compiler makes a `jmp` in front of
  each one. `drawobjects.cpp` and `drawoverlays.cpp` have no initializer, and
  they give the retail bytes only with `/Ob1`.
* **`d3d.ren` is `/O2`.** With `/O1`, our source does not link: the
  compiler does not inline `d3d_ClipPoly`, and three objects define it.
* **The three `0x04` rows of build 8168 in `client.exe` are not its
  linker.** They are the three descriptor objects of an import library:
  `lib.exe` starts the `link.exe` beside it, which writes its own build
  there. When we make `mss32.lib` with RTM's tools, our `client.exe` has
  the same row as retail (8168 x3). With SP4's tools, the row is 8447 x3.
  Thus the Miles library was made with RTM's tools. The `link.exe` of
  `msvc-6.00-8799` is the same file as that of `msvc-6.00-8447`, and
  `client.exe` is linked with it.
* **The DirectX headers do not decide anything yet.** `client.exe` gets the
  same score with the headers of the DirectX 6.0 and the 8.0 SDK. The
  build uses 8.0, whose libraries it links.
