// CannonBall.h -- CCannonBall, which CBallBuster shoots.
//
// object.lto 0x1007c540 to 0x1007cf00. The names of the members are ours.

#ifndef __CANNONBALL_H__
#define __CANNONBALL_H__

#include "BaseProjectile.h"

// The size is 0x80.
class CCannonBall : public CBaseProjectile
{
	public:

						CCannonBall(DBYTE nType=OT_MODEL);				// 0x1007c600

		static CCannonBall*	Create(ObjectCreateStruct *pStruct);		// 0x1007c5b0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1007c680
		virtual void	InitialUpdate(int nType);						// 0x1007c740
		virtual void	Update();										// 0x1007c7d0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x1007ca60
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1007ce80
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1007cdf0

		void			HitObject(HOBJECT hObject);						// 0x1007c850

		bool			m_bFirstUpdate;		// +0x68
		bool			m_bStopped;			// +0x69
		float			m_fAlpha;			// +0x6c
		float			m_fFadeStart;		// +0x70
		float			m_fStartTime;		// +0x74
		DBYTE			m_Unknown78;
		int				m_nHits;			// +0x7c
};

extern float	g_fCannonBallDamage;		// 0x10134890

#endif  // __CANNONBALL_H__
