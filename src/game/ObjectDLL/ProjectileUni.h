// ProjectileUni.h -- CProjectileUni, the fire ball of the unipsychos of map 24.
//
// object.lto 0x100216e0 to 0x10021ea0. The names are ours, but for the class.

#ifndef __PROJECTILEUNI_H__
#define __PROJECTILEUNI_H__

#include "BaseClass.h"
#include "Sound.h"

// The size is 0x1b0.
class CProjectileUni : public CBaseClass
{
	public:

						CProjectileUni();											// 0x10021820
		virtual			~CProjectileUni();											// 0x100218a0

		static CProjectileUni*	Create(ObjectCreateStruct *pStruct);				// 0x100217d0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x10021910
		virtual void	InitialUpdate(int nType);									// 0x10021940
		virtual void	Update();													// 0x10021a00
		virtual void	TouchNotify(ObjectRef hObject, float fForce);				// 0x10021b80
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x10021e50
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x10021df0

		void			Explode();													// 0x10021cb0
		void			Launch(float fSpeed, DVector *pDir, float fTurnSpeed, ObjectRef hShooter);	// 0x10021d70

		DVector			m_vDir;					// +0x54
		float			m_fSpeed;				// +0x60
		float			m_fTurnSpeed;			// +0x64: radians in one second
		float			m_fEndTime;				// +0x68
		ObjectRef		m_hShooter;				// +0x6c
		SoundPlayer		m_Sound;				// +0x70
};

#endif  // __PROJECTILEUNI_H__
