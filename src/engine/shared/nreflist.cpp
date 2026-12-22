//------------------------------------------------------------------
//
//	FILE	  : nreflist.cpp
//
//	PURPOSE	  : ObjRefList (reflist.h).
//
//	NOTE	  : KISS: new, in both binaries. Client.exe
//              0x1cedf80..0x1cee077, server.dll 0x1001cb4e..0x1001cbc4
//              (the server does not use Remove and Find). The names
//              are ours.
//
//------------------------------------------------------------------

#include "reflist.h"


ObjRefList::ObjRefList()
{
	Init(NULL);
}


ObjRefList::~ObjRefList()
{
	Term();
}


BOOL ObjRefList::Init(void *pUser)
{
	m_pHead = NULL;
	m_pUser = pUser;
	return TRUE;
}


void ObjRefList::Term()
{
	DDWORD bFree;

	bFree = TRUE;
	Notify(0, &bFree);
}


DRESULT ObjRefList::Notify(DDWORD a1, void *a2)
{
	ObjRef *pRef, *pNext;
	ObjRefType *pType;

	pRef = m_pHead;
	while(pRef)
	{
		pNext = pRef->m_pNext;

		for(pType=pRef->m_pType; pType; pType=pType->m_pNext)
		{
			pType->m_Fn(this, pRef, a1, a2);
		}

		pRef = pNext;
	}

	return LT_OK;
}


void ObjRefList::Remove(ObjRef *pRef)
{
	ObjRef **ppCur, *pCur;

	ppCur = &m_pHead;
	for(pCur=m_pHead; pCur; pCur=pCur->m_pNext)
	{
		if(pCur == pRef)
		{
			*ppCur = pCur->m_pNext;
			return;
		}

		ppCur = &pCur->m_pNext;
	}
}


ObjRef* ObjRefList::Find(ObjRefType *pType)
{
	ObjRef *pCur;

	for(pCur=m_pHead; pCur; pCur=pCur->m_pNext)
	{
		if(pCur->m_pType == pType)
			return pCur;
	}

	return NULL;
}
