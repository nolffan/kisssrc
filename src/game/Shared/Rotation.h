// Rotation.h -- a rotation, with the functions of the engine as members.
//
// object.lto 0x10053760 to 0x10053a20. The names are ours.

#ifndef __ROTATION_H__
#define __ROTATION_H__

#include <math.h>
#include "GameEngine.h"

// The cast is necessary for the retail code: it has two multiplications.
#define DEG_TO_RAD(a)	((float)((a) * MATH_PI) * (1.0f/180.0f))

// The same data as a DVector.
class VectorCopy : public DVector
{
	public:

		void		Set(const DVector &other)	{x = other.x; y = other.y; z = other.z;}	// 0x10006ad0
};

// The same data as a DRotation.
class Rotation : public DRotation
{
	public:

					Rotation()
					{
						m_Vec.x = m_Vec.y = m_Vec.z = 0.0f;
						m_Spin = 1.0f;
					}
					Rotation(DVector *pAxis, float fAngle);
		void		operator=(const Rotation &other)		// 0x1005b530
		{
			((VectorCopy*)&m_Vec)->Set(other.m_Vec);
			m_Spin = other.m_Spin;
		}
		void		SetAxis(DVector *pAxis, float fAngle);
		void		SetEuler(float fYaw, float fPitch, float fRoll);
		void		Align(DVector *pForward, DVector *pUp);
		void		GetVectors(DVector *pForward, DVector *pUp, DVector *pRight);
		void		GetForward(DVector *pForward);
		float		GetYaw();
		void		GetYawPitch(float *pYaw, float *pPitch);
		void		RotateAroundAxis(DVector *pAxis, float fAngle);
#ifdef CLIENTSHELL
		void		Interpolate(DRotation *pRot1, DRotation *pRot2, float fFraction);	// 0x20082950
#endif
};

// Gets the first object with the name. Gives false if there is none.
class ObjectFinder
{
	public:

		bool		Find(char *pName);				// 0x10053a20

		HOBJECT		m_hObject;
};

// Gives an angle from 0 to a full circle.
inline float GetWrappedAngle(float fAngle)
{
	fAngle -= (float)(floor(fAngle * (1.0f / MATH_CIRCLE)) * MATH_CIRCLE);
	return fAngle;
}

#endif  // __ROTATION_H__
