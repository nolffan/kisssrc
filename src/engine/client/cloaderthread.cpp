//------------------------------------------------------------------
//
//	FILE	  : cloaderthread.cpp
//
//	PURPOSE	  : CLoaderThread (cloaderthread.h).
//
//	CREATED	  : KISS client.exe 0x1cb6fc0..0x1cb72ac. LithTech 1.0 does
//              not have this file.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "clientmgr.h"
#include "engine_vars.h"


// setupobject.cpp. KISS client 0x1d08ea0.
DRESULT cm_LoadModelData(CClientMgr *pClientMgr, char *pFilename, ClientFileIdent *pFile, Model **ppModel);


CLoaderThread::CLoaderThread()
{
	m_pClientMgr = DNULL;
}


BOOL CLoaderThread::Init(CClientMgr *pClientMgr)
{
	m_pClientMgr = pClientMgr;
	return TRUE;
}


BOOL CLoaderThread::IsFileQueued(ClientFileIdent *pFile)
{
	GPOS pos;
	LAutoLock inLock(&m_InQueue.m_CS);
	LAutoLock outLock(&m_OutQueue.m_CS);

	if (!m_pClientMgr)
		return FALSE;

	for (pos=m_InQueue.m_Messages.GetHeadPosition(); pos; )
	{
		if (m_InQueue.m_Messages.GetNext(pos)->m_pFile == (UsedFile*)pFile)
			return TRUE;
	}

	for (pos=m_OutQueue.m_Messages.GetHeadPosition(); pos; )
	{
		if (m_OutQueue.m_Messages.GetNext(pos)->m_pFile == (UsedFile*)pFile)
			return TRUE;
	}

	return FALSE;
}


DRESULT CLoaderThread::WaitForFile(ClientFileIdent *pFile, Model **ppModel)
{
	LThreadMessage msg;

	if (!m_pClientMgr)
		return LT_ERROR;

	*ppModel = DNULL;

	while (m_OutQueue.GetMessage(&msg, TRUE) == DE_OK)
	{
		if (m_pClientMgr)
			m_pClientMgr->ProcessLoaderMessage(&msg);

		if (msg.m_pFile == (UsedFile*)pFile)
		{
			if (msg.m_ID == 0)
			{
				*ppModel = (Model*)msg.m_pData;
				return DE_OK;
			}

			return LT_ERROR;
		}
	}

	RETURN_ERROR(1, CLoaderThread::WaitForFile, LT_ERROR);
}


void CLoaderThread::ProcessMessage(LThreadMessage *pMsg)
{
	if (m_pClientMgr && pMsg->m_ID == 0 && pMsg->m_FileType == 0)
	{
		LoadModel((ClientFileIdent*)pMsg->m_pFile);
	}
}


void CLoaderThread::LoadModel(ClientFileIdent *pFile)
{
	LThreadMessage msg;
	Model *pModel;

	if (!m_pClientMgr)
		return;

	if (g_CV_DebugLoaders)
	{
		dsi_ConsolePrint("CLoaderThread::LoadModel(%s)", pFile->m_Filename);
	}

	msg.m_ID = cm_LoadModelData(m_pClientMgr, pFile->m_Filename, pFile, &pModel) != DE_OK;
	msg.m_pData = pModel;
	msg.m_FileType = 0;
	msg.m_pFile = (UsedFile*)pFile;
	m_OutQueue.PostMessage(&msg);
}
