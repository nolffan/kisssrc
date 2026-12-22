//------------------------------------------------------------------
//
//	FILE	  : videomgr.h
//
//	PURPOSE	  : The video manager of the client (KISS: new; it replaces
//              the smk_ functions of LithTech 1.0).
//
//	NOTE	  : SmackVideoMgr and SmackVideoInst, and their functions
//              Init, InitScreen, InitTexture, BindToSurface,
//              UpdateOnScreen and UpdateTextureVideo, are from the
//              strings (client 0x1d45bd0 .. 0x1d45e30). The other names
//              are ours. The addresses are KISS client.exe addresses.
//
//------------------------------------------------------------------

#ifndef __VIDEOMGR_H__
#define __VIDEOMGR_H__

	#include "bdefs.h"
	#include "MultiLinkList.h"
	#include "reflist.h"

	class CClientMgr;
	class SharedTexture;
	class Surface;
	class CVideoInst;


	// A surface of the world that shows a video. 0x2c bytes. It keeps
	// the texture that the surface had before.
	class CVideoSurface
	{
	public:

						CVideoSurface(CVideoInst *pInst);	// 0x1d1a290
						~CVideoSurface();					// 0x1d1a2c0

		void			SetSurface(Surface *pSurface);		// 0x1d1a2e0
		void			SetTexture(SharedTexture *pTexture);	// 0x1d1a320

	public:

		Surface			*m_pSurface;		// +0x00
		ObjRef			m_SurfaceRef;		// +0x04
		SharedTexture	*m_pTexture;		// +0x10
		ObjRef			m_TextureRef;		// +0x14
		CMLLNode		m_Link;				// +0x20 in CVideoInst::m_Surfaces
	};

	typedef char __check_CVideoSurface[(sizeof(CVideoSurface) == 0x2c) ? 1 : -1];


	// A video. The base class. Vtable: 0x1d38274.
	class CVideoInst
	{
	public:

		virtual			~CVideoInst() {}

		virtual void	Release() {}
		virtual void	OnRenderInit() = 0;			// The renderer starts.
		virtual void	OnRenderTerm() = 0;			// The renderer stops.
		virtual DRESULT	Update() = 0;				// Draws the next frame into the texture.
		virtual DRESULT	DrawOnScreen() = 0;			// Draws the video on the screen.
		virtual DRESULT	GetVideoStatus() = 0;		// 0, or LT_FINISHED.
		virtual DRESULT	BindToSurface(Surface *pSurface) = 0;

		// The surface or the texture goes away.
		void			OnRemoveSurface(Surface *pSurface);			// 0x1d1acc0
		void			OnRemoveTexture(SharedTexture *pTexture);	// 0x1d1ad40

	public:

		CMLLNode		m_Link;				// +0x04 in CVideoMgr::m_Videos
		CMultiLinkList<CVideoSurface*>	m_Surfaces;	// +0x10
	};


	// The video manager. The base class.
	class CVideoMgr
	{
	public:

		virtual DRESULT	CreateScreenVideo(char *pFilename, DDWORD flags, CVideoInst **ppVideo) = 0;
		virtual DRESULT	CreateTextureVideo(char *pFilename, DDWORD flags, CVideoInst **ppVideo) = 0;
		virtual void	Update();					// 0x1d1a170
		virtual void	OnRenderInit();				// 0x1d1a1d0
		virtual void	OnRenderTerm();				// 0x1d1a200

	public:

		CMultiLinkList<CVideoInst*>	m_Videos;	// +0x04
	};


	// Makes the video manager with this name ("SMACKER"), or gives NULL.
	// 0x1d1b260.
	CVideoMgr*	CreateVideoMgr(CClientMgr *pClientMgr, char *pName);


#endif  // __VIDEOMGR_H__
