//------------------------------------------------------------------
//
//	FILE	  : concommand.cpp
//
//	PURPOSE	  : The console variables and commands (the console
//              state), and the console line parser (ConParse).
//
//	NOTE	  : In both binaries. Client.exe 0x414440..0x415180,
//              server.dll 0x10003e38..0x100047b5. The name is from the
//              LithTech 3.x engine (shared/src/concommand.cpp): the
//              functions have its cc_ names. In 3.x the parser is in
//              conparse.cpp; here it is in the same object (it is
//              between cc_PrintVarDescription and the client console
//              in Client.exe, and it ends server.dll's range).
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "console.h"
#include <ctype.h>
#include "dhashtable.h"


// Defined in other files (to headers at integration)

	// The hash table of the engine: dhashtable.h.

	// Makes the LASM machine. Not zero if it fails. (lasm.cpp; name ours)
	int				lasm_CreateMachine(LasmMachine **ppMachine);					// Client 0x4307e0, server 0x10011eae


// The hash type of the two hash tables (3.x: HASH_STRING_NOCASE).
#define HASH_STRING_NOCASE	1

// What cp_GetNextToken finds.
#define GNT_NoToken			0
#define GNT_GotToken		1
#define GNT_GotSemicolon	2


// Prototypes...

static char* cc_AddString(ConsoleState *pState, char *pName);
static LTCommandVar* cc_AddConsoleVar(ConsoleState *pState, char *pName, DDWORD owner);
static void cc_SetEngineVar(ConsoleState *pState, LTCommandVar *pVar);
static LTEngineVar* cc_FindEngineVar(ConsoleState *pState, char *pName);

int cp_Parse(char *pCommand, char **pNewCommandPos, char *argBuffer, char **argPointers, int *nArgs);
static int cp_GetNextToken(char *&pCurPos, char *&pTokenPos);

// KISS (names ours).
char	*g_ResourceDirs[MAX_RESOURCEDIRS];	// server 0x10049770
DDWORD	g_nResourceDirs;					// server 0x100497c0
char	*g_pLocalDir;						// server 0x100497c4


// ------------------------------------------------------------------ //
// Helpers..
// ------------------------------------------------------------------ //

inline char cc_Toupper(char theChar)
{
	if(theChar >= 'a' && theChar <= 'z')
		return 'A' + (theChar - 'a');
	else
		return theChar;
}

// Client.exe expands it in each caller. server.dll calls one copy
// (0x1000412d).
inline int cc_UpperStrcmp(char *pStr1, char *pStr2)
{
	for(;;)
	{
		if(cc_Toupper(*pStr1) != cc_Toupper(*pStr2))
			return 0;

		if(*pStr1 == 0)
			return 1;

		++pStr1;
		++pStr2;
	}
}


// ------------------------------------------------------------------ //
// Main functions.
// ------------------------------------------------------------------ //

// Client 0x414440, server 0x10003e38. The print function of the LASM
// machine. server.dll formats the message and does not print it.
void cc_PrintStringColor(DBYTE r, DBYTE g, DBYTE b, char *pMsg, ...)
{
	va_list marker;
	char msg[256];

	va_start(marker, pMsg);
#ifdef KISSSRC_MODERN
	// M-B42.
	_vsnprintf(msg, sizeof(msg) - 1, pMsg, marker);
	msg[sizeof(msg) - 1] = 0;
#else
	vsprintf(msg, pMsg, marker);
#endif
	va_end(marker);

	#ifdef LT_CLIENT_BUILD
		con_PrintString(CONRGB(r,g,b), 0, msg);
	#endif
}


// Client 0x4144a0, server 0x10003e59.
void cc_HandleCommand(ConsoleState *pState, char *pCommand, DDWORD owner, DDWORD setter, DDWORD create)
{
	cc_HandleCommand2(pState, pCommand, 0, owner, setter, create);
}


// Client 0x4144c0, server 0x10003e6c.
void cc_HandleCommand2(ConsoleState *pState, char *pCommand, DDWORD flags, DDWORD owner, DDWORD setter, DDWORD create)
{
	cc_HandleCommand3(pState, pCommand, flags, 0, owner, setter, create);
}


