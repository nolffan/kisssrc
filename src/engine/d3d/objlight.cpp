// objlight.cpp -- the light and the fog at a point, for the objects.
//
// d3d.ren 0x100164b0 .. 0x100167b4: 2 functions.
//
// The object light from the dynamic lights (0x100164b0) and the fog value
// at a point from the light grid of the main world (0x100165b0).
//
// Related source: PH common_draw.cpp
//
// Functions (retail address, name):
//   0x100164b0  d3d_GetDynamicLightColor
//   0x100165b0  d3d_GetFogColor


// Includes...

#include "r_types.h"
#include <windows.h>
#include <math.h>
#include <string.h>


// StdLith struct_bank.h.


// A plane (basetypes_de.h DPlane).


// The view box: the centre of projection and the view window around it
// (the SDK's ViewBoxDef).


// The clip planes, in their order in the view.


// The view state shared by the draw modules (0x3cc bytes; g_ViewParams).


// A visibility node (?) with a box.
struct VisNode
{
	BYTE		m_Pad00[0x0c];
	DVector		m_vCenter;			// +0x0c
	DVector		m_vHalfDims;		// +0x18
};


#define VEC_MAGSQR(v) ((v).x*(v).x + (v).y*(v).y + (v).z*(v).z)
#define VEC_MAG(v) ((float)sqrt(VEC_MAGSQR(v)))
#define VEC_SET(v, vx, vy, vz) \
	{\
		(v).x = (float)(vx); (v).y = (float)(vy); (v).z = (float)(vz);\
	}
#define VEC_ADD(d, v1, v2) \
	{\
	(d).x = (v1).x + (v2).x;\
	(d).y = (v1).y + (v2).y;\
	(d).z = (v1).z + (v2).z;\
	}
#define VEC_DOT(v1, v2) ( (v1).x*(v2).x + (v1).y*(v2).y + (v1).z*(v2).z )

// A float overload of sqrt (the engine headers; modelanim.cpp has the
// same overloads of acos and sin). VEC_MAG with this overload gives the
// two copies of the argument (two inline levels: this function and
// sqrtf of math.h) in the unoptimized d3d_InitViewParams.
__inline float sqrt(float x) {return sqrtf(x);}

#define VEC_NORM(v) \
	{\
		float __temp_normalizer_____;\
		__temp_normalizer_____ = 1.0f / VEC_MAG(v);\
		(v).x *= __temp_normalizer_____;\
		(v).y *= __temp_normalizer_____;\
		(v).z *= __temp_normalizer_____;\
	}

#define MAT_SET(dest, \
	e00, e01, e02, e03,\
	e10, e11, e12, e13,\
	e20, e21, e22, e23,\
	e30, e31, e32, e33)\
	{\
	(dest).m[0][0] = e00; (dest).m[0][1] = e01; (dest).m[0][2] = e02; (dest).m[0][3] = e03;\
	(dest).m[1][0] = e10; (dest).m[1][1] = e11; (dest).m[1][2] = e12; (dest).m[1][3] = e13;\
	(dest).m[2][0] = e20; (dest).m[2][1] = e21; (dest).m[2][2] = e22; (dest).m[2][3] = e23;\
	(dest).m[3][0] = e30; (dest).m[3][1] = e31; (dest).m[3][2] = e32; (dest).m[3][3] = e33;\
	}


#define MAT_COPY(dest, src) \
	{\
	(dest).m[0][0] = (src).m[0][0];\
	(dest).m[0][1] = (src).m[0][1];\
	(dest).m[0][2] = (src).m[0][2];\
	(dest).m[0][3] = (src).m[0][3];\
	(dest).m[1][0] = (src).m[1][0];\
	(dest).m[1][1] = (src).m[1][1];\
	(dest).m[1][2] = (src).m[1][2];\
	(dest).m[1][3] = (src).m[1][3];\
	(dest).m[2][0] = (src).m[2][0];\
	(dest).m[2][1] = (src).m[2][1];\
	(dest).m[2][2] = (src).m[2][2];\
	(dest).m[2][3] = (src).m[2][3];\
	(dest).m[3][0] = (src).m[3][0];\
	(dest).m[3][1] = (src).m[3][1];\
	(dest).m[3][2] = (src).m[3][2];\
	(dest).m[3][3] = (src).m[3][3];\
	}


