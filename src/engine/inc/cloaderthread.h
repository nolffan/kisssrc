//------------------------------------------------------------------
//
//	FILE	  : cloaderthread.h
//
//	PURPOSE	  : CLoaderThread: the thread that loads the models of the
//              client (CClientMgr::m_LoaderThread). KISS: new.
//
//	NOTE	  : The class name, LoadModel and WaitForFile are from the
//              strings (client 0x1d40788, 0x1d4076c). The other names
//              are ours. The addresses are KISS client.exe addresses.
//              SLoaderThread (sloaderthread.h) is the server's.
//
//------------------------------------------------------------------

#ifndef __CLOADERTHREAD_H__
#define __CLOADERTHREAD_H__

	#include "lthread.h"

	class CClientMgr;
	class Model;
	struct ClientFileIdent;		// client/soundmgr.h


	// Size 0x58. Vtable: 0x1d378a0.
	class CLoaderThread : public LThread
	{
	public:

						CLoaderThread();					// 0x1cb6fc0
		BOOL			Init(CClientMgr *pClientMgr);		// 0x1cb7000

		// TRUE if a queue has a message for the file.
		BOOL			IsFileQueued(ClientFileIdent *pFile);	// 0x1cb7010

		// Waits until the thread has loaded the file. The client
		// processes all the answers that come before it.
		DRESULT			WaitForFile(ClientFileIdent *pFile, Model **ppModel);	// 0x1cb7140

		virtual void	ProcessMessage(LThreadMessage *pMsg);	// 0x1cb7200
		void			LoadModel(ClientFileIdent *pFile);	// 0x1cb7230

	public:

		CClientMgr		*m_pClientMgr;		// +0x54
	};

	typedef char __check_CLoaderThread[(sizeof(CLoaderThread) == 0x58) ? 1 : -1];


#endif  // __CLOADERTHREAD_H__
