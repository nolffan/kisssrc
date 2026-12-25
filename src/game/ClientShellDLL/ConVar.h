// ConVar.h -- the values of console variables. (The names are ours.)

#ifndef __CONVAR_H__
#define __CONVAR_H__

#include "GameEngine.h"

// 0 if there is no such variable.
inline float GetVarFloat(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(!hVar)
		return 0.0f;
	return g_pCommonLT->GetVarValueFloat(hVar);
}

// NULL if there is no such variable.
inline char* GetVarString(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(!hVar)
		return 0;
	return g_pCommonLT->GetVarValueString(hVar);
}

inline bool IsVarOn(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(!hVar)
		return false;
	return g_pCommonLT->GetVarValueFloat(hVar) != 0.0f;
}

#endif  // __CONVAR_H__
