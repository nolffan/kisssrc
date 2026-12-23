# d3d.ren: the module map

Section 1 is for `d3d.ren` of KISS. The other sections are the survey of
Shogo's `d3d.ren` (LithTech 1.0), from which the source came. All the
addresses in the other sections, and the addresses in the comments that do
not say "KISS" or "retail", are Shogo's.

## 1. KISS

- Compiler: Visual C++ 6.0 SP3 (8447), `/O2`. `d3d_surface.cpp` has `/O1`.
  `d3d_texture.cpp` and `d3d_init.cpp` also have `/Ob2`: retail expands
  functions there that are not `inline`.
- The table gives the first and the last byte-identical function of each
  file, and the number of these functions. `make progress` makes the full
  list (`out/progress/pairs.csv`).
- New files, which Shogo does not have: `portals.cpp` (the portals: a
  surface with a portal index, `Surface` +0x58), `surfsprites.cpp` (the
  surface sprites) and `visibleset.h` (the visible sets).
- Also new: `draw_canvas.cpp` (the canvases, 0x100259a0 to 0x10026b40; the
  interface for the client shell is `ICanvasDraw` in `canvas_de.h`),
  `d3d_clip.h` (the clippers, and the transform to the screen) and
  `texbind.h` (the bind of a texture to a stage). Shogo has copies of the
  code of the two headers in many files. KISS has one copy of each function.
- Not written: the draw functions of the portals (0x10011b10, 0x10013210,
  0x10013be0).

| File | First | Last | Identical |
|---|---|---|---|
| drawmodel_tri.cpp | 0x10001000 | 0x1000a280 | 19 |
| drawmodel.cpp | 0x10006970 | 0x100116d0 | 18 |
| d3d_skyobjects.cpp | 0x10009250 | 0x1001eed0 | 2 |
| drawoverlays.cpp | 0x1000a390 | 0x1000a8d0 | 6 |
| drawpsys_tri.cpp | 0x1000a7e0 | 0x1000b740 | 3 |
| intersect_line.cpp | 0x1000b870 | 0x1000be80 | 4 |
| lmsurfaces.cpp | 0x1000bf00 | 0x1000e570 | 11 |
| drawmodelshadows.cpp | 0x1000c480 | 0x1002b470 | 4 |
| texstage.cpp | 0x1000c6b0 | 0x1000c6d0 | 2 |
| d3d_draw.cpp | 0x1000ca50 | 0x1001dc90 | 30 |
| portals.cpp | 0x1000d5c0 | 0x10013c70 | 13 |
| common_draw.cpp | 0x10010a30 | 0x10019f40 | 12 |
| histogram.cpp | 0x10011790 | 0x10011790 | 1 |
| modellight.cpp | 0x10012eb0 | 0x10014fb0 | 8 |
| drawpolygrid.cpp | 0x10013bc0 | 0x1002da20 | 11 |
| quantize.cpp | 0x10015610 | 0x10015a80 | 2 |
| pcxfile.cpp | 0x10015c10 | 0x10015e20 | 5 |
| surfsprites.cpp | 0x10015f30 | 0x100161c0 | 7 |
| modelanim.cpp | 0x10016230 | 0x10035430 | 3 |
| objlight.cpp | 0x100164b0 | 0x100165b0 | 2 |
| common_init.cpp | 0x10019f70 | 0x1001a860 | 10 |
| common_stuff.cpp | 0x1001a9e0 | 0x1001ab80 | 7 |
| conparse.cpp | 0x1001ac00 | 0x1001ac40 | 2 |
| counter.cpp | 0x1001ac60 | 0x1001ac90 | 3 |
| d3d_gamma.cpp | 0x1001f0e0 | 0x1001f0e0 | 1 |
| d3d_init.cpp | 0x1001f230 | 0x10020a20 | 18 |
| d3d_optimizedsurface.cpp | 0x10020a30 | 0x100213e0 | 6 |
| d3d_surface.cpp | 0x10021900 | 0x1002278e | 24 |
| d3d_texture.cpp | 0x100227d0 | 0x10025930 | 26 |
| draw_canvas.cpp | 0x10025980 | 0x10026a90 | 19 |
| drawgouraud.cpp | 0x10026d90 | 0x100273a0 | 6 |
| drawlight.cpp | 0x10027410 | 0x10027790 | 2 |
| drawlinesystem.cpp | 0x100277c0 | 0x10029e70 | 5 |
| drawobjects.cpp | 0x1002b6a0 | 0x1002bdc0 | 8 |
| drawparticles.cpp | 0x1002beb0 | 0x1002c180 | 6 |
| drawsky.cpp | 0x1002db10 | 0x1002deb0 | 2 |
| drawsprite.cpp | 0x1002dfd0 | 0x1002fed0 | 5 |
| worldtree.cpp | 0x100305d0 | 0x100376d0 | 2 |
| drawworldmodel.cpp | 0x100305e0 | 0x10030d00 | 5 |
| gdenum.cpp | 0x100310f0 | 0x100312a0 | 3 |
| geomroutines.cpp | 0x100312c0 | 0x100314c0 | 2 |
| lightmap.cpp | 0x100315d0 | 0x10031630 | 2 |
| lmpaging.cpp | 0x10031bc0 | 0x10032500 | 5 |
| drawlightmaps.cpp | 0x100325d0 | 0x10034310 | 13 |
| lthread.cpp | 0x100345a0 | 0x10034600 | 4 |
| tagnodes.cpp | 0x100356e0 | 0x10037640 | 24 |

