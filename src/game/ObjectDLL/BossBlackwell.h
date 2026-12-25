// BossBlackwell.h -- the boss Blackwell: its controller, its nodes, its body and its projectiles.
//
// object.lto 0x10013a80 to 0x10018c20. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __BOSSBLACKWELL_H__
#define __BOSSBLACKWELL_H__

#include "AnimState.h"
#include "Boss.h"
#include "BossCommon.h"
#include "BossNode.h"
#include "BossWalker.h"
#include "SafeRef.h"
#include "Timer.h"

// The size is 0x7c.
class CBossControllerBlackwell : public CBossController
{
	public:

						CBossControllerBlackwell();					// 0x10013d50
		virtual			~CBossControllerBlackwell();				// 0x10013d90

		DECLARE_GAMECLASS(CBossControllerBlackwell)			// 0x10013cd0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);					// 0x10013e00
		virtual void	Update();									// 0x100221b0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10014050
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10013ff0
		virtual void	OnCommand(char *pCommand);			// 0x10013f00: slot 28

		void			GetCenterPos(DVector *pPos);		// 0x10013fd0

		SafeRef			m_hCharacter;			// +0x58
		float			m_fStartY;				// +0x5c
		DVector			m_vBattleStart;			// +0x60
		DVector			m_vCenterRing;			// +0x6c
		int				m_bStarted;				// +0x78
};

// The size is 0x2b8.
class blackwellNode_t : public CBossNode
{
	public:

						blackwellNode_t(DBYTE nType=OT_WORLDMODEL);	// 0x10014210
		virtual			~blackwellNode_t();							// 0x10014250

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10014260

		bool			m_bDoubleSpawn;			// +0x2b4
};

#define MAX_BLACKWELLNODES		6
#define MAX_BLACKWELLMONSTERS	10
#define MAX_BLACKWELLCLONES		2

// CBossCharacterBlackwell::m_nState.
enum BlackwellState
{
	BLACKWELL_TELEPORT,		// goes away, and comes back near the player
	BLACKWELL_FADEIN,		// a clone
	BLACKWELL_FADEOUT,		// a clone; then the object goes
	BLACKWELL_IDLE,
	BLACKWELL_WALK,
	BLACKWELL_SWING,
	BLACKWELL_HATS,
	BLACKWELL_MAKECLONES,
	BLACKWELL_FIRE,
	BLACKWELL_PAIN,
	BLACKWELL_SUMMON,		// the start of a new stage
	BLACKWELL_WAIT,
	BLACKWELL_DEAD
};

// The indexes of CBossCharacterBlackwell::m_hAnims.
enum BlackwellAnim
{
	BLACKWELLANIM_AMBA,
	BLACKWELLANIM_WALK,
	BLACKWELLANIM_DEATH,
	BLACKWELLANIM_ATTACKA,
	BLACKWELLANIM_ATTACKB,
	BLACKWELLANIM_ATTACKC,
	BLACKWELLANIM_PAIN,
	BLACKWELLANIM_VANISH,
	BLACKWELLANIM_APPEAR,
	BLACKWELLANIM_SUMMON,
	BLACKWELLANIM_CLONE,
	NUM_BLACKWELLANIMS
};

// The size is 0x22c.
class CBossCharacterBlackwell : public CBossCharacter
{
	public:

						CBossCharacterBlackwell();					// 0x10014630
		virtual			~CBossCharacterBlackwell();					// 0x100147d0

		DECLARE_GAMECLASS(CBossCharacterBlackwell)			// 0x100143a0

		static CBossCharacterBlackwell*	Spawn(DVector *pPos, DRotation *pRot, bool bClone, CBossControllerBlackwell *pController);	// 0x100144d0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{CBossCharacter::PreCreate(pCreate, nType);}	// 0x1001b030
		virtual void	InitialUpdate(int nType);					// 0x100148a0
		virtual void	Update();									// 0x10014ae0
		virtual void	ModelStringKey(void *pData);				// 0x10016610
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10017630
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100175c0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100169e0

