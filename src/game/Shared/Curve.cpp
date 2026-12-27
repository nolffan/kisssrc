// Curve.cpp -- a function that some points give, with a line between two points.
//
// object.lto 0x10102bd0 to 0x10102eb0. The names are ours.

#include "Curve.h"


CurvePoint::CurvePoint()
{
	x = 0.0f;
	y = 0.0f;
	m_fSlope = 0.0f;
}


void CurvePoint::operator=(const CurvePoint &other)
{
	x = other.x;
	y = other.y;
	m_fSlope = other.m_fSlope;
}


void CurvePoint::SetSlope(CurvePoint *pNext)
{
	m_fSlope = 0.0f;
	if(x > pNext->x)
		return;
	if(x == pNext->x)
		m_fSlope = 0.0f;
	m_fSlope = (pNext->y - y) / (pNext->x - x);
}


Curve::Curve()
{
	m_nPoints = 0;
	m_pPoints = 0;
}


Curve::~Curve()
{
	if(m_pPoints)
	{
		delete[] m_pPoints;
		m_pPoints = 0;
	}
}


float Curve::GetEnd()
{
	if(m_nPoints < 1)
		return 0.0f;
	return m_pPoints[m_nPoints-1].x;
}


void Curve::SetLine(float x1, float y1, float x2, float y2)
{
	AddPoint(x1, y1);
	AddPoint(x2, y2);
}


// The points must come in the sequence of x.
void Curve::AddPoint(float x, float y)
{
	if(!m_nPoints)
	{
		m_pPoints = new CurvePoint[1];
		m_pPoints->x = x;
		m_pPoints->y = y;
		m_nPoints = 1;
		return;
	}

	if(x < m_pPoints[m_nPoints-1].x)
		return;

	CurvePoint *pNew = new CurvePoint[m_nPoints+1];
	for(int i=0; i < m_nPoints; i++)
		pNew[i] = m_pPoints[i];
	if(m_pPoints)
	{
		delete[] m_pPoints;
		m_pPoints = 0;
	}
	m_pPoints = pNew;
	m_pPoints[m_nPoints].x = x;
	m_pPoints[m_nPoints].y = y;
	m_pPoints[m_nPoints-1].SetSlope(&m_pPoints[m_nPoints]);
	m_nPoints++;
}


float Curve::Get(float x)
{
	if(m_nPoints < 1)
		return 0.0f;
	if(x <= m_pPoints[0].x)
		return m_pPoints[0].y;
	if(x >= m_pPoints[m_nPoints-1].x)
		return m_pPoints[m_nPoints-1].y;
	if(m_nPoints == 2)
		return m_pPoints[0].Get(x);

	int nHigh = m_nPoints - 2;
	int nLow = 0;
	while(nHigh != nLow)
	{
		if(nHigh == nLow + 1)
		{
			if(x >= m_pPoints[nHigh].x)
				return m_pPoints[nHigh].Get(x);
			return m_pPoints[nLow].Get(x);
		}

		int nMid = (nLow + nHigh) / 2;
		if(x >= m_pPoints[nMid].x)
			nLow = nMid;
		else
			nHigh = nMid - 1;
	}
	return m_pPoints[nLow].Get(x);
}