## 2. Shogo: Facts about the image

- Compiler: Intel C/C++ 2.4 (plug-in for VC5), `/O1`. Linker: VC5 (5.10).
- There are 303 functions in the application code. The list of the survey
  (d3d-functions.csv) has 316 rows. Its errors are in section 6.
- The libraries follow the application code: 0x100338c0 the DDRAW thunks,
  0x100338d0 operator delete, 0x100338e0 .. 0x10033a10 StdLith struct_bank
  (src/engine/lib/StdLith, hybrid compiler), then libm and LIBCMT.
- The exports come from a .def file (d3d.def). The DLL name in the export
  directory is "d3drender.DLL". The ordinals are GetSupportedModes 1,
  FreeModeList 2, RenderDLLSetup 3.
- The linker folds identical functions (ICF). Example: all empty
  `void f() {}` functions become one function. 0x10041070 (.CRT$XCU) and
  0x10041010 point to the same initializer 0x10009380 for this reason.

## 3. icl 2.4 rules that help to find the files

Tests with icl 2.4 `/O1` (out/engine/survey-ren/t/lead/) show these rules:

1. Each function is in its own COMDAT .text section, in source order.
2. The dynamic initializer (`___sti__<file>`) and its atexit destructor
   come after the functions of the file. A template member or an
   `__inline` function that the compiler does not inline is a COMDAT
   function. It comes after the function that first needs it. When only
   the initializer needs it, it comes after the initializer.
3. A static function, or a function that a caller in the same file calls,
   has a stack entry (`mov eax/edx/ecx,[esp+N]`) and a register entry
   after it. The register order is eax, edx, ecx. A call to the register
   entry proves that the caller and the callee are in one file.
4. The float constants of a file are in one .data1 pool (16-byte
   aligned). The strings are COMDAT .data1 sections after the pool. In one
   function the strings can be in the reverse order of the source (see
   d3d_GetHook in common_init.cpp).
5. `.data` is in the order of definition. `.bss` is in the REVERSE order
   of definition. The `.data` and `.bss` of the files are in link order.
6. A conversion from float to int with the FPU (`fld; fistp`, no `_ftol`)
   comes from inline assembly. It also gives the function an ebp frame
   (see RoundFloatToLong in common_stuff.cpp).

## 4. The module map

"Proof" gives the strongest evidence for each file. "Start" and "end" are
not certain when the comment of the file says so.

