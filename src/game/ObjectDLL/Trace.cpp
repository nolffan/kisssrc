// Trace.cpp -- the filters of the rays.
//
// object.lto 0x10102730 to 0x101027e0. The names are ours.

#include "Trace.h"


DBOOL FilterObject(HOBJECT hObject, void *pUserData)
{
	if(!hObject)
		return DFALSE;
	bool bOther = (hObject != (HOBJECT)pUserData);
	return bOther;
}


DBOOL TraceFilterWorld(HOBJECT hObject, void *pUserData)
{
	DDWORD dwType;
	g_pCommonLT->GetObjectType(hObject, &dwType);
	bool bWorld = (dwType == OT_WORLDMODEL);
	return bWorld;
}


DBOOL FilterWorld(HOBJECT hObject, void *pUserData)
{
	HOBJECT hWorld = 0;
	if(g_pPhysicsLT->GetWorldObject(&hWorld) == DE_OK && hWorld == hObject)
		return DTRUE;

	if(g_pServerDE->GetObjectType(hObject) != OT_WORLDMODEL)
		return DFALSE;

	bool bSolid = (g_pServerDE->GetObjectFlags(hObject) & FLAG_SOLID) != 0;
	return bSolid;
}
