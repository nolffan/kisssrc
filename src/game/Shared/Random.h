// Random.h -- random numbers and colors.
//
// object.lto 0x100d66d0 to 0x100d6b30. The names are ours.

#ifndef __RANDOM_H__
#define __RANDOM_H__

#include "GameEngine.h"

float	Random();									// 0x100d66d0, 0x200c3020: 0 to 1
int		RandomInt(int nMax);						// 0x100d66f0, 0x200c3040: 0 to nMax; for -1, -1 to 0
int		RandomInt(int nMin, int nMax);				// 0x100d6720
float	Random(float fMin, float fMax);				// 0x100d6760, 0x200c30b0
float	RandomOffset(float fRange, float fOffset);	// 0x100d6790, 0x200c30e0: 0 to fRange, less fOffset
D_WORD	ColorTo565(DVector *pColor);				// 0x100d67b0, 0x200c3100: the parts are 0 to 255
#ifdef CLIENTSHELL
void	ColorFrom565(D_WORD nColor, DVector *pColor);	// 0x200c3150
bool	IsNear(DVector *pPos1, DVector *pPos2);			// 0x200c31a0: closer than 0.001 on each axis
#endif
void	HueToColor(float fHue, float *pR, float *pG, float *pB);		// 0x100d6800, 0x200c3240: the hue is 0 to 100
void	HueToColor(float fHue, float fLight, DVector *pColor);		// 0x100d69a0, 0x200c33e0
float	RandomSpread(float fCenter, float fLow, float fHigh);		// 0x100d6aa0
float	RandomSpread(float fCenter, float fRange);	// 0x100d6af0, 0x200c3530

#endif  // __RANDOM_H__
