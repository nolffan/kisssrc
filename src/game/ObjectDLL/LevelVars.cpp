// LevelVars.cpp -- the variables of the level: a name and a number.
//
// object.lto 0x1003e210 to 0x1003ebf0.

#include <stdarg.h>
#include <stdio.h>
#include "LevelVars.h"
#include "ObjectCreate.h"
#include "SortedList.h"
#include "StrCopy.h"


// The size is 0x24.
class LevelVar
{
	public:

					LevelVar(char *pName, float fValue);	// 0x1003e820

		char*		GetName();
		float		GetValue();								// 0x1003e870
		void		SetValue(float fValue);					// 0x1003e880

		FixedString<32>	m_Name;			// +0x00
		float		m_fValue;			// +0x20
};


static SortedList<LevelVar>	s_Vars;		// 0x10152d60

static int CompareVars(LevelVar **ppVar1, LevelVar **ppVar2);
static int CompareVarName(LevelVar *pVar, char *pName);


void DeleteLevelVars()						// 0x1003e270
{
	s_Vars.DeleteAll();
}


void ClearLevelVars()						// 0x1003e2e0
{
	s_Vars.DeleteAll();
}


void SetLevelVar(char *pName, float fValue)
{
	LevelVar *pVar = s_Vars.Find(pName, CompareVarName);
	if(!pVar)
	{
		pVar = new LevelVar(pName, fValue);
		s_Vars.Insert(pVar, CompareVars);
	}
	else
		pVar->SetValue(fValue);
}


void AddLevelVar(char *pName, float fValue)
{
	LevelVar *pVar = s_Vars.Find(pName, CompareVarName);
	if(!pVar)
	{
		pVar = new LevelVar(pName, fValue);
		s_Vars.Insert(pVar, CompareVars);
	}
	else
		pVar->SetValue(pVar->GetValue() + fValue);
}


float GetLevelVar(char *pName)
{
	LevelVar *pVar = s_Vars.Find(pName, CompareVarName);
	if(!pVar)
		return 0.0f;
	return pVar->GetValue();
}


DBOOL IsLevelVarInRange(char *pName, float fLow, float fHigh)
{
	float fValue = GetLevelVar(pName);
	return fValue >= fLow && fValue <= fHigh;
}


LevelVar::LevelVar(char *pName, float fValue)
{
	m_Name.Set(pName);
	m_Name.ToLower();
	m_fValue = fValue;
}


char* LevelVar::GetName()
{
	return m_Name;
}


float LevelVar::GetValue()
{
	return m_fValue;
}


void LevelVar::SetValue(float fValue)
{
	m_fValue = fValue;
}


static int CompareVars(LevelVar **ppVar1, LevelVar **ppVar2)		// 0x1003e890
{
	if(ppVar1 && ppVar2 && *ppVar1 && *ppVar2)
		return stricmp((*ppVar1)->m_Name, (*ppVar2)->m_Name);
	return 0;
}


static int CompareVarName(LevelVar *pVar, char *pName)				// 0x1003e8c0
{
	if(pVar && pName)
		return stricmp(pName, pVar->m_Name);
	return 0;
}


BEGIN_CLASS(CLevelVarSaveObject)
END_CLASS_DEFAULT_FLAGS(CLevelVarSaveObject, CSaveGameObject, NULL, NULL, CF_HIDDEN)


CLevelVarSaveObject* CLevelVarSaveObject::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CLevelVarSaveObject");
	return (CLevelVarSaveObject*)g_pServerDE->CreateObject(hClass, pStruct);
}


CLevelVarSaveObject::CLevelVarSaveObject()
{
}


CLevelVarSaveObject::~CLevelVarSaveObject()
{
}


void CLevelVarSaveObject::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CSaveGameObject::SaveObject(hWrite, dwParam);

	int nVars = s_Vars.m_nItems;
	g_pServerDE->WriteToMessageDWord(hWrite, nVars);
	for(int i=0; i < nVars; i++)
	{
		LevelVar *pVar = s_Vars.Get(i);
		if(pVar)
		{
			g_pServerDE->WriteToMessageString(hWrite, pVar->GetName());
			g_pServerDE->WriteToMessageFloat(hWrite, pVar->GetValue());
		}
	}
}


// Retail has one copy, 0x1003ebc0.
inline char* FormatVarName(char *pBuf, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(pBuf, 32, pFormat, args);
	va_end(args);
	pBuf[31] = 0;
	return pBuf;
}


void CLevelVarSaveObject::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CSaveGameObject::LoadObject(hRead, dwParam);

	int nVars = g_pServerDE->ReadFromMessageDWord(hRead);
	for(int i=0; i < nVars; i++)
	{
		char name[32];
		FormatVarName(name, g_pServerDE->ReadFromMessageString(hRead));
		float fValue = g_pServerDE->ReadFromMessageFloat(hRead);
		SetLevelVar(name, fValue);
	}
}


void AddLevelVarSaveObject(ObjectList *pList)
{
	ObjectCreate create((DBYTE)OT_NORMAL);
	CLevelVarSaveObject *pObject = CLevelVarSaveObject::Create(&create);
	if(pObject)
		g_pServerDE->AddObjectToList(pList, pObject->m_hObject);
}