| Range | File | Fns | What it does | Proof |
|---|---|---|---|---|
| 0x10001000 .. 0x10007a00 | drawmodel_tri.cpp | 17 | model triangle setup, draw and clip | register entry 0x10001034, one pool |
| 0x10007a00 .. 0x10009390 | drawpsys_tri.cpp | 8 | dynamic lights for model vertices | initializer 0x10009380 at the end |
| 0x10009390 .. 0x10009f30 | d3d_matrix.cpp | 5 | floor, MatMul, MatVMul_3x3, light grid, MatVMul_InPlace_3x3 | no caller before it; not inline |
| 0x10009f30 .. 0x1000c8f0 | drawmodel.cpp | 21 | one model: buffers, light, draw | register entry 0x1000aa9c; initializer 0x1000c7a0 |
| 0x1000c8f0 .. 0x1000f6c0 | common_draw.cpp | 14 | world banks, frame init, view setup, perspective | register entry 0x1000d0e4 |
| 0x1000f6c0 .. 0x10010150 | common_init.cpp | 12 | exports, Init, Term, GetHook | strings, .data 0x100410f0 |
| 0x10010150 .. 0x10010390 | common_stuff.cpp | 6 | dalloc, debug output, console variables | strings, cvar table |
| 0x10010390 .. 0x10010410 | conparse.cpp | 2 | MyStrUpr, CountBits | same as soft.ren |
| 0x10010410 .. 0x100104b0 | counter.cpp | 4 | QueryPerformanceCounter counters | register entry 0x10010474 |
| 0x100104b0 .. 0x10010900 | d3d_common.cpp | 5 | render-state helpers | no strings (start of d3d_draw not certain) |
| 0x10010900 .. 0x100126a0 | d3d_draw.cpp | 16 | world draw, Clear, RenderScene | register entries; initializer 0x10012600 |
| 0x100126a0 .. 0x10013240 | d3d_skyobjects.cpp | 2 | sky objects (?) | register entry 0x100126a8, new pool |
| 0x10013240 .. 0x10015480 | d3d_init.cpp | 19 | device setup, Start3D, RenderCommand | strings, register entry 0x100142a8 |
| 0x10015480 .. 0x10016330 | d3d_optimizedsurface.cpp | 8 | optimized 2D surfaces | register entry 0x1001550c |
| 0x10016330 .. 0x10016be0 | d3d_surface.cpp | 12 | surfaces, screen lock, screenshot, swap | register entry 0x10016614 |
| 0x10016be0 .. 0x1001a180 | d3d_texture.cpp | 31 | pixel formats, texture upload, bind | register entries; initializer 0x1001a020 |
| 0x1001a180 .. 0x1001ac60 | drawgouraud.cpp | 4 | gouraud polygons, render states | register entry 0x1001a184, new pool |
| 0x1001ac60 .. 0x1001b2b0 | drawlight.cpp | 4 | light objects | module table type 4 |
| 0x1001b2b0 .. 0x1001cbb0 | drawlinesystem.cpp | 4 | line systems | module table type 8 |
| 0x1001cbb0 .. 0x10020a00 | drawmodelshadows.cpp | 10 | model shadows, model parts | register entry 0x1001f134 |
| 0x10020a00 .. 0x10020d10 | drawobjects.cpp | 7 | object queues, module table | uses .data 0x100419a0 |
| 0x10020d10 .. 0x10021860 | drawoverlays.cpp | 4 | a queue at 0x100466a0 (name not certain) | .bss order |
| 0x10021860 .. 0x10021c30 | drawparticles.cpp | 10 | particle systems, CMoArray members | initializer 0x10021a80 |
| 0x10021c30 .. 0x10023cc0 | drawpolygrid.cpp | 8 | poly grids | register entry 0x10021d5c |
| 0x10023cc0 .. 0x100243f0 | drawsky.cpp | 4 | sky, portals | call graph only |
| 0x100243f0 .. 0x10027640 | drawsprite.cpp | 6 | sprites | register entry 0x100260a8 |
| 0x10027640 .. 0x10029e50 | drawworldmodel.cpp | 7 | world models | module table types 2, 9 |
| 0x10029e50 .. 0x1002a0a0 | gdenum.cpp | 3 | DirectDraw device enumeration | register entry 0x10029e5c |
| 0x1002a0a0 .. 0x1002a3d0 | intersect_line.cpp | 1 | line intersection | pool and strings on each side |
| 0x1002a3d0 .. 0x1002ac50 | lightmap.cpp | 3 | lightmap helpers | .bss order |
| 0x1002ac50 .. 0x1002b900 | lmpaging.cpp | 3 | lightmap paging | register entries 0x1002ac54, 0x1002b28c |
| 0x1002b900 .. 0x1002cb70 | lmsurfaces.cpp | 2 | lightmapped surfaces | new pool at 0x1002b9f0 |
| 0x1002cb70 .. 0x10030840 | lmworld.cpp | 16 | world draw with lightmaps, span drawers | call graph, .bss order |
| 0x10030840 .. 0x10031a70 | modelanim.cpp | 6 | animation math (name not certain) | .bss 0x10047f20 .. 0x10047f9c |
| 0x10031a70 .. 0x10032fa0 | tagnodes.cpp | 14 | visibility pass, CMoArray members | register entries; initializer 0x10032d40 |
| 0x10032fa0 .. 0x100338c0 | worldtree.cpp | 5 | world tree walk with callbacks | after the COMDAT members of tagnodes |

