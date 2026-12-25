// ExternalFloat.cpp -- one number of the file external_data.txt.
//
// object.lto 0x1007d970 to 0x1007d9b7. The names are ours.

#include "ExternalData.h"
#include "Print.h"


void ExternalFloat::Load(char *pHeader, char *pItem, float fDefault)
{
	if(g_ExternalData.GetFloat(pHeader, pItem, &m_fValue))
		m_bFound = true;
	else
	{
		m_fValue = fDefault;
		m_bFound = false;
		ConsolePrintf("Could not find '%s' for '%s' in external_data.txt!!", pItem, pHeader);
	}
}
