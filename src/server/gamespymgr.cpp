//------------------------------------------------------------------
//
//	FILE	  : gamespymgr.cpp
//
//	PURPOSE	  : CGameSpyMgr, which reports the server to GameSpy.
//
//	CREATED	  : dedicated.exe 0x4042a0..0x4043e4
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include "gamespymgr.h"
#ifdef KISSSRC_MODERN
#include <stdio.h>
#include "dedserver.h"
#include "../modern/gamespy/master.h"

extern "C" struct sockaddr_in qr_modern_masters[M18_MAX_MASTERS];
extern "C" int qr_modern_num_masters;

// The masters of the variable MasterServer (docs/MODERN.md, M-18).
static void FindMasters()
{
	char sSetting[256];
	char sHost[M18_MASTER_LEN];
	unsigned long nIP;
	int nPort;

	sSetting[0] = 0;
	g_Server.GetVar("MasterServer", sSetting, sizeof(sSetting) - 1);
	sSetting[sizeof(sSetting) - 1] = 0;
	qr_modern_num_masters = 0;
	for (int i = 0; i < M18_MAX_MASTERS && M18_GetMaster(sSetting, i, sHost, sizeof(sHost)); i++)
	{
		if (!M18_Resolve(sHost, M18_HEARTBEAT_PORT, &nIP, &nPort))
		{
			printf("The master server %s has no address.\n", sHost);
			continue;
		}
		struct sockaddr_in *pAddr = &qr_modern_masters[qr_modern_num_masters++];
		memset(pAddr, 0, sizeof(*pAddr));
		pAddr->sin_family = AF_INET;
		pAddr->sin_port = htons((unsigned short)nPort);
		pAddr->sin_addr.s_addr = nIP;
	}
}
#endif


#define GAMESPY_GAME_NAME	"kiss"


CGameSpyMgr::CGameSpyMgr()
{
	m_bInitted = FALSE;
	m_bEnabled = TRUE;
}


CGameSpyMgr::~CGameSpyMgr()
{
	Term();
}


void CGameSpyMgr::Init(const char *sIP, int nPort, qr_querycallback_t pBasicFn, qr_querycallback_t pInfoFn, qr_querycallback_t pRulesFn, qr_querycallback_t pPlayersFn)
{
	char sKey[16];

	if (!m_bEnabled)
		return;

	if (m_bInitted == TRUE)
		Term();

	SetCallbacks(pBasicFn, pInfoFn, pRulesFn, pPlayersFn);

	// The key of the game, one character at a time: it is not a string in
	// the image.
	sKey[0] = '9';
	sKey[1] = 't';
	sKey[2] = 'F';
	sKey[3] = 'A';
	sKey[4] = 'l';
	sKey[5] = 'e';
	sKey[6] = 0;

	qr_init(NULL, sIP, nPort, GAMESPY_GAME_NAME, sKey, m_pBasicFn, m_pInfoFn, m_pRulesFn, m_pPlayersFn, NULL);
#ifdef KISSSRC_MODERN
	FindMasters();
#endif

	m_bInitted = TRUE;
}


void CGameSpyMgr::Term()
{
	if (m_bInitted)
	{
		qr_shutdown(NULL);
		m_bInitted = FALSE;
	}
}


void CGameSpyMgr::SetCallbacks(qr_querycallback_t pBasicFn, qr_querycallback_t pInfoFn, qr_querycallback_t pRulesFn, qr_querycallback_t pPlayersFn)
{
	m_pBasicFn = pBasicFn;
	m_pInfoFn = pInfoFn;
	m_pRulesFn = pRulesFn;
	m_pPlayersFn = pPlayersFn;
}


void CGameSpyMgr::Update()
{
	if (m_bEnabled)
		qr_process_queries(NULL);
}


void CGameSpyMgr::StateChanged()
{
	if (m_bEnabled)
		qr_send_statechanged(NULL);
}


void CGameSpyMgr::Enable(BOOL bEnable)
{
	if (m_bEnabled == TRUE)
		Term();

	m_bEnabled = bEnable;
}
