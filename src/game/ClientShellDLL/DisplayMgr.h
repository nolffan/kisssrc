// DisplayMgr.h -- the screen: the mode, the sizes and the main surface.
//
// cshell.dll 0x200e2720 to 0x200e2d40, and 0x200e3fb0. The names are ours.

#ifndef __DISPLAYMGR_H__
#define __DISPLAYMGR_H__

#include "Crosshair.h"

// The size is 0x588. The menus use coordinates for a screen of 640 x 480.
class DisplayMgr : public Crosshair
{
	public:

						DisplayMgr();									// 0x200e2720
		void			Reset();										// 0x200e2740

		// These give 0 for success.
		int				InitScreen();									// 0x200e2770: after each new mode
		void			SaveMode();										// 0x200e2800: in the settings
		int				Init(struct RMode_t *pMode, bool bSave);		// 0x200e28d0
		int				RestoreMode(int nReason);						// 0x200e29b0: the last mode
		void			SetModeFromSettings(int nReason);				// 0x200e2a20
		int				GetScreenRect(DRect *pRect);					// 0x200e2ad0

		void			ShowTitle(HLOCALOBJ hCamera);					// 0x200e2b50
		bool			Clear();										// 0x200e2c30
		void			Flip(DDWORD dwFlags);							// 0x200e2c60

		// From 640 x 480 to the size of the screen.
		void			ScalePos(DDWORD x, DDWORD y, int *pX, int *pY);	// 0x200e2cc0

		void			SetClearColor(float r, float g, float b);		// 0x200e3fb0: 0 to 1
		float			GetScaleX()		{return m_nWidth * (1.0f/640.0f);}
		float			GetScaleY()		{return m_nHeight * (1.0f/480.0f);}

		// Each buffer needs a clear.
		void			RequestClear()
		{
			m_bClear = true;
			m_nClears = m_nBuffers;
			m_nBuffer = 0;
			m_nLastBuffer = -1;
		}

		// The shell sets the mode after the frame.
		void SetNewMode(RMode *pMode, int nReason)
		{
			m_NewMode = *pMode;
			m_bNewMode = true;
			m_nReason = nReason;
		}

		DDWORD			m_nHeight;				// +0x20c
		DDWORD			m_nWidth;				// +0x210
		int				m_nClears;				// +0x214: the buffers that still need a clear
		bool			m_bClear;				// +0x218
		int				m_nBuffers;				// +0x21c
		int				m_nBuffer;				// +0x220
		int				m_nLastBuffer;			// +0x224: or -1
		bool			m_bAlwaysClear;			// +0x228
		RMode			m_OldMode;				// +0x22c
		bool			m_bHasOldMode;			// +0x3d0
		bool			m_bOldWindowed;			// +0x3d1
		bool			m_bWindowed;			// +0x3d2
		bool			m_bNewMode;				// +0x3d3: the shell must set m_NewMode
		int				m_nReason;				// +0x3d4: of the new mode
		RMode			m_NewMode;				// +0x3d8
		DVector			m_vClearColor;			// +0x57c
};

#endif  // __DISPLAYMGR_H__
