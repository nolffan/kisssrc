// PlayerObj.h -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#ifndef __PLAYEROBJ_H__
#define __PLAYEROBJ_H__

#include "BaseClass.h"
#include "Inventory.h"

// The size is 0x2b8.
class CPlayerObj : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CPlayerObj)		// 0x100ee7d0

		static CPlayerObj*	FromObject(CBaseClass *pObject);	// 0x100ee850

		void		AddVelocity(DVector *pVel);				// 0x100eef50
		bool		GiveArmor(int nID);							// 0x100f2510
		bool		GiveItem(int nID, int nCount, bool bSend);	// 0x100f3440
		bool		AddHealth(float fHealth);					// 0x100f43c0: not more than the maximum
		bool		AddBonusHealth(float fHealth);				// 0x100f4410: not more than 250
		void		StartInvulnerability(float fTime);			// 0x100f4460
		void		StartRage(float fTime);						// 0x100f4540
		bool		StartPurifier(float fTime);					// 0x100f46d0
		void		StartChaosHeart(float fTime);				// 0x100f4720

		PlayerInventory	*m_pInventory;			// +0x54
		DBYTE		m_Unknown058[0xc8];
		HCLIENT		m_hClient;				// +0x120
		DBYTE		m_Unknown124[0x74];
		int			m_nState;				// +0x198: 1 = alive
		DBYTE		m_Unknown19c[0xc8];
		int			m_nCharacter;			// +0x264: 0 to 3
		DBYTE		m_Unknown268[0x50];
};

// The player of a client, or NULL.
CPlayerObj*	FindPlayer(HCLIENT hClient);	// 0x100f4370

#endif  // __PLAYEROBJ_H__
