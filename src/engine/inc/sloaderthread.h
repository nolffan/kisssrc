//------------------------------------------------------------------
//
//	FILE	  : sloaderthread.h
//
//	PURPOSE	  : SLoaderThread: the thread that loads the models of the
//              server (CServerMgr::m_LoaderThread). KISS: new.
//
//	NOTE	  : The class name and WaitForFile are from the string
//              "SLoaderThread::WaitForFile" (server 0x1004752c). The
//              other names are ours. The addresses are KISS server.dll
//              addresses.
//
//------------------------------------------------------------------

#ifndef __SLOADERTHREAD_H__
#define __SLOADERTHREAD_H__

	#include "lthread.h"

	class CServerMgr;
	class Model;


	// Size 0x58. Vtable: 0x10041a38.
	class SLoaderThread : public LThread
	{
	public:

						SLoaderThread();					// 0x1002bfbc
		BOOL			Init(CServerMgr *pServerMgr);		// 0x1002bfd2

		// Waits until the thread has loaded the file. The server
		// processes all the answers that come before it.
		DRESULT			WaitForFile(UsedFile *pFile, Model **ppModel);	// 0x1002bfdf

		// TRUE if a queue has a message for the file.
		BOOL			IsFileQueued(UsedFile *pFile);		// 0x1002c06b

		virtual void	ProcessMessage(LThreadMessage *pMsg);	// 0x1002c0f2

	public:

		CServerMgr		*m_pServerMgr;		// +0x54
	};

	typedef char __check_SLoaderThread[(sizeof(SLoaderThread) == 0x58) ? 1 : -1];


#endif  // __SLOADERTHREAD_H__
