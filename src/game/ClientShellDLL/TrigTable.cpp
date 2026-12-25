// TrigTable.cpp -- a table of sines.
//
// cshell.dll 0x200dc2f0 to 0x200dc4e0. The names are ours.

#include <math.h>
#include "TrigTable.h"

TrigTable	g_TrigTable;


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
