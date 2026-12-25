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


#ifdef CLIENTSHELL
DBOOL FilterNotContainer(HOBJECT hObject, void *pUserData)
{
	if(!hObject)
		return DFALSE;
	if(hObject == (HOBJECT)pUserData)
		return DFALSE;

	DDWORD dwType;
	g_pCommonLT->GetObjectType(hObject, &dwType);
	bool bOk = (dwType != OT_CONTAINER);
	return bOk;
}


// The same as FilterNotContainer.
DBOOL FilterNotContainer2(HOBJECT hObject, void *pUserData)
{
	if(!hObject)
		return DFALSE;
	if(hObject == (HOBJECT)pUserData)
		return DFALSE;

	DDWORD dwType;
	g_pCommonLT->GetObjectType(hObject, &dwType);
	bool bOk = (dwType != OT_CONTAINER);
	return bOk;
}
#endif


DBOOL TraceFilterWorld(HOBJECT hObject, void *pUserData)
{
	DDWORD dwType;
	g_pCommonLT->GetObjectType(hObject, &dwType);
	bool bWorld = (dwType == OT_WORLDMODEL);
	return bWorld;
}


#ifdef CLIENTSHELL
DBOOL FilterOtherWorld(HOBJECT hObject, void *pUserData)
{
	DDWORD dwType;
	g_pCommonLT->GetObjectType(hObject, &dwType);
	if((HOBJECT)pUserData == hObject)
		return DFALSE;
	bool bWorld = (dwType == OT_WORLDMODEL);
	return bWorld;
}
#endif


DBOOL FilterWorld(HOBJECT hObject, void *pUserData)
{
	HOBJECT hWorld = 0;
	if(g_pPhysicsLT->GetWorldObject(&hWorld) == DE_OK && hWorld == hObject)
		return DTRUE;

	if(g_pGameDE->GetObjectType(hObject) != OT_WORLDMODEL)
		return DFALSE;

	bool bSolid = (g_pGameDE->GetObjectFlags(hObject) & FLAG_SOLID) != 0;
	return bSolid;
}
