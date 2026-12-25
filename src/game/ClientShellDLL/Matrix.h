// Matrix.h -- a matrix of 4 x 4. The functions use the first 3 rows.
//
// cshell.dll 0x200d4610 to 0x200d4b80. The names are ours.

#ifndef __MATRIX_H__
#define __MATRIX_H__

#include "ClientGlobals.h"
#include "Rotation.h"

// The size is 0x40.
class Matrix
{
	public:

		void		Multiply(Matrix *pA, Matrix *pB);		// 0x200d4610
		// From the world to a camera.
		void		SetView(DVector *pForward, DVector *pRight, DVector *pUp, DVector *pPos);	// 0x200d4750
		void		SetView(Rotation *pRot, DVector *pPos);	// 0x200d47f0
		void		SetScale(DVector *pScale);				// 0x200d48d0
		void		SetTranslation(DVector *pPos);			// 0x200d4910
		void		SetAxes(DVector *pX, DVector *pY, DVector *pZ);	// 0x200d4960
		void		SetAxes(Rotation *pRot);				// 0x200d49c0
		void		SetRotation(DVector *pAxis, float fAngle);	// 0x200d4a90

		void SetIdentity()
		{
			m[0][0] = 1.0f;
			m[0][1] = 0.0f;
			m[0][2] = 0.0f;
			m[0][3] = 0.0f;
			m[1][0] = 0.0f;
			m[1][1] = 1.0f;
			m[1][2] = 0.0f;
			m[1][3] = 0.0f;
			m[2][0] = 0.0f;
			m[2][1] = 0.0f;
			m[2][2] = 1.0f;
			m[2][3] = 0.0f;
			m[3][0] = 0.0f;
			m[3][1] = 0.0f;
			m[3][2] = 0.0f;
			m[3][3] = 1.0f;
		}

		float		m[4][4];
};

// *pOut = m * v
struct MatrixPoint : public DVector
{
	void			Transform(Matrix *pMatrix, DVector *pIn);	// 0x20082630
};

#endif  // __MATRIX_H__
