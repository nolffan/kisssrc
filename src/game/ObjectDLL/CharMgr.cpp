// CharMgr.cpp -- the lists of the players, of the monsters and of one more type.
//
// object.lto 0x1007cf00 to 0x1007d490. The names are ours, but for the name of the class.

#include "CharMgr.h"
#include "Print.h"

extern ServerDE	*g_pServerDE;

CharMgr	*g_pCharMgr;


CharMgr::CharMgr()
{
	m_Players.m_pCur = 0;
	m_Type2.m_pCur = 0;
	m_Type1.m_pCur = 0;
}


CharMgr::~CharMgr()
{
	Clear();
}


bool CharMgr::Add(HOBJECT hObject, int nType)
{
	switch(nType)
	{
		case CHAR_PLAYER:
			m_Players.m_List.Add(hObject);
			return true;
		case CHAR_TYPE1:
			m_Type1.m_List.Add(hObject);
			return true;
		case CHAR_TYPE2:
			m_Type2.m_List.Add(hObject);
			return true;
	}

	DebugPrintf("Did not know how to add object to CharMgr.");
	return false;
}


bool CharMgr::Remove(HOBJECT hObject, int nType)
{
	switch(nType)
	{
		case CHAR_PLAYER:
			m_Players.m_List.Remove(m_Players.m_List.Find(hObject));
			return true;
		case CHAR_TYPE1:
			m_Type1.m_List.Remove(m_Type1.m_List.Find(hObject));
			return true;
		case CHAR_TYPE2:
			m_Type2.m_List.Remove(m_Type2.m_List.Find(hObject));
			return true;
	}

	DebugPrintf("Did not know how to remove object from CharMgr.");
	return false;
}


int CompareHandles(HOBJECT h1, HOBJECT h2)
{
	if(h1 == h2)
		return 0;

	return (h1 < h2) ? -1 : 1;
}


HOBJECT CharMgr::GetFirst(int nType)
{
	switch(nType)
	{
		case CHAR_PLAYER:
			m_Players.m_pCur = m_Players.m_List.m_pHead;
			if(!m_Players.m_pCur)
				return 0;
			return m_Players.m_pCur->m_hObject;
		case CHAR_TYPE1:
			m_Type1.m_pCur = m_Type1.m_List.m_pHead;
			if(!m_Type1.m_pCur)
				return 0;
			return m_Type1.m_pCur->m_hObject;
		case CHAR_TYPE2:
			m_Type2.m_pCur = m_Type2.m_List.m_pHead;
			if(!m_Type2.m_pCur)
				return 0;
			return m_Type2.m_pCur->m_hObject;
	}

	return 0;
}


// If the object is not in the list, this uses a NULL pointer (a retail bug).
HOBJECT CharMgr::GetNext(HOBJECT hObject, int nType)		// 0x1007d260
{
	CharNode *pNode;

	switch(nType)
	{
		case CHAR_PLAYER:
			if(!m_Players.m_List.m_pHead)
				return 0;
			pNode = m_Players.m_List.Find(hObject)->m_pNext;
			if(!pNode)
				return 0;
			return pNode->m_hObject;
		case CHAR_TYPE1:
			if(!m_Type1.m_List.m_pHead)
				return 0;
			pNode = m_Type1.m_List.Find(hObject)->m_pNext;
			if(!pNode)
				return 0;
			return pNode->m_hObject;
		case CHAR_TYPE2:
			if(!m_Type2.m_List.m_pHead)
				return 0;
			pNode = m_Type2.m_List.Find(hObject)->m_pNext;
			if(!pNode)
				return 0;
			return pNode->m_hObject;
	}

	return 0;
}


HOBJECT CharMgr::GetNext(int nType)
{
	switch(nType)
	{
		case CHAR_PLAYER:
			if(m_Players.m_pCur)
			{
				m_Players.m_pCur = m_Players.m_pCur->m_pNext;
				if(m_Players.m_pCur)
					return m_Players.m_pCur->m_hObject;
			}
			break;
		case CHAR_TYPE1:
			if(m_Type1.m_pCur)
			{
				m_Type1.m_pCur = m_Type1.m_pCur->m_pNext;
				if(m_Type1.m_pCur)
					return m_Type1.m_pCur->m_hObject;
			}
			break;
		case CHAR_TYPE2:
			if(m_Type2.m_pCur)
			{
				m_Type2.m_pCur = m_Type2.m_pCur->m_pNext;
				if(m_Type2.m_pCur)
					return m_Type2.m_pCur->m_hObject;
			}
			break;
	}

	return 0;
}


void CharMgr::Clear()
{
	m_Players.m_List.Clear();
	m_Type2.m_List.Clear();
	m_Type1.m_List.Clear();
}


void GetPlayerPos(DVector *pPos)
{
	if(g_pCharMgr)
		g_pServerDE->GetObjectPos(g_pCharMgr->GetFirst(CHAR_PLAYER), pPos);
}


void GetPlayerObject(HOBJECT *phObject)
{
	*phObject = 0;
	if(g_pCharMgr)
		*phObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
}


void CharList::Add(HOBJECT hObject)
{
	CharNode *pNode = new CharNode;
	pNode->m_hObject = hObject;
	pNode->m_pNext = m_pHead;
	m_pHead = pNode;
	m_nCount++;
}
