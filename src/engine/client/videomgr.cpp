//------------------------------------------------------------------
//
//	FILE	  : videomgr.cpp
//
//	PURPOSE	  : The video manager (videomgr.h) with its Smacker part.
//
//	CREATED	  : KISS client.exe 0x1d1a170..0x1d1b2b9. The file name is
//              ours. It sorts between timemgr.cpp and visit_pvs.cpp, as
//              the link order needs.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include <ddraw.h>
#include "clientmgr.h"
#include "videomgr.h"
#include "de_world.h"
#include "render.h"
#include "dtxmgr.h"
#include "engine_vars.h"


extern RenderStruct g_RenderStruct;			// render.cpp
extern void *g_pPaletteTable;				// render.cpp

// render.cpp (name ours).
void*	r_FindOrAddPalette(void *pPaletteTable, DDWORD *pKey, DDWORD *pColors);

#define SURF_TEXTURE(pSurface)	(*(SharedTexture**)&(pSurface)->m_Unknown_0x44)


// ------------------------------------------------------------------ //
// The parts of the Smacker SDK (smack.h) that the engine uses.
// ------------------------------------------------------------------ //

#define SMACKTRACKS			0xFE000L	// Play all the sound tracks.
#define SMACKYINTERLACE		0x100000L	// Interlace the output lines.

#define SMACKBUFFER555		0x80000000L
#define SMACKBUFFER565		0xC0000000L

struct Smack
{
	DDWORD		Version;				// +0x00
	DDWORD		Width;					// +0x04
	DDWORD		Height;					// +0x08
	DDWORD		Frames;					// +0x0c
	DBYTE		m_Unknown_0x10[0x5c];	// +0x10 not used here
	DBYTE		Palette[0x300];			// +0x6c
	DBYTE		m_Unknown_0x36c[8];		// +0x36c
	DDWORD		FrameNum;				// +0x374
};

typedef void	(__stdcall *SmackSoundUseMSSFn)(void *pDigDriver);
typedef Smack*	(__stdcall *SmackOpenFn)(char *pName, DDWORD flags, DDWORD extraBuf);
typedef void	(__stdcall *SmackCloseFn)(Smack *pSmack);
typedef DDWORD	(__stdcall *SmackWaitFn)(Smack *pSmack);
typedef void	(__stdcall *SmackToBufferFn)(Smack *pSmack, DDWORD left, DDWORD top,
	DDWORD pitch, DDWORD destHeight, void *pBuf, DDWORD flags);
typedef DDWORD	(__stdcall *SmackDoFrameFn)(Smack *pSmack);
typedef void	(__stdcall *SmackNextFrameFn)(Smack *pSmack);


class SmackVideoInst;

// The video manager for Smacker files. 0x38 bytes. Vtable: 0x1d38240.
class SmackVideoMgr : public CVideoMgr
{
public:

					SmackVideoMgr(CClientMgr *pClientMgr);	// 0x1d1a350
					~SmackVideoMgr();						// 0x1d1a390

	DRESULT			Init();									// 0x1d1a3c0
	DRESULT			CreateVideo(char *pFilename, DDWORD flags, CVideoInst **ppVideo, BOOL bTexture);	// 0x1d1a510

	virtual DRESULT	CreateScreenVideo(char *pFilename, DDWORD flags, CVideoInst **ppVideo);		// 0x1d1a640
	virtual DRESULT	CreateTextureVideo(char *pFilename, DDWORD flags, CVideoInst **ppVideo);	// 0x1d1a690

public:

	CClientMgr			*m_pClientMgr;		// +0x0c
	DDWORD				m_Unknown_0x10;		// +0x10 not known
	SmackSoundUseMSSFn	m_SmackSoundUseMSS;	// +0x14
	SmackOpenFn			m_SmackOpen;		// +0x18
	SmackCloseFn		m_SmackClose;		// +0x1c
	SmackWaitFn			m_SmackWait;		// +0x20
	SmackToBufferFn		m_SmackToBuffer;	// +0x24
	SmackDoFrameFn		m_SmackDoFrame;		// +0x28
	SmackNextFrameFn	m_SmackNextFrame;	// +0x2c
	HINSTANCE			m_hSmackDLL;		// +0x30
	BOOL				m_bSoundInited;		// +0x34
};

