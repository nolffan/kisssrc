//------------------------------------------------------------------
//
//	FILE	  : geomroutines.cpp
//
//	PURPOSE	  : Geometry helpers: the matrix of a position, a rotation
//              and a scale.
//
//	CREATED	  : For the Shogo engine decompilation.
//
//	NOTE	  : In both binaries. Client.exe 0x425f00..0x4260db,
//              server.dll 0x1000e210..0x1000e2f0. The name of the file
//              and of gr_SetupTransformation are from LithTech 3.x
//              (shared/src/geomroutines.cpp). The link order puts this
//              file between game_serialize.cpp and huffman.cpp.
//
//              Client.exe expands quat_ConvertToMatrix and Mat_Identity
//              in gr_SetupTransformation. Server.dll calls them: its
//              Mat_Identity (matrix_ops.h) is the COMDAT at 0x1000e29d
//              (this file is its first user); its quat_ConvertToMatrix
//              is the copy of de_objects.cpp (0x100084dc).
//
//              The .data of this file is the header copy of the
//              quaternion table {1, 2, 0} (Client 0x48323c, server
//              0x1004776c), as in each file that includes the header.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "matrix_ops.h"
#include "geomroutines.h"


// ------------------------------------------------------------------ //
// Functions.
// ------------------------------------------------------------------ //

// The octant of an angle: the index is 4*(x > 0) + 2*(y > 0) +
// (|y| > |x|). A static object with a constructor fills the table. Its
// destructor is empty and out of line (the atexit thunk jumps to a
// shared `ret`: Client 0x446920, server 0x1001d6f4). Names ours.
// Object: Client 0x48b308, server 0x1004df08.
static DBYTE g_Octants[8];		// Client 0x48b30c, server 0x1004df0c

class COctantInit
{
public:
	COctantInit();
	~COctantInit();
};

// Client 0x425ec0, server 0x1000e1d5.
COctantInit::COctantInit()
{
	g_Octants[7] = 0;
	g_Octants[6] = 1;
	g_Octants[2] = 2;
	g_Octants[3] = 3;
	g_Octants[1] = 4;
	g_Octants[0] = 5;
	g_Octants[4] = 6;
	g_Octants[5] = 7;
}

COctantInit::~COctantInit()
{
}

static COctantInit g_OctantInit;


// KISS client 0x1cce450 (name ours; no caller). The angle of the vector
// (x, y), from 0 to 2*PI. It is not exact: in each octant the angle is
// linear in the ratio of the components.
float gr_FastAngle(float x, float y)
{
	DBYTE octant;
	int bXPos, bYPos, bYLarger;
	float fRatio, fAbsX, fAbsY;

	if (x == 0.0f)
	{
		if (y == 0.0f)
			return 0.0f;

		return y > 0.0f ? MATH_HALFPI : (MATH_PI + MATH_HALFPI);
	}
	else if (y == 0.0f)
	{
		return x > 0.0f ? 0.0f : MATH_PI;
	}

	bXPos = x > 0.0f;
	bYPos = y > 0.0f;
	fAbsX = x < 0.0f ? -x : x;
	fAbsY = y < 0.0f ? -y : y;
	bYLarger = fAbsY > fAbsX;

	octant = g_Octants[bXPos*4 + bYPos*2 + bYLarger];
	switch (octant)
	{
		case 0:
		case 4:
			fRatio = y / x;
			break;

		case 1:
		case 5:
			fRatio = 1.0f - x / y;
			break;

		case 2:
			fRatio = (x < 0.0f ? -x : x) / y;
			break;

		case 3:
			fRatio = 1.0f - y / (x < 0.0f ? -x : x);
			break;

		case 6:
			fRatio = x / (y < 0.0f ? -y : y);
			break;

		case 7:
			fRatio = 1.0f - (y < 0.0f ? -y : y) / x;
			break;
	}

	return (octant + fRatio) * (MATH_PI * 2.0f) / 8.0f;
}


