// Random.h -- random numbers and colors.
//
// object.lto 0x100d66d0 to 0x100d6b30. The names are ours.

#ifndef __RANDOM_H__
#define __RANDOM_H__

#include "cpp_server_de.h"

float	Random();									// 0x100d66d0: 0 to 1
int		RandomInt(int nMax);						// 0x100d66f0: 0 to nMax; for -1, -1 to 0
int		RandomInt(int nMin, int nMax);				// 0x100d6720
float	Random(float fMin, float fMax);				// 0x100d6760
float	RandomOffset(float fRange, float fOffset);	// 0x100d6790: 0 to fRange, less fOffset
D_WORD	ColorTo565(DVector *pColor);				// 0x100d67b0: the parts are 0 to 255
void	HueToColor(float fHue, float *pR, float *pG, float *pB);		// 0x100d6800: the hue is 0 to 100
void	HueToColor(float fHue, float fLight, DVector *pColor);		// 0x100d69a0
float	RandomSpread(float fCenter, float fLow, float fHigh);		// 0x100d6aa0
float	RandomSpread(float fCenter, float fRange);	// 0x100d6af0

#endif  // __RANDOM_H__