// Client 0x4144e0, server 0x10003e83.
// KISS: cc_SetConsoleVariable does the work for a variable ("+", "-",
// the callbacks); the "!" value is gone.
void cc_HandleCommand3(ConsoleState *pState, char *pCommand, DDWORD flags, DDWORD varFlags,
	DDWORD owner, DDWORD setter, DDWORD create)
{
	LTCommandVar *pVar;
	DLink *pCur;
	LTExtraCommandStruct *pExtraCommand;
	ConParse parse;


	if(pCommand[0] == '#')
	{
		// Run this line in normal mode.
		++pCommand;
	}
	else if(pCommand[0] == '$')
	{
		// Toggle LASM mode.
		pState->m_bLasmMode = !pState->m_bLasmMode;
		if(pState->m_bLasmMode)
			pState->ConsolePrint("---- Entering LASM mode ----");
		else
			pState->ConsolePrint("---- Exiting LASM mode ----");

		return;
	}
	else if(pState->m_bLasmMode)
	{
		// Give the line to the LASM machine.
		if(!pState->m_pLasm)
		{
			if(lasm_CreateMachine(&pState->m_pLasm))
			{
				pState->ConsolePrint("Unable to create LASM manager");
				return;
			}

			pState->m_pLasm->ConsolePrint = pState->ConsolePrint;
			pState->m_pLasm->PrintStringColor = cc_PrintStringColor;
			pState->m_pLasm->m_pConsoleState = pState;
		}

		pState->m_pLasm->Execute(pState->m_pLasm, pCommand);
		return;
	}

	parse.Init(pCommand);
	while(parse.Parse())
	{
		if(parse.m_nArgs > 0)
		{
			// Forward the command to command structs.
			if(!(flags & CC_NOCOMMANDS))
			{
				pCur = pState->m_ExtraCommands.m_pNext;
				while(pCur != &pState->m_ExtraCommands)
				{
					pExtraCommand = (LTExtraCommandStruct*)pCur->m_pData;

					if(cc_UpperStrcmp(pExtraCommand->pCmdName, parse.m_Args[0]))
					{
						pExtraCommand->fn(parse.m_nArgs-1, &parse.m_Args[1]);
						goto NextCommand;
					}

					pCur = pCur->m_pNext;
				}
			}

			// Treat it like a variable.
			if(parse.m_nArgs == 2)
			{
				if(flags & CC_NOVARS)
					continue;

				cc_SetConsoleVariable(pState, parse.m_Args[0], parse.m_Args[1], owner, setter, create, varFlags);
			}
			else if(parse.m_nArgs == 1)
			{
				pVar = cc_FindConsoleVar(pState, parse.m_Args[0]);
				if(pVar)
					cc_PrintVarDescription(pState, pVar);
			}
		}

		NextCommand:;
	}
}


// KISS server 0x10004f05 (name ours). Sets the value. FALSE if the
// variable has this value.
static BOOL cc_SetVarValue(ConsoleState *pState, LTCommandVar *pVar, char *pValue)
{
	char *pString;

	if(pVar->pStringVal && strcmp(pVar->pStringVal, pValue)==0)
		return FALSE;

	if(strlen(pValue) < VARBUF_LEN)
	{
		// Put it in its own buffer so we don't have to allocate or search.
		strcpy(pVar->m_Buffer, pValue);
		pString = pVar->m_Buffer;
	}
	else
	{
		pString = cc_AddString(pState, pValue);
	}

	pVar->pStringVal = pString;
	pVar->floatVal = (float)atof(pValue);
	return TRUE;
}


// Client 0x4148a0, server 0x1000416e.
static char* cc_AddString(ConsoleState *pState, char *pName)
{
	HHashElement *hElement;
	int nStrLen;

	nStrLen = strlen(pName);

	// See if it's in the hash table.
	hElement = hs_FindElement(pState->m_StringHash, pName, nStrLen + 1);
	if(!hElement)
	{
		// Make a new one...
		hElement = hs_AddElement(pState->m_StringHash, pName, nStrLen + 1);
		if(!hElement)
			return NULL;
	}

	return (char*)hs_GetElementKey(hElement, NULL);
}


