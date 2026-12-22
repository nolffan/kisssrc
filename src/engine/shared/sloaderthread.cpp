//------------------------------------------------------------------
//
//	FILE	  : sloaderthread.cpp
//
//	PURPOSE	  : SLoaderThread (sloaderthread.h).
//
//	CREATED	  : KISS server.dll 0x1002bfbc..0x1002c162. LithTech 1.0 does
//              not have this file.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "servermgr.h"
#include "sloaderthread.h"


// server_extload.cpp. Server 0x100223d6.
DRESULT se_LoadModel(CServerMgr *pServerMgr, char *pFilename, UsedFile *pFile, Model **ppModel);


SLoaderThread::SLoaderThread()
{
	m_pServerMgr = DNULL;
}

BOOL SLoaderThread::Init(CServerMgr *pServerMgr)
{
	m_pServerMgr = pServerMgr;
	return TRUE;
}

DRESULT SLoaderThread::WaitForFile(UsedFile *pFile, Model **ppModel)
{
	LThreadMessage msg;

	*ppModel = DNULL;

	while (m_OutQueue.GetMessage(&msg, TRUE) == DE_OK)
	{
		if (m_pServerMgr)
			m_pServerMgr->ProcessLoaderMessage(&msg);

		if (msg.m_pFile == pFile)
		{
			if (msg.m_ID == 0)
			{
				*ppModel = (Model*)msg.m_pData;
				return DE_OK;
			}

			return DE_ERROR;
		}
	}

	RETURN_ERROR(1, SLoaderThread::WaitForFile, LT_ERROR);
}

BOOL SLoaderThread::IsFileQueued(UsedFile *pFile)
{
	GPOS pos;
	LAutoLock inLock(&m_InQueue.m_CS);
	LAutoLock outLock(&m_OutQueue.m_CS);

	if (!m_pServerMgr)
		return FALSE;

	for (pos=m_InQueue.m_Messages.GetHeadPosition(); pos; )
	{
		if (m_InQueue.m_Messages.GetNext(pos)->m_pFile == pFile)
			return TRUE;
	}

	for (pos=m_OutQueue.m_Messages.GetHeadPosition(); pos; )
	{
		if (m_OutQueue.m_Messages.GetNext(pos)->m_pFile == pFile)
			return TRUE;
	}

	return FALSE;
}

void SLoaderThread::ProcessMessage(LThreadMessage *pMsg)
{
	LThreadMessage msg;
	UsedFile *pFile;
	Model *pModel;
	char *pFilename;

	if (m_pServerMgr && pMsg->m_ID == 0 && pMsg->m_FileType == 0)
	{
		pFile = pMsg->m_pFile;

		pFilename = sfm_GetUsedFilename(&m_pServerMgr->m_FileMgr, pFile);
		msg.m_ID = se_LoadModel(m_pServerMgr, pFilename, pFile, &pModel) != DE_OK;
		msg.m_FileType = 0;
		msg.m_pFile = pFile;
		msg.m_pData = pModel;
		m_OutQueue.PostMessage(&msg);
	}
}
