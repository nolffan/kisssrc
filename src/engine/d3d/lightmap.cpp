// lightmap.cpp -- the dynamic lights on the lightmaps.
//
// d3d.ren 0x100315d0 .. 0x10031bb8 (Shogo 0x1002a3d0 .. 0x1002ac50).
//
// The dynamic lights of a polygon added to its 16-bit (565) lightmap,
// the clamp table and the light scale table (from the console variable
// LightSaturate).
//
// KISS: the size of a light map pixel is in the world
// (MainWorld::m_LMGridSize). In Shogo it was 20.
//
// Related source: PH lmdynamic.cpp (names only)
//
// Functions (retail address, name):
//   0x100315d0  lm_SetLightSaturate
//   0x10031630  lm_InitClampTable
//   0x10031660  lm_AddDynamicLights


// Includes...

#include "r_types.h"
#include <math.h>
#include <string.h>
#include "common_stuff.h"
#include "common_draw.h"


// Defines...

// A 16-bit (565) color from three values 0..255.
#define LM_RGB565(r, g, b)	((((((r) & 0xF8) << 5) | ((g) & 0xFC)) << 3) | ((b) >> 3))


// Globals...

// 0..255 at [256..511], 0 below, 255 above.
WORD	g_ClampTable[256*3];					// 0x10175804
// The light scale (16.16) by the distance (63: at the light).
long	g_LMLightScale[64];						// 0x10175608


// Functions...

// ----------------------------------------------------------------------- //
//	The high 32 bits of a * b.
// ----------------------------------------------------------------------- //

__inline long lm_FixedMul(long a, long b)
{
	long result;

	__asm
	{
		mov eax, a
		imul b
		mov result, edx
	}

	return result;
}


// ----------------------------------------------------------------------- //
//	The squared distance of pPos and of the next two steps on pStep: it
//	returns the first and gives the first and the second difference.
//	Retail writes d[] and delta[] to the frame, thus they are arrays.
// ----------------------------------------------------------------------- //

