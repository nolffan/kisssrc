// AcidBall.h -- CAcidBall, the acid that CGasbag shoots.
//
// object.lto 0x10063500 to 0x10063e40. The names of the members are ours.

#ifndef __ACIDBALL_H__
#define __ACIDBALL_H__

#include "BaseProjectile.h"

// The size is 0x70.
class CAcidBall : public CBaseProjectile
{
	public:

						CAcidBall(DBYTE nType=OT_MODEL);				// 0x10063640

		static CAcidBall*	Create(ObjectCreateStruct *pStruct);		// 0x100635f0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10063670
		virtual void	InitialUpdate(int nType);						// 0x10063750
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100639a0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10063e00
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10063dc0
		virtual void	Remove(bool bEffect);							// 0x10063c60

		bool			HitObject(HOBJECT hObject);						// 0x100637d0

		int				m_nTouches;			// +0x68
		DBYTE			m_bRemove;			// +0x6c: remove the ball at this touch
};

extern float	g_fAcidBallDamage;			// 0x101362dc

#endif  // __ACIDBALL_H__