		void			SelectAttack();						// 0x10014fc0
		bool			WalkToPlayer();						// 0x10015070
		void			UpdateWalk(float fTime);			// 0x100150d0
		bool			TryTeleport();						// 0x10015100
		void			UpdateTeleport(float fTime);		// 0x10015160
		void			UpdatePain(float fTime);			// 0x100154c0
		void			UpdateSummon(float fTime);			// 0x10015500
		void			OnStageDone();						// 0x100159b0
		void			PlayAnim(int nAnim);				// 0x10015a10
		bool			TrySwing();							// 0x10015a30
		void			UpdateSwing(float fTime);			// 0x10015aa0
		void			HitPlayer();						// 0x10015af0
		bool			TryHatsOrClones();					// 0x10015bd0
		bool			TryHats();							// 0x10015c60
		void			UpdateHats(float fTime);			// 0x10015cd0
		bool			TryClones();						// 0x10015d30
		void			UpdateMakeClones(float fTime);		// 0x10015d70
		void			SpawnClones();						// 0x10015d90
		bool			TryFire();							// 0x10015f00
		void			UpdateFire(float fTime);			// 0x10015f80
		void			UpdateFadeIn(float fTime);			// 0x10016000
		void			UpdateFadeOut(float fTime);			// 0x10016070
		void			UpdateDead(float fTime);			// 0x100160f0
		bool			CanSeePlayer();						// 0x10016370
		void			SetGoal(DVector *pPos);				// 0x10016d60
		void			Start();							// 0x10016d90
		void			SetState(int nState);				// 0x10016db0
		void			ThrowHat();							// 0x10016f30
		void			BreatheFire();						// 0x10016fb0
		void			DamagePlayer(float fDamage);		// 0x100170a0
		bool			FindMonsters();						// 0x10017170
		void			KillMonster();						// 0x10017320: one of m_hMonsters
		void			TurnToPoint(DVector vPos, float fRate);		// 0x10017430

		SafeRef			m_hController;				// +0x58
		BossWalker		*m_pWalker;					// +0x5c
		bool			m_bReady;					// +0x60
		bool			m_bClone;					// +0x61
		int				m_nState;					// +0x64: a BlackwellState
		int				m_nOldState;				// +0x68
		AnimState		m_Anim;						// +0x6c
		HMODELANIM		m_hAnims[NUM_BLACKWELLANIMS];	// +0x74
		Timer			m_TeleportTimer;			// +0xa0: no teleport while a timer is active
		Timer			m_UnknownTimer;				// +0xb4
		Timer			m_HatTimer;					// +0xc8
		Timer			m_FireTimer;				// +0xdc
		Timer			m_SwingTimer;				// +0xf0
		Timer			m_PainTimer;				// +0x104
		Timer			m_FadeTimer;				// +0x118
		Timer			m_SummonTimer;				// +0x12c
		Timer			m_EndTimer;					// +0x140
		float			m_fMaxHealth;				// +0x154
		int				m_nStage;					// +0x158: 1 to 5
		bool			m_bCanDamage;				// +0x15c
		int				m_nShots;					// +0x160
		DVector			m_vPos;						// +0x164
		DVector			m_vOldPos;					// +0x170
		DVector			m_vPlayer;					// +0x17c
		DVector			m_vStart;					// +0x188
		DVector			m_vGoal;					// +0x194
		float			m_fCameraRate;				// +0x1a0: degrees in one second
		float			m_fCameraDist;				// +0x1a4
		float			m_fCameraAngle;				// +0x1a8: degrees
		int				m_nSummonStep;				// +0x1ac
		int				m_nTeleportStep;			// +0x1b0
		int				m_nCloneID;					// +0x1b4
		float			m_fUnknown1b8;				// +0x1b8
		float			m_fSpeed;					// +0x1bc
		float			m_fPlayerDist;				// +0x1c0
		bool			m_bCanSeePlayer;			// +0x1c4
		int				m_nNodes;					// +0x1c8
		CBossNode		*m_Nodes[MAX_BLACKWELLNODES];	// +0x1cc: not the double spawn nodes
		int				m_nMonsters;				// +0x1e4
		SafeRef			m_hMonsters[MAX_BLACKWELLMONSTERS];	// +0x1e8
		bool			m_bUseGroundNodes;			// +0x210
		DVector			m_vGroundNodes[MAX_BLACKWELLCLONES];	// +0x214
};

