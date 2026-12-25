// PlayerObj.cpp -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#include "PlayerObj.h"
#include "CharMgr.h"

extern ServerDE	*g_pServerDE;


IMPLEMENT_GAMECLASS(CPlayerObj)


CPlayerObj* FindPlayer(HCLIENT hClient)
{
	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);

	while(hObject)
	{
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject);
		if(pPlayer && pPlayer->m_hClient == hClient)
			return pPlayer;

		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	return 0;
}
