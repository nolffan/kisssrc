// ColorCurve.cpp -- a curve for each of the three parts of a color.
//
// cshell.dll 0x200e2470 to 0x200e2650. The names are ours.

#include "ColorCurve.h"


ColorCurve::ColorCurve()
{
}


ColorCurve::~ColorCurve()
{
}


void ColorCurve::SetLine(float x1, DVector *pColor1, float x2, DVector *pColor2)
{
	m_Red.SetLine(x1, pColor1->x, x2, pColor2->x);
	m_Green.SetLine(x1, pColor1->y, x2, pColor2->y);
	m_Blue.SetLine(x1, pColor1->z, x2, pColor2->z);
}


void ColorCurve::AddPoint(float x, DVector *pColor)
{
	m_Red.AddPoint(x, pColor->x);
	m_Green.AddPoint(x, pColor->y);
	m_Blue.AddPoint(x, pColor->z);
}


void ColorCurve::AddPoint(float x, float r, float g, float b)
{
	m_Red.AddPoint(x, r);
	m_Green.AddPoint(x, g);
	m_Blue.AddPoint(x, b);
}


void ColorCurve::Get(float x, DVector *pColor)
{
	pColor->x = m_Red.Get(x);
	pColor->y = m_Green.Get(x);
	pColor->z = m_Blue.Get(x);
}
