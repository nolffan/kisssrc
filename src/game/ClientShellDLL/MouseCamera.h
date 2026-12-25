// MouseCamera.h -- a camera that the player turns with the mouse.
//
// cshell.dll 0x20023930 to 0x20023df0. The names are ours.

#ifndef __MOUSECAMERA_H__
#define __MOUSECAMERA_H__

#include "RotatingCamera.h"

// The size is 0x44.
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

#endif  // __MOUSECAMERA_H__