// KISS server 0x10004fa1 (name ours). Makes a variable with a value,
// if the setter can make it.
static LTCommandVar* cc_CreateVar(ConsoleState *pState, char *pName, char *pValue,
	DDWORD owner, DDWORD setter, DDWORD create, DDWORD varFlags)
{
	LTCommandVar *pVar;

	if(create == VARCREATE_NONE)
		return NULL;

	if(create == VARCREATE_ENGINE && !cc_FindEngineVar(pState, pName))
		return NULL;

	if(setter == VARSETTER_CLIENT)
	{
		if(owner != VAROWNER_CLIENT && owner != VAROWNER_SHARED)
			return NULL;
	}
	else if(setter == VARSETTER_FROMSERVER)
	{
		if(owner == VAROWNER_CLIENT || owner == VAROWNER_SERVERONLY)
			return NULL;
	}
	else if(setter == VARSETTER_SERVER)
	{
		if(owner == VAROWNER_CLIENT)
			return NULL;
	}
	else if(setter == VARSETTER_FROMCLIENT)
	{
		if(owner != VAROWNER_SHARED)
			return NULL;
	}

	pVar = cc_AddConsoleVar(pState, pName, owner);
	if(!pVar)
		return NULL;

	pVar->m_VarFlags = varFlags;
	cc_SetVarValue(pState, pVar, pValue);
	cc_SetEngineVar(pState, pVar);

	if(pState->NewVar)
		pState->NewVar(pState, pVar, setter);

	return pVar;
}


// Client 0x414900, server 0x100041b5.
static LTCommandVar* cc_AddConsoleVar(ConsoleState *pState, char *pName, DDWORD owner)
{
	LTCommandVar *pVar;
	HHashElement *hElement;
	int nStrLen;

	nStrLen = strlen(pName);

	// See if it's in the hash table.
	hElement = hs_FindElement(pState->m_VarHash, pName, nStrLen + 1);
	if(hElement)
		return (LTCommandVar*)hs_GetElementUserData(hElement);

	// Make a new one...
	pVar = (LTCommandVar*)pState->Alloc(sizeof(LTCommandVar));
	if(!pVar)
		return NULL;
	memset(pVar, 0, sizeof(LTCommandVar));

	// Add to the var hash table...
	hElement = hs_AddElement(pState->m_VarHash, pName, nStrLen + 1);
	if(!hElement)
	{
		pState->Free(pVar);
		return NULL;
	}

	// Setup member variables...
	pVar->pVarName = (char*)hs_GetElementKey(hElement, NULL);
	pVar->hElement = hElement;
	hs_SetElementUserData(hElement, pVar);
	pVar->m_Owner = owner;

	return pVar;
}


// Client 0x4149b0, server 0x10004238.
static void cc_SetEngineVar(ConsoleState *pState, LTCommandVar *pVar)
{
	LTEngineVar *pEngineVar = cc_FindEngineVar(pState, pVar->pVarName);

	if(pEngineVar)
	{
		if(pEngineVar->pCommandVarAddress)
			*pEngineVar->pCommandVarAddress = pVar;

		if(pEngineVar->pValueAddressFloat)
			*pEngineVar->pValueAddressFloat = pVar->floatVal;

		if(pEngineVar->pValueAddressLong)
			*pEngineVar->pValueAddressLong = (long)pVar->floatVal;

		if(pEngineVar->pValueAddressString)
			*pEngineVar->pValueAddressString = pVar->pStringVal;
	}
}


// Client 0x414a10, server 0x10004289.
static LTEngineVar* cc_FindEngineVar(ConsoleState *pState, char *pName)
{
	int i;

	for(i=0; i < pState->m_nEngineVars; i++)
	{
		if(cc_UpperStrcmp(pState->m_pEngineVars[i].pVarName, pName))
			return &pState->m_pEngineVars[i];
	}

	return NULL;
}