typedef char __check_SmackVideoMgr[(sizeof(SmackVideoMgr) == 0x38) ? 1 : -1];


// A Smacker video. 0x60 bytes. Vtable: 0x1d38254.
class SmackVideoInst : public CVideoInst
{
public:

					SmackVideoInst(SmackVideoMgr *pMgr);	// 0x1d1a6b0
	virtual			~SmackVideoInst();						// 0x1d1a7b0

	void			Term();									// 0x1d1a810
	DRESULT			Init(char *pFilename, DDWORD flags, BOOL bTexture);	// 0x1d1a8b0
	DRESULT			InitScreen();							// 0x1d1a940
	DRESULT			InitTexture();							// 0x1d1aaf0

	virtual void	Release();								// 0x1d1aea0
	virtual void	OnRenderInit();							// 0x1d1ac40
	virtual void	OnRenderTerm();							// 0x1d1ac70
	virtual DRESULT	Update();								// 0x1d1ad80
	virtual DRESULT	DrawOnScreen();							// 0x1d1ada0
	virtual DRESULT	GetVideoStatus();						// 0x1d1adc0
	virtual DRESULT	BindToSurface(Surface *pSurface);		// 0x1d1ade0

	BOOL			IsFinished();							// 0x1d1af20
	DRESULT			UpdateOnScreen();						// 0x1d1af50
	DRESULT			UpdateTextureVideo();					// 0x1d1b1a0

	// The surface or the texture goes away.
	void			OnRemoveSurface(Surface *pSurface);			// 0x1d1acc0
	void			OnRemoveTexture(SharedTexture *pTexture);	// 0x1d1ad40

public:

	// Not in CVideoInst: ~SmackVideoInst (0x1d1a7b0) clears it before it
	// sets the vtable of CVideoInst.
	CMultiLinkList<CVideoSurface*>	m_Surfaces;	// +0x10
	Smack			*m_pSmack;			// +0x18
	SmackVideoMgr	*m_pMgr;			// +0x1c
	LPDIRECTDRAWSURFACE4	m_pSurface;	// +0x20 the frame of a screen video
	TextureData		*m_pTextureData;	// +0x24 the frame of a texture video
	SharedTexture	m_Texture;			// +0x28
	DDWORD			m_Flags;			// +0x58 PLAYBACK_ flags
	BOOL			m_bTexture;			// +0x5c
};

typedef char __check_SmackVideoInst[(sizeof(SmackVideoInst) == 0x60) ? 1 : -1];


// ------------------------------------------------------------------ //
// CVideoMgr.
// ------------------------------------------------------------------ //

void CVideoMgr::Update()
{
	MPOS pos;
	CVideoInst *pVideo;
	int nActive;

	nActive = 0;
	for (pos=m_Videos.GetHeadPosition(); pos; )
	{
		pVideo = m_Videos.GetNext(pos);
		pVideo->Update();
		if (pVideo->GetVideoStatus() == DE_OK)
			nActive++;
	}

	if (g_CV_VideoDebug)
	{
		dsi_PrintToConsole("%d videos, %d active", m_Videos.GetSize(), nActive);
	}
}


void CVideoMgr::OnRenderInit()
{
	MPOS pos;

	for (pos=m_Videos.GetHeadPosition(); pos; )
		m_Videos.GetNext(pos)->OnRenderInit();
}


void CVideoMgr::OnRenderTerm()
{
	MPOS pos;

	for (pos=m_Videos.GetHeadPosition(); pos; )
		m_Videos.GetNext(pos)->OnRenderTerm();
}


// ------------------------------------------------------------------ //
// CVideoSurface.
// ------------------------------------------------------------------ //

