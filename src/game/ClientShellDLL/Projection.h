// Projection.h -- from a position in the world to a position on the screen.
//
// cshell.dll 0x200e3fe0 to 0x200e4130. The names are ours.

#ifndef __PROJECTION_H__
#define __PROJECTION_H__

#include "ClientGlobals.h"
#include "Matrix.h"

// The size is 0x50.
class Projection
{
	public:

					Projection();						// 0x200e3fe0
					~Projection();						// 0x200e3ff0

		// False if the position is behind the camera. pView gets the position
		// from the camera.
		bool		Project(DVector *pPos, float *pX, float *pY, DVector *pView);	// 0x200e4000
		void		Init(DDWORD nWidth, DDWORD nHeight, int x, int y, float fFovX, float fFovY);	// 0x200e4070: the angles in degrees
		void		SetCamera(Rotation *pRot, DVector *pPos);						// 0x200e40f0

		Matrix		m_View;			// +0x00
		float		m_fScaleX;		// +0x40
		float		m_fScaleY;		// +0x44
		float		m_fCenterX;		// +0x48
		float		m_fCenterY;		// +0x4c
};

#endif  // __PROJECTION_H__
