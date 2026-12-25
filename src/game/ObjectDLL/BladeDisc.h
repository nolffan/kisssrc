// BladeDisc.h -- CBladeDisc, which CBladeMaster throws. It turns to its target.
//
// object.lto 0x10077b90 to 0x100788f0. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __BLADEDISC_H__
#define __BLADEDISC_H__

#include "BaseProjectile.h"
#include "Sound.h"

// The size is 0x1c4.
class CBladeDisc : public CBaseProjectile
{
	public:

						CBladeDisc(DBYTE nType=OT_MODEL);				// 0x10077c50
						~CBladeDisc()	{}								// 0x10077cf0

		static CBladeDisc*	Create(ObjectCreateStruct *pStruct);		// 0x10077c00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10077d70
		virtual void	InitialUpdate(int nType);						// 0x10077e30
		virtual void	Update();										// 0x10077ed0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x10078090
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10078760
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100786e0

		virtual void	Remove(bool bEffect);							// 0x100786b0

		void			Launch(DVector *pDir);							// 0x10078550

		bool			m_Unknown68;
		float			m_fLastTime;		// +0x6c
		bool			m_bStopped;			// +0x70: it is in a wall
		DVector			m_vUp;				// +0x74
		SafeRef			m_hTarget;			// +0x80
		SoundPlayer		m_Sound;			// +0x84
};

extern float	g_fBladeDiscSpeed;			// 0x101356b0
extern float	g_fBladeDiscTurnRate;		// 0x101356b4
extern float	g_fBladeDiscDamage;			// 0x101356b8

#endif  // __BLADEDISC_H__
