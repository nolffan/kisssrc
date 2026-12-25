// BossTiberius.h -- the boss Tiberius: its controller, its nodes and its body.
//
// object.lto 0x10023870 to 0x10028a60. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __BOSSTIBERIUS_H__
#define __BOSSTIBERIUS_H__

#include "AnimState.h"
#include "Boss.h"
#include "BossCommon.h"
#include "BossNode.h"
#include "BossWalker.h"
#include "SafeRef.h"
#include "Timer.h"

#define MAX_TIBERIUSMONSTERS	60
#define MAX_TIBERIUSJUMPNODES	32

// The size is 0x1c8.
class CBossControllerTiberius : public CBossController
{
	public:

						CBossControllerTiberius();									// 0x10023a30
		virtual			~CBossControllerTiberius();									// 0x10023ae0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x10023b70
		virtual void	InitialUpdate(int nType);									// 0x10023c10
		virtual void	Update();													// 0x10023d00
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x100242c0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x10024230
		virtual void	OnCommand(char *pCommand);									// 0x10023dc0: slot 28

		static void		DamagePlayer(float fDamage, HOBJECT *phAttacker);			// 0x10023e20
		void			CheckPit(float fTime, DVector *pPlayerPos);					// 0x10023ee0
		bool			FindMonsters();												// 0x10023fa0
		void			KillMonster();												// 0x10024120

		char			m_Cinematic[64];		// +0x58
		SafeRef			m_hCharacter;			// +0x98
		DVector			m_vStart;				// +0x9c
		float			m_fPitHeight;			// +0xa8: a player who is not higher goes up
		Timer			m_PitTimer;				// +0xac
		int				m_nMonsters;			// +0xc0
		SafeRef			m_hMonsters[MAX_TIBERIUSMONSTERS];	// +0xc4: retail does not save these
		int				m_nState;				// +0x1b4: 0, 1 = started. For 3, there is no pit.
		void			*m_pCinematic;			// +0x1b8
		DDWORD			m_Unknown1bc[3];		// +0x1bc
};

// The size is 0x2b8.
class tiberiusNode_t : public CBossNode
{
	public:

						tiberiusNode_t(DBYTE nType=OT_WORLDMODEL);					// 0x10024560
		virtual			~tiberiusNode_t();											// 0x100245a0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x100245b0

		bool			m_bNet;					// +0x2b4: on the net, not on the floor
		bool			m_bJump;				// +0x2b5
		bool			m_bLand;				// +0x2b6
};

// The path of a jump.
struct JumpArc
{
		void			Set(DVector *pFrom, DVector *pTo, float fTime)
		{
			if(fTime < 0.001f)
				fTime = 0.001f;
			else if(fTime > 9999.0f)
				fTime = 9999.0f;

			m_vStart = *pFrom;
			m_vDir.x = pTo->x - pFrom->x;
			m_vDir.y = 0.0f;
			m_vDir.z = pTo->z - pFrom->z;
			float fDist = m_vDir.Normalize();
			if(fDist > 9999.0f)
				fDist = 9999.0f;
			float fDrop = pFrom->y - pTo->y;
			if(fDrop < -9999.0f)
				fDrop = -9999.0f;
			else if(fDrop > 9999.0f)
				fDrop = 9999.0f;
			m_fSpeed = fDist / fTime;
			m_fUpSpeed = (fTime * fTime * 300.0f - fDrop) / fTime;
		}

		void			GetPos(float fTime, DVector *pPos)
		{
			float fDist = fTime * m_fSpeed;
			pPos->x = fDist * m_vDir.x + m_vStart.x;
			pPos->z = fDist * m_vDir.z + m_vStart.z;
			pPos->y = (m_fUpSpeed - fTime * 300.0f) * fTime + m_vStart.y;
		}

		DVector			m_vStart;				// +0x00
		Direction		m_vDir;					// +0x0c
		float			m_fUpSpeed;				// +0x18
		float			m_fSpeed;				// +0x1c
};

// CBossCharacterTiberius::m_nState.
enum TiberiusState
{
	TIBERIUS_WAIT,
	TIBERIUS_STAND,
	TIBERIUS_WALK,
	TIBERIUS_SWING,
	TIBERIUS_WHIP,
	TIBERIUS_GRAB,			// pulls the player with a rope
	TIBERIUS_JUMP,
	TIBERIUS_CHARGE,
	TIBERIUS_PAIN,
	TIBERIUS_DEAD,
	TIBERIUS_OVER
};

