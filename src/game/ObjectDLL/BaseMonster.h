// BaseMonster.h -- CBaseMonster, the base of the monsters.
//
// object.lto 0x1006d3e0 to 0x10077390. The names of the class and of the
// properties are in the retail binary. A few names of functions and members
// come from its debug text (UpdateAI_Aggressive, m_hEnemy, m_bStuck). The
// others are ours.

#ifndef __BASEMONSTER_H__
#define __BASEMONSTER_H__

#include "BaseAI.h"
#include "Damage.h"
#include "NodeVolume.h"
#include "PlayerObj.h"
#include "ObjectGroup.h"
#include "ScriptState.h"

#define STARTSCRIPT_LEN		64

enum MonsterState
{
	MSTATE_AGGRESSIVE,		// goes to the enemy
	MSTATE_DEFENSIVE,		// stays near its start position
	MSTATE_HUNT,			// goes from node volume to node volume
	MSTATE_SCRIPT,
	MSTATE_DEAD,
	MSTATE_PAIN,
	MSTATE_FADE,			// a dead monster disappears
	MSTATE_SPECIAL			// UpdateSpecial of the derived class
};

// The results of FindPath and FindHuntPath.
enum PathResult
{
	PATH_SAMEVOLUME,
	PATH_OK,
	PATH_NOLINK,
	PATH_NOSOURCE,
	PATH_NOGOALVOLUME,
	PATH_NOGOAL,
	PATH_DEADEND
};

// The parts of a model that can come off. (Not complete.)
struct GibInfo
{
	DBYTE		m_Unknown00[0x14];
	bool		m_Unknown14;		// +0x14
};

// The size is 0x2dc.
inline bool IsAnimDone(HOBJECT hObject)
{
	return (g_pServerDE->GetModelPlaybackState(hObject) & MS_PLAYDONE) != 0;
}


class CBaseMonster : public CBaseAI
{
	public:

						CBaseMonster(DBYTE nType=OT_WORLDMODEL);		// 0x1006d990
						~CBaseMonster();								// 0x1006dbb0

		DECLARE_GAMECLASS(CBaseMonster)									// 0x1006d910

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1006dd50
		virtual void	InitialUpdate(int nType);						// 0x1006e060
		virtual void	Update();										// 0x1006fd90
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x10070460
		virtual void	Crush(ObjectRef hObject);						// 0x10070370
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10076d30
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10076760
		virtual void	SetGroup(char *pName);							// 0x1006e570
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x10070f70
		virtual bool	Unknown22()			{return true;}
		virtual bool	Unknown24();									// 0x10075f90: true if dead
		virtual bool	Unknown28();									// 0x10076400
		virtual void	Resume();										// 0x10076420
		virtual void	Think();										// 0x1006fb30
		virtual void	Move();											// 0x1006fc60

		virtual void	LeaveGroup();									// 0x1006e4e0: 38
		virtual void	UpdateSpecial()		{}							// 39
		virtual void	ClearEnemy();									// 0x1006ef70: 40
		virtual void	ScaleDamage(DamageInfo *pDamage);				// 0x10070ce0: 41
		virtual bool	DamageLimb(DamageInfo damage, float fMin, float fMinDead, int nChance, bool bGib);	// 0x100757a0: 42
		virtual void	SetEnemy(HOBJECT hObject);						// 0x10071650: 43
		virtual void	DropItem(DVector *pVel);						// 0x10070d30: 44
		virtual void	Unknown45();									// 0x10071950: 45
		virtual void	Unknown46()			{}
		virtual void	Unknown47()			{}
		virtual void	PlayPainSound()		{}							// 48
		virtual void	PlayAmbientSound()	{}							// 49
		virtual void	PlayHitSound();									// 0x10071960: 50
		virtual void	PlaySplatterSound();							// 0x10071990: 51
		virtual void	Gib(DamageInfo *pDamage);						// 0x100754a0: 52
		virtual void	Unknown53()			{}
		virtual void	Unknown54()			{}
		virtual bool	CanAttack();									// 0x10075d90: 55
		virtual bool	CanShoot(HOBJECT hObject);						// 0x10075e60: 56
		virtual bool	CanShootEnemy();								// 0x10075f60: 57
		virtual bool	CanHit(HOBJECT hObject);						// 0x10075db0: 58
		virtual bool	CanHitEnemy();									// 0x10075e30: 59
		virtual bool	CanReachEnemy();								// 0x10070240: 60
		virtual bool	IsPathExpired();								// 0x10070320: 61
		virtual bool	RetryPath();									// 0x10070340: 62
		virtual void	SetDifficulty(int nDifficulty);					// 0x10075fa0: 63

