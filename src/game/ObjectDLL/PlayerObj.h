// PlayerObj.h -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#ifndef __PLAYEROBJ_H__
#define __PLAYEROBJ_H__

#include "BaseClass.h"
#include "Inventory.h"
#include "PlayerAnims.h"
#include "PlayerCamera.h"
#include "PlayerWeapon.h"
#include "Timer.h"

// What MID_PLAYER_UPDATE_DATA sends: CPlayerObj::m_nChanged.
enum
{
	PLAYERCHANGE_NAME		= 0x01,
	PLAYERCHANGE_TITLE		= 0x02,
	PLAYERCHANGE_COLOR		= 0x04,
	PLAYERCHANGE_CHARACTER	= 0x08,
	PLAYERCHANGE_UNKNOWN10	= 0x10
};

// The bits of CPlayerObj::m_dwMoveFlags.
#define MOVE_WALK			0x001
#define MOVE_DIRECTIONS		0x618
#define MOVE_ATTACK			0x800

#define MOVECHANGE	0x10		// CPlayerObj::m_dwChanges: send the velocities

// The size is 0x2b8.
class CPlayerObj : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CPlayerObj)		// 0x100ee7d0

		virtual bool	IsDead();							// slot 24: name ours, from ServerShell::HandleSaveGame

		int			GetCharacter()	{return m_nCharacter;}
		void		SetCharacter(int nCharacter)
		{
			if(nCharacter > 3)
				nCharacter = 0;
			int nOld = m_nCharacter;
			m_nCharacter = nCharacter;
			if(nCharacter != nOld)
				LoadCharacter(true);
		}

		void		SetWalkVel(float fVel)	{m_fWalkVel = fVel; m_dwChanges |= MOVECHANGE; WriteMoveParams(0);}
		void		SetRunVel(float fVel)	{m_fRunVel = fVel; m_dwChanges |= MOVECHANGE; WriteMoveParams(0);}
		void		SetJumpVel(float fVel)	{m_fJumpVel = fVel; m_dwChanges |= MOVECHANGE; WriteMoveParams(0);}

		int			GetTeam()		{return m_nTeam;}
		int			GetUnknownf4()	{return m_Unknown0f4;}

		static bool	IsClass(HOBJECT &hObject);			// 0x100ee900

		DVector		GetEyeOffset();						// 0x100f5440: name ours
		void		PlayVoice(char *pName);				// 0x100f3b60: name ours
		void		AddVelocity(DVector *pVel);				// 0x100eef50
		void		AddSplat(struct SplatInfo *pInfo);		// 0x100f4160
		void		WriteMoveParams(HMESSAGEWRITE hWrite);		// 0x100f0030: if MOVECHANGE is set
		void		LoadCharacter(bool bLocal);					// 0x100f2090: the model of m_nCharacter
		bool		HasArmor(int nID);							// 0x100f25f0
		bool		RemoveArmor(int nID);						// 0x100f2690
		void		RemoveHealth(float fHealth);				// 0x100f3400
		void		SelectWeapon(int nID, int nUnused);			// 0x100f42a0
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
		DDWORD		m_Unknown09c;
		float		m_fWalkVel;				// +0xa0
		float		m_fRunVel;				// +0xa4
		float		m_Unknown0a8;
		float		m_fJumpVel;				// +0xac
		float		m_Unknown0b0;
		float		m_Unknown0b4;
		float		m_Unknown0b8;
		DBYTE		m_Unknown0bc[0x38];
		int			m_Unknown0f4;
		DDWORD		m_Unknown0f8[2];
		int			m_nChanged;				// +0x100: PLAYERCHANGE_
		DVector		m_vAimPos;				// +0x104
		DRotation	m_rAimRot;				// +0x110
		HCLIENT		m_hClient;				// +0x120
		DBYTE		m_Unknown124[0xc];
		DDWORD		m_dwChanges;			// +0x130: MOVECHANGE is 0x10
		DDWORD		m_dwMoveFlags;			// +0x134: MOVE_
		DBYTE		m_Unknown138;
		bool		m_Unknown139;
		DBYTE		m_Unknown13a[0x4];
		bool		m_bInvulnerable;		// +0x13e
		DBYTE		m_Unknown13f;
		bool		m_Unknown140;			// +0x140: if true, the monsters do not attack
		Timer		m_InvulnerableTimer;	// +0x144
		Timer		m_RageTimer;			// +0x158: more damage without ammo, and no ammo is necessary
		Timer		m_ChaosHeartTimer;		// +0x16c
		DBYTE		m_Unknown180[0x18];
		int			m_nState;				// +0x198: 1 = alive
		int			m_Unknown19c;
		DBYTE		m_Unknown1a0[0x2c];
		float		m_fHealth;				// +0x1cc
		DBYTE		m_Unknown1d0[0x18];
		char		m_Name[33];				// +0x1e8
		char		m_Title[67];				// +0x209
		int			m_nTeam;				// +0x24c
		int			m_nScore;				// +0x250
		int			m_Unknown254;
		float		m_fColor;				// +0x258: 0 to 100
		float		m_fBrightness;			// +0x25c: 0 to 2
		DDWORD		m_dwArmor;				// +0x260: bits 26 to 31
		int			m_nCharacter;			// +0x264: 0 Starbearer, 1 Beast King, 2 Celestial, 3 Demon
		float		m_Unknown268;
		float		m_Unknown26c;
		DBYTE		m_Unknown270[0x30];
		PlayerAnims	*m_pAnims;				// +0x2a0
		bool		m_bCrouch;				// +0x2a4
		DBYTE		m_Unknown2a5[0x13];
};

inline CPlayerObj*	GetPlayer(HOBJECT hObject)		{return CPlayerObj::FromHandle(hObject);}

// The player of a client, or NULL.
CPlayerObj*	FindPlayer(HCLIENT hClient);	// 0x100f4370

#endif  // __PLAYEROBJ_H__
