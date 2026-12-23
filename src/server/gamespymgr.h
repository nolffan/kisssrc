//------------------------------------------------------------------
//
//	FILE	  : gamespymgr.h
//
//	PURPOSE	  : CGameSpyMgr, which reports the server to GameSpy. The names are
//              ours: retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __GAMESPYMGR_H__
#define __GAMESPYMGR_H__

#include "gamespy/gqueryreporting.h"


class CGameSpyMgr
{
public:

	CGameSpyMgr();
	~CGameSpyMgr();

	void	Init(const char *sIP, int nPort, qr_querycallback_t pBasicFn, qr_querycallback_t pInfoFn, qr_querycallback_t pRulesFn, qr_querycallback_t pPlayersFn);
	void	Term();

	void	SetCallbacks(qr_querycallback_t pBasicFn, qr_querycallback_t pInfoFn, qr_querycallback_t pRulesFn, qr_querycallback_t pPlayersFn);

	void	Update();
	void	StateChanged();

	void	Enable(BOOL bEnable);

protected:

	BOOL				m_bInitted;		// 0x00
	BOOL				m_bEnabled;		// 0x04
	qr_querycallback_t	m_pBasicFn;		// 0x08
	qr_querycallback_t	m_pInfoFn;		// 0x0c
	qr_querycallback_t	m_pRulesFn;		// 0x10
	qr_querycallback_t	m_pPlayersFn;	// 0x14
};

#endif  // __GAMESPYMGR_H__
