// renderstruct.h -- the interface between the engine and a render DLL.
//
// Client.exe (0x442510) loads the render DLL, gets "RenderDLLSetup" and
// calls it with &g_RenderStruct (Client.exe 0x48c0d8). The engine fills
// the fields 0x00 .. 0x30 (0x44218c) before the call. RenderDLLSetup
// (d3d.ren 0x1000fbd0) fills the slots 0x50 .. 0xd4. Then the engine calls
// Init (0x50) with a RenderStructInit.
//
// The offsets come from the code of Client.exe and d3d.ren. The names of
// the slots come from what each function does; NOLF and PH have a
// different (later) RenderStruct. A name with "(?)" is not certain.

#ifndef __RENDERSTRUCT_H__
#define __RENDERSTRUCT_H__

	#include <windows.h>
	#include "../../AppHeaders/basedefs_de.h"


	// The argument of Init (0x1a8 bytes). Client.exe gives the mode that
	// the user selected and the main window. There is no version field.
	struct RenderStructInit
	{
		RMode		m_Mode;			// 0x000 (0x1a4 bytes)
		HWND		m_hWnd;			// 0x1a4
	};


	// A console variable of the engine (Client.exe gives the handle only).
	typedef void* HRENDERVAR;


	struct RenderStruct
	{
		// Engine functions (Client.exe fills them at 0x44218c).

		// Client.exe 0x441970: gets the texture data of a shared texture (?).
		void*		(*GetSharedTexture)(void *pTexture);						// 0x00
		// Client.exe 0x442210: makes the texture data of a texture ready (?).
		void*		(*GetTexture)(void *pTexture, DBOOL bFlag);				// 0x04
		// Client.exe 0x442440: frees the texture data (?).
		void		(*FreeTexture)(void *pTexture);							// 0x08
		// Client.exe 0x442460: returns pTexture->0x08.
		void*		(*GetTextureData)(void *pTexture);						// 0x0c
		// Client.exe 0x442470: returns pTexture + 0x18.
		void*		(*GetTextureRect)(void *pTexture);						// 0x10
		// Client.exe 0x442480: returns the render data of a texture (+0x0c).
		void*		(*GetTextureRenderData)(void *pTexture);					// 0x14
		// Client.exe 0x442490: sets the render data of a texture (+0x0c).
		void		(*SetTextureRenderData)(void *pTexture, void *pData);		// 0x18
		// Client.exe 0x4424a0: runs a console string.
		void		(*RunConsoleString)(char *pString);						// 0x1c
		// Client.exe 0x4424c0: prints to the console.
		void		(*ConsolePrint)(char *pMsg, ...);							// 0x20
		// Client.exe 0x408c20: finds a console variable (NULL if not set).
		HRENDERVAR	(*GetParameter)(char *pName);								// 0x24
		// Client.exe 0x4424f0
		float		(*GetParameterValueFloat)(HRENDERVAR hVar);				// 0x28
		// Client.exe 0x408c40
		char*		(*GetParameterValueString)(HRENDERVAR hVar);				// 0x2c
		// An empty function (KISS client 0x1cf34c0).
		void		(*Unused30)();											// 0x30
		// KISS: makes and frees a DWORD (client 0x1cf3180, 0x1cf31a0;
		// names ours).
		DWORD*		(*AllocDword)();										// 0x34
		void		(*FreeDword)(DWORD *pDword);							// 0x38
		// KISS: the next frame code of the client objects (client
		// 0x1cf34d0; name ours).
		WORD		(*GetNextFrameCode)();									// 0x3c

		// Data.
		DWORD		m_Width;			// 0x40: Init writes it.
		DWORD		m_Height;			// 0x44
		DWORD		m_bInitted;			// 0x48 TRUE when the renderer runs
		DWORD		m_nTrisDrawn;		// 0x4c: RenderScene writes it (?).
		DWORD		m_nPolysDrawn;		// 0x50: RenderScene writes it (?).
		DWORD		m_Data54;			// 0x54: used by the lightmap paging.
		DWORD		m_Data58;			// 0x58: used by the texture code.

		// Render DLL functions (RenderDLLSetup fills them).
		int			(*Init)(RenderStructInit *pInit);							// 0x5c 0x1000fd10
		void		(*Term)();												// 0x60 0x1000f8f0
		void		(*Unknown58)();											// 0x64 0x10032fa0 (empty)
		void		(*BindTexture)(void *pTexture, DBOOL bChanged);							// 0x68 0x10019ac0
		void		(*UnbindTexture)(void *pTexture);							// 0x6c 0x10019ae0
		int			(*ReleaseTexture)(void *pTexture);						// 0x70 0x10019bd0 (?)
		int			(*SetMasterTexture)(void *pTexture);						// 0x74 0x10019c10 (?)
		void*		(*CreateContext)(void *pParams);							// 0x78 0x10014710
		void		(*DeleteContext)(void *pContext);							// 0x7c 0x10014420
		void		(*Clear)(RECT *pRect, DWORD flags, DWORD color);						// 0x80 0x10011930
		int			(*Start3D)();											// 0x84 0x10014660
		int			(*End3D)();												// 0x88 0x100146a0
		int			(*IsIn3D)();												// 0x8c 0x100146e0
		int			(*StartOptimized2D)();									// 0x90 0x10015e10
		void		(*EndOptimized2D)();										// 0x94 0x10015ef0
		int			(*IsInOptimized2D)();										// 0x98 0x10015fb0
		int			(*RenderScene)(void *pContext);							// 0x9c 0x10011c50
		void		(*RenderCommand)(int argc, char **argv);					// 0xa0 0x10014530
		void*		(*GetHook)(char *pName);									// 0xa4 0x1000f7a0
		void		(*SwapBuffers)();										// 0xa8 0x10016a50
		DWORD		(*GetInfoFlags)();										// 0xac 0x10014650
		DWORD		(*GetScreenFormat)();										// 0xb0 0x10016a40 (?)
		void*		(*CreateSurface)(int width, int height);					// 0xb4 0x10016330
		void		(*DeleteSurface)(void *pSurface);							// 0xb8 0x10016460
		void		(*GetSurfaceInfo)(void *pSurface, DWORD *pWidth, DWORD *pHeight, int *pPitch);	// 0xbc 0x10016490
		void*		(*LockSurface)(void *pSurface);							// 0xc0 0x100164c0
		void		(*UnlockSurface)(void *pSurface);							// 0xc4 0x10016510
		int			(*OptimizeSurface)(void *pSurface, DWORD transparentColor);	// 0xc8 0x100159b0
		void		(*UnoptimizeSurface)(void *pSurface);						// 0xcc 0x10015930
		int			(*LockScreen)(int left, int top, int right, int bottom, void **pData, long *pPitch);	// 0xd0 0x10016530
		void		(*UnlockScreen)();										// 0xd4 0x100165d0
		void		(*BlitToScreen)(void *pParams);							// 0xd8 0x10016710
		void		(*MakeScreenShot)(char *pFilename);						// 0xdc 0x10016760
		void		(*ReadConsoleVariables)();								// 0xe0 0x100102f0

		// KISS: new (names ours).
		void		(*UnknownE4)(DWORD *pNumBackBuffers);						// 0xe4 d3d.ren 0x1002278e
		void		(*UnknownE8)();											// 0xe8 d3d.ren 0x1001a6b0
		void		(*UnknownEC)(void *p1, void *p2, void *p3);											// 0xec d3d.ren 0x10021c36
		void		(*SetShadowTexture)(void *pTexture);					// 0xf0 d3d.ren 0x100209f0
		void		(*SetSkyBoxTextures)(DWORD *pTextures);					// 0xf4 d3d.ren 0x10020a00 (six dwords)
		void		(*UnknownF8)(DBYTE val);								// 0xf8 d3d.ren 0x10020a20

		// Engine data after the slots.
		DWORD		m_DataFC;			// 0xfc
		DWORD		m_pEnvMap;			// 0x100 the environment map, a SharedTexture (consolecommands.cpp)
		DWORD		m_GlobalPans[10];	// 0x104 two GlobalPanInfo (clientde_impl.cpp RENDER_GLOBALPANS)
		DWORD		m_Data12C;			// 0x12c r_InitRenderStruct: 0
		DWORD		m_Data130;			// 0x130
	};

#endif  // __RENDERSTRUCT_H__
