//------------------------------------------------------------------
//
//	FILE	  : lthread.cpp
//
//	PURPOSE	  : LThread and LThreadQueue (lthread.h).
//
//	CREATED	  : KISS server.dll 0x10014cc6..0x100151ce. LithTech 1.0 does
//              not have this file.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "lthread.h"


// All the queues use one bank of messages, with one lock.
LCriticalSection			g_ThreadCS;				// server 0x10049ba0
ObjectBank<LThreadMessage>	g_ThreadMessageBank;	// server 0x10049bb8


// ------------------------------------------------------------------ //
// LCriticalSection.
// ------------------------------------------------------------------ //

LCriticalSection::LCriticalSection()
{
	memset(&m_CS, 0, sizeof(m_CS));
	InitializeCriticalSection(&m_CS);
}

LCriticalSection::~LCriticalSection()
{
	DeleteCriticalSection(&m_CS);
}

BOOL LCriticalSection::IsValid()
{
	return TRUE;
}

void LCriticalSection::Enter()
{
	EnterCriticalSection(&m_CS);
}

void LCriticalSection::Leave()
{
	LeaveCriticalSection(&m_CS);
}


// ------------------------------------------------------------------ //
// LThreadMessage.
// ------------------------------------------------------------------ //

LThreadMessage::LThreadMessage()
{
	m_ID = 0;
	m_Unknown_0x0c = 0;
}


// ------------------------------------------------------------------ //
// LThreadQueue.
// ------------------------------------------------------------------ //

LThreadQueue::LThreadQueue()
{
}

LThreadQueue::~LThreadQueue()
{
	Flush();
}

DRESULT LThreadQueue::Init()
{
	if (g_ThreadCS.IsValid() && m_CS.IsValid())
	{
		Flush();
		return DE_OK;
	}

	RETURN_ERROR(1, LThreadQueue::Init, LT_NOTINITIALIZED);
}

void LThreadQueue::Flush()
{
	GDeleteAndRemoveElementsOB(m_Messages, g_ThreadMessageBank);
}

DRESULT LThreadQueue::PostMessage(LThreadMessage *pMsg)
{
	LThreadMessage *pNew;

	if (!g_ThreadCS.IsValid())
	{
		RETURN_ERROR(1, LThreadQueue::PostMessage, LT_NOTINITIALIZED);
	}

	m_CS.Enter();
	g_ThreadCS.Enter();

	pNew = g_ThreadMessageBank.Allocate();
	if (pNew)
	{
		*pNew = *pMsg;
		m_Messages.AddTail(pNew);
	}

	g_ThreadCS.Leave();
	m_CS.Leave();

	if (pNew)
		return DE_OK;

	RETURN_ERROR(1, LThreadQueue::PostMessage, DE_OUTOFMEMORY);
}

DDWORD LThreadQueue::GetCount()
{
	DDWORD nMessages;

	m_CS.Enter();
	nMessages = m_Messages.GetCount();
	m_CS.Leave();

	return nMessages;
}

DRESULT LThreadQueue::GetMessage(LThreadMessage *pMsg, BOOL bWait)
{
	LThreadMessage *pHead;

	if (GetCount() == 0)
	{
		if (bWait)
		{
			while (GetCount() == 0)
				Sleep(2);
		}
		else
		{
			return DE_NOTFOUND;
		}
	}

	if (!g_ThreadCS.IsValid())
	{
		RETURN_ERROR(1, LThreadQueue::GetMessage, LT_NOTINITIALIZED);
	}

	m_CS.Enter();
	pHead = m_Messages.GetHead();
	*pMsg = *pHead;
	m_Messages.RemoveAt(pHead);
	m_CS.Leave();

	g_ThreadCS.Enter();
	g_ThreadMessageBank.Free(pHead);
	g_ThreadCS.Leave();

	return DE_OK;
}