// A rotation (the SDK's DRotation: a quaternion).


// A light table link (the leaf object lists).


// A world model (?): the first field is its BSP.

// The main world data, with the light table (the fog grid).


// The quaternion to a rotation matrix (?) (the engine's quat_ConvertToMatrix).
__inline void quat_ConvertToMatrix(const float *pQuat, float mat[4][4])
{
	float s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;

	s = 2.0f / ((pQuat[0] * pQuat[0]) + (pQuat[1] * pQuat[1]) +
		(pQuat[2] * pQuat[2]) + (pQuat[3] * pQuat[3]));

	xs = pQuat[0] * s;
	ys = pQuat[1] * s;
	zs = pQuat[2] * s;

	wx = pQuat[3] * xs;
	wy = pQuat[3] * ys;
	wz = pQuat[3] * zs;

	xx = pQuat[0] * xs;
	xy = pQuat[0] * ys;
	xz = pQuat[0] * zs;

	yy = pQuat[1] * ys;
	yz = pQuat[1] * zs;

	zz = pQuat[2] * zs;

	mat[0][0] = 1.0f - (yy + zz);
	mat[0][1] = xy - wz;
	mat[0][2] = xz + wy;

	mat[1][0] = xy + wz;
	mat[1][1] = 1.0f - (xx + zz);
	mat[1][2] = yz - wx;

	mat[2][0] = xz - wy;
	mat[2][1] = yz + wx;
	mat[2][2] = 1.0f - (xx + yy);

	mat[0][3] = mat[1][3] = mat[2][3] = mat[3][0] = mat[3][1] = mat[3][2] = 0.0f;
	mat[3][3] = 1.0f;
}

// Round to the nearest in the FPU mode (LithTech's RoundFloatToInt).
__inline long RoundFloatToInt(float val)
{
	long ret;

	__asm
	{
		fld		val
		fistp	ret
	}

	return(ret);
}


void			ReadConsoleVariables();		// 0x100102f0 (common_stuff.cpp)
extern DWORD	g_nFramesDrawn;				// 0x10045c40 (common_stuff.cpp)

int d3d_InitFrustum(ViewParams *pParams, DVector vUnused,
	float xFov, float yFov, float nearZ, float farZ,
	float screenMinX, float screenMinY, float screenMaxX, float screenMaxY,
	DVector *pPos, DRotation *pRot);


// The globals (common_draw.cpp).

#include "common_draw.h"


// The light grid of the main world (MainWorld +0x0c; de_mainworld.cpp has
// the same structure). One byte for each cell, 400 units a side.
struct LightGrid
{
	DBYTE		*m_pData;			// +0x00
	DDWORD		m_nCells;			// +0x04
	DDWORD		m_XSize;			// +0x08 (also the Y stride)
	DDWORD		m_YSize;			// +0x0c
	DDWORD		m_ZSize;			// +0x10
	DDWORD		m_ZStride;			// +0x14
	DVector		m_Origin;			// +0x18
};

#define FOG_INV_CELLSIZE	0.0025f		// 1 / 400 units

// Functions...


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetDynamicLightColor   [0x100164b0]
//
//	PURPOSE:	Adds the light of the dynamic lights that touch an object.
// ----------------------------------------------------------------------- //

