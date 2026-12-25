// RotatingCamera.h -- a camera that turns around an object, in a part of the screen.
//
// cshell.dll 0x2002c160 to 0x2002c810. CRotatingCamera is in a string of the
// retail binary. The other names are ours.

#ifndef __ROTATINGCAMERA_H__
#define __ROTATINGCAMERA_H__

#include "ClientGlobals.h"

class MenuCursor;

// The size is 0x3c. The rectangle is for a screen of 640 x 480.
class CRotatingCamera
{
	public:

						CRotatingCamera();				// 0x2002c160
						~CRotatingCamera();				// 0x2002c1a0

		virtual bool	InitPos(DVector *pPos, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);			// 0x2002c4d0
		virtual bool	InitObject(HLOCALOBJ hObject, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x2002c4a0
		virtual bool	IsMouseOver(MenuCursor *pCursor);	// 0x2002c550
		virtual DRESULT	Render(HLOCALOBJ *pObjects, int nObjects);	// 0x2002c500

		bool			Init(HLOCALOBJ hObject, DVector *pPos, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x2002c1c0
		void			SetDistance(float fDist);		// 0x2002c650
		void			Rotate(float fPitch, float fYaw);	// 0x2002c770

		void			SetYaw(float fYaw)		{m_fYaw = fYaw;}
		void			SetPitch(float fPitch)	{m_fPitch = fPitch;}
		void			SetOffset(float x, float y, float z)
		{
			m_vOffset.x = x;
			m_vOffset.y = y;
			m_vOffset.z = z;
		}

		HLOCALOBJ		m_hCamera;				// +0x04
		float			m_fYaw;					// +0x08
		float			m_fPitch;				// +0x0c
		DVector			m_vOffset;				// +0x10
		DVector			m_vTarget;				// +0x1c: if there is no object
		HLOCALOBJ		m_hTarget;				// +0x28
		DDWORD			m_nWidth;				// +0x2c
		DDWORD			m_nHeight;				// +0x30
		DDWORD			m_nX;					// +0x34
		DDWORD			m_nY;					// +0x38
};

#endif  // __ROTATINGCAMERA_H__
