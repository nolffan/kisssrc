// CacheList.cpp -- a list of the files that the engine must load before the level starts.
//
// object.lto 0x100d64e0 to 0x100d66d0. The names are ours.

#include <string.h>
#include "CacheList.h"

CacheList	g_CacheList;			// 0x1015ba50

extern ServerDE	*g_pServerDE;


void CacheList::Start()
{
	if(m_pFirst)
		Clear();
	m_bActive = true;
}


void CacheList::Add(DDWORD nType, char *pName)
{
	if(m_bActive && pName && Find(pName) != true)
	{
		CacheNode *pNext = m_pFirst;
		m_pFirst = new CacheNode(pName, (DBYTE)nType);
		m_pFirst->m_pNext = pNext;
	}
}


void CacheHead::Clear()
{
	CacheNode *pNode = m_pFirst;
	while(pNode)
	{
		CacheNode *pNext = pNode->m_pNext;
		delete pNode;
		pNode = pNext;
	}
	m_pFirst = 0;
}


void CacheList::CacheAll()
{
	CacheNode *pNode = m_pFirst;
	while(pNode)
	{
		CacheNode *pNext = pNode->m_pNext;
		g_pServerDE->CacheFile(pNode->m_nType, pNode->m_Name);
		delete pNode;
		pNode = pNext;
	}
	m_pFirst = 0;
	m_bActive = false;
}


bool CacheList::Find(char *pName)
{
	for(CacheNode *pNode=m_pFirst; pNode; pNode=pNode->m_pNext)
	{
		if(stricmp(pName, pNode->m_Name) == 0)
			return true;
	}

	return false;
}


CacheHead::CacheHead()
{
	m_pFirst = 0;
}
