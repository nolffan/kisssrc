//------------------------------------------------------------------
//
//	FILE	  : dstreamopenqueuemgr.h
//
//	PURPOSE	  : A queue of the DStreams that were used last. It keeps
//              only some of the files open. The DirectMusic loader
//              (ltdirectmusicloader.cpp) uses it.
//
//	NOTE	  : KISS client 0x1ca1290..0x1ca12d0, 0x1ca2880..0x1ca2dc1.
//              The names are from the LithTech Jupiter engine.
//
//------------------------------------------------------------------

#ifndef __DSTREAMOPENQUEUEMGR_H__
#define __DSTREAMOPENQUEUEMGR_H__


	#include "baselist.h"
	#include "filemgr.h"


	class CDStreamOpenQueueMgr;


	class CDStreamOpenQueueItem : public CBaseListItem
	{
	public:

					CDStreamOpenQueueItem(CDStreamOpenQueueMgr *pMgr)
					{
						m_pDStream = DNULL;
						m_nLockCount = 0;
						m_FileRef.m_pFilename = DNULL;
						m_pMgr = pMgr;
						m_nSaveSeekPos = 0;
					}

					~CDStreamOpenQueueItem()
					{
						if (m_pDStream != DNULL)
							Close();
						if (m_FileRef.m_pFilename != DNULL)
							delete m_FileRef.m_pFilename;
					}

		// Opens the file. Without a name it opens the same file again.
		DRESULT		Open(char *sFileName=DNULL);
		DRESULT		Close();

		// Gives the stream, and keeps it open until UnLockDStream.
		DStream*	LockDStream();
		void		UnLockDStream();

		char*		GetFileName() { return m_FileRef.m_pFilename; }

		CDStreamOpenQueueItem*	Next() { return (CDStreamOpenQueueItem*)CBaseListItem::Next(); }
		CDStreamOpenQueueItem*	Prev() { return (CDStreamOpenQueueItem*)CBaseListItem::Prev(); }

	private:

		friend class CDStreamOpenQueueMgr;

		DRESULT		OpenDStream();
		DRESULT		CloseDStream();

		DStream					*m_pDStream;	// +0x08 NULL = the item is in the closed list
		CDStreamOpenQueueMgr	*m_pMgr;		// +0x0c
		unsigned int			m_nLockCount;	// +0x10
		FileRef					m_FileRef;		// +0x14
		DDWORD					m_nSaveSeekPos;	// +0x20 the position when the file was closed
	};

	typedef char __check_CDStreamOpenQueueItem[(sizeof(CDStreamOpenQueueItem) == 0x24) ? 1 : -1];


	// A list that knows its number of items.
	class CDStreamOpenQueueList : public CBaseList
	{
	public:

					CDStreamOpenQueueList() { m_nNumItems = 0; CBaseList::CBaseList(); }

		void		Insert(CBaseListItem *pItem) { m_nNumItems++; CBaseList::Insert(pItem); }
		void		InsertFirst(CBaseListItem *pItem) { m_nNumItems++; CBaseList::InsertFirst(pItem); }
		void		Delete(CBaseListItem *pItem) { m_nNumItems--; CBaseList::Delete(pItem); }

		unsigned int	GetNumItems() { return m_nNumItems; }

		CDStreamOpenQueueItem*	GetFirst() { return (CDStreamOpenQueueItem*)CBaseList::GetFirst(); }
		CDStreamOpenQueueItem*	GetLast() { return (CDStreamOpenQueueItem*)CBaseList::GetLast(); }

	private:

		unsigned int	m_nNumItems;
	};


	class CDStreamOpenQueueMgr
	{
	public:

					CDStreamOpenQueueMgr() { m_bInitialized = FALSE; }
					~CDStreamOpenQueueMgr() { if (m_bInitialized) Term(); }

		void		Init(int nNumItems);
		void		Term();

		CDStreamOpenQueueItem*	Create(char *sFileName=DNULL);
		void		Destroy(CDStreamOpenQueueItem *pItem);
		void		DestroyAll();
		DRESULT		CloseAll();

	private:

		friend class CDStreamOpenQueueItem;

		// Closes the oldest files that are more than the maximum.
		void		ReduceOpenedItems();

		void		EnterCriticalSection() { ::EnterCriticalSection(&m_CriticalSection); }
		void		LeaveCriticalSection() { ::LeaveCriticalSection(&m_CriticalSection); }

		CRITICAL_SECTION		m_CriticalSection;	// +0x00
		CDStreamOpenQueueList	m_lstOpenedItems;	// +0x18
		CDStreamOpenQueueList	m_lstClosedItems;	// +0x24
		unsigned int			m_nMaxOpenedItems;	// +0x30
		BOOL					m_bInitialized;		// +0x34 (retail: always FALSE)
	};


#endif  // __DSTREAMOPENQUEUEMGR_H__
