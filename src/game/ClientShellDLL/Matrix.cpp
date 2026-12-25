// Matrix.cpp -- a matrix of 4 x 4. The functions use the first 3 rows.
//
// cshell.dll 0x200d4610 to 0x200d4b80. The names are ours.

#include <math.h>
#include "Matrix.h"
#include "VectorNorm.h"


void Matrix::Multiply(Matrix *pA, Matrix *pB)
{
	m[0][0] = pA->m[0][0] * pB->m[0][0] + pA->m[0][1] * pB->m[1][0] + pA->m[0][2] * pB->m[2][0];
	m[0][1] = pA->m[0][0] * pB->m[0][1] + pA->m[0][1] * pB->m[1][1] + pA->m[0][2] * pB->m[2][1];
	m[0][2] = pA->m[0][0] * pB->m[0][2] + pA->m[0][1] * pB->m[1][2] + pA->m[0][2] * pB->m[2][2];
	m[0][3] = pA->m[0][0] * pB->m[0][3] + pA->m[0][1] * pB->m[1][3] + pA->m[0][2] * pB->m[2][3] + pA->m[0][3];

	m[1][0] = pA->m[1][0] * pB->m[0][0] + pA->m[1][1] * pB->m[1][0] + pA->m[1][2] * pB->m[2][0];
	m[1][1] = pA->m[1][0] * pB->m[0][1] + pA->m[1][1] * pB->m[1][1] + pA->m[1][2] * pB->m[2][1];
	m[1][2] = pA->m[1][0] * pB->m[0][2] + pA->m[1][1] * pB->m[1][2] + pA->m[1][2] * pB->m[2][2];
	m[1][3] = pA->m[1][0] * pB->m[0][3] + pA->m[1][1] * pB->m[1][3] + pA->m[1][2] * pB->m[2][3] + pA->m[1][3];

	m[2][0] = pA->m[2][0] * pB->m[0][0] + pA->m[2][1] * pB->m[1][0] + pA->m[2][2] * pB->m[2][0];
	m[2][1] = pA->m[2][0] * pB->m[0][1] + pA->m[2][1] * pB->m[1][1] + pA->m[2][2] * pB->m[2][1];
	m[2][2] = pA->m[2][0] * pB->m[0][2] + pA->m[2][1] * pB->m[1][2] + pA->m[2][2] * pB->m[2][2];
	m[2][3] = pA->m[2][0] * pB->m[0][3] + pA->m[2][1] * pB->m[1][3] + pA->m[2][2] * pB->m[2][3] + pA->m[2][3];
}


void MatrixPoint::Transform(Matrix *pMatrix, DVector *pIn)
{
	x = pMatrix->m[0][0] * pIn->x + pMatrix->m[0][1] * pIn->y + pMatrix->m[0][2] * pIn->z + pMatrix->m[0][3];
	y = pMatrix->m[1][0] * pIn->x + pMatrix->m[1][1] * pIn->y + pMatrix->m[1][2] * pIn->z + pMatrix->m[1][3];
	z = pMatrix->m[2][0] * pIn->x + pMatrix->m[2][1] * pIn->y + pMatrix->m[2][2] * pIn->z + pMatrix->m[2][3];
}


void Matrix::SetView(DVector *pForward, DVector *pRight, DVector *pUp, DVector *pPos)
{
	m[0][0] = pRight->x;
	m[0][1] = pRight->y;
	m[0][2] = pRight->z;
	m[0][3] = -VEC_DOT(*pRight, *pPos);

	m[1][0] = -pUp->x;
	m[1][1] = -pUp->y;
	m[1][2] = -pUp->z;
	m[1][3] = VEC_DOT(*pUp, *pPos);

	m[2][0] = pForward->x;
	m[2][1] = pForward->y;
	m[2][2] = pForward->z;
	m[2][3] = -VEC_DOT(*pForward, *pPos);
}


void Matrix::SetView(Rotation *pRot, DVector *pPos)
{
	static Vector3 vForward;		// 0x201d2498
	static Vector3 vUp;				// 0x201d2488
	static Vector3 vRight;			// 0x201d2458

	pRot->GetVectors(&vForward, &vUp, &vRight);
	SetView(&vForward, &vRight, &vUp, pPos);
}


void Matrix::SetScale(DVector *pScale)
{
	m[0][0] = pScale->x;
	m[0][1] = 0.0f;
	m[0][2] = 0.0f;
	m[0][3] = 0.0f;
	m[1][0] = 0.0f;
	m[1][1] = pScale->y;
	m[1][2] = 0.0f;
	m[1][3] = 0.0f;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[2][2] = pScale->z;
	m[2][3] = 0.0f;
}


void Matrix::SetTranslation(DVector *pPos)
{
	m[0][0] = 1.0f;
	m[0][1] = 0.0f;
	m[0][2] = 0.0f;
	m[0][3] = pPos->x;
	m[1][0] = 0.0f;
	m[1][1] = 1.0f;
	m[1][2] = 0.0f;
	m[1][3] = pPos->y;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[2][2] = 1.0f;
	m[2][3] = pPos->z;
}


void Matrix::SetAxes(DVector *pX, DVector *pY, DVector *pZ)
{
	m[0][0] = pX->x;
	m[0][1] = pX->y;
	m[0][2] = pX->z;
	m[0][3] = 0.0f;
	m[1][0] = -pY->x;
	m[1][1] = -pY->y;
	m[1][2] = -pY->z;
	m[1][3] = 0.0f;
	m[2][0] = pZ->x;
	m[2][1] = pZ->y;
	m[2][2] = pZ->z;
	m[2][3] = 0.0f;
}


void Matrix::SetAxes(Rotation *pRot)
{
	static Vector3 vForward;		// 0x201d24a8
	static Vector3 vUp;				// 0x201d2478
	static Vector3 vRight;			// 0x201d2468

	pRot->GetVectors(&vForward, &vUp, &vRight);
	SetAxes(&vForward, &vRight, &vUp);
}


void Matrix::SetRotation(DVector *pAxis, float fAngle)
{
	float fSin = (float)sin(fAngle);
	float fCos = (float)cos(fAngle);
	float f = 1.0f - fCos;
	float tx = f * pAxis->x;
	float ty = f * pAxis->y;
	float tz = f * pAxis->z;
	float sx = fSin * pAxis->x;
	float sy = fSin * pAxis->y;
	float sz = fSin * pAxis->z;

	m[0][0] = tx * pAxis->x + fCos;
	m[1][0] = tx * pAxis->y + sz;
	m[2][0] = tx * pAxis->z - sy;
	m[0][1] = tx * pAxis->y - sz;
	m[1][1] = ty * pAxis->y + fCos;
	m[2][1] = ty * pAxis->z + sx;
	m[0][2] = tx * pAxis->z + sy;
	m[1][2] = ty * pAxis->z - sx;
	m[2][2] = tz * pAxis->z + fCos;
	m[3][0] = 0.0f;
	m[3][1] = 0.0f;
	m[3][2] = 0.0f;
	m[0][3] = 0.0f;
	m[1][3] = 0.0f;
	m[2][3] = 0.0f;
	m[3][3] = 1.0f;
}
