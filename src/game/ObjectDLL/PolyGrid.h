// PolyGrid.h -- PolyGrid, a surface that moves. Not complete.
//
// object.lto 0x100f7f80. The names of the functions are ours.

#ifndef __POLYGRID_H__
#define __POLYGRID_H__

#include "BaseClass.h"

class PolyGrid : public CBaseClass
{
	public:

		void		Setup(DVector *pMin, DVector *pMax, DVector *pTroughColor, DVector *pCrestColor,
						char *pSprite, float fXScaleMin, float fXScaleMax, float fYScaleMin, float fYScaleMax,
						float fXScaleDuration, float fYScaleDuration, float fXPan, float fYPan,
						float fAlpha, DDWORD nPolies);			// 0x100f7f80
};

#endif  // __POLYGRID_H__
