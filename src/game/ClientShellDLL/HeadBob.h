// HeadBob.h -- the movement of the camera when the player walks.
//
// cshell.dll 0x200c56e0 to 0x200c58e0 and 0x200d3780 to 0x200d3990. The names are ours.

#ifndef __HEADBOB_H__
#define __HEADBOB_H__

#include "ClientGlobals.h"

// How much a crouch lowers the eyes. The size is 0x10.
class EyeDrop
{
	public:

		enum State {UP, RISES, FALLS, DOWN};

					EyeDrop();								// 0x200c5700
		void		Init(float fTime, float fHeight);		// 0x200c5720
		void		Update(float fTime, DVector *pOffset);	// 0x200c5730
		void		Start();								// 0x200c57c0
		void		Stop();									// 0x200c5800
		void		Save(HMESSAGEWRITE hWrite);				// 0x200c5830
		void		Load(HMESSAGEREAD hRead);				// 0x200c5890

		float		m_fMoveTime;	// +0x00
		float		m_fHeight;		// +0x04
		float		m_fTime;		// +0x08
		int			m_nState;		// +0x0c
};

extern EyeDrop	g_EyeDrop;			// 0x201c8898

// The angles are numbers of items of g_TrigTable. The size is 0x3c.
class HeadBob
{
	public:

					HeadBob();						// 0x200d3780
		void		Init(float fSizeY, float fRateY, float fSizeX, float fRateX,
						float fMinSize, float fMaxSize, float fMinRate, float fMaxRate,
						float fMinSpeed, float fMaxSpeed);			// 0x200d3790
		void		Update(float fTime, DRotation *pRot, float fSpeed);	// 0x200d37f0

		float		m_fAngleY;		// +0x00
		float		m_fAngleX;		// +0x04
		float		m_fSizeY;		// +0x08
		float		m_fSizeX;		// +0x0c
		float		m_fRateY;		// +0x10
		float		m_fRateX;		// +0x14
		float		m_fMinSize;		// +0x18
		float		m_fMaxSize;		// +0x1c
		float		m_fMinRate;		// +0x20
		float		m_fMaxRate;		// +0x24
		float		m_fMinSpeed;	// +0x28
		float		m_fMaxSpeed;	// +0x2c
		DVector		m_vOffset;		// +0x30: the result
};

#endif  // __HEADBOB_H__
