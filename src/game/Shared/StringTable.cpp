// StringTable.cpp -- the texts of SRes.dll.
//
// object.lto 0x10101fb0 to 0x10102120.

#include <windows.h>
#include "StringTable.h"

StringTable	g_StringTable;

static char	s_Format[MAX_TABLE_LENGTH];		// 0x101735c0


void LoadStringTable(char *pFilename)
{
	g_StringTable.Load(pFilename);
}


char* FormatTableString(int nId, ...)
{
	va_list args;
	va_start(args, nId);

	LoadString((HINSTANCE)g_StringTable.m_hModule, nId, s_Format, MAX_TABLE_LENGTH);

	FormatMessage(FORMAT_MESSAGE_FROM_STRING, s_Format, 0, 0,
		g_StringTable.m_Strings[g_StringTable.m_nNext], MAX_TABLE_LENGTH, &args);

	char *pString = g_StringTable.m_Strings[g_StringTable.m_nNext];
	g_StringTable.Next();
	return pString;
}


char* GetTableString(int nId)
{
	LoadString((HINSTANCE)g_StringTable.m_hModule, nId,
		g_StringTable.m_Strings[g_StringTable.m_nNext], MAX_TABLE_LENGTH);

	char *pString = g_StringTable.m_Strings[g_StringTable.m_nNext];
	g_StringTable.Next();
	return pString;
}


StringTable::StringTable()
{
	m_nNext = 0;
	memset(m_Strings, 0, sizeof(m_Strings));
	m_hModule = 0;
	m_bLoaded = 0;
}


void StringTable::Unload()
{
	if(m_hModule && m_bLoaded == 1)
	{
		FreeLibrary((HINSTANCE)m_hModule);
		m_bLoaded = 0;
		m_hModule = 0;
	}
}


int StringTable::Load(char *pFilename)
{
	if(!(m_hModule = LoadLibraryEx(pFilename, 0, LOAD_LIBRARY_AS_DATAFILE | LOAD_WITH_ALTERED_SEARCH_PATH)))
		return 0;

	m_bLoaded = 1;
	return 1;
}


#ifdef CLIENTSHELL
int StringTable::SetModule(void *hModule)
{
	m_bLoaded = 0;
	m_hModule = hModule;
	return m_hModule != 0;
}


int SetStringTable(void *hModule)
{
	return g_StringTable.SetModule(hModule);
}


static char	s_TextFormat[MAX_TABLE_LENGTH];		// 0x201d8de0

void FormatTableText(int nId, char *pBuffer, int nLen, ...)
{
	va_list args;
	va_start(args, nLen);

	LoadString((HINSTANCE)g_StringTable.m_hModule, nId, s_TextFormat, MAX_TABLE_LENGTH);
	FormatMessage(FORMAT_MESSAGE_FROM_STRING, s_TextFormat, 0, 0, pBuffer, nLen, &args);
}


int LoadTableString(int nId, char *pBuffer, int nLen)
{
	return LoadString((HINSTANCE)g_StringTable.m_hModule, nId, pBuffer, nLen);
}
#endif