// 0x1d1a230. The surface goes away.
static DRESULT VideoSurfaceRefFn(ObjRefList *pList, ObjRef *pRef, DDWORD a1, void *a2)
{
	SmackVideoInst *pInst = (SmackVideoInst*)pRef->m_pUser;
	Surface *pSurface = (Surface*)pList->m_pUser;

	if (a1 == 0)
	{
		*(DDWORD*)a2 = 0;
		pInst->OnRemoveSurface(pSurface);
	}

	return DE_OK;
}


// 0x1d1a260. The texture goes away.
static DRESULT VideoTextureRefFn(ObjRefList *pList, ObjRef *pRef, DDWORD a1, void *a2)
{
	SmackVideoInst *pInst = (SmackVideoInst*)pRef->m_pUser;
	SharedTexture *pTexture = (SharedTexture*)pList->m_pUser;

	if (a1 == 0)
	{
		*(DDWORD*)a2 = 0;
		pInst->OnRemoveTexture(pTexture);
	}

	return DE_OK;
}


static ObjRefType g_VideoSurfaceRefType = {VideoSurfaceRefFn, &g_FileObjRefType};	// 0x1d45bc0
static ObjRefType g_VideoTextureRefType = {VideoTextureRefFn, &g_FileObjRefType};	// 0x1d45bc8


CVideoSurface::CVideoSurface(CVideoInst *pInst)
{
	m_SurfaceRef.m_pType = &g_VideoSurfaceRefType;
	m_SurfaceRef.m_pUser = pInst;
	m_TextureRef.m_pType = &g_VideoTextureRefType;
	m_TextureRef.m_pUser = pInst;
	m_pSurface = DNULL;
	m_pTexture = DNULL;
}


CVideoSurface::~CVideoSurface()
{
	if (m_pSurface)
		m_pSurface->m_Refs.Remove(&m_SurfaceRef);

	SetTexture(DNULL);
}


void CVideoSurface::SetSurface(Surface *pSurface)
{
	if (m_pSurface)
		m_pSurface->m_Refs.Remove(&m_SurfaceRef);

	m_pSurface = pSurface;
	if (m_pSurface)
		AddObjRef(&m_pSurface->m_Refs, &m_SurfaceRef);
}


void CVideoSurface::SetTexture(SharedTexture *pTexture)
{
	if (m_pTexture)
		m_pTexture->m_ObjectRefs.Remove(&m_TextureRef);

	m_pTexture = pTexture;
	if (m_pTexture)
		AddObjRef(&m_pTexture->m_ObjectRefs, &m_TextureRef);
}


// ------------------------------------------------------------------ //
// SmackVideoMgr.
// ------------------------------------------------------------------ //

SmackVideoMgr::SmackVideoMgr(CClientMgr *pClientMgr)
{
	m_pClientMgr = pClientMgr;
	m_SmackSoundUseMSS = DNULL;
	m_SmackOpen = DNULL;
	m_SmackClose = DNULL;
	m_SmackWait = DNULL;
	m_SmackToBuffer = DNULL;
	m_SmackDoFrame = DNULL;
	m_SmackNextFrame = DNULL;
	m_hSmackDLL = DNULL;
	m_bSoundInited = FALSE;
}


SmackVideoMgr::~SmackVideoMgr()
{
	if (m_hSmackDLL)
	{
		FreeLibrary(m_hSmackDLL);
		m_hSmackDLL = DNULL;
	}
}


