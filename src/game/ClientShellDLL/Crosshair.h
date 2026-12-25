// Crosshair.h -- the crosshair, and the object that it is on.
//
// cshell.dll 0x200e2d40 to 0x200e3fb0. The names are ours.

#ifndef __CROSSHAIR_H__
#define __CROSSHAIR_H__

#include "ClientGlobals.h"

#define NUM_CROSSHAIR_SETS	3		// none, default, triangle
#define NUM_CROSSHAIRS		8		// the pictures of a set

// A picture. The size is 0x14.
struct CrosshairPicture
{
	bool		Load();					// 0x200e30a0
	void		Unload();				// 0x200e3110

	char		*m_pName;				// +0x00
	HSURFACE	m_hSurface;				// +0x04
	DDWORD		m_nWidth;				// +0x08
	DDWORD		m_nHeight;				// +0x0c
	HDECOLOR	m_hTransparent;			// +0x10
};

// What the crosshair is on: the number of the picture in the set.
enum CrosshairTarget
{
	CROSSHAIR_NEUTRAL,
	CROSSHAIR_TARGET_NEAR,
	CROSSHAIR_TARGET_NEAR_CENTER,
	CROSSHAIR_TARGET_LOCKED,
	CROSSHAIR_TARGET_LOCKED_CENTER,
	CROSSHAIR_CLUE_NEAR,
	CROSSHAIR_CLUE_LOCKED,
	CROSSHAIR_TIMER
};

void	HideCrosshair();				// 0x200e2d60
void	ShowCrosshair();				// 0x200e2d70


// The size is 0x20c: the base class of DisplayMgr.
class Crosshair
{
	public:

					Crosshair();								// 0x200e2f60

		void		Draw();										// 0x200e2d80
		void		Init();										// 0x200e2fd0
		bool		LoadSet(int nSet);							// 0x200e3020
		void		UnloadSet(int nSet);						// 0x200e3070
		void		ReadVar();									// 0x200e3140
		void		SetTarget(int nTarget, HLOCALOBJ hObj);		// 0x200e31b0
		CrosshairPicture* GetPicture();							// 0x200e31d0

		// The size of the view at a distance.
		void		GetViewSize(float fDist, float *pWidth, float *pHeight);	// 0x200e3280
		void		FindTarget();								// 0x200e3390
		void		GetTargetPos(float *pX, float *pY);			// 0x200e3da0: on the screen

		CrosshairPicture m_Pictures[NUM_CROSSHAIR_SETS][NUM_CROSSHAIRS];	// +0x000
		int			m_nSet;					// +0x1e0
		HLOCALOBJ	m_hTraceObject;			// +0x1e4: "show_trace_obj"
		HLOCALOBJ	m_hTarget;				// +0x1e8
		int			m_nTarget;				// +0x1ec: CROSSHAIR_
		float		m_fTargetDist;			// +0x1f0
		float		m_fNextTime;			// +0x1f4
		HSURFACE	m_hScreen;				// +0x1f8
		DRect		m_rcScreen;				// +0x1fc
};

#endif  // __CROSSHAIR_H__
