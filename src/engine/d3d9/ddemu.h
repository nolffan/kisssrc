// ddemu.h -- the DirectDraw 6 and Direct3D 6 objects of d3d.ren
// (ddemu.cpp; docs/MODERN.md, M-21).
//
// The modern d3d.ren is the source of src/engine/d3d/ compiled with
// KISSSRC_MODERN. That code draws through IDirectDraw4,
// IDirectDrawSurface4, IDirect3D3, IDirect3DDevice3, IDirect3DTexture2 and
// IDirect3DViewport3. In d3d.ren these are objects of ddemu.cpp, which do
// the work with Direct3D 9 (d9_device.cpp). d3d_state.h includes this
// header after ddraw.h and d3d.h, so that DirectDrawCreate and
// DirectDrawEnumerate make our objects, not ddraw.dll's. d3d.ren does
// not load ddraw.dll.
//
// Engine-generic: shared with blood2src. A Blood II light-map file that
// calls g_pD3DDevice-> works without a change.

#ifndef __DDEMU_H__
#define __DDEMU_H__

#ifdef KISSSRC_MODERN

	HRESULT WINAPI	ddemu_DirectDrawCreate(GUID *pGUID, LPDIRECTDRAW *ppDD, IUnknown *pOuter);
	HRESULT WINAPI	ddemu_DirectDrawEnumerateA(LPDDENUMCALLBACKA pCallback, LPVOID pContext);

	// d3d_SwapBuffers: shows the screen (all window kinds).
	void			ddemu_Present();

	// The "RenderCommand info" text.
	const char*		ddemu_Describe();

	#undef DirectDrawEnumerate
	#define DirectDrawCreate		ddemu_DirectDrawCreate
	#define DirectDrawEnumerate		ddemu_DirectDrawEnumerateA

#endif  // KISSSRC_MODERN

#endif  // __DDEMU_H__
