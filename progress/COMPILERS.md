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
`msvc-6.00-8447` and `msvc-6.00-8799`. Nothing is proven by
byte-matching yet. Until it is, the attribution below is only what the
headers say.

| Binary | From | Link date | Own objects (C++ unless said) | Also | Built here with |
|---|---|---|---|---|---|
| `client.exe` | 1.13 | 2001-02-08 | **8799** x129, 8168 x10 | `libcmt.lib` (C 8797 x154, C++ 8797 x8, masm 6.13 x38); one C and one C++ object of cl 13.00.8830 and 8 objects of tool 0x25 build 8755 (a DirectX SDK's libraries, as in AvP2's `d3d.ren`); 4 without a `@comp.id`; import libraries of 5.12.8034; link 6.00.8168; cvtres 5.00.1735 | -- (no build yet) |
| `server.dll` | 1.12 | 2000-08-30 | **8447** x79, 8168 x20 | `libcmt.lib` (C 8168 x146, masm x43); 2 without a `@comp.id`; import libraries of 5.12.9049 and 8034; link 6.00.8447 | -- |
| `d3d.ren` | 1.12 | 2000-08-23 | **8447** x52, 8168 x4 | `libcmt.lib` (C 8168 x120); one without a `@comp.id`; import libraries of 5.12.9049 and 8034; link 6.00.8447 | -- |
| `cdaudio.dll` | disc | 2000-04-22 | **8168** x50 | MFC (`nafxcw.lib`) and `libcmt.lib`, 8168's (C 8168 x74); 6 without a `@comp.id`; link 6.00.8168 | -- |
| `ima.dll` | 1.12 | 2000-08-16 | **8168** x11, 8447 x1 | `libcmt.lib` (C 8168 x78); 9 without a `@comp.id` (not identified; possibly the import libraries of `IMUSIC25.DLL` and `MSYNTH25.DLL`); link 6.00.8447 | -- |
| `DE_Msg.dll` | disc | 2000-06-09 | 8168 x1, 8447 x1 | resources; `libcmt.lib` (C 8168 x23) | -- |
| `psycho.exe` | 1.12 | 2000-09-27 | **8447** x65, 8168 x10 | MFC (`nafxcw.lib`) and `libcmt.lib` (C 8168 x135); 7 without a `@comp.id` | -- |
| `dedicated.exe` | 1.12 | 2000-09-08 | **8447** x12 (and C x2), 8168 x8 | `libcmt.lib` (C 8168 x86) | -- |
| `cshell.dll` | 1.13 | 2001-02-10 | **8799** x266, 8797 x10 | `libcmt.lib` (C 8797 x139); 3 without a `@comp.id`; link 6.00.8447 | -- |
| `object.lto` | 1.13 | 2001-02-09 | **8799** x287, 8797 x10 | `libcmt.lib` (C 8797 x116); link 6.00.8447 | -- |
| `cres.dll`, `sres.dll` | 1.12 | 2000-09-01 | 8168 x1, 8447 x1 | resources; `libcmt.lib` (C 8168 x22) | -- |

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
  260 in `object.lto`, each in one run. (ext/toolchains/README.md still
  says that no tree has the 8797 runtime. That note is old.)
* **The objects of cl 13.00.8830 and of tool 0x25 build 8755** in
  `client.exe` are not identified. AvP2's `d3d.ren` has the same pair. They
  are probably in a DirectX SDK library (for example `dxguid.lib` or
  `d3dx.lib`). No toolchain here has that SDK yet.
* **The objects without a `@comp.id`** (`client.exe` 4, `server.dll` 2,
  `ima.dll` 9, `cdaudio.dll` 6, `psycho.exe` 7, ...) are from older tools
  or other compilers (an SDK's import library, or hand-written assembly).
  Find them when the links are made.
* **`client.exe` is linked by link 6.00.8168** while its objects are
  8799's. The other binaries use the link of their compiler revision. Prove
  which `link.exe` makes the same image.
