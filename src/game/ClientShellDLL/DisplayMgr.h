// DisplayMgr.h -- the screen: the mode, the sizes and the main surface.
//
// cshell.dll 0x200e2720 to 0x200e2f60. The names are ours.

#ifndef __DISPLAYMGR_H__
#define __DISPLAYMGR_H__

#include "ClientGlobals.h"

// The size is 0x588. The menus use coordinates for a screen of 640 x 480.
class DisplayMgr
{
	public:

						DisplayMgr();									// 0x200e2720
						~DisplayMgr();									// 0x200e2740

		int				Init(struct RMode_t *pMode, int p2);			// 0x200e28d0
		void			ShowTitle(HLOCALOBJ hCamera);					// 0x200e2b50
		void			Clear();										// 0x200e2c30
		void			Flip(DDWORD dwFlags);							// 0x200e2c60

		// From 640 x 480 to the size of the screen.
		void			ScalePos(DDWORD x, DDWORD y, int *pX, int *pY)	// 0x200e2cc0
		{
			float fScaleY = m_nHeight * (1.0f/480.0f);
			float fScaleX = m_nWidth * (1.0f/640.0f);
			*pX = (int)(x * fScaleX);
			*pY = (int)(y * fScaleY);
		}

		DBYTE			m_Unknown000[0x1e8];
		HLOCALOBJ		m_hAimObject;			// +0x1e8: the object that the player looks at
		int				m_nAimType;				// +0x1ec: 3 for an object that the weapons can aim at
		DBYTE			m_Unknown1f0[8];
		HSURFACE		m_hScreen;				// +0x1f8
		DBYTE			m_Unknown1fc[0x10];
		DDWORD			m_nHeight;				// +0x20c
		DDWORD			m_nWidth;				// +0x210
		DBYTE			m_Unknown214[0x374];
};

#endif  // __DISPLAYMGR_H__
