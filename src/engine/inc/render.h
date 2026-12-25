//------------------------------------------------------------------
//
//	FILE	  : render.h
//
//	PURPOSE	  : The engine side of the interface between Client.exe
//              and a render DLL: RenderStruct as Client.exe sees it
//              (g_RenderStruct, render.cpp).
//
//	NOTE	  : Ours. d3d.ren has its own copy (d3d/render.h,
//              soft/render.h). The engine copy is different in
//              two places, from the Client.exe code:
//              - The struct has a size check.
//              - IsIn3D, OptimizeSurface and LockScreen return a byte.
//              The engine files include this header, not the copy of
//              a render DLL.
//
//------------------------------------------------------------------

#ifndef __RENDER_H__
#define __RENDER_H__


	#include <windows.h>
	#include "basedefs_de.h"
	#include "reflist.h"


	// RenderStruct::m_ObjectChanges (names ours): what the client did
	// since the last frame.
	#define OBJECTS_ADDED		(1<<0)
	#define OBJECTS_REMOVED		(1<<1)

	// The argument of Init (0x1a8 bytes). Client.exe gives the mode that
	// the user selected and the main window. There is no version field.
	struct RenderStructInit
	{
		RMode		m_Mode;			// 0x000 (0x1a4 bytes)
		HWND		m_hWnd;			// 0x1a4
	};


	// A console variable of the engine (Client.exe gives the handle only).
	typedef void* HRENDERVAR;


	class LTObject;
	class Attachment;

	struct RenderStruct
	{
		// Engine functions (Client.exe fills them at 0x44218c).

		// Client.exe 0x441970: the object of an attachment (the renderer calls
		// it for each attachment of a model). Shogo has another function here.
		LTObject*	(*ProcessAttachment)(LTObject *pParent, Attachment *pAttachment);	// 0x00 (d3d.ren 0x10036888)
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
		DBOOL			(*ReleaseTexture)(void *pTexture);						// 0x70 0x10019bd0 (?)
		DBOOL			(*SetMasterTexture)(void *pTexture);						// 0x74 0x10019c10 (?)
		void*		(*CreateContext)(void *pParams);							// 0x78 0x10014710
		void		(*DeleteContext)(void *pContext);							// 0x7c 0x10014420
		void		(*Clear)(RECT *pRect, DWORD flags, DVector *pColor);					// 0x80 0x10011930
		DBOOL			(*Start3D)();											// 0x84 0x10014660
		DBOOL			(*End3D)();												// 0x88 0x100146a0
		// Returns a byte (Client 0x407676: test al,al).
		DBOOL		(*IsIn3D)();												// 0x8c 0x100146e0
		DBOOL			(*StartOptimized2D)();									// 0x90 0x10015e10
		void		(*EndOptimized2D)();										// 0x94 0x10015ef0
		DBOOL			(*IsInOptimized2D)();										// 0x98 0x10015fb0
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
		// Returns a byte (Client 0x40b97a: neg al).
		DBOOL		(*OptimizeSurface)(void *pSurface, DWORD transparentColor);	// 0xc8 0x100159b0
		void		(*UnoptimizeSurface)(void *pSurface);						// 0xcc 0x10015930
		// Returns a byte (Client 0x40ae8b, 0x463e4c: test al,al).
		DBOOL		(*LockScreen)(int left, int top, int right, int bottom, void **pData, long *pPitch);	// 0xd0 0x10016530
		void		(*UnlockScreen)();										// 0xd4 0x100165d0
		void		(*BlitToScreen)(void *pParams);							// 0xd8 0x10016710
		void		(*MakeScreenShot)(char *pFilename);						// 0xdc 0x10016760
		void		(*ReadConsoleVariables)();								// 0xe0 0x100102f0

		// KISS: new (names ours).
		void		(*UnknownE4)(DWORD *pNumBackBuffers);						// 0xe4 d3d.ren 0x1002278e
		void		(*UnknownE8)();											// 0xe8 d3d.ren 0x1001a6b0
		void		(*UnknownEC)(void *p1, void *p2, void *p3);			// 0xec d3d.ren 0x10021c36: writes the screen to a PCX file (name, width, height)
		void		(*SetShadowTexture)(void *pTexture);					// 0xf0 d3d.ren 0x100209f0
		void		(*SetSkyBoxTextures)(DWORD *pTextures);					// 0xf4 d3d.ren 0x10020a00 (six dwords)
		void		(*UnknownF8)(DBYTE val);								// 0xf8 d3d.ren 0x10020a20

		// Engine data after the slots.
		DWORD		m_DataFC;			// 0xfc
		DWORD		m_pEnvMap;			// 0x100 the environment map, a SharedTexture (consolecommands.cpp)
		DWORD		m_GlobalPans[10];	// 0x104 two GlobalPanInfo (clientde_impl.cpp RENDER_GLOBALPANS)
		DWORD		m_ObjectChanges;	// 0x12c KISS: OBJECTS_ flags, 0 after each frame (client 0x1cb4bb1, 0x1cb4c5d, 0x1cb49e7). Name ours.
		DWORD		m_Data130;			// 0x130
	};

	// Client.exe clears 0x4d dwords (KISS client 0x1cf31e7), and g_hRenderDLL
	// (Client 0x48c1e0) follows g_RenderStruct (Client 0x48c0d8).
	typedef char __check_RenderStruct[(sizeof(RenderStruct) == 0x134) ? 1 : -1];


	// ---------------------------------------------------------------- //
	// render.cpp (the 3.x names where 3.x has the function).
	// ---------------------------------------------------------------- //

	class CClientMgr;
	class LTObject;
	class Attachment;
	struct TextureData;		// dtxmgr.h
	struct FileData;		// the record of a file of the client file manager


	struct ClientFileIdent;		// client/soundmgr.h

	// A texture that the engine shares between its users (the 3.x
	// name). KISS: 0x30 bytes (1.0: 0x24), from the bank at
	// CClientMgr+0xce4. The constructor is inline (KISS client
	// 0x1ca5b50, the Allocate of the bank).
	class SharedTexture
	{
	public:

		SharedTexture()
		{
			m_Flags = 0;
			m_pEngineData = DNULL;
			m_pRenderData = DNULL;
			m_Link.m_pData = this;
			m_pDetailTexture = DNULL;
			m_Unknown_0x24[0] = m_Unknown_0x24[1] = 0;
			m_pFile = DNULL;
			m_ObjectRefs.Init(this);
		}

		ObjRefList		m_ObjectRefs;		// +0x00
		DDWORD			m_Flags;			// +0x08 ST_ flags (KISS client 0x1ca52c8)
		TextureData		*m_pEngineData;		// +0x0c the system memory copy (KISS client 0x1cf2a13)
		struct RTexture	*m_pRenderData;		// +0x10 the renderer's texture (KISS client 0x1ca5161)
		DLink			m_Link;				// +0x14 in CClientMgr::m_SharedTextures
		SharedTexture	*m_pDetailTexture;	// +0x20 KISS: from "DetailTex" in the DTX file (client 0x1cf2a73)
		union {
		DDWORD			m_Unknown_0x24[2];	// +0x24
		// d3d.ren: the group of the texture in each pass (names ours).
		struct {
		struct PolyGroup	*m_pGroup;			// +0x24 the texture pass
		struct GouraudGroup	*m_pGouraudGroup;	// +0x28 the gouraud pass
		};
		};
		ClientFileIdent	*m_pFile;			// +0x2c (KISS client 0x1ca5157)
	};

	typedef char __check_SharedTexture[(sizeof(SharedTexture) == 0x30) ? 1 : -1];

	// SharedTexture::m_Flags.
	#define ST_TAGGED			1


	// The system memory cache of the texture data (the 3.x name).
	struct SysCache
	{
		DDWORD			m_MaxMem;			// +0x00 (Client 0x442908)
		DDWORD			m_CurMem;			// +0x04
		DList			m_List;				// +0x08 most recently used first
	};

	// Client 0x48bf18.
	extern SysCache g_SysCache;

	// The render struct of the engine. Client 0x48c0d8.
	extern RenderStruct g_RenderStruct;

	// Clears the render struct and sets the engine functions (all of
	// it when bFullClear is TRUE). Client 0x442170.
	void		r_InitRenderStruct(BOOL bFullClear);

	// Loads the render DLL of the mode and starts it. Client 0x442510.
	DRESULT		r_InitRender(CClientMgr *pClientMgr, RMode *pMode);

	// Stops the render DLL. surfaceHandling: 0, 1 or 2 (what happens
	// to the surfaces of the client). Client 0x442910.
	DRESULT		r_TermRender(CClientMgr *pClientMgr, int surfaceHandling);

	// Client 0x442a40, 0x442a60.
	// bChanged: the data of the texture changed (KISS: new; a video
	// gives TRUE).
	void		r_BindTexture(SharedTexture *pTexture, BOOL bChanged);
	DRESULT		r_LoadSystemTexture(SharedTexture *pTexture, TextureData **ppData, BOOL bBind, BOOL bUnknown);
	void		r_UnbindTexture(SharedTexture *pTexture);

	// Moves and turns the child of an attachment to its parent.
	// Client 0x441970.
	LTObject*	r_ProcessAttachment(LTObject *pParent, Attachment *pAttachment);


#endif  // __RENDER_H__