// CBossCharacterTiberius::m_nGrabStage.
enum TiberiusGrabStage
{
	GRAB_START,
	GRAB_OUT,				// the end of the rope goes to the player
	GRAB_HOLD,
	GRAB_PULL
};

// CBossCharacterTiberius::m_nChargeStage.
enum TiberiusChargeStage
{
	CHARGE_START,
	CHARGE_RUN,
	CHARGE_END
};

// The size is 0x37c.
class CBossCharacterTiberius : public CBossCharacter
{
	public:

						CBossCharacterTiberius();									// 0x10024840
		virtual			~CBossCharacterTiberius();									// 0x10024a50

		DECLARE_CLASSHANDLE(CBossCharacterTiberius)
		static CBossCharacterTiberius*	FromHandle(HOBJECT &hObject);				// 0x10024740
		static CBossCharacterTiberius*	Create(ObjectCreateStruct *pStruct);		// 0x100247c0
		static CBossCharacterTiberius*	Spawn(DVector *pPos, DRotation *pRot, CBossControllerTiberius *pController);	// 0x10024b10

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{CBossCharacter::PreCreate(pCreate, nType);}	// 0x1001b030
		virtual void	InitialUpdate(int nType);									// 0x10024c20
		virtual void	Update();													// 0x10024e70
		virtual void	TouchNotify(ObjectRef hObject, float fForce);				// 0x10025280
		virtual void	ModelStringKey(void *pData);								// 0x10026f40
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x100283c0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x100281d0
		virtual void	Unknown20(DamageInfo *pDamage);								// 0x10027490

		void			SelectAction();												// 0x10025300
		bool			StartWalk();												// 0x100253e0
		void			UpdateWalk(float fTime);									// 0x10025580
		void			WalkTo(DVector *pPos);										// 0x100255b0
		bool			TrySwing();													// 0x10025620
		void			HitPlayer();												// 0x100256d0
		void			UpdateSwing(float fTime);									// 0x10025800
		bool			TryWhip();													// 0x10025850
		void			UpdateWhip(float fTime);									// 0x10025910
		void			WhipAttack();												// 0x100259e0
		bool			TryGrab();													// 0x10025bd0
		void			UpdateGrab(float fTime);									// 0x10025c80
		void			StartGrab();												// 0x10025d30
		void			StopGrab();													// 0x10025d70
		void			ThrowRope();												// 0x10025db0
		void			UpdateRopeOut(float fTime);									// 0x10025e50
		void			UpdatePain(float fTime);									// 0x10025f30
		bool			TryJump();													// 0x10025f80
		void			UpdateJump(float fTime);									// 0x10026070
		bool			TryPush();													// 0x10026330
		bool			TryCharge();												// 0x100264f0
		bool			CanCharge();												// 0x10026580
		void			UpdateCharge(float fTime);									// 0x10026640
		void			ChargeHit();												// 0x10026af0
		void			Start();													// 0x10026c70
		bool			IsPlayerOnLevel();											// 0x10026ca0
		void			PlayStep();													// 0x10026ce0
		float			GetPlayerHeight();											// 0x10026d50: from feet to feet
		float			GetPlayerHeightAbs();										// 0x10026d70
		void			SelectLevel();												// 0x10026d90
		void			FindJumpNodes(int nLevel);									// 0x10026df0
		CBossNode*		FindJumpNode(int nLevel, DVector vPos, float fMaxDist);		// 0x10026e80
		void			SetState(int nState);										// 0x10027670
		void			LeaveState();												// 0x100277e0
		bool			CanSeePlayer();												// 0x10027870
		void			GrabPlayer();												// 0x10027b10
		void			StartPull();												// 0x10027bf0
		void			UpdatePull(float fTime);									// 0x10027c20
		void			RemoveGrabEffect();											// 0x10027d10
		void			BreakRope();												// 0x10027d50
		bool			IsFacingPlayer(float fMinDot);								// 0x10027eb0
		void			TurnToGoal(float fRate);									// 0x10027fe0
		void			GoToFirstNode();											// 0x10028170

