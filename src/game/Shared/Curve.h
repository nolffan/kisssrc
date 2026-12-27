// Curve.h -- a function that some points give, with a line between two points.
//
// object.lto 0x10102bd0 to 0x10102eb0. The names are ours.

#ifndef __CURVE_H__
#define __CURVE_H__

// The size is 0x0c.
struct CurvePoint
{
				CurvePoint();								// 0x10102bd0

	void		operator=(const CurvePoint &other);			// 0x10102be0
	void		SetSlope(CurvePoint *pNext);				// 0x10102c00, 0x200e21a0
	float		Get(float fX)		{return (fX - x) * m_fSlope + y;}

	float		x;
	float		y;				// +0x04
	float		m_fSlope;		// +0x08: of the line to the next point
};

class Curve
{
	public:

					Curve();										// 0x10102c40
					~Curve();										// 0x10102c50

		void		SetLine(float x1, float y1, float x2, float y2);	// 0x10102c70, 0x200e2230
		void		AddPoint(float x, float y);						// 0x10102ca0, 0x200e2260
		float		GetEnd();										// 0x200e2210: the x of the last point
		float		Get(float x);									// 0x10102db0

		CurvePoint	*m_pPoints;
		int			m_nPoints;		// +0x04
};

#endif  // __CURVE_H__
