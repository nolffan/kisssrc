//------------------------------------------------------------------
//
//	FILE	  : lthread.h
//
//	PURPOSE	  : LThread (a worker thread) and LThreadQueue (its two
//              message queues). KISS: new, LithTech 1.0 does not have
//              these classes. The server uses them to load models
//              (sloaderthread.h).
//
//	NOTE	  : The class names LThread, LThreadQueue and the function
//              names Start, Init, PostMessage and GetMessage are from
//              the strings in server.dll (0x10045ce8..0x10045d50). The
//              other names are ours, or as in the later engine.
//              The addresses are KISS server.dll addresses.
//
//------------------------------------------------------------------

#ifndef __LTHREAD_H__
#define __LTHREAD_H__

	#include <windows.h>
	#include "GoodLinkList.h"
	#include "object_bank.h"


	struct UsedFile;


	// A lock. Size 0x18.
	class LCriticalSection
	{
	public:

				LCriticalSection();			// 0x10014cc6
				~LCriticalSection();		// 0x10014ce1

		BOOL	IsValid();					// 0x10014ce9: always TRUE
		void	Enter();					// 0x10014ced
		void	Leave();					// 0x10014cf5

	public:

		CRITICAL_SECTION	m_CS;
	};


	// Holds a lock for the time of a scope (name ours; inline in
	// IsFileQueued, server 0x1002c06b).
	class LAutoLock
	{
	public:

				LAutoLock(LCriticalSection *pCS)	{ m_pCS = pCS; m_pCS->Enter(); }
				~LAutoLock()						{ m_pCS->Leave(); }

	public:

		LCriticalSection	*m_pCS;
	};


	// One message. PostMessage copies it (8 DWORDs, 0x10014e1b). The
	// field names are from the use in the server loader thread.
	class LThreadMessage : public CGLLNode
	{
	public:

				LThreadMessage();			// 0x10014cfd: clears +0x08 and +0x0c

		DDWORD		m_ID;				// +0x08 a request: 0 = load a file; an answer: 0 = no error
		DDWORD		m_Unknown_0x0c;		// +0x0c
		DDWORD		m_FileType;			// +0x10 0 = a model
		UsedFile	*m_pFile;			// +0x14
		void		*m_pData;			// +0x18 the loaded Model
		DDWORD		m_Unknown_0x1c;		// +0x1c
	};

	typedef char __check_LThreadMessage[(sizeof(LThreadMessage) == 0x20) ? 1 : -1];


	// A queue of messages. Size 0x20.
	class LThreadQueue
	{
	public:

				LThreadQueue();							// 0x10014d08
				~LThreadQueue();						// 0x10014d1c

		DRESULT	Init();									// 0x10014d35
		void	Flush();								// 0x10014d8f
		DRESULT	PostMessage(LThreadMessage *pMsg);		// 0x10014da0
		DDWORD	GetCount();								// 0x10014e77

		// Gives the first message and removes it. With bWait, it waits
		// for a message.
		DRESULT	GetMessage(LThreadMessage *pMsg, BOOL bWait);	// 0x10014e8f

		DRESULT	PeekMessage(LThreadMessage *pMsg);		// 0x10014f53: does not remove it
		void	RemoveMessage();						// 0x10014f85: removes the first message

	public:

		LCriticalSection				m_CS;			// +0x00
		CGLinkedList<LThreadMessage*>	m_Messages;		// +0x18
	};

	typedef char __check_LThreadQueue[(sizeof(LThreadQueue) == 0x20) ? 1 : -1];


	// A thread. Size 0x54. Vtable: 0x10041568.
	class LThread
	{
	public:

						LThread();						// 0x10014fcc
		virtual			~LThread();						// 0x10015013

		virtual void	ThreadTerm();					// 0x1001502e
		virtual void	ThreadRun();					// 0x10015185
		virtual void	ProcessMessage(LThreadMessage *pMsg) = 0;

		// Priority: 0 (idle) to 5 (highest). 3 is normal.
		DRESULT			Start(int priority);			// 0x1001504b
		DRESULT			Term(BOOL bWait);				// 0x10015148

		DRESULT			Suspend();						// KISS client 0x1cde5a0
		DRESULT			Resume();						// KISS client 0x1cde5b0
		BOOL			IsCurrentThread();				// KISS client 0x1cde690

	public:

		LThreadQueue	m_InQueue;			// +0x04
		LThreadQueue	m_OutQueue;			// +0x24
		BOOL	m_bRunning;				// +0x44
		BOOL	m_bStop;				// +0x48
		HANDLE			m_hThread;			// +0x4c
		DWORD			m_ThreadID;			// +0x50
	};

	typedef char __check_LThread[(sizeof(LThread) == 0x54) ? 1 : -1];


#endif  // __LTHREAD_H__
