// PlayerObj.h -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#ifndef __PLAYEROBJ_H__
#define __PLAYEROBJ_H__

#include <string.h>
#include "BaseClass.h"
#include "ContainerTracker.h"
#include "Inventory.h"
#include "PlayerAnims.h"
#include "PlayerCamera.h"
#include "Rotation.h"
#include "Timer.h"
#include "PlayerWeapon.h"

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

// CPlayerObj::m_nState
enum
{
	PLAYERSTATE_ALIVE	= 1,
	PLAYERSTATE_DEAD	= 2,
	PLAYERSTATE_DYING	= 3
};

#define LEVEL_UNDER	5			// CPlayerObj::m_nLiquidLevel

// CPlayerObj::m_dwArmor: the parts of the armor.
#define ARMOR_27	0x04000000
#define ARMOR_28	0x08000000
#define ARMOR_29	0x10000000
#define ARMOR_2A	0x20000000
#define ARMOR_2B	0x40000000
#define ARMOR_2C	0x80000000
#define ARMOR_ALL	0xfc000000

#define NUM_PLAYERWEAPONS	13

// The size is 0x2b8.
class CPlayerObj : public CBaseClass
{
	public:

						CPlayerObj();						// 0x100ee960
		virtual			~CPlayerObj();						// 0x100eece0

		DECLARE_GAMECLASS(CPlayerObj)						// 0x100ee7d0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100eeda0
		virtual void	InitialUpdate(int nType);			// 0x100eee20
		virtual void	Update();							// 0x100efbc0
		virtual void	ModelStringKey(void *pData);		// 0x100f4310
		virtual void	Crush(ObjectRef hObject);			// 0x100f5bf0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100f62f0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100f5d70
		virtual void	Unknown16();						// 0x100f5d10
		virtual void	Unknown20(DamageInfo *pDamage);		// 0x100f3bc0
		virtual bool	Unknown21();						// 0x100f5d50: true in a multiplayer game
		virtual bool	Unknown24();						// 0x100f5d30: true if dead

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
		int			GetUnknownf4()	{return m_nPing;}

		void		SetName(char *pName)
		{
			strncpy(m_Name, pName, 32);
			m_Name[32] = 0;
		}
		void		SetTitle(char *pTitle)
		{
			strncpy(m_Title, pTitle, 64);
			m_Title[64] = 0;
		}

		static bool	IsClass(HOBJECT &hObject);			// 0x100ee900

		void		GetEyeOffset(DVector *pOffset);			// 0x100f5440: name ours
		void		PlayVoice(char *pName);				// 0x100f3b60: name ours
		void		DamageTouch();							// 0x100f3870: a damage of 25, no type (name ours)
		void		DamageRing();							// 0x100f38e0: a damage of 35, no type (name ours)
		void		AddVelocity(DVector *pVel);				// 0x100eef50
		void		AddSplat(struct SplatInfo *pInfo);		// 0x100f4160
		void		WriteMoveParams(HMESSAGEWRITE hWrite);		// 0x100f0030: if MOVECHANGE is set
		void		LoadCharacter(bool bLocal);					// 0x100f2090: the model of m_nCharacter
		bool		CanTakeItem(class pickupItem_t *pItem);				// 0x100f37f0 (name ours)
		DBYTE		HasArmor(int nID);							// 0x100f25f0
		void		RemoveArmor(int nID);						// 0x100f2690
		void		RemoveHealth(float fHealth);				// 0x100f3400
		void		SelectWeapon(DBYTE nID, int nUnused);			// 0x100f42a0
		void		GiveArmor(int nID);							// 0x100f2510
		bool		GiveItem(int nID, int nCount, bool bSend);	// 0x100f3440
		bool		AddHealth(float fHealth);					// 0x100f43c0: not more than the maximum
		bool		AddBonusHealth(float fHealth);				// 0x100f4410: not more than 250
		void		StartInvulnerability(float fTime);			// 0x100f4460
		void		StartRage(float fTime);						// 0x100f4540
		bool		StartPurifier(float fTime);					// 0x100f46d0
		void		StartChaosHeart(float fTime);				// 0x100f4720