		float			GetChargeDist()
		{
			return (m_fPhasePart + 1.0f) * 0.5f * m_fSpeed * 0.25f + 128.0f;
		}

		BossWalker		*m_pWalker;				// +0x58
		int				m_nFrames;				// +0x5c
		float			m_fFloorY;				// +0x60: the height of the body on the floor
		float			m_fNetY;				// +0x64: the height of the body on the net
		float			m_fFeet;				// +0x68: from the feet to the center
		float			m_fPlayerFeet;			// +0x6c
		HMODELANIM		m_hStand;				// +0x70
		HMODELANIM		m_hWalk;				// +0x74
		HMODELANIM		m_hDeath;				// +0x78
		HMODELANIM		m_hAttackB;				// +0x7c
		HMODELANIM		m_hAttackA;				// +0x80
		HMODELANIM		m_hAttackC;				// +0x84
		HMODELANIM		m_hJumpA;				// +0x88
		HMODELANIM		m_hJumpB;				// +0x8c
		HMODELANIM		m_hChargeStart;			// +0x90
		HMODELANIM		m_hChargeLoop;			// +0x94
		HMODELANIM		m_hChargeEnd;			// +0x98
		HMODELANIM		m_hPain;				// +0x9c
		JumpArc			m_Jump;					// +0xa0
		bool			m_bOnNet;				// +0xc0
		bool			m_bFarNode;				// +0xc1: the next node is far from the body
		DVector			m_vNetCenter;			// +0xc4
		float			m_fMaxHealth;			// +0xd0
		float			m_fTurnScale;			// +0xd4: the difficulty sets this and the next
		float			m_fDamageScale;			// +0xd8
		DVector			m_vGoal;				// +0xdc
		float			m_fUnknowne8;			// +0xe8: only the save functions use it
		float			m_fPhase;				// +0xec: 1, 2 or 3, from the health
		int				m_nState;				// +0xf0: a TiberiusState
		int				m_nOldState;			// +0xf4
		AnimState		m_Anim;					// +0xf8
		SafeRef			m_hRope;				// +0x100
		SafeRef			m_hGrabEffect;			// +0x104
		Timer			m_BreathTimer;			// +0x108
		bool			m_bReady;				// +0x11c
		DVector			m_vPos;					// +0x120
		DVector			m_vOldPos;				// +0x12c
		DVector			m_vPlayer;				// +0x138
		float			m_fPlayerDist;			// +0x144: with no height
		bool			m_bSeePlayer;			// +0x148
		float			m_fPhasePart;			// +0x14c: m_fPhase / 3
		float			m_fSpeed;				// +0x150
		DVector			m_vLand;				// +0x154: the end of the jump
		Timer			m_JumpTime;				// +0x160
		Timer			m_NextJump;				// +0x174
		CBossNode		*m_pTarget;				// +0x188: a jump node to go to
		DDWORD			m_Unknown18c[8];		// +0x18c
		Timer			m_NextPush;				// +0x1ac
		int				m_nWhips;				// +0x1c0
		Timer			m_WhipTurn;				// +0x1c4
		int				m_nGrabStage;			// +0x1d8: a TiberiusGrabStage
		DVector			m_vGrab;				// +0x1dc
		Timer			m_NextWhip;				// +0x1e8
		Timer			m_PullTime;				// +0x1fc
		Timer			m_RopeTime;				// +0x210
		Timer			m_NextSwing;			// +0x224
		Timer			m_NextCharge;			// +0x238
		int				m_nChargeStage;			// +0x24c: a TiberiusChargeStage
		int				m_nLevel;				// +0x250: 0 = the floor, 1 = the net
		int				m_nOtherLevel;			// +0x254
		CBossNodeMgr	*m_pMgr;				// +0x258: the nodes of m_nLevel
		CBossNodeMgr	*m_pOtherMgr;			// +0x25c
		Timer			m_NextPain;				// +0x260
		int				m_nJumpNodes[MAX_BOSSNODEMGRS];								// +0x274
		CBossNode		*m_pJumpNodes[MAX_BOSSNODEMGRS][MAX_TIBERIUSJUMPNODES];		// +0x27c
};

#endif  // __BOSSTIBERIUS_H__
