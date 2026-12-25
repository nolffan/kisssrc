// BaseProjectile.h -- CBaseProjectile, the base of what the monsters throw.
//
// object.lto 0x10077390 to 0x10077b10. The names of the members are ours.

#ifndef __BASEPROJECTILE_H__
#define __BASEPROJECTILE_H__

#include "BaseClass.h"
#include "SafeRef.h"

// The size is 0x68.
class CBaseProjectile : public CBaseClass
{
	public:

						CBaseProjectile(DBYTE nType=OT_MODEL);			// 0x10077480
						~CBaseProjectile()	{}							// 0x10077530

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100775a0
		virtual void	InitialUpdate(int nType);						// 0x10077650
		virtual void	Update()										// 0x100a9d70
		{
			if(g_pServerDE->GetTime() >= m_fEndTime)
				Remove(true);
		}
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100776a0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10077a70
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100779f0

		virtual void	Remove(bool bEffect)							// 0x100931a0: 28
						{g_pServerDE->RemoveObject(m_hObject);}

		void			SetDamage(float fDamage)	{m_fDamage = fDamage;}
		void			SetSpeed(float fSpeed)		{m_fSpeed = fSpeed;}

		float			m_fDamage;			// +0x54
		SafeRef			m_hOwner;			// +0x58
		float			m_fSpeed;			// +0x5c
		float			m_fLifeTime;		// +0x60: the time of the first update
		float			m_fEndTime;			// +0x64
};

#endif  // __BASEPROJECTILE_H__
