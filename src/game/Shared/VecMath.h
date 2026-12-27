// VecMath.h -- inline functions for a vector. (The names are ours.)

#ifndef __VECMATH_H__
#define __VECMATH_H__

#include <math.h>
#include "GameEngine.h"

// The parameter makes the compiler copy the number with the FPU, as retail does.
inline void SetFloat(float &fDest, float fVal)		{fDest = fVal;}

// The length of the vector. A very short vector gives 0.
inline float VectorLength(DVector &v)
{
	float fMagSqr = VEC_MAGSQR(v);
	if(fMagSqr <= 1e-5)
		return 0.0f;
	return (float)sqrt(fMagSqr);
}

#endif  // __VECMATH_H__