// The path of a missile that falls.
struct MissilePath
{
		void			Set(DVector *pFrom, DVector *pTo, float fTime);

		void			GetPos(float fTime, DVector *pPos)
		{
			float fDist = m_fSpeed * fTime;
			pPos->x = m_vDir.x * fDist + m_vStart.x;
			pPos->z = m_vDir.z * fDist + m_vStart.z;
			pPos->y = (m_fSpeedY - fTime * 300.0f) * fTime + m_vStart.y;
		}

		void			GetVel(float fTime, DVector *pVel)
		{
			float fSpeed = m_fSpeed;
			VEC_MULSCALAR(*pVel, m_vDir, fSpeed);
			pVel->y += m_fSpeedY - fTime * 600.0f;
		}

		void			SetVel(DVector *pPos, DVector *pVel)
		{
			m_vStart = *pPos;
			m_fSpeedY = pVel->y;
			m_vDir.x = pVel->x;
			m_vDir.z = pVel->z;
			m_vDir.y = 0.0f;
			m_fSpeed = m_vDir.Normalize();
		}

		DVector			m_vStart;				// +0x00
		Direction		m_vDir;					// +0x0c
		float			m_fSpeedY;				// +0x18
		float			m_fSpeed;				// +0x1c
};

// The size is 0x7c.
class CBossBlackwellHatMissile : public CBossEffect
{
	public:

						CBossBlackwellHatMissile();					// 0x10017900
		virtual			~CBossBlackwellHatMissile();				// 0x100179a0

		DECLARE_GAMECLASS(CBossBlackwellHatMissile)			// 0x10017830

		static CBossBlackwellHatMissile*	Spawn(DVector *pFrom, DVector *pTo, float fTime);	// 0x100179b0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{}
		virtual void	InitialUpdate(int nType);					// 0x10017b80
		virtual void	Update();									// 0x10017c80
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x10018040
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10018350
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100182c0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100183d0

		void			Steer();							// 0x10017d60
		void			Explode();							// 0x10018080
		void			DamagePlayers(DVector *pPos);		// 0x100180d0

		MissilePath		m_Path;					// +0x54
		float			m_fTimeLeft;			// +0x74
		float			m_fTime;				// +0x78: from the start of the path
};

// The size is 0x6c.
class CBossBlackwellFireBreath : public CBossEffect
{
	public:

						CBossBlackwellFireBreath();					// 0x10018530
		virtual			~CBossBlackwellFireBreath();				// 0x10018610

		static CBossBlackwellFireBreath*	Create(ObjectCreateStruct *pStruct);			// 0x100184e0
		static CBossBlackwellFireBreath*	Spawn(DVector *pPos, DVector *pDir);			// 0x10018620

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{}
		virtual void	InitialUpdate(int nType);					// 0x10018690
		virtual void	Update();									// 0x10018820
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x10018a90
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10018bc0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10018b60

		void			Steer(DVector *pPos, float fDelta);								// 0x10018910
		void			Remove();														// 0x10018b50

		float			m_fTime;				// +0x54
		bool			m_bSteer;				// +0x58
		DVector			m_vDir;					// +0x5c
		float			m_fSpeed;				// +0x68
};

#endif  // __BOSSBLACKWELL_H__
