//------------------------------------------------------------------
//
//	FILE	  : concmd.cpp
//
//	PURPOSE	  : CConCmdMgr, the commands of the server's console.
//
//	CREATED	  : dedicated.exe 0x401550..0x40174d
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "concmd.h"


CConCmdMgr g_ConCmdMgr;		// 0x410e50


void CConCmd::Exec(CCmdLine *pCmdLine)
{
	if (m_pFn)
	{
		m_pFn(pCmdLine, 0, 0);
		return;
	}

	if (pCmdLine->GetNumArgs() > 1)
	{
		char *sValue = pCmdLine->GetArg(1);

		if (sValue)
			SetValue(sValue);
	}
}


BOOL CConCmdMgr::AddCommand(char *sName, ConCmdFn pFn)
{
	CConCmd *pCmd = FindOrCreate(sName);
	if (!pCmd)
		return FALSE;

	pCmd->SetName(sName);
	pCmd->m_pFn = pFn;

	AddHead(pCmd);

	return TRUE;
}


CConCmd* CConCmdMgr::Find(char *sName)
{
	CConCmd *pCmd = m_pHead;

	while (pCmd)
	{
		if (stricmp(pCmd->m_sName, sName) == 0)
			return pCmd;

		pCmd = pCmd->m_pNext;
	}

	return NULL;
}


CConCmd* CConCmdMgr::FindOrCreate(char *sName)
{
	CConCmd *pCmd = Find(sName);
	if (pCmd)
		return pCmd;

	pCmd = new CConCmd;
	pCmd->SetName(sName);
	pCmd->SetValue("");

	return pCmd;
}


CConCmdMgr::~CConCmdMgr()
{
	CConCmd *pCmd = m_pHead;

	while (pCmd)
	{
		CConCmd *pNext = pCmd->m_pNext;
		delete pCmd;
		pCmd = pNext;
	}

	m_pHead = NULL;
}


void CConCmdMgr::AddHead(CConCmd *pCmd)
{
	pCmd->m_pNext = m_pHead;
	m_pHead = pCmd;
}
