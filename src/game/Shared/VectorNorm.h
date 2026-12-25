// VectorNorm.h -- the normalization of a vector that the game uses in place of
// the function of the SDK. (The names are ours.)

#ifndef __VECTORNORM_H__
#define __VECTORNORM_H__

#include <math.h>
#include "GameEngine.h"

// The same data as a DVector.
inline void CrossVec(DVector *pOut, DVector *pA, DVector *pB)
{
	pOut->x = pB->y * pA->z - pA->y * pB->z;
	pOut->z = pA->y * pB->x - pA->x * pB->y;
	pOut->y = pA->x * pB->z - pB->x * pA->z;
}

class Vector3 : public DVector
{
	public:

		float	DotPtr(const DVector *p) const	{return x*p->x + y*p->y + z*p->z;}	// 0x1001ca40, 0x2005c060
#ifdef CLIENTSHELL
		// The direction after the hit of a surface.
		void	Reflect(DVector *pDir, DVector *pNormal)		// 0x20089ee0
		{
			float fDot = VEC_DOT(*pDir, *pNormal);
			DVector vMove = *pNormal * fDot;
			*(DVector*)this = *pDir - (vMove + vMove);
		}
#endif
		void	Cross(DVector *pA, DVector *pB);						// 0x100d2c30, 0x200b1710
		void	Combine(DVector *pA, float fA, DVector *pB, float fB);	// 0x100d2be0, 0x200b16c0
};

// A vector that is too short becomes 0, 0, 1.
inline void Normalize(DVector *pVec)
{
	float fMagSqr = ((Vector3*)pVec)->DotPtr(pVec);
	if(fMagSqr < 0.0001f)
		pVec->Init(0.0f, 0.0f, 1.0f);
	else
	{
		float fMag = (float)sqrt(fMagSqr);
		*pVec *= 1.0f / fMag;
	}
}

// The same, and it returns the length: 0 for a vector that is too short.
inline float NormalizeLength(DVector *pVec)
{
	float fMagSqr = ((Vector3*)pVec)->DotPtr(pVec);
	if(fMagSqr < 0.0001f)
	{
		pVec->Init(0.0f, 0.0f, 1.0f);
		return 0.0f;
	}

	float fMag = (float)sqrt(fMagSqr);
	*pVec *= 1.0f / fMag;
	return fMag;
}

#endif  // __VECTORNORM_H__
