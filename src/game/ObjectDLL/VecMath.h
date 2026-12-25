// VecMath.h -- inline functions for a vector. (The names are ours.)

#ifndef __VECMATH_H__
#define __VECMATH_H__

#include <math.h>
#include "cpp_server_de.h"

// The parameter makes the compiler copy the number with the FPU, as retail does.
inline void SetFloat(float &fDest, float fVal)		{fDest = fVal;}

// Makes the length of the vector 1 and gives the old length. A vector that is
// too short becomes 0, 0, 1, and the length is then 0.
inline float NormalizeVector(DVector &v)
{
	float fLength = VEC_MAGSQR(v);
	if(fLength < 0.0001f)
	{
		VEC_SET(v, 0.0f, 0.0f, 1.0f);
		return 0.0f;
	}

	fLength = (float)sqrt(fLength);
	float fScale = 1.0f / fLength;
	v *= fScale;
	return fLength;
}

// The length of the vector. A very short vector gives 0.
inline float VectorLength(DVector &v)
{
	float fMagSqr = VEC_MAGSQR(v);
	if(fMagSqr <= 1e-5)
		return 0.0f;
	return (float)sqrt(fMagSqr);
}

#endif  // __VECMATH_H__
