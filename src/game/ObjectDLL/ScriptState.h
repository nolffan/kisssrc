// ScriptState.h -- the script that a monster runs. (The names are ours, but for
// m_pScript and m_pScriptLine.)
//
// object.lto 0x10097a60 to 0x1009a300.

#ifndef __SCRIPTSTATE_H__
#define __SCRIPTSTATE_H__

#include "SafeRef.h"

class AIScript;
class ScriptLine;
class ScriptLineInt;
class CBaseMonster;

#define SCRIPTNAME_LEN	127

// The results of Start.
enum ScriptStart
{
	SCRIPT_NOTREADY,			// CScriptMgr did not load the scripts yet
	SCRIPT_FAILED,
	SCRIPT_STARTED
};

enum TargetType
{
	TARGET_PLAYER,
	TARGET_OBJECT,
	TARGET_GROUP
};

// The size is 0x1c8.
class ScriptState
{
	public:

						ScriptState();									// 0x10097a60

		virtual int		Start(char *pName, CBaseMonster *pMonster);		// 0x100996c0: slot 1
		virtual int		Start(AIScript *pScript, CBaseMonster *pMonster);	// 0x100997d0: slot 0
		virtual void	Stop();											// 0x10099850
		virtual void	Update();										// 0x100986a0
		virtual void	Save(HMESSAGEWRITE hWrite);						// 0x10099aa0
		virtual void	Load(HMESSAGEREAD hRead, HOBJECT hObject);		// 0x10099e50
		virtual void	Think();										// 0x100984e0
		virtual void	Move()		{}
		virtual bool	MoveToGoal();									// 0x10097e70
		virtual void	StopMoving();									// 0x100980c0

		bool			IsInRange(HOBJECT hObject, float *pDist);		// 0x10097b70
		bool			IsAlive(HOBJECT hObject);						// 0x10097bf0
		HOBJECT			FindPlayer();									// 0x10097c60
		HOBJECT			FindInGroup();									// 0x10097d10
		HOBJECT			FindTarget();									// 0x10097e00
		bool			IsTargetVisible();								// 0x10098140
		void			CheckTarget();									// 0x100981f0
		void			UpdateTarget();									// 0x10098360
		void			CheckEnemies(bool bNow);						// 0x100983a0
		void			CheckTimer();									// 0x10098450
		void			CheckDamage();									// 0x100984a0
		bool			GetGotoLine(ScriptLine *pLine, int *pnLine);	// 0x100986e0
		int				RunLine(ScriptLine *pLine);						// 0x10098740: a ScriptCommandKind
		void			RunLines();										// 0x10099650
		void			SaveMonster();									// 0x10099880
		void			RestoreMonster();								// 0x10099970
		void			OnLoaded();										// 0x1009a250

		void			SetAttacker(HOBJECT hObject)
		{
			m_hAttacker.Set(hObject);
			m_bDamaged = true;
		}

		CBaseMonster	*m_pMonster;		// +0x04
		AIScript		*m_pScript;			// +0x08
		ScriptLine		*m_pScriptLine;		// +0x0c: the command that runs
		int				m_nLine;			// +0x10: the next line
		int				m_nCommand;			// +0x14
		float			m_fStartTime;		// +0x18
		float			m_fEndTime;			// +0x1c
		float			m_fTimeOut;			// +0x20
		bool			m_bFaceMoveDir;		// +0x24
		bool			m_bFacePos;			// +0x25
		DVector			m_vFacePos;			// +0x28
		float			m_fTurnAngle;		// +0x34
		DVector			m_vMovePos;			// +0x38
		DBYTE			m_bStopOnDamage;	// +0x44
		DBYTE			m_bStopOnEnemySighted;	// +0x45
		bool			m_bWalk;			// +0x46: false: run
		bool			m_bLoopAnim;		// +0x47
		DBYTE			m_bAmbientSounds;	// +0x48
		DBYTE			m_bIgnoreAlertNear;	// +0x49
		DBYTE			m_bIgnoreAlertGroup;	// +0x4a
		DBYTE			m_bStopWhenGoalReached;	// +0x4b
		DBYTE			m_bCanBeMoved;		// +0x4c
		float			m_fReachedGoalDist;	// +0x50
		float			m_fTimerEnd;		// +0x54
		int				m_nTimerLine;		// +0x58: the line numbers of the events
		int				m_nDamageLine;		// +0x5c
		SafeRef			m_hAttacker;		// +0x60
		bool			m_bDamaged;			// +0x64
		SafeRef			m_hTarget;			// +0x68
		int				m_nTargetType;		// +0x6c: a TargetType
		float			m_fNextCheck;		// +0x70
		float			m_fCheckInterval;	// +0x74
		float			m_fLastSeen;		// +0x78
		int				m_nSightedLine;		// +0x7c
		int				m_nOutOfRangeLine;	// +0x80
		char			m_TargetName[SCRIPTNAME_LEN];	// +0x84
		int				m_nSavedState;		// +0x104
		DVector			m_vSavedTurnRate;	// +0x108
		float			m_fSavedWalkSpeed;	// +0x114
		float			m_fSavedRunSpeed;	// +0x118
		float			m_fSavedSightRange;	// +0x11c
		DDWORD			m_dwSavedFlags;		// +0x120
		float			m_fSavedSightCos;	// +0x124
		DBYTE			m_bSavedAlertGroup;	// +0x128
		float			m_fSavedGroupAlertRange;	// +0x12c
		DBYTE			m_bSavedAlertNear;	// +0x130
		float			m_fSavedNearAlertRange;	// +0x134
		float			m_fSavedMeleeRange;	// +0x138
		float			m_fSaved1e8;		// +0x13c
		float			m_fSavedMaxRange;	// +0x140
		HOBJECT			m_hSavedEnemy;		// +0x144
		char			m_LoadName[SCRIPTNAME_LEN];	// +0x148: only after a load
};

#endif  // __SCRIPTSTATE_H__
