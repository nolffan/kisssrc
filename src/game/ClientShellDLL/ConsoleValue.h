// ConsoleValue.h -- the values of the console variables that the effects read. (The name is ours.)

#ifndef __CONSOLEVALUE_H__
#define __CONSOLEVALUE_H__

#include "ClientGlobals.h"

// True if the variable is there, and is not 0.
inline bool IsConsoleVarOn(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	return hVar && g_pCommonLT->GetVarValueFloat(hVar) != 0.0f;
}

inline bool IsConsoleVarOff(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	return !hVar || g_pCommonLT->GetVarValueFloat(hVar) == 0.0f;
}

inline bool IsConsoleVarOne(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	return hVar && g_pCommonLT->GetVarValueFloat(hVar) == 1.0f;
}

#endif  // __CONSOLEVALUE_H__
