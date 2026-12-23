// ----------------------------------------------------------------------- //
//
// MODULE  : STRINGMGR.CPP
//
// PURPOSE : The strings of the resources (StringMgr.h)
//
// NOTES   : Retail range 0x00406e50..0x00406f6b.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "StringMgr.h"

CStringMgr g_StringMgr;			// 0x0042b4b8

BOOL InitResStrings(HINSTANCE hInstance)
{
	return g_StringMgr.Init(hInstance);
}

char* GetResString(UINT nID)
{
	return g_StringMgr.GetString(nID);
}

CStringMgr::CStringMgr()
{
	m_nBuffer = 0;
	memset(m_szBuffers, 0, sizeof(m_szBuffers));
	m_hInstance = NULL;
	m_bOwnModule = FALSE;
}

CStringMgr::~CStringMgr()
{
	if (m_hInstance && m_bOwnModule == TRUE)
	{
		FreeLibrary(m_hInstance);
		m_bOwnModule = FALSE;
		m_hInstance = NULL;
	}
}

BOOL CStringMgr::Init(HINSTANCE hInstance)
{
	m_bOwnModule = FALSE;
	m_hInstance = hInstance;
	return m_hInstance != NULL;
}