void d3d_GetDynamicLightColor(LTObject *pObj, DVector *pColor)
{
	DWORD i;
	LTObject *pLight;
	float distSqr, scale;

	pColor->x = 0.0f;
	pColor->y = 0.0f;
	pColor->z = 0.0f;

	if(g_CV_LightModels)
	{
		for(i=0; i < g_nDynamicLights; i++)
		{
			pLight = g_DynamicLights[i];

			distSqr = VEC_DISTSQR(pLight->m_Pos, pObj->m_Pos);

			if(distSqr < ((DynamicLight*)pLight)->m_LightRadius*((DynamicLight*)pLight)->m_LightRadius)
			{
				scale = (1.0f - (float)sqrt(distSqr) / ((DynamicLight*)pLight)->m_LightRadius) * 0.7f;
				pColor->x += (float)(pLight->m_ColorR - (255 - pLight->m_ColorR)) * scale;
				pColor->y += (float)(pLight->m_ColorG - (255 - pLight->m_ColorG)) * scale;
				pColor->z += (float)(pLight->m_ColorB - (255 - pLight->m_ColorB)) * scale;
				pLight->m_Flags2 = pLight->m_Flags2;
			}
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetFogColor   [0x100165b0]
//
//	PURPOSE:	Gets the fog value at a point from the light grid of the
//				world. It writes the value to pColor[3]. Without cool fog
//				it writes 0xff.
// ----------------------------------------------------------------------- //

void d3d_GetFogColor(DVector *pPos, unsigned char *pColor)
{
	LightGrid *pTable;
	DVector v;
	DVector vInv;
	int iPos[3];
	float c[8];
	float lerpX[2], lerpY[2];
	BYTE *pData;

	if(g_CV_CoolFog)
	{
		pTable = (LightGrid*)g_pRenderWorld->m_Unknown_0xc;

		v.x = pPos->x - pTable->m_Origin.x;
		v.y = pPos->y - pTable->m_Origin.y;
		v.z = pPos->z - pTable->m_Origin.z;
		v.x *= FOG_INV_CELLSIZE;
		v.y *= FOG_INV_CELLSIZE;
		v.z *= FOG_INV_CELLSIZE;

#ifdef KISSSRC_MODERN
		// (a position out of the grid gets the value of its edge)
		if(v.x > pTable->m_XSize - 1.01f) v.x = pTable->m_XSize - 1.01f;
		if(v.y > pTable->m_YSize - 1.01f) v.y = pTable->m_YSize - 1.01f;
		if(v.z > pTable->m_ZSize - 1.01f) v.z = pTable->m_ZSize - 1.01f;
		if(v.x < 0.0f) v.x = 0.0f;
		if(v.y < 0.0f) v.y = 0.0f;
		if(v.z < 0.0f) v.z = 0.0f;

#endif
		iPos[0] = (int)v.x;
		iPos[1] = (int)v.y;
		iPos[2] = (int)v.z;

		v.x -= (float)floor(v.x);
		v.y -= (float)floor(v.y);
		v.z -= (float)floor(v.z);
		vInv.x = 1.0f - v.x;
		vInv.y = 1.0f - v.y;
		vInv.z = 1.0f - v.z;

		pData = &pTable->m_pData[iPos[2]*pTable->m_ZStride + iPos[1]*pTable->m_XSize + iPos[0]];
		c[0] = pData[pTable->m_XSize];
		c[1] = pData[pTable->m_XSize + 1];
		c[2] = pData[0];
		c[3] = pData[1];

		pData += pTable->m_ZStride;
		c[4] = pData[pTable->m_XSize];
		c[5] = pData[pTable->m_XSize + 1];
		c[6] = pData[0];
		c[7] = pData[1];

		lerpX[0] = c[2]*vInv.y + c[0]*v.y;
		lerpX[1] = c[3]*vInv.y + c[1]*v.y;
		lerpY[0] = lerpX[0]*vInv.x + lerpX[1]*v.x;

		lerpX[0] = c[6]*vInv.y + c[4]*v.y;
		lerpX[1] = c[7]*vInv.y + c[5]*v.y;
		lerpY[1] = lerpX[0]*vInv.x + lerpX[1]*v.x;

		pColor[3] = (unsigned char)(lerpY[0]*vInv.z + lerpY[1]*v.z);
	}
	else
	{
		pColor[3] = 0xff;
	}
}