// Client 0x414a90, server 0x100042c8. Sets a specific variable without
// having to parse it...
// KISS: a new function (server 0x10005157). "+name" makes the variable a
// saved one and "-name" makes it not a saved one.
LTCommandVar* cc_SetConsoleVariable(ConsoleState *pState, char *pName, char *pValue,
	DDWORD owner, DDWORD setter, DDWORD create, DDWORD varFlags)
{
	LTCommandVar *pVar;
	DDWORD newFlags;
	BOOL bChanged;

	if(!pState)
		return NULL;

	newFlags = varFlags;
	if(pName[0] == '+')
	{
		newFlags |= VARFLAG_SAVE;
		++pName;
	}
	else if(pName[0] == '-')
	{
		newFlags &= ~VARFLAG_SAVE;
		++pName;
	}

	pVar = cc_FindConsoleVar(pState, pName);
	if(!pVar)
		return cc_CreateVar(pState, pName, pValue, owner, setter, create, newFlags);

	if(setter == VARSETTER_CLIENT)
	{
		if(pVar->m_Owner != VAROWNER_CLIENT && pVar->m_Owner != VAROWNER_SHARED)
			return NULL;
	}
	else if(setter == VARSETTER_FROMSERVER)
	{
		if(pVar->m_Owner != VAROWNER_SHARED && pVar->m_Owner != VAROWNER_SERVER)
			return NULL;
	}
	else if(setter == VARSETTER_SERVER)
	{
		if(pVar->m_Owner == VAROWNER_CLIENT)
			return NULL;
	}
	else if(setter == VARSETTER_FROMCLIENT)
	{
		if(pVar->m_Owner != VAROWNER_SHARED)
			return NULL;
	}
	else
	{
		return NULL;
	}

	pVar->m_VarFlags |= newFlags;

	// This also ends LASM mode (both binaries).
	pState->m_bLasmMode = FALSE;

	bChanged = cc_SetVarValue(pState, pVar, pValue);
	cc_SetEngineVar(pState, pVar);

	if(bChanged == TRUE)
	{
		if(pState->VarChange)
			pState->VarChange(pState, pVar, setter);
	}

	return pVar;
}


// Client 0x414b30, server 0x10004347.
void cc_InitState(ConsoleState *pState, DDWORD owner, BOOL bNoEngineVars)
{
	LTEngineVar *pEngineVar;
	int i;

	pState->m_StringHash = hs_CreateHashTable(500, HASH_STRING_NOCASE);
	pState->m_VarHash = hs_CreateHashTable(500, HASH_STRING_NOCASE);
	dl_TieOff(&pState->m_ExtraCommands);

	// Register the commands.
	for(i=0; i < pState->m_nCommandStructs; i++)
	{
		cc_AddCommand(pState, pState->m_pCommandStructs[i].pCmdName, pState->m_pCommandStructs[i].fn,
			pState->m_pCommandStructs[i].flags);
	}

	// KISS: make the variables of the engine, with the values that the
	// engine has.
	if(!bNoEngineVars)
	{
		for(i=0; i < pState->m_nEngineVars; i++)
		{
			pEngineVar = &pState->m_pEngineVars[i];

			if(pEngineVar->pValueAddressFloat)
			{
				char str[1024];

				_snprintf(str, sizeof(str)-1, "%f", *pEngineVar->pValueAddressFloat);
				cc_SetConsoleVariable(pState, pEngineVar->pVarName, str, owner, VARSETTER_CLIENT, VARCREATE_ALL, 0);
			}
			else if(pEngineVar->pValueAddressLong)
			{
				char str[1024];

				_snprintf(str, sizeof(str)-1, "%d", *pEngineVar->pValueAddressLong);
				cc_SetConsoleVariable(pState, pEngineVar->pVarName, str, owner, VARSETTER_CLIENT, VARCREATE_ALL, 0);
			}
			else if(pEngineVar->pValueAddressString)
			{
				if(!*pEngineVar->pValueAddressString)
				{
					char str[1024];

					str[0] = 0;
					cc_SetConsoleVariable(pState, pEngineVar->pVarName, str, owner, VARSETTER_CLIENT, VARCREATE_ALL, 0);
				}
				else
				{
					cc_SetConsoleVariable(pState, pEngineVar->pVarName, *pEngineVar->pValueAddressString, owner, VARSETTER_CLIENT, VARCREATE_ALL, 0);
				}
			}
		}
	}
}


