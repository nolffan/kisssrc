// PlayerObj.h -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#ifndef __PLAYEROBJ_H__
#define __PLAYEROBJ_H__

#include "BaseClass.h"
#include "Inventory.h"
#include "PlayerCamera.h"
#include "WeaponAttack.h"

// What MID_PLAYER_UPDATE_DATA sends: CPlayerObj::m_nChanged.
enum
{
	PLAYERCHANGE_NAME		= 0x01,
	PLAYERCHANGE_SKIN		= 0x02,
	PLAYERCHANGE_COLOR		= 0x04,
	PLAYERCHANGE_CHARACTER	= 0x08,
	PLAYERCHANGE_UNKNOWN10	= 0x10
};

// The size is 0x2b8.
class CPlayerObj : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CPlayerObj)		// 0x100ee7d0

		virtual bool	IsDead();							// slot 24: name ours, from ServerShell::HandleSaveGame

		int			GetCharacter()	{return m_nCharacter;}
		int			GetTeam()		{return m_nTeam;}
		int			GetUnknownf4()	{return m_Unknown0f4;}

		static bool	IsClass(HOBJECT &hObject);			// 0x100ee900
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

		void		LoadDefaults(char *pModel, int nLoadType);			// 0x100f15d0
		void		LoadSaved(char *pSaveName, int nLoadType);			// 0x100f17e0
		void		Unknown_100f12a0(char *pModel, int nUnused);
		void		Unknown_100f1cf0(char *pSaveName, char *pLevel, char *pPlayerName, int nLoadType);
		void		Unknown_100f5d20(HMESSAGEREAD hMessage);
		void		OnNextLevel();										// 0x100f4d60
		void		UpdateFrame();										// 0x100f3b00
		class CNodeVolume*	GetNodeVolume();							// 0x100f39f0
		void		AddKillScore(int nScore);							// 0x100f54b0

		// The messages from cshell.dll.
		void		HandleUpdate(HMESSAGEREAD hMessage);				// 0x100eef90
		void		HandlePosition(HMESSAGEREAD hMessage);				// 0x100f2990
		void		HandleUseAction(HMESSAGEREAD hMessage);				// 0x100f2e00
		void		HandleFlags(HMESSAGEREAD hMessage);					// 0x100f2da0
		void		HandleInitVars(HCLIENT hClient, HMESSAGEREAD hMessage);		// 0x100f4cf0
		void		HandleSinglePlayerInit(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100f4d10
		void		HandleMultiplayerInit(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100f4be0
		void		HandleInvUse(int nItem, DVector vPos, DRotation rRot);		// 0x100f3750

		PlayerInventory			*m_pInventory;	// +0x54
		class PlayerWeapon		*m_pWeapon;		// +0x58
		DBYTE		m_Unknown05c[0x34];
		float		m_fCharge;				// +0x90: 1 - (1 - t)^30 or similar, from MID_WEAPON_ATTACK
		float		m_fAttackTime;			// +0x94
		PlayerCamera			*m_pCamera;		// +0x98
		DBYTE		m_Unknown09c[0x58];
		int			m_Unknown0f4;
		DDWORD		m_Unknown0f8[2];
		int			m_nChanged;				// +0x100: PLAYERCHANGE_
		DBYTE		m_Unknown104[0x1c];
		HCLIENT		m_hClient;				// +0x120
		DBYTE		m_Unknown124[0x1c];
		bool		m_Unknown140;			// +0x140: if true, the monsters do not attack
		DBYTE		m_Unknown141[0x57];
		int			m_nState;				// +0x198: 1 = alive
		DBYTE		m_Unknown19c[0x4c];
		char		m_Name[33];				// +0x1e8
		char		m_Skin[67];				// +0x209
		int			m_nTeam;				// +0x24c
		int			m_nScore;				// +0x250
		int			m_Unknown254;
		DBYTE		m_Unknown258[0xc];
		int			m_nCharacter;			// +0x264: 0 Starbearer, 1 Beast King, 2 Celestial, 3 Demon
		float		m_Unknown268;
		float		m_Unknown26c;
		DBYTE		m_Unknown270[0x48];
};

// The player of a client, or NULL.
CPlayerObj*	FindPlayer(HCLIENT hClient);	// 0x100f4370

#endif  // __PLAYEROBJ_H__
