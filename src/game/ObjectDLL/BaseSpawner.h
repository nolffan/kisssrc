// BaseSpawner.h -- CBaseSpawner, which makes objects of one class.
//
// object.lto 0x100d45d0 to 0x100d5c10. The names of the class and of the
// properties are in the retail binary. The other names are ours.

#ifndef __BASESPAWNER_H__
#define __BASESPAWNER_H__

#include "BaseClass.h"

#define SPAWNCLASS_LEN		32
#define SPAWNGROUP_LEN		64
#define SPAWNNAME_LEN		127

// The size is 0x224.
class CBaseSpawner : public CBaseClass
{
	public:

						CBaseSpawner(DBYTE nType=OT_NORMAL);			// 0x100d4740
						~CBaseSpawner();								// 0x100d4800

		static CBaseSpawner*	Find(char *pName);						// 0x100d46b0

		virtual DDWORD	ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead);	// 0x100d4fe0
		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100d4810
		virtual void	InitialUpdate(int nType);						// 0x100d4be0
		virtual void	Update();										// 0x100d4ed0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100d57f0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100d5590

		virtual HOBJECT	Spawn();										// 0x100d4e90: 28
		virtual HOBJECT	SpawnAt(DVector *pPos);							// 0x100d4ce0: 29
		virtual void	OnObjectDead(HOBJECT hObject);					// 0x100d4ec0: 30
		virtual void	Activate();										// 0x100d5490: 31
		virtual void	Deactivate();									// 0x100d54e0: 32
		virtual void	SpawnEffect(DVector *pPos);						// 0x100d5510: 33

		void			CheckActivator();								// 0x100d5050
		bool			CanSpawn();										// 0x100d53e0

		int				m_nAlive;				// +0x054
		float			m_fMinTime;				// +0x058
		float			m_fMaxTime;				// +0x05c
		int				m_nMaxAlive;			// +0x060
		int				m_nMaxSpawned;			// +0x064
		int				m_nSpawned;				// +0x068
		char			m_SpawnClass[SPAWNCLASS_LEN];	// +0x06c
		DRotation		m_rSpawnFacing;			// +0x08c
		DVector			m_vForward;				// +0x09c
		float			m_fSpawnVelocity;		// +0x0a8
		char			m_Unknown0ac[SPAWNNAME_LEN];	// only the save functions use it
		char			m_SpawnGroup[SPAWNGROUP_LEN];	// +0x12b
		DBYTE			m_bRemove;				// +0x16b: a property has an incorrect value
		DBYTE			m_bActive;				// +0x16c
		HOBJECT			m_hActivator;			// +0x170
		DBYTE			m_bUseActiveRadius;		// +0x174
		float			m_fActiveRadiusSqr;		// +0x178
		DBYTE			m_bActivatorVisible;	// +0x17c
		DVector			m_vPos;					// +0x180
		DBYTE			m_bSpawnOutOfView;		// +0x18c
		DBYTE			m_bStartWhenLooking;	// +0x18d
		DBYTE			m_bStarted;				// +0x18e
		DBYTE			m_bVisible;				// +0x18f: a line to the activator is free
		float			m_fDistSqr;				// +0x190: to the activator
		DBYTE			m_bLooking;				// +0x194: the activator looks to the spawner
		float			m_fActivateTime;		// +0x198
		float			m_fLookingTimeOut;		// +0x19c
		char			m_Name[SPAWNNAME_LEN];	// +0x1a0
		DBYTE			m_bRetrigger;			// +0x21f
		DBYTE			m_bDoSpawnEffect;		// +0x220
};

#endif  // __BASESPAWNER_H__