DRESULT LThreadQueue::PeekMessage(LThreadMessage *pMsg)
{
	if (m_Messages.GetCount() == 0)
		return DE_NOTFOUND;

	m_CS.Enter();
	*pMsg = *m_Messages.GetHead();
	m_CS.Leave();

	return DE_OK;
}

void LThreadQueue::RemoveMessage()
{
	LThreadMessage *pHead;

	m_CS.Enter();

	if (m_Messages.GetCount() >= 1)
	{
		pHead = m_Messages.GetHead();
		m_Messages.RemoveAt(pHead);

		g_ThreadCS.Enter();
		g_ThreadMessageBank.Free(pHead);
		g_ThreadCS.Leave();
	}

	m_CS.Leave();
}


// ------------------------------------------------------------------ //
// LThread.
// ------------------------------------------------------------------ //

LThread::LThread()
{
	m_hThread = DNULL;
	m_ThreadID = 0;
	m_bRunning = FALSE;
	m_bStop = FALSE;
}

LThread::~LThread()
{
}

void LThread::ThreadTerm()
{
	m_hThread = DNULL;
	m_ThreadID = 0;
	m_InQueue.Flush();
	m_OutQueue.Flush();
}

// Server 0x100150f9 (name ours).
static DWORD WINAPI thread_Main(void *pParam)
{
	LThread *pThread = (LThread*)pParam;

	pThread->ThreadRun();
	pThread->m_bRunning = FALSE;
	pThread->ThreadTerm();

	return 0;
}

// Server 0x10015116 (name ours).
static int thread_TranslatePriority(int priority)
{
	if (priority == 0)
		return THREAD_PRIORITY_IDLE;
	else if (priority == 1)
		return THREAD_PRIORITY_LOWEST;
	else if (priority == 2)
		return THREAD_PRIORITY_BELOW_NORMAL;
	else if (priority == 3)
		return THREAD_PRIORITY_NORMAL;
	else if (priority == 4)
		return THREAD_PRIORITY_ABOVE_NORMAL;
	else
		return THREAD_PRIORITY_HIGHEST;
}

DRESULT LThread::Start(int priority)
{
	if (m_InQueue.Init() == DE_OK && m_OutQueue.Init() == DE_OK)
	{
		m_hThread = CreateThread(DNULL, 0, thread_Main, this, CREATE_SUSPENDED, &m_ThreadID);
		if (!m_hThread)
		{
			RETURN_ERROR(1, LThread::Start, LT_ERROR);
		}

		SetThreadPriority(m_hThread, thread_TranslatePriority(priority));
		m_bRunning = TRUE;
		ResumeThread(m_hThread);

		return DE_OK;
	}
	else
	{
		m_InQueue.Flush();
		m_OutQueue.Flush();
	}

	return DE_ERROR;
}

// KISS client 0x1cde5a0 (name ours; no caller).
DRESULT LThread::Suspend()
{
	SuspendThread(m_hThread);
	return DE_OK;
}


// KISS client 0x1cde5b0 (name ours; no caller).
DRESULT LThread::Resume()
{
	ResumeThread(m_hThread);
	return DE_OK;
}


DRESULT LThread::Term(BOOL bWait)
{
	if (m_hThread)
	{
		m_bStop = TRUE;

		if (bWait)
		{
			while (m_bRunning)
				Sleep(5);
		}

		m_bStop = FALSE;
		CloseHandle(m_hThread);
		m_hThread = DNULL;
	}

	return DE_OK;
}

void LThread::ThreadRun()
{
	LThreadMessage msg;

	do
	{
		if (m_InQueue.PeekMessage(&msg) == DE_OK)
		{
			// The message stays in the queue while the thread does the
			// work: SLoaderThread::IsFileQueued then finds it.
			ProcessMessage(&msg);
			m_InQueue.RemoveMessage();
		}
		else
		{
			Sleep(20);
		}
	} while (!m_bStop);
}


// KISS client 0x1cde690 (name ours; no caller).
BOOL LThread::IsCurrentThread()
{
	if (!m_ThreadID)
		return FALSE;

	return GetCurrentThreadId() == m_ThreadID;
}
