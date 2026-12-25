// PlayerObj.h -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#ifndef __PLAYEROBJ_H__
#define __PLAYEROBJ_H__

#include "BaseClass.h"
#include "WeaponAttack.h"

// The size is 0x2b8.
class CPlayerObj : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CPlayerObj)		// 0x100ee7d0

		virtual bool	IsDead();							// slot 24: name ours, from ServerShell::HandleSaveGame

		int			GetCharacter()	{return m_nCharacter;}

		void		LoadDefaults(char *pModel, int nLoadType);			// 0x100f15d0
		void		LoadSaved(char *pSaveName, int nLoadType);			// 0x100f17e0
		void		Unknown_100f12a0(char *pModel, int nUnused);
		void		Unknown_100f1cf0(char *pSaveName, char *pLevel, char *pPlayerName, int nLoadType);
		void		Unknown_100f5d20(HMESSAGEREAD hMessage);
		void		OnNextLevel();										// 0x100f4d60
		void		UpdateFrame();										// 0x100f3b00

		// The messages from cshell.dll.
		void		HandleUpdate(HMESSAGEREAD hMessage);				// 0x100eef90
		void		HandlePosition(HMESSAGEREAD hMessage);				// 0x100f2990
		void		HandleUseAction(HMESSAGEREAD hMessage);				// 0x100f2e00
		void		HandleFlags(HMESSAGEREAD hMessage);					// 0x100f2da0
		void		HandleInitVars(HCLIENT hClient, HMESSAGEREAD hMessage);		// 0x100f4cf0
		void		HandleSinglePlayerInit(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100f4d10
		void		HandleMultiplayerInit(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100f4be0
		void		HandleInvUse(int nItem, DVector vPos, DRotation rRot);		// 0x100f3750

		class PlayerInventory	*m_pInventory;	// +0x54
		class PlayerWeapon		*m_pWeapon;		// +0x58
		DBYTE		m_Unknown05c[0x34];
		float		m_fCharge;				// +0x90: 1 - (1 - t)^30 or similar, from MID_WEAPON_ATTACK
		float		m_fAttackTime;			// +0x94
		class PlayerCamera		*m_pCamera;		// +0x98
		DBYTE		m_Unknown09c[0x84];
		HCLIENT		m_hClient;				// +0x120
		DBYTE		m_Unknown124[0x74];
		int			m_nState;				// +0x198: 1 = alive
		DBYTE		m_Unknown19c[0x4c];
		char		m_Name[33];				// +0x1e8
		char		m_Unknown209[67];
		int			m_Unknown24c;
		int			m_Unknown250;
		int			m_Unknown254;
		DBYTE		m_Unknown258[0xc];
		int			m_nCharacter;			// +0x264: 0 Starbearer, 1 Beast King, 2 Celestial, 3 Demon
		DBYTE		m_Unknown268[0x50];
};

// The player of a client, or NULL.
CPlayerObj*	FindPlayer(HCLIENT hClient);	// 0x100f4370

#endif  // __PLAYEROBJ_H__