		virtual void	UpdateAI_Aggressive();							// 0x10071a00: 64
		virtual void	GoalReached_Aggressive();						// 0x10071eb0: 65
		virtual void	UpdateMovement_Aggressive();					// 0x10072160: 66
		virtual void	UpdateAI_Defensive();							// 0x100726d0: 67
		virtual void	GoalReached_Defensive();						// 0x10072e70: 68
		virtual void	UpdateMovement_Defensive();						// 0x100730d0: 69
		virtual void	UpdateAI_Hunt();								// 0x10074170: 70
		virtual void	GoalReached_Hunt();								// 0x10074840: 71
		virtual void	UpdateMovement_Hunt();							// 0x10074bb0: 72
		virtual void	UpdateAI_Dead();								// 0x10075130: 73
		virtual void	GoalReached_Dead();								// 0x10075240: 74
		virtual void	UpdateMovement_Dead();							// 0x10075320: 75
		virtual void	UpdateAI_Pain();								// 0x10075ab0: 76
		virtual void	UpdateMovement_Pain();							// 0x10075b30: 77
		virtual void	UpdateMovement_Jump();							// 0x10076450: 78
		virtual void	StartPain(DamageInfo *pDamage);					// 0x10075930: 79
		virtual void	EndPain();										// 0x10075a40: 80

		void			AlertGroup(HOBJECT hEnemy);						// 0x1006e7c0
		void			AlertNear(HOBJECT hEnemy);						// 0x1006e960
		HOBJECT			CheckForPlayerTarget(bool bCheckCone);			// 0x1006eac0
		void			ResetStuck();									// 0x1006eb90
		int				FindPath(bool bNewTarget);						// 0x1006ebe0
		void			PathingFailed(int nResult);						// 0x1006f060
		void			UpdateStuck();									// 0x1006f380
		CNodeVolume*	GetPointNodeVolume(DVector *pPos);				// 0x1006f590
		CNodeVolume*	GetObjectNodeVolume(HOBJECT hObject);			// 0x1006f6b0
		CNodeVolume*	GetTargetNodeVolume(HOBJECT hObject);			// 0x1006f880
		void			AccelerateTo(DVector vDir, float fSpeed, DVector *pVel, float fAccel, float fTime);	// 0x1006f8e0
		void			AccelerateLimited(DVector vDir, float fMax, DVector *pVel, float fAccel, float fTime);	// 0x1006f9c0
		void			ApplyFriction(DVector *pVel, float fFriction, float fTime);		// 0x1006fab0
		void			GoalReached();									// 0x1006fc10
		DVector			GetStrafeDir(DVector vNormal, DVector vDir);	// 0x10070130
		bool			IsEnemyDead();									// 0x10071470
		void			ChaseObject(HOBJECT hObject);					// 0x10071780
		void			UpdateAmbientSound();							// 0x100719c0
		int				FindHuntPath(bool bNewTarget);					// 0x10073850
		void			SlowDown();
		void			FollowVolumeHeight(DVector *pVel);				// 0x10085e70 (in Gasbag.cpp): flies through a link
		void			StopMoving();
		void			MoveSmooth();

		// Damages a player. Remembers if this killed the player.
		void			DamagePlayer(CPlayerObj *pPlayer, DamageInfo *pDamage)
		{
			int nState = pPlayer->m_nState;
			pPlayer->Unknown20(pDamage);
			if(nState == 1 && (pPlayer->m_nState == 3 || pPlayer->m_nState == 2))
				m_bKilledPlayer = true;
			else
				m_bKilledPlayer = false;
		}

		// Gives 1 = a player, 2 = an other object. (0x10065ad0)
		int				DamageObject(HOBJECT hObject, DamageInfo *pDamage)
		{
			CPlayerObj *pPlayer = CPlayerObj::Get(hObject);
			if(pPlayer)
			{
				DamagePlayer(pPlayer, pDamage);
				return 1;
			}
			CBaseClass *pObject = CBaseClass::Get(hObject);
			if(pObject)
			{
				pObject->Unknown20(pDamage);
				return 2;
			}
			return 0;
		}

		// The same, and gives the object: 1 = a player, 2 = an other object. (0x1008b520)
		int				DamageObject2(HOBJECT hObject, DamageInfo *pDamage, CPlayerObj **ppPlayer, CBaseClass **ppObject)
		{
			*ppPlayer = CPlayerObj::Get(hObject);
			if(*ppPlayer)
			{
				int nState = (*ppPlayer)->m_nState;
				(*ppPlayer)->Unknown20(pDamage);
				if(nState == 1 && ((*ppPlayer)->m_nState == 3 || (*ppPlayer)->m_nState == 2))
					m_bKilledPlayer = true;
				else
					m_bKilledPlayer = false;
				return 1;
			}
			*ppObject = CBaseClass::Get(hObject);
			if(*ppObject)
			{
				(*ppObject)->Unknown20(pDamage);
				return 2;
			}
			return 0;
		}

		// The extents of the model from its center.
		void			CalcDims()
		{
			float f = -m_vMin.x;
			m_vDims.x = (f > m_vMax.x) ? f : m_vMax.x;
			f = -m_vMin.y;
			m_vDims.y = (f > m_vMax.y) ? f : m_vMax.y;
			f = -m_vMin.z;
			m_vDims.z = (f > m_vMax.z) ? f : m_vMax.z;
		}

