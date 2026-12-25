// BrainShot.h -- CBrainShot, a projectile of the Nightmare Child that follows its target.
//
// object.lto 0x10008bf0 to 0x10009770. The names are ours, but for the name of the class.

#ifndef __BRAINSHOT_H__
#define __BRAINSHOT_H__

#include "BaseClass.h"
#include "SafeRef.h"
#include "Sound.h"

// The size is 0x1bc.
class CBrainShot : public CBaseClass
{
	public:

						CBrainShot();								// 0x10008d30
		virtual			~CBrainShot();								// 0x10008e10

		static CBrainShot*	Create(ObjectCreateStruct *pStruct);						// 0x10008ce0
		static CBrainShot*	Spawn(HOBJECT hOwner, HOBJECT hUnknown58, HOBJECT hTarget, DVector *pPos,
								float fSpeed, float fDamage, float fTurnRate, char *pSprite, bool bLead);	// 0x10008eb0

		virtual void	InitialUpdate(int nType);					// 0x10009150
		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10001d00
		virtual void	Update();									// 0x10009200
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x10009440

		void			Destroy();				// 0x100096b0
		void			StartSound();			// 0x10009750

		SafeRef			m_hOwner;				// +0x54
		HOBJECT			m_hUnknown58;			// +0x58: if it is not NULL, the owner is not a CNightmareFetus
		SafeRef			m_hTarget;				// +0x5c
		float			m_fSpeed;				// +0x60
		float			m_fEndTime;				// +0x64
		float			m_fDamage;				// +0x68
		float			m_fLastTime;			// +0x6c
		float			m_fTurnRate;			// +0x70: radians in one second
		char			*m_pSprite;				// +0x74
		bool			m_bLead;				// +0x78: it aims at the position where the target will be
		SoundPlayer		m_Sound;				// +0x7c
};

#endif  // __BRAINSHOT_H__
