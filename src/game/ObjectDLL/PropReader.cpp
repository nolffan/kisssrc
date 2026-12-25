// PropReader.cpp -- reads the properties of the object that the engine makes.
//
// object.lto 0x10053340 to 0x10053760. The names are ours.

#include <string.h>
#include "PropReader.h"

extern ServerDE	*g_pServerDE;


static inline void CopyString(char *pDest, char *pSrc, int nMax)
{
	if(pSrc && pSrc[0])
	{
		strncpy(pDest, pSrc, nMax);
		pDest[nMax] = 0;
	}
	else
		pDest[0] = 0;
}


PropReader::PropReader()
{
}


bool PropReader::GetVector(DVector *pVal, char *pName)
{
	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		*pVal = m_Prop.m_Vec;
		return true;
	}

	return false;
}


bool PropReader::GetFloat(float *pVal, char *pName)
{
	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		*pVal = m_Prop.m_Float;
		return true;
	}

	return false;
}


bool PropReader::GetBool(bool *pVal, char *pName)
{
	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		*pVal = (DBYTE)m_Prop.m_Bool != 0;
		return true;
	}

	return false;
}


bool PropReader::GetString256(char *pVal, char *pName)
{
	CopyString(pVal, "", 255);

	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		CopyString(pVal, m_Prop.m_String, 255);
		return true;
	}

	return false;
}


bool PropReader::GetString128(char *pVal, char *pName)
{
	CopyString(pVal, "", 127);

	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		CopyString(pVal, m_Prop.m_String, 127);
		return true;
	}

	return false;
}


bool PropReader::GetString32(char *pVal, char *pName)
{
	CopyString(pVal, "", 31);

	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		CopyString(pVal, m_Prop.m_String, 31);
		return true;
	}

	return false;
}


bool PropReader::GetString16(char *pVal, char *pName)
{
	CopyString(pVal, "", 15);

	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		CopyString(pVal, m_Prop.m_String, 15);
		return true;
	}

	return false;
}


bool PropReader::GetRotation(DRotation *pVal, char *pName)
{
	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		pVal->m_Vec.x = m_Prop.m_Rotation.m_Vec.x;
		pVal->m_Vec.y = m_Prop.m_Rotation.m_Vec.y;
		pVal->m_Vec.z = m_Prop.m_Rotation.m_Vec.z;
		pVal->m_Spin = m_Prop.m_Rotation.m_Spin;
		return true;
	}

	return false;
}


bool PropReader::GetLong(long *pVal, char *pName)
{
	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		*pVal = m_Prop.m_Long;
		return true;
	}

	return false;
}


bool PropReader::GetString(char **pVal, char *pName)
{
	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		*pVal = m_Prop.m_String;
		return true;
	}

	*pVal = 0;
	return false;
}


bool PropReader::GetByte(DBYTE *pVal, char *pName)
{
	if(g_pServerDE->GetPropGeneric(pName, &m_Prop) == DE_OK)
	{
		*pVal = (DBYTE)m_Prop.m_Bool;
		return true;
	}

	return false;
}
