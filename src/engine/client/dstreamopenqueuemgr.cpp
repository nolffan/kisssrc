//------------------------------------------------------------------
//
//	FILE	  : dstreamopenqueuemgr.cpp
//
//	PURPOSE	  : A queue of the DStreams that were used last.
//
//	NOTE	  : KISS client 0x1ca2880..0x1ca2dc1. The form follows the
//              LithTech Jupiter engine; the code is from the binary.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "clientmgr.h"
#include "dstreamopenqueuemgr.h"


// ------------------------------------------------------------------ //
// CDStreamOpenQueueItem.
// ------------------------------------------------------------------ //

// KISS client 0x1ca2880.
DRESULT CDStreamOpenQueueItem::Open(char *sFileName)
{
	DRESULT dResult;

	m_pMgr->EnterCriticalSection();

	if (m_nLockCount > 0)
	{
		m_pMgr->LeaveCriticalSection();
		return DE_ERROR;
	}

	if (m_pDStream != DNULL)
		Close();

	if (sFileName != DNULL)
	{
		if (m_FileRef.m_pFilename != DNULL)
			delete m_FileRef.m_pFilename;

		m_FileRef.m_pFilename = new char[strlen(sFileName)+1];
		if (m_FileRef.m_pFilename == DNULL)
		{
			m_pMgr->LeaveCriticalSection();
			return DE_ERROR;
		}
		strcpy(m_FileRef.m_pFilename, sFileName);
	}

	dResult = OpenDStream();

	m_pMgr->LeaveCriticalSection();
	return dResult;
}


// KISS client 0x1ca2940.
DRESULT CDStreamOpenQueueItem::Close()
{
	DRESULT dResult;

	m_pMgr->EnterCriticalSection();

	if (m_nLockCount > 0)
	{
		m_pMgr->LeaveCriticalSection();
		return DE_ERROR;
	}

	if (m_pDStream == DNULL)
	{
		m_pMgr->LeaveCriticalSection();
		return DE_OK;
	}

	dResult = CloseDStream();

	m_pMgr->LeaveCriticalSection();
	return dResult;
}


// KISS client 0x1ca29a0.
DStream* CDStreamOpenQueueItem::LockDStream()
{
	m_pMgr->EnterCriticalSection();

	m_nLockCount++;

	if (m_pDStream == DNULL)
	{
		if (OpenDStream() != DE_OK)
		{
			m_nLockCount--;
			m_pMgr->LeaveCriticalSection();
			return DNULL;
		}
	}
	else
	{
		// It is now the item that was used last.
		if (m_pMgr->m_lstOpenedItems.GetFirst() != this)
		{
			m_pMgr->m_lstOpenedItems.Delete(this);
			m_pMgr->m_lstOpenedItems.InsertFirst(this);
		}
	}

	m_pMgr->LeaveCriticalSection();
	return m_pDStream;
}


// KISS client 0x1ca2a20.
void CDStreamOpenQueueItem::UnLockDStream()
{
	m_pMgr->EnterCriticalSection();

	if (m_nLockCount == 0)
	{
		m_pMgr->LeaveCriticalSection();
		return;
	}

	m_nLockCount--;
	m_pMgr->ReduceOpenedItems();

	m_pMgr->LeaveCriticalSection();
}


// KISS client 0x1ca2a60.
DRESULT CDStreamOpenQueueItem::OpenDStream()
{
	m_pMgr->EnterCriticalSection();

	if (m_FileRef.m_pFilename == DNULL)
	{
		m_pMgr->LeaveCriticalSection();
		return DE_ERROR;
	}

	if (m_pDStream != DNULL)
	{
		m_pMgr->LeaveCriticalSection();
		return DE_OK;
	}

	m_FileRef.m_FileType = FILE_ANYFILE;
	m_pDStream = cfm_OpenFile(g_pClientMgr->m_hFileMgr, &m_FileRef);
	if (m_pDStream == DNULL)
	{
		m_pMgr->LeaveCriticalSection();
		return DE_ERROR;
	}

	if (m_nSaveSeekPos != 0)
		m_pDStream->SeekTo(m_nSaveSeekPos);

	m_pMgr->m_lstClosedItems.Delete(this);
	m_pMgr->m_lstOpenedItems.InsertFirst(this);
	m_pMgr->ReduceOpenedItems();

	m_pMgr->LeaveCriticalSection();
	return DE_OK;
}