		bool			IsEnemyType(CBaseMonster *pMonster)
						{return (m_dwEnemyTypes & pMonster->m_dwType) != 0;}

		// Gives the monster the time to go to a position.
		void			SetPathTimes(DVector *pPos)						// 0x10074030
		{
			float fTime = (*pPos - m_vPos).Mag() / m_fRunSpeed;
			fTime = fTime + fTime + m_fTime;
			m_fPathEndTime = fTime + 12.0f;
			m_fPathRetryTime = fTime + 5.0f;
		}

		void			FadeOut();										// 0x10075ca0
		void			UpdateFade();									// 0x10075cf0

		bool			m_bStarting;			// +0x160
		float			m_fMaxHealth;			// +0x164
		float			m_fHealth;				// +0x168
		float			m_fGibDamage;			// +0x16c: a hit with more damage breaks the body
		float			m_fBodyHealth;			// +0x170: the health of the dead body
		SafeRef			m_hEnemy;				// +0x174
		DVector			m_vMin;					// +0x178
		DVector			m_vMax;					// +0x184
		DVector			m_vDims;				// +0x190
		float			m_fWalkSpeed;			// +0x19c
		float			m_fRunSpeed;			// +0x1a0
		float			m_fReachedGoalDist;		// +0x1a4
		SafeRef			m_hPathTarget;			// +0x1a8
		float			m_fPathEndTime;			// +0x1ac
		float			m_fPathRetryTime;		// +0x1b0
		CNodeVolume		*m_pVolume;				// +0x1b4
		CNodeVolume		*m_pGoalVolume;			// +0x1b8
		CNodeVolume		*m_pLastVolume;			// +0x1bc
		float			m_fAmbientTime;			// +0x1c0
		float			m_fAmbientMin;			// +0x1c4
		float			m_fAmbientMax;			// +0x1c8
		int				m_nPainChance;			// +0x1cc: in percent
		float			m_fPainInterval;		// +0x1d0
		float			m_fNextPain;			// +0x1d4
		float			m_fPainStart;			// +0x1d8
		HMODELANIM		m_hSavedAnim;			// +0x1dc
		bool			m_bSavedLoop;			// +0x1e0
		float			m_fMaxRange;			// +0x1e4
		float			m_Unknown1e8;
		float			m_fMeleeRange;			// +0x1ec
		DVector			m_vStart;				// +0x1f0
		DVector			m_vStartForward;		// +0x1fc
		bool			m_bDeadDone;			// +0x208
		float			m_fFadeStart;			// +0x20c
		GibInfo			*m_pGibInfo;			// +0x210
		HOBJECT			m_hSpawner;				// +0x214
		ScriptState		*m_pScript;				// +0x218
		char			m_StartScript[STARTSCRIPT_LEN];	// +0x21c
		bool			m_bStartScript;			// +0x25c
		DBYTE			m_bAlertGroup;			// +0x25d
		float			m_fGroupAlertRange;		// +0x260
		DBYTE			m_bAlertNear;			// +0x264
		float			m_fNearAlertRange;		// +0x268
		float			m_fDamageScale08;		// +0x26c: for the damage flag 0x08
		float			m_fDamageScale02;		// +0x270
		float			m_fDamageScale04;		// +0x274
		float			m_fDamageScale10;		// +0x278
		DBYTE			m_bDeaf;				// +0x27c
		DBYTE			m_bDeafToGroupAlerts;	// +0x27d
		bool			m_bKilledPlayer;
		ObjectGroup		*m_pGroup;				// +0x280
		DDWORD			m_dwType;				// +0x284: one bit
		DDWORD			m_dwEnemyTypes;			// +0x288
		int				m_nScore;				// +0x28c
		float			m_fNextAttack;			// +0x290
		float			m_fDropChance;			// +0x294
		int				m_nDropItem;			// +0x298
		int				m_nDropCount;			// +0x29c
		bool			m_bJump;				// +0x2a0
		float			m_fLastDamage;			// +0x2a4
		float			m_fLastDamageEnd;		// +0x2a8
		bool			m_bSeenPlayer;			// +0x2ac
		float			m_fNextLook;			// +0x2b0
		bool			m_bLook;				// +0x2b4
		float			m_fLookInterval;		// +0x2b8
		bool			m_Unknown2bc;
		int				m_nState;				// +0x2c0
		int				m_Unknown2c4;
		int				m_nSavedState;			// +0x2c8
		bool			m_bLoaded;				// +0x2cc
		HOBJECT			m_hLoadVolume;			// +0x2d0
		HOBJECT			m_hLoadGoalVolume;		// +0x2d4
		HOBJECT			m_hLoadLastVolume;		// +0x2d8
};

// Changes a velocity.

// The numbers of a level.
extern int	g_nDifficulty;			// 0x1015b678
extern int	g_nMonsters;			// 0x1015b684
extern int	g_nMonstersKilled;		// 0x1015b688
extern int	g_nGibs;				// 0x1015bb94

#endif  // __BASEMONSTER_H__
