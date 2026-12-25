// Random.cpp -- random numbers and colors.
//
// object.lto 0x100d66d0 to 0x100d6b30. The names are ours.

#include <stdlib.h>
#include <math.h>
#include "Random.h"


float Random()
{
	return rand() * (1.0f / RAND_MAX);
}


int RandomInt(int nMax)
{
	if(nMax == -1)
		return rand() % 2 - 1;

	return rand() % (nMax + 1);
}


int RandomInt(int nMin, int nMax)
{
	int nRange = nMax - nMin + 1;

	if(nRange == 0)
	{
		if(rand() & 1)
			return nMin;
		return nMax;
	}

	return rand() % nRange + nMin;
}


float Random(float fMin, float fMax)
{
	float fRand = rand() * (1.0f / RAND_MAX);
	return fRand * (fMax - fMin) + fMin;
}


float RandomOffset(float fRange, float fOffset)
{
	float fRand = rand() * (1.0f / RAND_MAX);
	return fRand * fRange - fOffset;
}


D_WORD ColorTo565(DVector *pColor)
{
	return (D_WORD)((((D_WORD)pColor->x & 0xfff8) << 8) | ((((DDWORD)pColor->y >> 2) & 0x3f) << 5) | (((DDWORD)pColor->z >> 3) & 0x1f));
}


#ifdef CLIENTSHELL
// The parts are 0 to 248 (252 for green).
void ColorFrom565(D_WORD nColor, DVector *pColor)		// 0x200c3150
{
	pColor->x = (float)(int)((nColor >> 8) & 0xf8);
	pColor->y = (float)(int)((nColor >> 3) & 0xfc);
	pColor->z = (float)(int)((nColor & 0x1f) << 3);
}


// Nothing calls this function in retail.
bool IsNear(DVector *pPos1, DVector *pPos2)			// 0x200c31a0
{
	DVector vDiff;

	VEC_SUB(vDiff, *pPos1, *pPos2);
	if(vDiff.x >= -0.001f && vDiff.x <= 0.001f && vDiff.y >= -0.001f && vDiff.y <= 0.001f && vDiff.z >= -0.001f && vDiff.z <= 0.001f)
		return true;
	return false;
}
#endif


void HueToColor(float fHue, float *pR, float *pG, float *pB)
{
	*pR = 0.0f;
	*pG = 0.0f;
	*pB = 0.0f;

	if(fHue > 16.667f && fHue < 83.333f)
	{
		if(fHue >= 33.333f && fHue <= 66.666f)
			*pR = 0.0f;
		else if(fHue < 33.333f)
			*pR = (33.333f - fHue) * (1.0f / 16.666f);
		else
			*pR = (fHue - 66.666f) * (1.0f / 16.666f);
	}
	else
		*pR = 1.0f;

	if(fHue >= 16.666f && fHue <= 50.0f)
		*pG = 1.0f;
	else if(fHue >= 66.666f)
		*pG = 0.0f;
	else if(fHue < 16.666f)
		*pG = fHue * (1.0f / 16.666f);
	else if(fHue > 50.0f)
		*pG = (66.666f - fHue) * (1.0f / 16.666f);

	if(fHue >= 50.0f && fHue <= 83.333f)
		*pB = 1.0f;
	else if(fHue <= 33.333f)
		*pB = 0.0f;
	else if(fHue < 50.0f)
		*pB = (fHue - 33.333f) * (1.0f / 16.666f);
	else if(fHue > 83.333f)
		*pB = (100.0f - fHue) * (1.0f / 16.666f);
}


void HueToColor(float fHue, float fLight, DVector *pColor)
{
	float r, g, b;

	HueToColor(fHue, &r, &g, &b);

	if(fLight > 1.0f)
	{
		fLight -= 1.0f;

		r += (1.0f - r) * fLight;
		if(r > 1.0f)
			r = 1.0f;

		g += (1.0f - g) * fLight;
		if(g > 1.0f)
			g = 1.0f;

		b += (1.0f - b) * fLight;
		if(b > 1.0f)
			b = 1.0f;
	}
	else
	{
		r *= fLight;
		g *= fLight;
		b *= fLight;
	}

	pColor->x = r;
	pColor->y = g;
	pColor->z = b;
}


float RandomSpread(float fCenter, float fLow, float fHigh)
{
	float fSin = (float)sin(Random(MATH_PI/2, MATH_PI*3/2));
	float fRange = (fSin < 0.0f) ? fCenter * fLow : fCenter * fHigh - fCenter;

	return Random(0.0f, fRange) * fSin + fCenter;
}


float RandomSpread(float fCenter, float fRange)
{
	float fSin = (float)sin(Random(MATH_PI/2, MATH_PI*3/2));

	return Random(0.0f, fCenter * fRange) * fSin + fCenter;
}
