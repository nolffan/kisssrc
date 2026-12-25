// Stargrave.h -- CStargrave, the boss Stargrave.
//
// object.lto 0x10002120 to 0x10005fd0. The names are ours, but for the names
// of the class and of the properties, and UpdateMovement_Aggressive.

#ifndef __STARGRAVE_H__
#define __STARGRAVE_H__

#include "BossAI.h"
#include "SafeRef.h"

struct GibInfo;

#define MAX_STATIONS		12
#define MAX_SKYLIGHTS		5

// CStargrave::m_nState.
enum StargraveState
{
	STARGRAVE_FIGHT,
	STARGRAVE_CHARGE,			// gets health
	STARGRAVE_DYING,
	STARGRAVE_DEAD,
	STARGRAVE_PAUSED
};

// CStargrave::m_nStage.
enum StargraveStage
{
	STAGE_START,
	STAGE_GO_CHARGE1,			// goes to the first point to get health
	STAGE_2,
	STAGE_GO_CHARGE2,			// the second point
	STAGE_4,
	STAGE_DEAD
};

// The size is 0x3e8. The parent in the class data is CBaseStargrave.
class CStargrave : public BossAI
{
	public:

						CStargrave(DBYTE nType=OT_MODEL);				// 0x100023f0
						~CStargrave();									// 0x10002540

		DECLARE_GAMECLASS(CStargrave)									// 0x10002340

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100025b0
		virtual void	InitialUpdate(int nType);						// 0x10002780
		virtual void	Update();										// 0x10002890
		virtual void	InitAnims();									// 0x10002940
		virtual void	ModelStringKey(void *pData);					// 0x10002d30
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x10002e00
		virtual bool	Unknown22();									// 0x10002f00
		virtual void	Think();										// 0x10003e60
		virtual void	Move();											// 0x10004e90

		bool			CanShoot();										// 0x10002f10
		void			SelectAttack();									// 0x10002f50
		void			StartMine();									// 0x10002fe0
		void			DropMine();										// 0x10003020
		void			StartBeams();									// 0x100030f0
		void			ShootBeams();									// 0x10003150
		void			UpdateBeams();									// 0x10003a70
		void			StopBeams();									// 0x10003ac0
		bool			IsNear(HOBJECT hObject);						// 0x10003ad0
		bool			CanMelee();										// 0x10003b60
		void			StartMelee();									// 0x10003b90
		void			Melee();										// 0x10003be0
		void			StartMove();									// 0x10003e00
		void			UpdateFight();									// 0x10003f30
		void			AddStation(HOBJECT hObject);					// 0x100043f0
		HOBJECT			FindStation(DVector *pPos);						// 0x10004420
		void			UpdateCharge();									// 0x100044f0
		void			StartCharge();									// 0x10004640
		void			StartStation();									// 0x100046e0
		void			StopStations();									// 0x10004720
		void			EndCharge();									// 0x10004780
		void			UpdateDeath();									// 0x100047f0
		void			StartDeath();									// 0x10004ca0
		void			EndDeath();										// 0x10004d80
		void			StartDeathCamera(DVector *pPos);				// 0x10004db0
		void			Pause();										// 0x10004e30
		void			Unpause();										// 0x10004e50
		void			UpdatePause();									// 0x10004e70
		void			UpdateDead();									// 0x1009c0e0
		void			UpdateMovement_Aggressive();					// 0x10004f40
		void			UpdateMovement_GoCharge1();				// 0x10005410
		void			UpdateMovement_Stage2();					// 0x10005410
		void			UpdateMovement_GoCharge2();				// 0x10005410
		void			UpdateMovement_Stage4();					// 0x10005410
		void			GoToFirstCharge();								// 0x10005420
		void			EndFirstCharge();								// 0x10005620
		void			GoToStation();									// 0x10005700
		void			EndSecondCharge();								// 0x10005920
		void			GoToFinalCharge();								// 0x100059f0
		void			EndFinalCharge();								// 0x10005bd0
		void			StartFinalCharge();								// 0x10005cb0
		void			UpdateFinalCharge();							// 0x10005d90
		bool			FindNextNode();									// 0x10005e90
		bool			SetDest(DVector *pPos);							// 0x10005fa0
		bool			InRange(HOBJECT hObject);						// 0x1000d3a0

		bool			m_bShowBar;				// +0x160
		int				m_nState;				// +0x164: a StargraveState
		int				m_nStage;				// +0x168: a StargraveStage
		SafeRef			m_hTarget;				// +0x16c
		float			m_fMaxHealth;			// +0x170
		float			m_fHealth;				// +0x174
		float			m_fSpeed;				// +0x178
		float			m_fNextAttack;			// +0x17c
		float			m_fEndAttack;			// +0x180
		float			m_Unknown184;			// +0x184: CStarMine sets it
		bool			m_bBeams;				// +0x188
		float			m_fNextBeams;			// +0x18c
		float			m_fBeamLag;				// +0x190: the beam goes this time behind the target
		float			m_fBeamInterval;		// +0x194
		float			m_fBeamDamage;			// +0x198
		int				m_nMines;				// +0x19c
		float			m_fChargeTime;			// +0x1a0: the time of the last update
		float			m_fChargeStart;			// +0x1a4
		float			m_fChargeStop;			// +0x1a8
		float			m_fChargeEnd;			// +0x1ac
		float			m_fChargeRate;			// +0x1b0: health in one second
		bool			m_bStationOn;			// +0x1b4
		HOBJECT			m_hStations[MAX_STATIONS];		// +0x1b8
		int				m_nStations;			// +0x1e8
		bool			m_bMelee;				// +0x1ec
		HOBJECT			m_hStation;				// +0x1f0
		DVector			m_vDest;				// +0x1f4
		DVector			m_vNextNode;			// +0x200
		HOBJECT			m_hSkyLights[MAX_SKYLIGHTS];	// +0x20c
		int				m_nSkyLights;			// +0x220
		int				m_nSkyBeam;				// +0x224
		float			m_fSkyTime;				// +0x228
		char			m_FirstChargeScriptObject[127];	// +0x22c
		char			m_FinalChargeScriptObject[127];	// +0x2ab
		char			m_DeathScriptObject[127];		// +0x32a
		GibInfo			*m_pGibInfo;			// +0x3ac
		float			m_fCameraTime;			// +0x3b0: the time of the last update
		float			m_fDeathTime;			// +0x3b4
		DVector			m_vDeathPos;			// +0x3b8
		DVector			m_vCameraOffset;		// +0x3c4
		float			m_fDeathEnd;			// +0x3d0
		int				m_nDeathNode;			// +0x3d4
		float			m_fDeathStart;			// +0x3d8
		float			m_fDeathAnim;			// +0x3dc
		int				m_nOldState;			// +0x3e0
		float			m_fPauseEnd;			// +0x3e4
};

#endif  // __STARGRAVE_H__