// Client 0x414ba0, server 0x100043a0.
void cc_TermState(ConsoleState *pState)
{
	LTCommandVar *pVar;
	char *pString;
	HHashIterator *hIterator;
	HHashElement *hElement;
	DLink *pCur, *pNext;
	int i;


	// Clear the console variable strings.
	for(i=0; i < pState->m_nEngineVars; i++)
	{
		if(pState->m_pEngineVars[i].pValueAddressString)
			*pState->m_pEngineVars[i].pValueAddressString = NULL;
	}

	// Remove the extra commands.
	pCur = pState->m_ExtraCommands.m_pNext;
	while(pCur && pCur != &pState->m_ExtraCommands)
	{
		pNext = pCur->m_pNext;
		cc_RemoveCommand(pState, (LTExtraCommandStruct*)pCur->m_pData);
		pCur = pNext;
	}

	// Delete the strings...
	hIterator = hs_GetFirstElement(pState->m_StringHash);
	while(hIterator)
	{
		hElement = hs_GetNextElement(hIterator);
		if(!hElement)
			continue;

		pString = (char*)hs_GetElementUserData(hElement);
		pState->Free(pString);
	}
	hs_DestroyHashTable(pState->m_StringHash);

	// Delete the vars...
	hIterator = hs_GetFirstElement(pState->m_VarHash);
	while(hIterator)
	{
		hElement = hs_GetNextElement(hIterator);
		if(!hElement)
			continue;

		pVar = (LTCommandVar*)hs_GetElementUserData(hElement);
		pState->Free(pVar);
	}
	hs_DestroyHashTable(pState->m_VarHash);

	memset(pState, 0, sizeof(ConsoleState));
}


// Client 0x414c90, server 0x1000446d.
LTExtraCommandStruct* cc_AddCommand(ConsoleState *pState, char *pCmdName, LTCommandFn fn, DDWORD flags)
{
	LTExtraCommandStruct *pCommand;

	pCommand = (LTExtraCommandStruct*)pState->Alloc(sizeof(LTExtraCommandStruct));
	if(!pCommand)
		return 0;

	pCommand->link.m_pData = pCommand;
	pCommand->fn = fn;
	pCommand->pCmdName = pCmdName;
	pCommand->flags = flags;
	dl_Insert(&pState->m_ExtraCommands, &pCommand->link);

	return pCommand;
}


// Client 0x414ce0, server 0x100044ac.
void cc_RemoveCommand(ConsoleState *pState, LTExtraCommandStruct *pCommand)
{
	dl_Remove(&pCommand->link);
	pState->Free(pCommand);
}


// Client 0x414d00 (server.dll does not use it).
LTExtraCommandStruct* cc_FindCommand(ConsoleState *pState, char *pName)
{
	DLink *pCur;
	LTExtraCommandStruct *pCommand;

	pCur = pState->m_ExtraCommands.m_pNext;
	while(pCur != &pState->m_ExtraCommands)
	{
		pCommand = (LTExtraCommandStruct*)pCur->m_pData;
		if(cc_UpperStrcmp(pCommand->pCmdName, pName))
			return pCommand;

		pCur = pCur->m_pNext;
	}

	return 0;
}


// Client 0x414d70, server 0x100044cb.
LTCommandVar* cc_FindConsoleVar(ConsoleState *pState, char *pName)
{
	HHashElement *hElement;

	if(pState->m_VarHash)
	{
		// See if it's in the hash table.
		hElement = hs_FindElement(pState->m_VarHash, pName, strlen(pName) + 1);
		if(hElement)
			return (LTCommandVar*)hs_GetElementUserData(hElement);
	}

	return NULL;
}


// Client 0x414db0, server 0x100044f8. KISS: client 0x1cbb260.
int cc_RunConfigFile(ConsoleState *pState, char *pFilename, DDWORD flags, DDWORD varFlags)
{
	return cc_RunConfigFile2(pState, pFilename, flags, varFlags, VAROWNER_CLIENT, VARSETTER_CLIENT, VARCREATE_ALL);
}