// KISS client 0x1ca2b20.
DRESULT CDStreamOpenQueueItem::CloseDStream()
{
	m_pMgr->EnterCriticalSection();

	if (m_pDStream == DNULL)
	{
		m_pMgr->LeaveCriticalSection();
		return DE_OK;
	}

	m_pDStream->GetPos(&m_nSaveSeekPos);
	m_pDStream->Release();
	m_pDStream = DNULL;

	m_pMgr->m_lstOpenedItems.Delete(this);
	m_pMgr->m_lstClosedItems.Insert(this);

	m_pMgr->LeaveCriticalSection();
	return DE_OK;
}


// ------------------------------------------------------------------ //
// CDStreamOpenQueueMgr.
// ------------------------------------------------------------------ //

// KISS client 0x1ca2b90. It does not set m_bInitialized, thus the
// destructor never calls Term (the loader does).
void CDStreamOpenQueueMgr::Init(int nNumItems)
{
	InitializeCriticalSection(&m_CriticalSection);
	m_nMaxOpenedItems = nNumItems;
}


// KISS client 0x1ca2bb0.
void CDStreamOpenQueueMgr::Term()
{
	DestroyAll();
	DeleteCriticalSection(&m_CriticalSection);
}


// KISS client 0x1ca2bd0.
CDStreamOpenQueueItem* CDStreamOpenQueueMgr::Create(char *sFileName)
{
	CDStreamOpenQueueItem *pItem;

	if (sFileName == DNULL)
		return DNULL;

	pItem = new CDStreamOpenQueueItem(this);
	if (pItem == DNULL)
		return DNULL;

	if (sFileName != DNULL)
	{
		pItem->m_FileRef.m_pFilename = new char[strlen(sFileName)+1];
		if (pItem->m_FileRef.m_pFilename == DNULL)
			return DNULL;
		strcpy(pItem->m_FileRef.m_pFilename, sFileName);
	}
	else
		pItem->m_FileRef.m_pFilename = DNULL;

	EnterCriticalSection();
	m_lstClosedItems.Insert(pItem);
	LeaveCriticalSection();

	return pItem;
}


// KISS client 0x1ca2c80.
void CDStreamOpenQueueMgr::Destroy(CDStreamOpenQueueItem *pItem)
{
	if (pItem == DNULL)
		return;

	EnterCriticalSection();

	if (pItem->m_pDStream != DNULL)
	{
		// A locked item does not close: it stays in the opened list.
		if (pItem->Close() != DE_OK)
			m_lstOpenedItems.Delete(pItem);
		else
			m_lstClosedItems.Delete(pItem);
	}
	else
		m_lstClosedItems.Delete(pItem);

	LeaveCriticalSection();

	delete pItem;
}


// KISS client 0x1ca2cf0.
void CDStreamOpenQueueMgr::DestroyAll()
{
	CDStreamOpenQueueItem *pItem;

	EnterCriticalSection();

	if (CloseAll() != DE_OK)
	{
		pItem = m_lstOpenedItems.GetFirst();
		while (pItem != DNULL)
		{
			Destroy(pItem);
			pItem = m_lstOpenedItems.GetFirst();
		}
	}

	pItem = m_lstClosedItems.GetFirst();
	while (pItem != DNULL)
	{
		Destroy(pItem);
		pItem = m_lstClosedItems.GetFirst();
	}

	LeaveCriticalSection();
}


// KISS client 0x1ca2d40. RETAIL BUG: Close moves the item to the closed
// list, thus Next gives an item of the closed list. The other files stay
// open.
DRESULT CDStreamOpenQueueMgr::CloseAll()
{
	CDStreamOpenQueueItem *pItem;

	EnterCriticalSection();

	pItem = m_lstOpenedItems.GetFirst();
	while (pItem != DNULL)
	{
		if (pItem->Close() != DE_OK)
		{
			LeaveCriticalSection();
			return DE_ERROR;
		}

		pItem = pItem->Next();
	}

	LeaveCriticalSection();
	return DE_OK;
}


// KISS client 0x1ca2d80.
void CDStreamOpenQueueMgr::ReduceOpenedItems()
{
	CDStreamOpenQueueItem *pItem, *pPrevItem;

	EnterCriticalSection();

	pItem = m_lstOpenedItems.GetLast();
	while ((m_lstOpenedItems.GetNumItems() > m_nMaxOpenedItems) && (pItem != DNULL))
	{
		pPrevItem = pItem->Prev();

		if (pItem->m_nLockCount == 0)
			pItem->CloseDStream();

		pItem = pPrevItem;
	}

	LeaveCriticalSection();
}
