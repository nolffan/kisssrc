// objtransform.h -- the transform of an object.

#ifndef __OBJTRANSFORM_H__
#define __OBJTRANSFORM_H__

	#include "r_types.h"
	#include "geomroutines.h"


	// Makes the transform of an object. A rotation value that is not
	// between -100000 and 100000 becomes 0 (w: 1). Retail has only inline
	// copies (name from drawpsys_tri.cpp).
	inline void d3d_SetupTransform(DVector *pPos, float *pRot, DVector *pScale, DMatrix *pMat)
	{
		if(pRot[0] > 100000.0f || pRot[0] < -100000.0f)
			pRot[0] = 0.0f;

		if(pRot[1] > 100000.0f || pRot[1] < -100000.0f)
			pRot[1] = 0.0f;

		if(pRot[2] > 100000.0f || pRot[2] < -100000.0f)
			pRot[2] = 0.0f;

		if(pRot[3] > 100000.0f || pRot[3] < -100000.0f)
			pRot[3] = 1.0f;

		quat_ConvertToMatrix(pRot, pMat->m);

		pMat->m[0][0] *= pScale->x;
		pMat->m[1][0] *= pScale->x;
		pMat->m[2][0] *= pScale->x;

		pMat->m[0][1] *= pScale->y;
		pMat->m[1][1] *= pScale->y;
		pMat->m[2][1] *= pScale->y;

		pMat->m[0][2] *= pScale->z;
		pMat->m[1][2] *= pScale->z;
		pMat->m[2][2] *= pScale->z;

		pMat->m[0][3] = pPos->x;
		pMat->m[1][3] = pPos->y;
		pMat->m[2][3] = pPos->z;
	}

#endif  // __OBJTRANSFORM_H__
