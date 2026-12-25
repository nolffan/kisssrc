// Spawner.h -- CSpawner, a machine that makes monsters, and CSpawnerTop, its top.
//
// object.lto 0x1009a380 to 0x1009c980. The names of the classes and of the
// properties are in the retail binary. The other names are ours.

#ifndef __SPAWNER_H__
#define __SPAWNER_H__

#include "MonsterSpawner.h"
#include "SafeRef.h"

// The part that goes up and turns. The size is 0x58.
class CSpawnerTop : public CBaseClass
{
	public:

						CSpawnerTop(DBYTE nType=OT_NORMAL)	{}
						~CSpawnerTop();									// 0x1009a400

		static CSpawnerTop*	Create(ObjectCreateStruct *pStruct);		// 0x1009a720

		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1009c680
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1009c650
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x1009c550
		virtual bool	Unknown22();									// 0x1009c6e0
		virtual bool	Unknown24();									// 0x1009c710

		SafeRef			m_hSpawner;				// +0x54
};

enum SpawnerState
{
	SPAWNERSTATE_DORMANT,
	SPAWNERSTATE_AWAKEN,		// the top goes up
	SPAWNERSTATE_ACTIVE,
	SPAWNERSTATE_DYING,
	SPAWNERSTATE_DEAD
};

// The size is 0x32c.
class CSpawner : public CMonsterSpawner
{
	public:

						CSpawner(DBYTE nType=OT_NORMAL);				// 0x1009a7f0
						~CSpawner();									// 0x1009a900

		DECLARE_GAMECLASS(CSpawner)										// 0x1009a770

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1009a990
		virtual void	InitialUpdate(int nType);						// 0x1009ad40
		virtual void	Update();										// 0x1009b060
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1009c340
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1009c130
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x1009b370
		virtual bool	Unknown22();									// 0x1009c0f0
		virtual bool	Unknown24();									// 0x1009c110: true if dead
		virtual void	Activate();										// 0x1009c0b0
		virtual void	Deactivate()		{}
		virtual void	SpawnEffect(DVector *pPos);						// 0x1009bf70

		virtual void	SetSpawnProps(HOBJECT hObject, int nSpawned);	// 0x1009c740: 35

		void			Die(DamageInfo *pDamage);						// 0x1009b500
		void			UpdateDormant();								// 0x1009b6f0
		void			UpdateAwaken();									// 0x1009b810
		void			UpdateActive();									// 0x1009b930
		void			UpdateDying();									// 0x1009b9d0
		void			Awaken(HOBJECT hActivator);						// 0x1009b9f0
		void			MakeSpark();									// 0x1009bb70
		int				FindNearBase(DVector *pPos);					// 0x1009bc30
		void			SpinTop(float fTime);							// 0x1009bce0
		void			WobbleTop(float fTime);							// 0x1009bd80
		void			SpawnMonster();									// 0x1009be60
		void			SetMaxHealth();									// 0x1009c040

		int				m_nState;				// +0x2b8: SPAWNERSTATE_
		float			m_fHealth;				// +0x2bc
		float			m_fMaxHealth;			// +0x2c0
		DBYTE			m_bCanAttack;			// +0x2c4: not used
		DBYTE			m_bSeePlayer;			// +0x2c5
		float			m_fAwakenRadius;		// +0x2c8
		float			m_fTopHeight;			// +0x2cc: where the top stops
		float			m_fAwakenEnd;			// +0x2d0
		float			m_fSpin;				// +0x2d4: the rate of the top
		DVector			m_vWobbleAxis;			// +0x2d8
		float			m_fWobble;				// +0x2e4: the maximum angle
		float			m_fWobbleAngle;			// +0x2e8
		float			m_fWobbleStart;			// +0x2ec
		DVector			m_vBasePos;				// +0x2f0
		SafeRef			m_hTop;					// +0x2fc: the CSpawnerTop
		float			m_fTime;				// +0x300
		float			m_fLastTime;			// +0x304
		float			m_fNextThink;			// +0x308
		float			m_fNextSpark;			// +0x30c
		DBYTE			m_nSprite;				// +0x310: the index of the lightning
		float			m_fPainEnd;				// +0x314
		DBYTE			m_bPain;				// +0x318
		DVector			m_vSpawnPos;			// +0x31c
		float			m_fNextSpawn;			// +0x328
};

void	LoadSpawnerHealth();					// 0x1009bff0

#endif  // __SPAWNER_H__
