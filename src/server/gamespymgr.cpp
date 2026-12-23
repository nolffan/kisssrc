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
