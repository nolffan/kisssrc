// VectorNorm.h -- the normalization of a vector that the game uses in place of
// the function of the SDK. (The names are ours.)

#ifndef __VECTORNORM_H__
#define __VECTORNORM_H__

#include <math.h>
#include "cpp_server_de.h"

inline float DotVec(const DVector &a, const DVector &b)
{
	return a.Dot(b);
}

// A vector that is too short becomes 0, 0, 1.
inline void Normalize(DVector *pVec)
{
	float fMagSqr = pVec->Dot(*pVec);
	if(fMagSqr < 0.0001f)
		pVec->Init(0.0f, 0.0f, 1.0f);
	else
		*pVec *= 1.0f / (float)sqrt(fMagSqr);
}

#endif  // __VECTORNORM_H__