__inline float lm_InitDeltas(DVector *pPos, DVector *pStep, float *pDelta, float *pDeltaDelta)
{
	DVector v1, v2;
	float d[3], delta[2];

	d[0] = VEC_MAGSQR(*pPos);
	VEC_ADD(v1, *pPos, *pStep);
	VEC_ADD(v2, v1, *pStep);
	d[1] = VEC_MAGSQR(v1);
	d[2] = VEC_MAGSQR(v2);
	delta[0] = d[1] - d[0];
	delta[1] = d[2] - d[1];
	*pDelta = delta[0];
	*pDeltaDelta = delta[1] - delta[0];
	return d[0];
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	lm_AddDynamicLights   [0x10031660]
//
//	PURPOSE:	Copies the lightmap of a polygon from pSrc to pDest and
//				adds its dynamic lights. Returns TRUE if a light changed
//				a pixel.
// ----------------------------------------------------------------------- //

// NEAR: the two pixel loops are the same as retail. The setup has the
// same steps, but the compiler keeps other values in the FPU registers.
// Retail calculates the 565 color from three BYTE values.

BOOL lm_AddDynamicLights(WorldPoly *pPoly, WORD *pSrc, long srcPitch,
	DWORD width, DWORD height, WORD *pDest, long destPitch)
{
	BOOL bChanged;
	LightLink *pLink;
	LTObject *pLight;
	DVector vRight, vUp, vDelta;
	float mag;
	float radius, radiusSqr, invRadiusSqr;
	float rowDist, rowDelta, rowDeltaDelta;
	float curDist, xDelta, xDelta0, xDeltaDelta;
	DWORD r, g, b;
	long subColor[3], addColor[3];
	WORD color;
	BOOL bShow;
	DWORD x, y;
	WORD *pSrcLine, *pDestLine, *pSrcPixel, *pDestPixel;
	long scale, index;
	long outColor[3];

	bChanged = FALSE;

	if (pPoly->m_pLights)
	{
		mag = 1.0f / pPoly->m_pSurface->m_Vectors[3].Mag();
		mag = (mag * g_pRenderWorld->m_LMGridSize) * mag;
		vRight.x = pPoly->m_pSurface->m_Vectors[3].x * mag;
		vRight.y = pPoly->m_pSurface->m_Vectors[3].y * mag;
		vRight.z = pPoly->m_pSurface->m_Vectors[3].z * mag;

		mag = 1.0f / pPoly->m_pSurface->m_Vectors[4].Mag();
		mag = (mag * g_pRenderWorld->m_LMGridSize) * mag;
		vUp.x = pPoly->m_pSurface->m_Vectors[4].x * mag;
		vUp.y = pPoly->m_pSurface->m_Vectors[4].y * mag;
		vUp.z = pPoly->m_pSurface->m_Vectors[4].z * mag;

		for (pLink=pPoly->m_pLights; pLink; pLink=pLink->m_pNext)
		{
			pLight = pLink->m_pLight;

			r = pLight->m_ColorR;
			g = pLight->m_ColorG;
			b = pLight->m_ColorB;

			radius = ((DynamicLight*)pLight)->m_LightRadius;
			radius *= radius;
			radiusSqr = radius;
			invRadiusSqr = 1.0f / radiusSqr;

			color = LM_RGB565(r, g, b);

			addColor[0] = r << 16;
			addColor[1] = g << 16;
			addColor[2] = b << 16;
			subColor[0] = 0xFF0000 - addColor[0];
			subColor[1] = 0xFF0000 - addColor[1];
			subColor[2] = 0xFF0000 - addColor[2];
			addColor[0] -= subColor[0];
			addColor[1] -= subColor[1];
			addColor[2] -= subColor[2];

			vDelta.x = pPoly->m_LMOrigin[0];
			vDelta.y = pPoly->m_LMOrigin[1];
			vDelta.z = pPoly->m_LMOrigin[2];
			vDelta.x -= pLight->m_Pos.x;
			vDelta.y -= pLight->m_Pos.y;
			vDelta.z -= pLight->m_Pos.z;

			bShow = g_CV_FastLight || (pLight->m_Flags & 0x10);

			// The squared distance and its first and second differences
			// on the Y axis and on the X axis of the lightmap.
			rowDist = lm_InitDeltas(&vDelta, &vUp, &rowDelta, &rowDeltaDelta);
			rowDist = lm_InitDeltas(&vDelta, &vRight, &xDelta, &xDeltaDelta);
			xDelta0 = xDelta;

			pSrcLine = pSrc;
			pDestLine = pDest;

			if (bShow)
			{
				y = height;
				while (y--)
				{
					curDist = rowDist;
					xDelta = xDelta0;
					pSrcPixel = pSrcLine;
					pDestPixel = pDestLine;

					x = width;
					while (x--)
					{
						if (curDist < radiusSqr)
						{
							*pDestPixel = color;
							bChanged = TRUE;
						}
						else
						{
							*pDestPixel = *pSrcPixel;
						}

						curDist += xDelta;
						xDelta += xDeltaDelta;
						pDestPixel++;
						pSrcPixel++;
					}

					pSrcLine += srcPitch >> 1;
					pDestLine += destPitch >> 1;
					rowDist += rowDelta;
					rowDelta += rowDeltaDelta;
				}
			}
			else
			{
				y = height;
				while (y--)
				{
					curDist = rowDist;
					xDelta = xDelta0;
					pSrcPixel = pSrcLine;
					pDestPixel = pDestLine;

					x = width;
					while (x--)
					{
						if (curDist < radiusSqr)
						{
							index = (long)((1.0f - curDist*invRadiusSqr) * -63.0f);
							scale = g_LMLightScale[-index];

							outColor[0] = (*pSrcPixel & 0xF800) >> 8;
							outColor[0] += lm_FixedMul(scale, addColor[0]);
							outColor[1] = (*pSrcPixel & 0x7E0) >> 3;
							outColor[1] += lm_FixedMul(scale, addColor[1]);
							outColor[2] = (*pSrcPixel & 0x1F) << 3;
							outColor[2] += lm_FixedMul(scale, addColor[2]);

							// RETAIL BUG: the clamp table gives 0..255 at
							// [256..511], thus [value + 255] is (value - 1).
							*pDestPixel = LM_RGB565(g_ClampTable[outColor[0] + 255],
								g_ClampTable[outColor[1] + 255], g_ClampTable[outColor[2] + 255]);
							bChanged = TRUE;
						}
						else
						{
							*pDestPixel = *pSrcPixel;
						}

						curDist += xDelta;
						xDelta += xDeltaDelta;
						pDestPixel++;
						pSrcPixel++;
					}

					pSrcLine += srcPitch >> 1;
					pDestLine += destPitch >> 1;
					rowDist += rowDelta;
					rowDelta += rowDeltaDelta;
				}
			}

			// The next light adds to the result of this one.
			pSrc = pDest;
			srcPitch = destPitch;
		}
	}
	else
	{
		memcpy(pDest, pSrc, width*height*2);
	}

	return(bChanged);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	lm_InitClampTable   [0x10031630]
// ----------------------------------------------------------------------- //

void lm_InitClampTable()
{
	WORD i;

	for (i=0; i < 256; i++)
	{
		g_ClampTable[i] = 0;
		g_ClampTable[i+256] = i;
		g_ClampTable[i+512] = 255;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	lm_SetLightSaturate   [0x100315d0]
//
//	PURPOSE:	Makes the light scale table. ReadConsoleVariables gives
//				it LightSaturate.
// ----------------------------------------------------------------------- //

void lm_SetLightSaturate(float saturate)
{
	WORD i;
	float val;

	for (i=0; i < 64; i++)
	{
		val = (float)i * (1.0f / 63.0f);
		val *= saturate;
		if (val > 1.0f)
			val = 1.0f;

		g_LMLightScale[i] = (long)(val * 65536.0f);
	}
}