// KISS server 0x100054cf, client 0x1cbb050. If there is a local directory,
// "autoexec.cfg" is in that directory, and the other files are in the
// resource directories.
// RETAIL BUG: the message prints fileName. It has no value if the file
// name has a drive or if there is no local directory.
int cc_RunConfigFile2(ConsoleState *pState, char *pFilename, DDWORD flags, DDWORD varFlags,
	DDWORD owner, DDWORD setter, DDWORD create)
{
	FILE *fp;
	char line[500];
	char fileName[MAX_PATH];
	char drive[_MAX_DRIVE];

	if(g_pLocalDir)
	{
		_splitpath(pFilename, drive, NULL, NULL, NULL);
		if(drive[0])
		{
			fp = fopen(pFilename, "rt");
			if(!fp)
				return FALSE;
		}
		else if(stricmp(pFilename, "autoexec.cfg") == 0)
		{
			sprintf(fileName, "%s\\%s", g_pLocalDir, pFilename);
			fp = fopen(fileName, "rt");
			if(!fp)
				return FALSE;
		}
		else
		{
#ifdef LT_SERVER_BUILD
			// server.dll has an older form: the first directory is the
			// first to try.
			DDWORD iDir;

			for(iDir=0; iDir < g_nResourceDirs; iDir++)
			{
				sprintf(fileName, "%s\\%s", g_ResourceDirs[iDir], pFilename);
				fp = fopen(fileName, "rt");
				if(fp)
					break;
			}

			if(iDir >= g_nResourceDirs)
				return FALSE;
#else
			int iDir;

			// The last directory is the first to try.
			for(iDir=g_nResourceDirs-1; iDir >= 0; iDir--)
			{
				sprintf(fileName, "%s\\%s", g_ResourceDirs[iDir], pFilename);
				fp = fopen(fileName, "rt");
				if(fp)
					break;
			}

			if(iDir < 0)
				return FALSE;
#endif
		}
	}
	else
	{
		fp = fopen(pFilename, "rt");
		if(!fp)
			return FALSE;
	}

	while(fgets(line, 500, fp))
	{
		cc_HandleCommand3(pState, line, flags, varFlags, owner, setter, create);
	}

	fclose(fp);

	if(flags != CC_NOVARS)
	{
		if(stricmp(pFilename, "default.cfg") == 0 || stricmp(pFilename, "autoexec.cfg") == 0)
#ifdef KISSSRC_MODERN
			dsi_PrintToConsole("Executed %s", pFilename);
#else
			dsi_PrintToConsole("Executed %s", fileName);
#endif
	}

	return TRUE;
}


// Client 0x414e50, server 0x1000456c.
int cc_SaveConfigFile(ConsoleState *pState, char *pFilename)
{
	FILE *fp;
	char fileName[MAX_PATH];
	char drive[_MAX_DRIVE];
	int i;
	LTCommandVar *pVar;
	HHashIterator *hIterator;
	HHashElement *hElement;

	if(g_pLocalDir)
	{
		_splitpath(pFilename, drive, NULL, NULL, NULL);
		if(drive[0])
		{
			fp = fopen(pFilename, "wt");
			if(!fp)
				return FALSE;
		}
		else if(stricmp(pFilename, "autoexec.cfg") == 0)
		{
			sprintf(fileName, "%s\\%s", g_pLocalDir, pFilename);
			fp = fopen(fileName, "wt");
			if(!fp)
				return FALSE;
		}
		else
		{
#ifdef LT_SERVER_BUILD
			// (as in cc_RunConfigFile2)
			DDWORD iDir;

			for(iDir=0; iDir < g_nResourceDirs; iDir++)
			{
				sprintf(fileName, "%s\\%s", g_ResourceDirs[iDir], pFilename);
				fp = fopen(fileName, "wt");
				if(fp)
					break;
			}

			if(iDir >= g_nResourceDirs)
				return FALSE;
#else
			int iDir;

			// The last directory is the first to try.
			for(iDir=g_nResourceDirs-1; iDir >= 0; iDir--)
			{
				sprintf(fileName, "%s\\%s", g_ResourceDirs[iDir], pFilename);
				fp = fopen(fileName, "wt");
				if(fp)
					break;
			}

			if(iDir < 0)
				return FALSE;
#endif
		}
	}
	else
	{
		fp = fopen(pFilename, "wt");
		if(!fp)
			return FALSE;
	}

	// Save the vars.
	hIterator = hs_GetFirstElement(pState->m_VarHash);
	while(hIterator)
	{
		hElement = hs_GetNextElement(hIterator);
		if(!hElement)
			continue;

		pVar = (LTCommandVar*)hs_GetElementUserData(hElement);
		if(pVar->m_VarFlags & VARFLAG_SAVE)
		{
			fprintf(fp, "\"%s\" \"%s\"\n", pVar->pVarName, pVar->pStringVal);
		}
	}

	// Call the save functions.
	for(i=0; i < pState->m_nSaveFns; i++)
	{
		pState->m_SaveFns[i](fp);
	}

	fclose(fp);
	return TRUE;
}


// Client 0x414f00, server 0x100045f5.
void cc_PrintVarDescription(ConsoleState *pState, LTCommandVar *pVar)
{
	if(pVar->pStringVal)
	{
		pState->ConsolePrint("%s = %s", pVar->pVarName, pVar->pStringVal);
	}
}



