//------------------------------------------------------------------
//
//	FILE	  : clientdemo.cpp
//
//	PURPOSE	  : A second demo recorder. Nothing in the engine uses it:
//              the client manager has CDemoMgr (demomgr.cpp). Its
//              playback is empty.
//
//	NOTE	  : KISS client 0x1ca1030..0x1ca1264. The names are ours.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "netmgr.h"
#include "clientmgr.h"
#include "clientshell_de.h"


// Defined in other files (to headers at integration)

	// streamsim.cpp.
	DStream*	streamsim_Open(char *pFilename, char *pMode);

	// dsys_interface.cpp.
	BOOL		dsi_IsConsoleUp();


class CClientDemo
{
public:

				CClientDemo();
				~CClientDemo();

	void		Term();
	void		DemoSerialize(DStream *pStream, DBOOL bLoad);
	DRESULT		StartRecording(char *pWorldName, char *pFilename);
	DRESULT		StartPlayback(char *pFilename, char *pWorldName, DDWORD maxWorldNameLen);
	DRESULT		Stop();
	BOOL		IsConsoleUp();

private:

	void		ReleaseStream(DStream **ppStream);

	DDWORD		m_State;			// +0x00 DEMO_
	DStream		*m_pStream;			// +0x04 the demo file
	DStream		*m_pShellState;		// +0x08 the state of the client shell
	CClientMgr	*m_pClientMgr;		// +0x0c
	DDWORD		m_nFrames;			// +0x10
	float		m_StartTime;		// +0x14
};


// KISS client 0x1ca1030.
void CClientDemo::ReleaseStream(DStream **ppStream)
{
	if (*ppStream)
	{
		(*ppStream)->Release();
		*ppStream = 0;
	}
}


// KISS client 0x1ca1050. RETAIL BUG: it does not set m_pShellState.
CClientDemo::CClientDemo()
{
	m_State = DEMO_NONE;
	m_pClientMgr = 0;
	m_pStream = 0;
}


// KISS client 0x1ca1060.
CClientDemo::~CClientDemo()
{
}


// KISS client 0x1ca1070.
void CClientDemo::Term()
{
	Stop();
	ReleaseStream(&m_pStream);
	ReleaseStream(&m_pShellState);
	m_State = DEMO_NONE;
}


// KISS client 0x1ca10a0.
void CClientDemo::DemoSerialize(DStream *pStream, DBOOL bLoad)
{
	if (m_pClientMgr && m_pClientMgr->m_pClientShell)
		m_pClientMgr->m_pClientShell->DemoSerialize(m_pClientMgr->m_pClientShell, pStream, bLoad);
}


// KISS client 0x1ca10d0.
DRESULT CClientDemo::StartRecording(char *pWorldName, char *pFilename)
{
	int i;

	if (m_State == DEMO_PLAYING || m_State == DEMO_RECORDING)
		return DE_ERROR;

	m_pStream = streamsim_Open(pFilename, "wb");
	if (!m_pStream)
		return DE_ERROR;

	// The version and a header that is not used.
	*m_pStream << (DDWORD)1;
	for (i=0; i < 16; i++)
		*m_pStream << (DDWORD)0;

	m_pStream->WriteString(pWorldName);

	m_pClientMgr->m_LastTime = m_pClientMgr->m_CurTime;
	m_pClientMgr->m_FrameTime = 0.0f;
	m_pClientMgr->m_Unknown_0xfec = 0;
	m_pStream->Write(&m_pClientMgr->m_CurTime, sizeof(float));
	m_pStream->Write(&m_pClientMgr->m_LastTime, sizeof(float));

	m_State = DEMO_RECORDING;
	DemoSerialize(m_pStream, FALSE);
	return DE_OK;
}


// KISS client 0x1ca11c0.
DRESULT CClientDemo::StartPlayback(char *pFilename, char *pWorldName, DDWORD maxWorldNameLen)
{
	m_nFrames = 0;
	m_StartTime = -1.0f;
	return DE_OK;
}


// KISS client 0x1ca11e0.
DRESULT CClientDemo::Stop()
{
	if (!m_pStream)
		return DE_ERROR;

	if (m_State == DEMO_RECORDING)
	{
		*m_pStream << (DBYTE)2;
	}
	else if (m_pShellState)
	{
		m_pShellState->SeekTo(0);
		DemoSerialize(m_pShellState, TRUE);
	}

	ReleaseStream(&m_pStream);
	ReleaseStream(&m_pShellState);
	m_State = DEMO_NONE;
	return DE_OK;
}


// KISS client 0x1ca1250.
BOOL CClientDemo::IsConsoleUp()
{
	if (m_State == DEMO_PLAYING || m_State == DEMO_RECORDING)
		return FALSE;

	return dsi_IsConsoleUp();
}