The names are ours. They come from what the code does and from the PH
renderer (src/engine/d3d/ph/ in avp2src; ~/src/avp2src/docs/AVP2_D3D_OBJECTS.md).
NOLF's d3d gave no useful names.

## 5. The work split

Do the ranges in parallel. Range B has the shared code (RenderStruct,
dalloc, the console variables). Its agent must write the headers first
(render.h, d3d_state.h, common_stuff.h, counter.h are ready).

### Range A: 0x10001000 .. 0x1000f6c0 (5 files, 65 functions, 59072 bytes)

- Files: drawmodel_tri.cpp, drawpsys_tri.cpp, d3d_matrix.cpp, drawmodel.cpp,
  common_draw.cpp.
- What they do: the model draw (triangle setup, clipping, lighting) and
  the common frame code (world struct banks, frame init, view and
  perspective matrices).
- Work: few but large float functions. drawmodel_tri.cpp is 27136 bytes.
- Related source: PH d3d_modelvb.cpp, drawmodel_clip.cpp, drawmodel.cpp,
  common_draw.cpp; the SDK's matrix_ops.h.
- Written: d3d_Floor, MatVMul_3x3, MatVMul_InPlace_3x3 (identical).

### Range B: 0x1000f6c0 .. 0x1001a180 (11 files, 117 functions, 43712 bytes)

- Files: common_init.cpp, common_stuff.cpp, conparse.cpp, counter.cpp,
  d3d_common.cpp, d3d_draw.cpp, d3d_skyobjects.cpp, d3d_init.cpp,
  d3d_optimizedsurface.cpp, d3d_surface.cpp, d3d_texture.cpp.
- What they do: the DLL interface and Init, memory and console
  variables, the DirectDraw/Direct3D device, the world draw and
  RenderScene, surfaces, textures and pixel formats.
- Work: many small functions with DirectX 6 COM calls. Most RenderStruct
  slots are here.
- Related source: PH common_init.cpp, common_stuff.cpp, conparse.cpp,
  counter.cpp, d3d_init.cpp, d3d_draw.cpp, d3d_surface.cpp,
  d3d_optimizedsurface.cpp, d3d_texture.cpp, pixelformat.cpp; soft.ren
  (the same common layer).
- Written: 15 functions (13 identical, 2 NEAR). The link stubs in
  common_init.cpp, d3d_init.cpp, d3d_draw.cpp, d3d_optimizedsurface.cpp,
  d3d_surface.cpp and d3d_texture.cpp are not retail code. Remove each
  stub when you write its function.

### Range C: 0x1001a180 .. 0x10027640 (10 files, 61 functions, 54464 bytes)

- Files: drawgouraud.cpp, drawlight.cpp, drawlinesystem.cpp,
  drawmodelshadows.cpp, drawobjects.cpp, drawoverlays.cpp,
  drawparticles.cpp, drawpolygrid.cpp, drawsky.cpp, drawsprite.cpp.
- What they do: the object types (lights, line systems, particles, poly
  grids, sprites), model shadows, the object module table (.data
  0x100419a0, 11 entries of 5 functions, by OT_ type) and the sky.
- Work: medium float functions. drawmodelshadows.cpp (15952 bytes) and
  drawsprite.cpp (12880 bytes) are the largest.
