// ColorCurve.h -- a curve for each of the three parts of a color.
//
// cshell.dll 0x200e2470 to 0x200e2650. The names are ours.

#ifndef __COLORCURVE_H__
#define __COLORCURVE_H__

#include "GameEngine.h"
#include "Curve.h"

// The size is 0x18.
class ColorCurve
{
	public:

						ColorCurve();			// 0x200e2470
						~ColorCurve();			// 0x200e24d0

		void			SetLine(float x1, DVector *pColor1, float x2, DVector *pColor2);	// 0x200e2530
		void			AddPoint(float x, DVector *pColor);					// 0x200e2590
		void			AddPoint(float x, float r, float g, float b);		// 0x200e25d0
		void			Get(float x, DVector *pColor);						// 0x200e2610

		Curve			m_Red;				// +0x00
		Curve			m_Green;			// +0x08
		Curve			m_Blue;				// +0x10
};

#endif  // __COLORCURVE_H__
