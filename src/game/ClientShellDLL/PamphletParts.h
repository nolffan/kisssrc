// PamphletParts.h -- the parts of the menus that the pamphlet viewer uses.
//
// These classes belong to the menus: only what the viewer needs is here. The
// names are ours.

#ifndef __PAMPHLETPARTS_H__
#define __PAMPHLETPARTS_H__

#include "ClientGlobals.h"
#include "DisplayMgr.h"

// The mouse pointer of the menus. The size is 0xa4.
class MenuCursor
{
	public:

						MenuCursor();					// 0x20023df0
						~MenuCursor()	{Term();}		// 0x20023e60

		void			ForgetBackground();				// 0x20023e70: the screen is new
		void			Reset();						// 0x20023fa0: after a change of the screen mode
		bool			Init(DisplayMgr *pDisplay, char *pName, int nPictures);	// 0x20023fc0
		void			Term();							// 0x20024110
		void			RestoreBackground(HSURFACE hDest);	// 0x20024250
		void			Draw(HSURFACE hDest);			// 0x20024440
		void			Move(DDWORD nMaxX, DDWORD nMaxY);	// 0x20024590

		// The width of the picture that is in use.
		DDWORD			GetWidth()
		{
			if(m_nPicture < 0 || m_nPicture > 2)
				return 0;
			return m_nWidths[m_nPicture];
		}

		DisplayMgr		*m_pDisplay;			// +0x00
		float			m_fX;					// +0x04
		float			m_fY;					// +0x08
		HSURFACE		m_hPictures[2];			// +0x0c
		DDWORD			m_nWidths[2];			// +0x14
		DDWORD			m_nHeights[2];			// +0x1c
		int				m_nPicture;				// +0x24: the one that is in use
		int				m_Unknown28[30];
		bool			m_bHidden;				// +0xa0
};

// A button. The size is 0xf4.
class MenuControl
{
	public:

						MenuControl();					// 0x200221d0
		virtual			~MenuControl();					// 0x20022280

		virtual bool	InitCursor(ClientDE *pClientDE, DisplayMgr *pDisplay, MenuCursor *pCursor);	// 0x200222c0
		virtual bool	Init(ClientDE *pClientDE, class MenuMgr *pMenuMgr, DisplayMgr *pDisplay);	// 0x20022290
		virtual void	Draw(HSURFACE hDest);			// 0x200225c0: only if the picture must change
		virtual void	DrawPicture(HSURFACE hDest);		// 0x20022440
		virtual void	DrawClicked(HSURFACE hDest);	// 0x20022640
		virtual void	DrawNormal(HSURFACE hDest);		// 0x20022780
		virtual void	Load(char *pNormal, char *pHighlight, char *pCurrent);	// 0x200222f0
		virtual void	Term();							// 0x200223d0
		virtual void	OnMouseMove(DDWORD x, DDWORD y);	// 0x20022860
		virtual bool	IsInside(DDWORD x, DDWORD y);	// 0x200229b0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20022a70
		virtual void	Reset();						// 0x20022a80
		virtual void	OnClick(bool bSound);			// 0x20022ab0
		virtual void	SetHighlight(bool bHighlight, bool bSound);	// 0x20022b00
		virtual void	SetCurrent(bool bCurrent);		// 0x20022b60

		void			SetPos(DDWORD x, DDWORD y)
		{
			m_nX = x;
			m_nY = y;
		}

		// Each buffer needs the picture again.
		void			Redraw()			{m_nRedraw = m_pDisplay->m_nBuffers;}

		ClientDE		*m_pClientDE;			// +0x04
		class MenuMgr	*m_pMenuMgr;			// +0x08
		DisplayMgr		*m_pDisplay;			// +0x0c
		int				m_Unknown10[6];
		DDWORD			m_nX;					// +0x28
		DDWORD			m_nY;					// +0x2c
		DDWORD			m_nWidth;				// +0x30
		DDWORD			m_nHeight;				// +0x34
		int				m_nRedraw;				// +0x38: how many back buffers have the old picture
		int				m_Unknown3c[37];
		bool			m_bTransparent;			// +0xd0
		int				m_Unknownd4[8];
};

// A camera that turns around a point, in a part of the screen. The size is 0x3c.
class CRotatingCamera
{
	public:

						CRotatingCamera();				// 0x2002c160
						~CRotatingCamera();				// 0x2002c1a0

		virtual bool	InitPos(DVector *pPos, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);			// 0x2002c4d0
		virtual bool	InitObject(HLOCALOBJ hObject, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x2002c4a0
		virtual bool	IsMouseOver(MenuCursor *pCursor);	// 0x2002c550
		virtual DRESULT	Render(HLOCALOBJ *pObjects, int nObjects);	// 0x2002c500

		void			SetDistance(float fDist);		// 0x2002c650

		HLOCALOBJ		m_hCamera;				// +0x04
		float			m_fYaw;					// +0x08
		float			m_fPitch;				// +0x0c
		int				m_Unknown10[11];
};

// A camera that the player turns with the mouse. The size is 0x44.
class MouseCamera : public CRotatingCamera
{
	public:

						MouseCamera();					// 0x20023930
						~MouseCamera();					// 0x20023960

		void			Update();						// 0x20023970
		bool			OnKey(int nKey, MenuCursor *pCursor);	// 0x20023d30: true while a button is down

		bool			m_bRotate;				// +0x3c: the left button
		bool			m_bZoom;				// +0x3d: the right button
		bool			m_bPan;					// +0x3e: the middle button
		bool			m_bUsed;				// +0x3f
		float			m_fUsedTime;			// +0x40: the owner sets it
};

// How a light moves.
#define LIGHTMOVE_WITH		1		// with the object

// A light of a scene. The size is 0xb8.
class SceneLight
{
	public:

						SceneLight();					// 0x200106d0
						~SceneLight();					// 0x20010730

		virtual void	Create(int nUnknown);			// 0x20010740
		virtual void	Update(float fTime);			// 0x20010890
		virtual void	Term();							// 0x20010aa0

		void			SetColor(float r, float g, float b)
		{
			m_vColor.x = r;
			m_vColor.y = g;
			m_vColor.z = b;
			g_pClientDE->SetLightColor(m_hLight, r, g, b);
		}

		void			SetMove(int nMove, HLOCALOBJ hObject)
		{
			m_nMove = nMove;
			m_hObject = hObject;
		}

		void			SetRadius(float fRadius)	{g_pClientDE->SetLightRadius(m_hLight, fRadius);}

		int				m_Unknown04[12];
		DVector			m_vColor;				// +0x34
		int				m_nMove;				// +0x40: LIGHTMOVE_
		int				m_Unknown44[17];
		HLOCALOBJ		m_hLight;				// +0x88
		HLOCALOBJ		m_hObject;				// +0x8c
		int				m_Unknown90[10];
};

#endif  // __PAMPHLETPARTS_H__
