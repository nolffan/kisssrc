// Matrix.h -- a matrix of 4 x 4. Partial.
//
// The class (cshell.dll 0x200d4610 to 0x200d4b80) belongs to another file: only
// what the effects use is here. The names are ours.

#ifndef __MATRIX_H__
#define __MATRIX_H__

#include "ClientGlobals.h"
#include "Rotation.h"

// The size is 0x40.
class Matrix
{
	public:

		void		SetScale(DVector *pScale);					// 0x200d48d0
		void		SetTranslation(DVector *pPos);				// 0x200d4910
		void		SetRotation(DVector *pAxis, float fAngle);	// 0x200d4a90

		float		m[4][4];
};

#endif  // __MATRIX_H__