// Client 0x4271b0, server 0x1000eec8 (the 3.x name). A vector at right
// angles to pVec, near pRef (or near the Y axis if pRef is 0).
void gr_GetPerpendicularVector(DVector *pVec, DVector *pRef, DVector *pPerp)
{
	float dot, t;
	DVector temp, tempRef;

	if (!pRef)
	{
		VEC_SET(tempRef, 0.0f, 1.0f, 0.0f);
		pRef = &tempRef;
	}

	VEC_COPY(*pPerp, *pRef);

	// Are pRef and pVec the same? If not, we can exit.
	dot = VEC_DOT(*pVec, *pPerp);
	if (dot > 0.99f || dot < -0.99f)
	{
		// Try to modify it as little as possible.
		pPerp->x += 5.0f;
		pPerp->y += 5.0f;
		pPerp->z += 5.0f;
		VEC_NORM(*pPerp);

		dot = VEC_DOT(*pVec, *pPerp);
		if (dot > 0.99f || dot < -0.99f)
		{
			pPerp->x += 5.0f;
			pPerp->y -= 2.0f;
			pPerp->z -= 5.0f;
			VEC_NORM(*pPerp);
		}
	}

	// Make pVec and pPerp linear independent.
	t = -VEC_DOT(*pVec, *pPerp);
	VEC_MULSCALAR(temp, *pVec, t);
	VEC_ADD(*pPerp, *pPerp, temp);
	VEC_NORM(*pPerp);
}


// Client 0x4273b0, server 0x1000f0a7 (the 3.x name).
void gr_BuildFrameOfReference(DVector *pVec, DVector *pUp, DVector *pRight, DVector *pNewUp, DVector *pForward)
{
	DVector tempRef;

	VEC_COPY(*pForward, *pVec);
	VEC_NORM(*pForward);

	// Treat the vector as the forward vector and come up with 2 other vectors.
	if (pUp)
	{
		VEC_COPY(tempRef, *pUp);
		VEC_NORM(tempRef);
		gr_GetPerpendicularVector(pForward, &tempRef, pNewUp);
	}
	else
	{
		gr_GetPerpendicularVector(pForward, DNULL, pNewUp);
	}

	// Create the right vector.
	VEC_CROSS(*pRight, *pForward, *pNewUp);
}


// KISS client 0x1cce9a0 (name ours; no caller). A matrix from the euler
// angles. POSSIBLE RETAIL BUG: element [3][3] is 0.
void gr_EulerToMatrix(DMatrix *pMat, float pitch, float yaw, float roll)
{
	float cosP, sinP, cosY, sinY, cosR, sinR, sinRsinP, cosRsinP;

	cosY = (float)cos(yaw);

	pMat->m[3][0] = pMat->m[3][1] = pMat->m[3][2] = pMat->m[3][3] = pMat->m[2][3] = pMat->m[1][3] = pMat->m[0][3] = 0.0f;

	sinY = (float)sin(yaw);
	cosP = (float)cos(pitch);
	sinP = (float)sin(pitch);
	cosR = (float)cos(roll);
	sinR = (float)sin(roll);

	sinRsinP = sinR * sinP;
	pMat->m[0][0] = sinRsinP*sinY + cosR*cosY;
	cosRsinP = cosR * sinP;
	pMat->m[0][1] = cosRsinP*sinY - sinR*cosY;
	pMat->m[0][2] = cosP*sinY;
	pMat->m[1][0] = sinR*cosP;
	pMat->m[1][1] = cosR*cosP;
	pMat->m[1][2] = -sinP;
	pMat->m[2][0] = sinRsinP*cosY - cosR*sinY;
	pMat->m[2][1] = cosRsinP*cosY + sinR*sinY;
	pMat->m[2][2] = cosP*cosY;
}


// Makes the matrix that scales, then rotates, then moves. Each of
// pPos, pRot and pScale can be NULL. Client 0x425f00, server 0x1000e210.
void gr_SetupTransformation(DVector *pPos, DRotation *pRot, DVector *pScale, DMatrix *pMat)
{
	if (pRot)
	{
		quat_ConvertToMatrix((float*)pRot, pMat->m);
	}
	else
	{
		Mat_Identity(pMat);
	}

	if (pScale)
	{
		pMat->m[0][0] *= pScale->x;
		pMat->m[1][0] *= pScale->x;
		pMat->m[2][0] *= pScale->x;

		pMat->m[0][1] *= pScale->y;
		pMat->m[1][1] *= pScale->y;
		pMat->m[2][1] *= pScale->y;

		pMat->m[0][2] *= pScale->z;
		pMat->m[1][2] *= pScale->z;
		pMat->m[2][2] *= pScale->z;
	}

	if (pPos)
	{
		pMat->m[0][3] = pPos->x;
		pMat->m[1][3] = pPos->y;
		pMat->m[2][3] = pPos->z;
	}
}
