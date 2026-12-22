//------------------------------------------------------------------
//
//	FILE	  : lfileref.cpp
//
//	PURPOSE	  : The bank of the object references (reflist.h) that the
//              client files have to their models. The loader thread
//              can use it too: thus the locks.
//
//	NOTE	  : KISS: new. Client.exe 0x1cdabb0..0x1cdacd2, between
//              lasm.cpp and linesystem.cpp. The names are ours.
//
//------------------------------------------------------------------

#include "reflist.h"
#include "lthread.h"


static DRESULT FileObjRefFn(ObjRefList *pList, ObjRef *pRef, DDWORD a1, void *a2);


// Client 0x1d4c2a8.
static ObjectBank<ObjRef, LCriticalSection>	g_ObjRefBank(32, 32);

// Client 0x1d4c290. The lock of the lists.
static LCriticalSection	g_ObjRefListCS;

ObjRefType g_FileObjRefType = {FileObjRefFn, NULL};


// Client 0x1cdac30. The object goes away: the reference leaves the
// list. *a2 is TRUE when the reference must go back to the bank.
static DRESULT FileObjRefFn(ObjRefList *pList, ObjRef *pRef, DDWORD a1, void *a2)
{
	if(!a1)
	{
		pList->Remove(pRef);
		if(a2 && *(DDWORD*)a2)
			g_ObjRefBank.Free(pRef);
	}

	return LT_OK;
}


ObjRef* CreateObjRef(ObjRefType *pType, void *pUser)
{
	ObjRef *pRef;

	pRef = g_ObjRefBank.Allocate();
	if(pRef)
	{
		pRef->m_pType = pType;
		pRef->m_pUser = pUser;
	}

	return pRef;
}


DRESULT AddObjRef(ObjRefList *pList, ObjRef *pRef)
{
	if(pRef)
	{
		g_ObjRefListCS.Enter();
			pRef->m_pNext = pList->m_pHead;
			pList->m_pHead = pRef;
		g_ObjRefListCS.Leave();

		return LT_OK;
	}

	return LT_ERROR;
}
