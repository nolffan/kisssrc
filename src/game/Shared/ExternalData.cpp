// ExternalData.cpp -- the numbers of the file external_data.txt.
//
// object.lto 0x100dac70 to 0x100db150. The names are ours.

#include <stdlib.h>
#include <string.h>
#include "ExternalData.h"
#include "Print.h"

ExternalData	g_ExternalData;


ExternalData::ExternalData()
{
	m_nHeaders = 0;
	m_pLast = 0;
}


#ifdef CLIENTSHELL
// Retail does not call this one.
ExternalData::ExternalData(char *pName)
{
	m_nHeaders = 0;
	m_pLast = 0;
	Load(pName);
}
#endif


ExternalData::~ExternalData()
{
	Free();
}


bool ExternalData::Load(char *pFilename)
{
	if(g_pGameDE->OpenFile(pFilename, &m_pStream) != DE_OK)
	{
		Free();
		return false;
	}

	m_pStream->GetLen(&m_nSize);
	m_pData = new char[m_nSize + 1];
	if(!m_pData)
	{
		Free();
		return false;
	}

	m_pEnd = m_pData + m_nSize;
	m_pStream->SeekTo(0);
	m_pStream->Read(m_pData, m_nSize);
	Parse();
	m_pStream->Release();
	m_pStream = 0;
	return true;
}


void ExternalData::Parse()
{
	char *pPos = m_pData;

	while(pPos < m_pEnd)
	{
		if(*pPos == '[')
			pPos = ParseHeader(pPos);
		else if(*pPos == '\r' || *pPos == '\n')
			pPos++;
		else if(*pPos == ';')
			pPos = SkipLine(pPos);
		else
			pPos = ParseItem(pPos);
	}
}


char* ExternalData::ParseHeader(char *pPos)
{
	if(m_nHeaders >= MAX_DATA_HEADERS)
	{
		ConsolePrintf("EXTERNAL DATA ERROR: Max headers exceeded.  Max = %d", MAX_DATA_HEADERS);
		return m_pEnd;
	}

	while(pPos < m_pEnd && *pPos != '[')
		pPos++;
	pPos++;
	while(pPos < m_pEnd && (*pPos == ' ' || *pPos == '\t'))
		pPos++;

	char *pName = pPos;
	while(pPos < m_pEnd && *pPos != ']')
		pPos++;

	char *pLast = pPos - 1;
	while(pLast > pName && (*pLast == ' ' || *pLast == '\t'))
		pLast--;

	m_Headers[m_nHeaders].m_pName = pName;
	pLast[1] = 0;
	m_Headers[m_nHeaders].m_nItems = 0;
	m_nHeaders++;
	return pPos + 1;
}


char* ExternalData::ParseItem(char *pPos)
{
	if(m_nHeaders == 0)
	{
		ConsolePrintf("EXTERNAL DATA ERROR: Defining items without headers.");
		return m_pEnd;
	}

	DataHeader *pHeader = &m_Headers[m_nHeaders-1];
	int nItem = pHeader->m_nItems;
	if(nItem >= MAX_DATA_ITEMS)
	{
		ConsolePrintf("EXTERNAL DATA ERROR: Max items exceeded under %s heading.  Max = %d", pHeader->m_pName, MAX_DATA_ITEMS);
		return m_pEnd;
	}

	while(pPos < m_pEnd && (*pPos == ' ' || *pPos == '\t'))
		pPos++;

	char *pName = pPos;
	while(pPos < m_pEnd && *pPos != '=')
		pPos++;

	char *pLast = pPos - 1;
	pPos++;
	while(pLast > pName && (*pLast == ' ' || *pLast == '\t'))
		pLast--;

	pHeader->m_nItems = nItem + 1;
	pHeader->m_Items[nItem].m_pName = pName;
	pLast[1] = 0;

	while(pPos < m_pEnd && (*pPos == ' ' || *pPos == '\t'))
		pPos++;

	char *pValue = pPos;
	while(pPos < m_pEnd && *pPos != ' ' && *pPos != '\r' && *pPos != '\n' && *pPos != ';' && *pPos != '\t')
		pPos++;
	*pPos = 0;
	pHeader->m_Items[nItem].m_fValue = (float)atof(pValue);

	pPos++;
	while(pPos < m_pEnd && *pPos != '\r' && *pPos != '\n')
		pPos++;
	return pPos;
}


char* ExternalData::SkipLine(char *pPos)
{
	while(pPos < m_pEnd && *pPos != '\n')
		pPos++;
	return pPos;
}


void ExternalData::Free()
{
	if(m_pData)
	{
		delete m_pData;
		m_pData = 0;
	}

	if(m_pStream)
	{
		m_pStream->Release();
		m_pStream = 0;
	}
}


bool ExternalData::GetFloat(char *pHeader, char *pItem, float *pVal)
{
	DataHeader *pFound;

	if(m_pLast && stricmp(pHeader, m_pLast->m_pName) == 0)
		pFound = m_pLast;
	else
		pFound = FindHeader(pHeader);

	if(pFound)
	{
		m_pLast = pFound;
		DataItem *pData = FindItem(pFound, pItem);
		if(pData)
		{
			*pVal = pData->m_fValue;
			return true;
		}
	}

	return false;
}


bool ExternalData::GetInt(char *pHeader, char *pItem, int *pVal)
{
	DataHeader *pFound;

	if(m_pLast && stricmp(pHeader, m_pLast->m_pName) == 0)
		pFound = m_pLast;
	else
		pFound = FindHeader(pHeader);

	if(pFound)
	{
		m_pLast = pFound;
		DataItem *pData = FindItem(pFound, pItem);
		if(pData)
		{
			*pVal = (int)pData->m_fValue;
			return true;
		}
	}

	return false;
}


DataHeader* ExternalData::FindHeader(char *pName)
{
	for(int i=0; i < m_nHeaders; i++)
	{
		if(stricmp(pName, m_Headers[i].m_pName) == 0)
			return &m_Headers[i];
	}

	return 0;
}


DataItem* ExternalData::FindItem(DataHeader *pHeader, char *pName)
{
	for(int i=0; i < pHeader->m_nItems; i++)
	{
		if(stricmp(pName, pHeader->m_Items[i].m_pName) == 0)
			return &pHeader->m_Items[i];
	}

	return 0;
}