DRESULT SmackVideoMgr::Init()
{
	m_hSmackDLL = LoadLibrary("smackw32.dll");
	if (!m_hSmackDLL)
	{
		dsi_PrintToConsole("Unable to find smackw32.dll, video playback disabled.");
		RETURN_ERROR(1, SmackVideoMgr::Init, LT_MISSINGFILE);
	}

	m_SmackSoundUseMSS = (SmackSoundUseMSSFn)GetProcAddress(m_hSmackDLL, "_SmackSoundUseMSS@4");
	m_SmackOpen = (SmackOpenFn)GetProcAddress(m_hSmackDLL, "_SmackOpen@12");
	m_SmackClose = (SmackCloseFn)GetProcAddress(m_hSmackDLL, "_SmackClose@4");
	m_SmackWait = (SmackWaitFn)GetProcAddress(m_hSmackDLL, "_SmackWait@4");
	m_SmackToBuffer = (SmackToBufferFn)GetProcAddress(m_hSmackDLL, "_SmackToBuffer@28");
	m_SmackDoFrame = (SmackDoFrameFn)GetProcAddress(m_hSmackDLL, "_SmackDoFrame@4");
	m_SmackNextFrame = (SmackNextFrameFn)GetProcAddress(m_hSmackDLL, "_SmackNextFrame@4");

	if (!m_SmackSoundUseMSS || !m_SmackOpen || !m_SmackClose || !m_SmackWait ||
		!m_SmackToBuffer || !m_SmackDoFrame || !m_SmackNextFrame)
	{
		dsi_PrintToConsole("Invalid smackw32.dll, video playback disabled.");
		FreeLibrary(m_hSmackDLL);
		m_hSmackDLL = DNULL;
		RETURN_ERROR(1, SmackVideoMgr::Init, LT_NOTINITIALIZED);
	}

	return DE_OK;
}


DRESULT SmackVideoMgr::CreateVideo(char *pFilename, DDWORD flags, CVideoInst **ppVideo, BOOL bTexture)
{
	SmackVideoInst *pVideo;
	DRESULT dResult;

	*ppVideo = DNULL;

	pVideo = new SmackVideoInst(this);
	if (!pVideo)
	{
		RETURN_ERROR(1, SmackVideoMgr, DE_OUTOFMEMORY);
	}

	dResult = pVideo->Init(pFilename, flags, bTexture);
	if (dResult != DE_OK)
	{
		pVideo->Release();
		return dResult;
	}

	if (!bTexture)
		dResult = pVideo->InitScreen();
	else
		dResult = pVideo->InitTexture();

	if (dResult != DE_OK)
	{
		pVideo->Release();
		return dResult;
	}

	m_Videos.AddTail(pVideo, &pVideo->m_Link);
	*ppVideo = pVideo;
	return DE_OK;
}


DRESULT SmackVideoMgr::CreateScreenVideo(char *pFilename, DDWORD flags, CVideoInst **ppVideo)
{
	if (!m_bSoundInited)
	{
		m_SmackSoundUseMSS(GetSoundMgr()->m_bValid ? GetSoundMgr()->m_hDigDriver : 0);
		m_bSoundInited = TRUE;
	}

	return CreateVideo(pFilename, flags, ppVideo, FALSE);
}


DRESULT SmackVideoMgr::CreateTextureVideo(char *pFilename, DDWORD flags, CVideoInst **ppVideo)
{
	return CreateVideo(pFilename, flags, ppVideo, TRUE);
}


// ------------------------------------------------------------------ //
// SmackVideoInst.
// ------------------------------------------------------------------ //

SmackVideoInst::SmackVideoInst(SmackVideoMgr *pMgr)
{
	m_pMgr = pMgr;
	m_pSmack = DNULL;
	m_pSurface = DNULL;
	m_pTextureData = DNULL;
}


SmackVideoInst::~SmackVideoInst()
{
	Term();
}


void SmackVideoInst::Term()
{
	MPOS pos;
	CVideoSurface *pSurface;

	OnRenderTerm();

	if (m_pSmack)
	{
		m_pMgr->m_SmackClose(m_pSmack);
		m_pSmack = DNULL;
	}

	if (m_pTextureData)
	{
		dtx_Destroy(m_pTextureData);
		m_pTextureData = DNULL;
	}

	// Give the surfaces their old textures.
	for (pos=m_Surfaces.GetHeadPosition(); pos; )
	{
		pSurface = m_Surfaces.GetNext(pos);
		if (pSurface->m_pSurface)
			SURF_TEXTURE(pSurface->m_pSurface) = pSurface->m_pTexture;
	}

	MDeleteAndRemoveElements(m_Surfaces);
}