// ------------------------------------------------------------------ //
// ConParse (basedefs_de.h).
// ------------------------------------------------------------------ //

// Client 0x414f20, server 0x10004614.
DBOOL ConParse::Parse()
{
	if(!m_pCommandPos)
		return FALSE;

	if(!cp_Parse(m_pCommandPos, &m_pCommandPos, m_ArgBuffer, m_Args, &m_nArgs))
	{
		m_pCommandPos = NULL;
	}

	return TRUE;
}


// Client 0x414f60, server 0x1000464c.
DBOOL ConParse::ParseFind(char *pLookFor, DBOOL bCaseSensitive, DDWORD minTokens)
{
	int equal;

	// Must have at least one token, otherwise it can't find anything.
	if(minTokens == 0)
		minTokens = 1;

	while(Parse())
	{
		if(m_nArgs >= (int)minTokens)
		{
			if(bCaseSensitive)
				equal = (strcmp(m_Args[0], pLookFor) == 0);
			else
				equal = (stricmp(m_Args[0], pLookFor) == 0);

			if(equal)
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}


// Client 0x415010, server 0x1000469d. Set pNewCommandPos to pCommand
// to start. Returns 1 if there are more strings to parse (after a
// semicolon): then pNewCommandPos is the position of the next one.
int cp_Parse(char *pCommand, char **pNewCommandPos, char *argBuffer, char **argPointers, int *nArgs)
{
	int status;
	char *pCurArgBufferPos, *pToken;
	char *pCurPos;

	// Parse.
	pCurPos = pCommand;
	pCurArgBufferPos = argBuffer;
	*nArgs = 0;

	while(1)
	{
		pToken = pCurArgBufferPos;
		status = cp_GetNextToken(pCurPos, pCurArgBufferPos);
		if(status == GNT_NoToken)
		{
			// All done..
			return 0;
		}
		else if(status == GNT_GotToken)
		{
			argPointers[*nArgs] = pToken;
			++(*nArgs);

			if(*nArgs >= PARSE_MAXARGS)
				break;
		}
		else if(status == GNT_GotSemicolon)
		{
			// Got a semicolon.. finish up and tell them that there are more.
			*pNewCommandPos = pCurPos;
			return 1;
		}
	}

	return 0;
}


// Client 0x415090, server 0x100046f9.
static int cp_GetNextToken(char *&pCurPos, char *&pTokenPos)
{
	char *pToken;
	char curChar;
	int bInQuotes, bEnd, status;

	bInQuotes = 0;

	// Skip spaces.
	while(pCurPos[0] == ' ')
		pCurPos++;

	// Is there even a string?
	if(pCurPos[0] == 0)
		return GNT_NoToken;

	// A quoted token ends at the next quote.
	if(pCurPos[0] == '\"')
	{
		bInQuotes = 1;
		pCurPos++;
	}

	pToken = pTokenPos;
	while(1)
	{
		// Get the char.
		curChar = *pCurPos;
		bEnd = 0;

		if((curChar == ';' || iscntrl(curChar)) && !bInQuotes)
		{
			// If this is the first character, then return the fact that it's a semicolon.
			*pTokenPos = 0;
			++pTokenPos;
			if(pToken[0] == 0)
			{
				// Only increment it if it's a full semicolon delimiter, so that
				// next time around parsing, it'll skip past the semicolon.
				++pCurPos;
				status = GNT_GotSemicolon;
			}
			else
			{
				status = GNT_GotToken;
			}

			return status;
		}
		else if(curChar == 0 || (curChar == ' ' && !bInQuotes))
		{
			bEnd = 1;
		}
		else if(curChar == '\"' && bInQuotes)
		{
			++pCurPos;
			bEnd = 1;
		}
		else
		{
			*pTokenPos = curChar;
			if((pTokenPos - pToken) >= PARSE_MAXARGLEN)
			{
				*pTokenPos = 0; // Just truncate it.
				--pTokenPos; // Decrement it so it doesn't overflow but it eats up the rest of the token.
			}
			++pTokenPos;
		}

		// Are we done?
		if(bEnd)
		{
			*pTokenPos = 0;
			++pTokenPos;
			return pToken[0] != 0;
		}

		++pCurPos;
	}
}
