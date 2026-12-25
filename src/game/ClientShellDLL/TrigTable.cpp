// TrigTable.cpp -- a table of sines.
//
// cshell.dll 0x200dc2f0 to 0x200dc4e0. The names are ours.

#include <math.h>
#include "TrigTable.h"

TrigTable	g_TrigTable;


TrigTable::TrigTable()
{
	m_pSines = 0;
	m_nSize = NUM_SINES;
	m_pSines = new float[NUM_SINES];
	m_nHalf = NUM_SINES / 2;
	m_nQuarter = NUM_SINES / 4;
	m_nThreeQuarters = NUM_SINES * 3 / 4;

	for(int i=0; i < NUM_SINES; i++)
		m_pSines[i] = (float)sin(i * (MATH_CIRCLE / NUM_SINES));

	m_fDegrees = NUM_SINES / 360.0f;
	m_fRadians = NUM_SINES / MATH_CIRCLE;
}


TrigTable::~TrigTable()
{
	if(m_pSines)
	{
		delete m_pSines;
		m_pSines = 0;
	}
}


static inline float GetCos(int i)
{
	if(i >= g_TrigTable.m_nQuarter)
		return g_TrigTable.m_pSines[i - g_TrigTable.m_nQuarter];
	return g_TrigTable.m_pSines[g_TrigTable.m_nThreeQuarters + i];
}


float SinDegrees(int nAngle)
{
	return g_TrigTable.m_pSines[(int)(nAngle * g_TrigTable.m_fDegrees)];
}


float CosDegrees(int nAngle)
{
	return GetCos((int)(nAngle * g_TrigTable.m_fDegrees));
}


float SinDegrees(float fAngle)
{
	return g_TrigTable.m_pSines[(int)(g_TrigTable.m_fDegrees * fAngle)];
}


float CosDegrees(float fAngle)
{
	return GetCos((int)(g_TrigTable.m_fDegrees * fAngle));
}


float SinRadians(float fAngle)
{
	return g_TrigTable.m_pSines[(int)(g_TrigTable.m_fRadians * fAngle)];
}


float CosRadians(float fAngle)
{
	return GetCos((int)(g_TrigTable.m_fRadians * fAngle));
}