		void		LoadDefaults(char *pModel, int nLoadType);			// 0x100f15d0
		void		LoadSaved(char *pSaveName, int nLoadType);			// 0x100f17e0
		void		Respawn(char *pStartName, int nUnused);				// 0x100f12a0
		bool		SaveLevel(char *pSaveName, char *pLevel, char *pPlayerName, int nLoadType);	// 0x100f1cf0
		void		Unknown_100f5d20(HMESSAGEREAD hMessage);			// 0x100f5d20
		void		OnNextLevel();										// 0x100f4d60
		void		UpdateFrame();										// 0x100f3b00
		class CNodeVolume*	GetNodeVolume();							// 0x100f39f0
		void		AddBlend(float fDamage);							// 0x100f3a10
		void		SendBlend(float fDamage);							// 0x100f3a40
		void		AddKillScore(int nScore);							// 0x100f54b0

		void		SetupStart(ObjectCreate *pCreate);					// 0x100ef0c0
		DBYTE		GetDebugKey();
		void		AnimDone()
		{
			if(m_nState == PLAYERSTATE_DYING)
				SetState(PLAYERSTATE_DEAD);
		}
		void		CheckDebugKeys();									// 0x100ef190
		void		UpdateMoveFlags();									// 0x100ef410
		void		UpdateSlide();										// 0x100ef6a0
		void		UpdateAnims(bool bStart);							// 0x100ef820
		void		PlayAnims(bool bStart);								// 0x100ef850
		void		UpdateCamera();										// 0x100ef900
		void		FixCamera(DVector *pPos);							// 0x100ef920
		void		FreeCamera();										// 0x100ef950
		void		CheckRespawn();										// 0x100ef960
		void		SendState();										// 0x100efa20
		void		UpdateAir();										// 0x100efa50
		void		SendHealth(bool bForce);							// 0x100eff30
		void		WriteContainer(HMESSAGEWRITE hWrite, HOBJECT hContainer, int nCode);	// 0x100f0100
		void		WriteEntered(HMESSAGEWRITE hWrite);					// 0x100f0230
		void		WriteLeft(HMESSAGEWRITE hWrite);					// 0x100f02e0
		void		CheckContainers();									// 0x100f03b0
		void		SendPhysics();										// 0x100f0410
		void		SetState(int nState);								// 0x100f0670
		class PlayerStart*	FindStart(char *pName);					// 0x100f08a0
		void		GetStarts(int nNotType, class PlayerStart **ppStarts, int *pCount, int nMax);	// 0x100f0a20
		class PlayerStart*	RandomStart();							// 0x100f0ad0
		class PlayerStart*	FarthestStart();						// 0x100f0b20
		class PlayerStart*	HiddenStart();							// 0x100f0c10
		class PlayerStart*	BestStart();							// 0x100f0d40
		class PlayerStart*	NextStart();							// 0x100f1010
		class PlayerStart*	SelectStart();							// 0x100f1070
		void		KillInBox(DVector *pPos, DVector *pMin, DVector *pMax);	// 0x100f10c0
		void		Respawn();											// 0x100f15c0
		bool		LoadGame(char *pSaveName, char *pPlayerName, int nLoadType);	// 0x100f1e80
		void		SetTimes(class CSaveWorldItem *pWorld, int nLoadType);	// 0x100f1ff0
		void		UpdateArmor(DDWORD dwOld);							// 0x100f22e0
		void		PackPitch(float fPitch, DDWORD *pFlags);			// 0x100f2770
		void		PackYaw(float fYaw, DDWORD *pFlags);				// 0x100f27b0
		void		UpdateLiquid();										// 0x100f32a0
		bool		DropWeapon(int nID);								// 0x100f3660
		void		SendHit(DamageInfo *pDamage);						// 0x100f3f30
		void		SendDeath(DamageInfo *pDamage, bool bGib);			// 0x100f3f80
		void		SaveStats(class PlayerStats *pStats);				// 0x100f4de0
		void		SetFullStats(class PlayerStats *pStats);			// 0x100f4eb0
		void		SetFirstStats(class PlayerStats *pStats);			// 0x100f50c0
		void		LoadStats(class PlayerStats *pStats);				// 0x100f51c0
		int			GetLiquidLevel(HOBJECT hLiquid);					// 0x100f5300
		void		SendYaw();											// 0x100f59f0
		void		SendForward(DVector *pForward, bool bForce);		// 0x100f5b10
		void		SendAngles(float fPitch, float fYaw, float fRoll, DBYTE bForce);	// 0x100f5b80
		void		LookAt(DVector *pTarget, bool bForce);				// 0x100f5a50
		void		Trigger(char *pText);								// 0x100f4da0
		void		Reload();											// 0x100f1770
		void		SendDirection();									// 0x100f3130
		void		Unknown_100f3250();							// 0x100f3250
		void		Unknown_100f3370();							// 0x100f3370
		void		Unknown_100f33e0();							// 0x100f33e0
		bool		IsOutside(CharList *pList);							// 0x100f3950
		void		UpdateNodeVolume();									// 0x100f39a0
		void		SendWeaponReady(int nReady);						// 0x100f4260
		HMESSAGEWRITE	StartMessage(DBYTE nMessage);					// 0x100f42e0
		void		StopInvulnerability();								// 0x100f44f0
		void		StopRage();											// 0x100f45f0
		bool		EnterLiquid(int nLiquid);							// 0x100f4600
		void		LeaveLiquid(int nLiquid);							// 0x100f4670
		void		StopChaosHeart();									// 0x100f4830
		void		CreateWeapons();									// 0x100f48f0
		void		DestroyWeapons();									// 0x100f4ba0
		void		Unknown_100f5590();							// 0x100f5590
		void		InitContainers();									// 0x100f59c0
		void		UpdateArmorEffects();								// 0x100f2840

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
		class PlayerWeapon		*m_Weapons[NUM_PLAYERWEAPONS];	// +0x5c
		float		m_fCharge;				// +0x90: 1 - (1 - t)^30 or similar, from MID_WEAPON_ATTACK
		float		m_fAttackTime;			// +0x94
		PlayerCamera			*m_pCamera;		// +0x98
		HMESSAGEREAD	m_hLoadMessage;		// +0x9c
		float		m_fWalkVel;				// +0xa0
		float		m_fRunVel;				// +0xa4
		float		m_Unknown0a8;
		float		m_fJumpVel;				// +0xac
		float		m_Unknown0b0;
		float		m_Unknown0b4;
		float		m_Unknown0b8;
		float		m_Unknown0bc;
		float		m_Unknown0c0;
		float		m_Unknown0c4;
		DDWORD		m_Unknown0c8;
		Timer		m_DeathTimer;			// +0xcc
		Timer		m_PingTimer;			// +0xe0
		int			m_nPing;				// +0xf4: in milliseconds
		float		m_fPitch;				// +0xf8
		float		m_fYaw;					// +0xfc
		int			m_nChanged;				// +0x100: PLAYERCHANGE_
		DVector		m_vAimPos;			// +0x104
		Rotation	m_rAimRot;					// +0x110
		HCLIENT		m_hClient;				// +0x120
		DDWORD		m_dwFlags;				// +0x124: the flags of the object
		D_WORD		m_nUpdateFlags;			// +0x128: from the last MID_PLAYER_UPDATE
		bool		m_bForceMove;			// +0x12a: m_dwForceMove has the move flags
		DDWORD		m_dwForceMove;			// +0x12c
		DDWORD		m_dwChanges;			// +0x130: MOVECHANGE_, for MID_PHYSICS_UPDATE
		DDWORD		m_dwMoveFlags;			// +0x134: MOVE_
		bool		m_bSlide;				// +0x138: on the ground; slides down if it is steep
		bool		m_bStart;				// +0x139: the player starts with the first items
		bool		m_Unknown13a;
		bool		m_Unknown13b;
		bool		m_Unknown13c;
		bool		m_Unknown13d;
		bool		m_bInvulnerable;		// +0x13e: from an item
		bool		m_bGodMode;				// +0x13f
		bool		m_Unknown140;			// +0x140: if true, the monsters do not attack ("Notarget")
		bool		m_Unknown141;
		Timer		m_InvulnerableTimer;
		Timer		m_RageTimer;
		Timer		m_ChaosHeartTimer;
		float		m_Unknown180;
		Timer		m_Timer184;
		int			m_nState;				// +0x198: PLAYERSTATE_
		int			m_nLiquid;				// +0x19c: the container code
		int			m_nLastLiquid;			// +0x1a0
		int			m_nNewState;			// +0x1a4
		int			m_nLiquidLevel;			// +0x1a8: from LEVEL_UNDER, the head is in the liquid
		int			m_nLastLiquidLevel;		// +0x1ac
		DBYTE		m_nPosIndex;			// +0x1b0: the client gives it back in MID_PLAYER_POSITION
		float		m_Unknown1b4;
		float		m_fAir;					// +0x1b8: 0 to 100
		float		m_fLastAir;				// +0x1bc
		ContainerTracker	*m_pContainers;	// +0x1c0
		HOBJECT		m_hNodeVolume;			// +0x1c4
		float		m_fMaxHealth;			// +0x1c8
		float		m_fHealth;				// +0x1cc
		float		m_fGibDamage;			// +0x1d0
		float		m_fSentHealth;			// +0x1d4
		float		m_fSentAir;				// +0x1d8
		float		m_fKeyTime;				// +0x1dc
		DBYTE		m_nLastKey;				// +0x1e0
		struct GibInfo	*m_pGibInfo;		// +0x1e4
		char		m_Name[33];				// +0x1e8
		char		m_Title[67];			// +0x209
		int			m_nTeam;				// +0x24c
		int			m_nScore;				// +0x250
		int			m_Unknown254;
		float		m_fColor;				// +0x258: 0 to 100
		float		m_fBrightness;			// +0x25c: 0 to 2
		DDWORD		m_dwArmor;				// +0x260: bits 26 to 31
		int			m_nCharacter;			// +0x264: 0 Starbearer, 1 Beast King, 2 Celestial, 3 Demon
		float		m_Unknown268;
		float		m_Unknown26c;
		DDWORD		m_Unknown270;
		float		m_Unknown274;
		int			m_nWeaponReady;			// +0x278: for MID_WEAPON_FORCEREADY
		class SaveFile		*m_pSaveFile;	// +0x27c
		DVector		m_vStartVel;			// +0x280
		DVector		m_vStartPos;			// +0x28c
		float		m_fDeathTime;			// +0x298
		bool		m_Unknown29c;
		PlayerAnims	*m_pAnims;				// +0x2a0
		bool		m_bCrouch;				// +0x2a4
		float		m_fNextPain;			// +0x2a8
		float		m_fBlendInterval;		// +0x2ac
		float		m_fBlend;				// +0x2b0: the damage for the next MID_BLEND_DAMAGE
		float		m_fNextBlend;			// +0x2b4
};

inline CPlayerObj*	GetPlayer(HOBJECT hObject)		{return CPlayerObj::FromHandle(hObject);}

// The player of a client, or NULL.
CPlayerObj*	FindPlayer(HCLIENT hClient);	// 0x100f4370

#endif  // __PLAYEROBJ_H__
