// HudView.h -- the fonts of the HUD, and a camera that shows models in a part of the screen.
//
// cshell.dll 0x200a7170 to 0x200a7a60. The names are ours.

#ifndef __HUDVIEW_H__
#define __HUDVIEW_H__

#include "BitmapFont.h"
#include "ClientObject.h"
#include "HudDecls.h"

class DisplayMgr;

#define MAX_HUDFONTS		10
#define MAX_VIEW_OBJECTS	20

// The size is 0x3460.
class HudFonts
{
	public:

						HudFonts();								// 0x200a7170
						// The destructor of the compiler is at 0x200a71a0.

		void			SetDisplay(DisplayMgr *pDisplay);		// 0x200a71c0
		int				Load(char *pName);						// 0x200a71d0: the number of the font, or -1
		void			Remove(char *pName);					// 0x200a72b0
		void			RemoveAll();							// 0x200a7300

		DisplayMgr		*m_pDisplay;			// +0x00
		int				m_nFonts;				// +0x04
		BitmapFont		m_Fonts[MAX_HUDFONTS];	// +0x08
};

extern HudFonts	g_HudFonts;			// 0x201c1398

// The size is 0xd0.
class HudView
{
	public:

						HudView();								// 0x200a7330
						~HudView();								// 0x200a7370

		// Starts a frame. The angle is in radians.
		void			Start(DRect rect, float fFovX, bool bLight);	// 0x200a7390
		void			AddObject(ObjectRef object, bool bShow);	// 0x200a7460: bShow = make it visible
		void			UpdateLight(float fTime);				// 0x200a74b0
		void			Draw();									// 0x200a74d0
		void			HideObjects();							// 0x200a7510
		void			SetFOV(float fFovX, int nWidth, int nHeight);	// 0x200a7560
		// The size of a point of the screen at a distance.
		void			GetPointSize(float fDist, float *pX, float *pY);	// 0x200a75a0
		bool			CreateCamera();							// 0x200a7610
		bool			CreateLight();							// 0x200a7730
		void			DeleteCamera();							// 0x200a7840
		void			DeleteLight();							// 0x200a7890
		void			UpdateScale();							// 0x200a78d0
		void			UpdateMatrix();							// 0x200a7940
		// From the world to the screen. False if the position is behind the camera.
		bool			Project(DVector vPos, float *pX, float *pY, DVector *pView);	// 0x200a79d0

		DisplayMgr		*m_pDisplay;			// +0x00
		ObjectRef		m_hCamera;				// +0x04
		SceneLight		*m_pLight;				// +0x08
		int				m_nObjects;				// +0x0c
		HLOCALOBJ		m_hObjects[MAX_VIEW_OBJECTS];	// +0x10
		DRect			m_Rect;					// +0x60
		int				m_nWidth;				// +0x70
		int				m_nHeight;				// +0x74
		float			m_fFovX;				// +0x78
		float			m_fFovY;				// +0x7c
		Matrix			m_Matrix;				// +0x80
		float			m_fScaleX;				// +0xc0
		float			m_fScaleY;				// +0xc4
		float			m_fCenterX;				// +0xc8
		float			m_fCenterY;				// +0xcc
};

#endif  // __HUDVIEW_H__
