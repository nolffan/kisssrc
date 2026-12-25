// MonsterSpawner.h -- CMonsterSpawner, a spawner that makes monsters.
//
// object.lto 0x10093920 to 0x100942d0. The names of the class and of the
// properties are in the retail binary. The other names are ours.

#ifndef __MONSTERSPAWNER_H__
#define __MONSTERSPAWNER_H__

#include "BaseSpawner.h"

// The size is 0x2b8.
class CMonsterSpawner : public CBaseSpawner
{
	public:

						CMonsterSpawner(DBYTE nType=OT_NORMAL);			// 0x10093a10
						~CMonsterSpawner();								// 0x10093a70

		DECLARE_GAMECLASS(CMonsterSpawner)								// 0x10093990

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10093a80
		virtual void	InitialUpdate(int nType);						// 0x10093c90
		virtual void	Update();										// 0x10093cb0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10094040
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10093f50

		virtual void	SetMonsterProps(HOBJECT hObject);				// 0x10094140: 34

		void			OnMonsterDead(HOBJECT hObject);					// 0x10093df0
		void			InitMonster(HOBJECT hObject);					// 0x10093e00
		void			SetInvisible(HOBJECT hObject);					// 0x10093e90

		DBYTE			m_bAttackActivator;		// +0x224
		DBYTE			m_bSpawnInvisible;		// +0x225
		DBYTE			m_bUseMonsterProps;		// +0x226
		char			m_StartScript[127];		// +0x227

		// These go to the members of the monster with the same names.
		DBYTE			m_bAlertGroup;			// +0x2a6
		float			m_fGroupAlertRange;		// +0x2a8
		DBYTE			m_bAlertNear;			// +0x2ac
		float			m_fNearAlertRange;		// +0x2b0
		DBYTE			m_bDeaf;				// +0x2b4
		DBYTE			m_bInvisible;			// +0x2b5
		DBYTE			m_bInstantPathing;		// +0x2b6
};

#endif  // __MONSTERSPAWNER_H__