DRESULT SmackVideoInst::Init(char *pFilename, DDWORD flags, BOOL bTexture)
{
	DDWORD openFlags;

	openFlags = bTexture ? 0 : SMACKTRACKS;
	if (flags & PLAYBACK_YINTERLACE)
		openFlags |= SMACKYINTERLACE;

	m_pSmack = m_pMgr->m_SmackOpen(pFilename, openFlags, (DDWORD)-1);
	if (!m_pSmack)
	{
		RETURN_ERROR_PARAM(1, SmackVideoInst::Init, DE_MISSINGFILE, "SmackOpen failed");
	}

	m_bTexture = bTexture;
	m_Flags = flags;
	return DE_OK;
}


DRESULT SmackVideoInst::InitScreen()
{
	LPDIRECTDRAW4 pDirectDraw;
	DDSURFACEDESC2 ddsd;
	DDBLTFX fx;

	OnRenderTerm();

	if (!m_pSmack || !g_RenderStruct.m_bInitted ||
		!(pDirectDraw = (LPDIRECTDRAW4)g_RenderStruct.GetHook("LPDIRECTDRAW")))
	{
		RETURN_ERROR(1, SmackVideoInst::InitScreen, LT_NOTINITIALIZED);
	}

	memset(&ddsd, 0, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	if (pDirectDraw->GetDisplayMode(&ddsd) != DD_OK)
	{
		RETURN_ERROR_PARAM(1, SmackVideoInst::InitScreen, LT_ERROR, "IDirectDraw::GetDisplayMode failed");
	}

	ddsd.dwWidth = m_pSmack->Width;
	ddsd.dwHeight = m_pSmack->Height;
	ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
	ddsd.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY;
	if (pDirectDraw->CreateSurface(&ddsd, &m_pSurface, NULL) != DD_OK)
	{
		m_pSurface = DNULL;
		RETURN_ERROR_PARAM(1, SmackVideoInst::InitScreen, LT_ERROR, "IDirectDraw::CreateSurface failed");
	}

	LPDIRECTDRAWSURFACE4 pSurface = m_pSurface;
	memset(&fx, 0, sizeof(fx));
	fx.dwSize = sizeof(fx);
	pSurface->Blt(NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_DDFX, &fx);
	return DE_OK;
}


DRESULT SmackVideoInst::InitTexture()
{
	DBYTE colors[256][4];
	DDWORD key[2];
	int i;

	OnRenderTerm();

	if (!m_pSmack)
	{
		RETURN_ERROR(1, SmackVideoInst::InitTexture, LT_NOTINITIALIZED);
	}

	m_pTextureData = dtx_Alloc(m_pSmack->Width, m_pSmack->Height, FALSE, 1, DNULL, DNULL, DNULL);
	if (!m_pTextureData)
	{
		RETURN_ERROR(1, SmackVideoInst::InitTexture, DE_OUTOFMEMORY);
	}

	// RETAIL BUG: colors[i][0] is not set.
	for (i=0; i < 256; i++)
	{
		colors[i][1] = m_pSmack->Palette[i*3+0];
		colors[i][2] = m_pSmack->Palette[i*3+1];
		colors[i][3] = m_pSmack->Palette[i*3+2];
	}

	dtx_MakePaletteKey((DDWORD*)colors, key);
	m_pTextureData->m_pPalette = r_FindOrAddPalette(g_pPaletteTable, key, (DDWORD*)colors);
	m_pTextureData->m_Unknown_0xc4 |= 2;
	m_pTextureData->m_Header.m_IFlags |= DTX_NOSYSCACHE;
	m_Texture.m_pEngineData = m_pTextureData;

	r_BindTexture(&m_Texture, TRUE);
	return DE_OK;
}


void SmackVideoInst::OnRenderInit()
{
	if (!m_bTexture)
	{
		if (InitScreen() != DE_OK)
			Term();
	}
	else
	{
		if (InitTexture() != DE_OK)
			Term();
	}
}


void SmackVideoInst::OnRenderTerm()
{
	if (m_pSurface)
	{
		m_pSurface->Release();
		m_pSurface = DNULL;
	}

	if (m_pTextureData)
	{
		r_UnbindTexture(&m_Texture);
		m_Texture.m_pEngineData = DNULL;
		dtx_Destroy(m_pTextureData);
		m_pTextureData = DNULL;
	}
}


void SmackVideoInst::OnRemoveSurface(Surface *pSurface)
{
	MPOS pos, curPos;
	CVideoSurface *pCur;

	for (pos=m_Surfaces.GetHeadPosition(); pos; )
	{
		curPos = pos;
		pCur = m_Surfaces.GetNext(pos);
		if (pCur->m_pSurface == pSurface)
		{
			m_Surfaces.RemoveAt(&pCur->m_Link);
			delete pCur;
		}
	}
}


void SmackVideoInst::OnRemoveTexture(SharedTexture *pTexture)
{
	MPOS pos;
	CVideoSurface *pCur;

	for (pos=m_Surfaces.GetHeadPosition(); pos; )
	{
		pCur = m_Surfaces.GetNext(pos);
		if (pCur->m_pTexture == pTexture)
			pCur->SetTexture(DNULL);
	}
}


DRESULT SmackVideoInst::Update()
{
	if (m_pSmack && m_bTexture == TRUE)
		return UpdateTextureVideo();

	return LT_FINISHED;
}


DRESULT SmackVideoInst::DrawOnScreen()
{
	if (m_pSmack && m_pSurface)
		return UpdateOnScreen();

	return LT_FINISHED;
}


DRESULT SmackVideoInst::GetVideoStatus()
{
	if (m_pSmack)
		return IsFinished() ? LT_FINISHED : DE_OK;

	return LT_FINISHED;
}


DRESULT SmackVideoInst::BindToSurface(Surface *pSurface)
{
	CVideoSurface *pNew;

	pNew = new CVideoSurface(this);
	if (pNew)
	{
		pNew->SetSurface(pSurface);
		pNew->SetTexture(SURF_TEXTURE(pSurface));
		SURF_TEXTURE(pSurface) = &m_Texture;
		m_Surfaces.AddTail(pNew, &pNew->m_Link);
		return DE_OK;
	}

	RETURN_ERROR(1, SmackVideoInst::BindToSurface, DE_OUTOFMEMORY);
}


void SmackVideoInst::Release()
{
	MPOS pos;

	if (m_pMgr->m_Videos.FindElement(this, &pos) != BAD_INDEX)
		m_pMgr->m_Videos.RemoveAt(&m_Link);

	delete this;
}


BOOL SmackVideoInst::IsFinished()
{
	if (m_pSmack)
		return m_pSmack->FrameNum == m_pSmack->Frames - 1;

	return TRUE;
}


DRESULT SmackVideoInst::UpdateOnScreen()
{
	LPDIRECTDRAWSURFACE4 pBackBuffer;
	DDWORD waitResult;
	DDSURFACEDESC2 ddsd;
	RECT srcRect, destRect;
	int left, top;

	pBackBuffer = (LPDIRECTDRAWSURFACE4)g_RenderStruct.GetHook("BACKBUFFER");
	if (!pBackBuffer)
	{
		RETURN_ERROR_PARAM(2, SmackVideoInst::UpdateOnScreen, LT_NOTINITIALIZED, "GetHook(BACKBUFFER) failed");
	}

	if (IsFinished())
		return DE_OK;

	waitResult = m_pMgr->m_SmackWait(m_pSmack);
	if (!waitResult)
	{
		ddsd.dwSize = sizeof(ddsd);
		if (m_pSurface->Lock(NULL, &ddsd, DDLOCK_WRITEONLY, NULL) == DD_OK)
		{
			m_pMgr->m_SmackToBuffer(m_pSmack, 0, 0, ddsd.lPitch, m_pSmack->Height, ddsd.lpSurface,
				g_RenderStruct.GetScreenFormat() ? SMACKBUFFER555 : SMACKBUFFER565);
			m_pMgr->m_SmackDoFrame(m_pSmack);
			m_pSurface->Unlock(NULL);
		}
	}

	if (m_Flags & PLAYBACK_FULLSCREEN)
	{
		srcRect.left = srcRect.top = 0;
		srcRect.right = m_pSmack->Width;
		srcRect.bottom = m_pSmack->Height;

		destRect.left = destRect.top = 0;
		destRect.right = g_RenderStruct.m_Width;
		destRect.bottom = g_RenderStruct.m_Height;

		pBackBuffer->Blt(&destRect, m_pSurface, &srcRect, 0, NULL);
	}
	else
	{
		srcRect.left = srcRect.top = 0;
		srcRect.right = m_pSmack->Width;
		srcRect.bottom = m_pSmack->Height;

		destRect.left = (g_RenderStruct.m_Width - m_pSmack->Width) >> 1;
		destRect.top = (g_RenderStruct.m_Height - m_pSmack->Height) >> 1;

		// Clip the video to the screen.
		if (destRect.left < 0)
		{
			srcRect.left -= destRect.left;
			srcRect.right -= destRect.left;
			destRect.left = 0;
		}

		if (destRect.top < 0)
		{
			srcRect.top -= destRect.top;
			srcRect.bottom -= destRect.top;
			destRect.top = 0;
		}

		destRect.right = destRect.left + (srcRect.right - srcRect.left);
		if (destRect.right > (int)g_RenderStruct.m_Width)
		{
			srcRect.right += g_RenderStruct.m_Width - destRect.right;
			destRect.right = g_RenderStruct.m_Width;
		}

		destRect.bottom = destRect.top + (srcRect.bottom - srcRect.top);
		if (destRect.bottom > (int)g_RenderStruct.m_Height)
		{
			srcRect.bottom += g_RenderStruct.m_Height - destRect.bottom;
			destRect.bottom = g_RenderStruct.m_Height;
		}

		pBackBuffer->BltFast(destRect.left, destRect.top, m_pSurface, &srcRect, DDBLTFAST_NOCOLORKEY);
	}

	if (!waitResult)
	{
		if (!IsFinished())
			m_pMgr->m_SmackNextFrame(m_pSmack);
	}

	return DE_OK;
}


DRESULT SmackVideoInst::UpdateTextureVideo()
{
	if (!m_pSmack || !m_pTextureData)
	{
		RETURN_ERROR(1, SmackVideoInst::UpdateTextureVideo, LT_FINISHED);
	}

	if (IsFinished())
		return DE_OK;

	if (!m_pMgr->m_SmackWait(m_pSmack))
	{
		m_pMgr->m_SmackToBuffer(m_pSmack, 0, 0, m_pTextureData->m_Mips[0].m_Pitch, m_pSmack->Height,
			m_pTextureData->m_Mips[0].m_Data, 0);
		m_pMgr->m_SmackDoFrame(m_pSmack);
		r_BindTexture(&m_Texture, TRUE);

		if (!IsFinished())
			m_pMgr->m_SmackNextFrame(m_pSmack);
	}

	return DE_OK;
}


CVideoMgr* CreateVideoMgr(CClientMgr *pClientMgr, char *pName)
{
	SmackVideoMgr *pMgr;

	if (stricmp(pName, "SMACKER") == 0)
	{
		pMgr = new SmackVideoMgr(pClientMgr);
		if (pMgr)
		{
			if (pMgr->Init() == DE_OK)
				return pMgr;

			delete pMgr;
		}
	}

	return DNULL;
}
