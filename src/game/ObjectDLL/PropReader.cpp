// PropReader.cpp -- reads the properties of the object that the engine makes.
//
// object.lto 0x10053340 to 0x10053850.

#include "PropReader.h"

extern ServerDE	*g_pServerDE;


PropReader::PropReader()
{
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