- Related source: PH drawgouraud.cpp, drawlight.cpp, drawmodelshadows.cpp,
  drawobjects.cpp, drawparticles.cpp, drawpolygrid.cpp, d3d_drawsky.cpp,
  d3d_portal.cpp, drawsprite.cpp; StdLith Dynarray.h (CMoArray).

### Range D: 0x10027640 .. 0x100338c0 (10 files, 60 functions, 49792 bytes)

- Files: drawworldmodel.cpp, gdenum.cpp, intersect_line.cpp, lightmap.cpp,
  lmpaging.cpp, lmsurfaces.cpp, lmworld.cpp, modelanim.cpp, tagnodes.cpp,
  worldtree.cpp.
- What they do: world models, device enumeration, line intersection,
  lightmaps (paging, surfaces, the lightmapped world and six span
  drawers), animation math, the visibility pass and the world tree walk.
- Work: lmworld.cpp (15568 bytes) has six similar span drawers. The tree
  walk 0x10033030 has a 20000-byte stack (`_chkstk`).
- Related source: PH drawworldmodel.cpp, gdenum.cpp, intersect_line.cpp,
  lmpaging.cpp, lmsurfaces.cpp, drawlightmaps.cpp, tagnodes.cpp.

## 6. Notes and open questions

- The CMoArray members (0x10021af0 .. 0x10021bb0, 0x10032db0 ..
  0x10032f60) are COMDAT template functions. Do not write them as file
  functions: use a CMoArray template in a header. The linker folds the
  members that have the same code (for example 0x10032df0 calls
  0x10021b10).
- 0x10021bf0 (Mat_Identity) is after the CMoArray members. It can be a
  COMDAT `__inline` function of drawparticles.obj or the first (static)
  function of drawpolygrid.cpp. Its only caller is 0x10021d50
  (drawpolygrid).
- 0x10032fa0 is the only empty function. RenderStruct 0x58 points to it.
  Because of ICF, the source of the slot function can be in common_init
  or another file; the kept copy is in worldtree.cpp.
- The initializer 0x1000d1c0 is inside the proven span 0x1000d0e0 ..
  0x1000daf0 (register entry 0x1000d0e4 is called from 0x1000daf0). Thus
  rule 2 is not always true, or 0x1000d1c0 is not an icl initializer.
- d3d_matrix.cpp: MatMul is called 13 times from other files and is not
  inline. The files of d3d.ren thus do not use the inline MatMul of the
  SDK's matrix_ops.h. d3d_matrix.cpp has local types until integration.
- The bytes 0x10009670 (light grid, 2176 bytes) can belong to drawmodel
  (its only caller is 0x1000a3c0).
- The start of d3d_draw (0x10010900 or 0x100104b0), d3d_init (0x10013240
  or 0x100126a0), d3d_optimizedsurface (0x10015480 or 0x10015500),
  drawsprite (0x100243f0) and modelanim (0x10030840) are not certain.

Wrong rows in out/engine/survey-ren/d3d-functions.csv:

- Register entries, not functions: 0x10001034, 0x1000aa9c, 0x1000d0e4,
  0x1000f948, 0x10010474, 0x10010904, 0x10010e24, 0x100119c4,
  0x10011a44, 0x10011ab8, 0x100126a8, 0x100142a8, 0x1001550c,
  0x10016614, 0x100175e8, 0x1001969c, 0x1001a184, 0x1001f134,
  0x10021d5c, 0x100260a8, 0x10029e5c, 0x1002ac54, 0x1002b28c,
  0x10031e04, 0x10032304.
- Labels inside a function, not functions: 0x1000e67e, 0x10011d19,
  0x10013127, 0x100133dd, 0x10016331 (0x10016330 is one function of 304
  bytes), 0x1001f3bd, 0x10029bcc, 0x1002a3a7, 0x1002bcdc, 0x100310cb.
- Functions that are not in the list (callbacks): 0x1000a820, 0x1000a900,
  0x1000a9f0, 0x1000fa10, 0x1001a0c0, 0x100217b0, 0x10021ad0,
  0x10032d90.
- d3d-vtables.csv: 0x10041a24 is not a vtable. It is in the object module
  table (.data 0x100419a0).
