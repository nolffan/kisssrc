// StarMine.h -- CStarMine, a skull that Stargrave drops and that goes to the nearest player.
//
// object.lto 0x10006af0 to 0x10007900. The names are ours, but for the name of the class.

#ifndef __STARMINE_H__
#define __STARMINE_H__

#include "Starburst.h"
#include "Sound.h"

// The size is 0x1c0.
class CStarMine : public CStarburst
{
	public:

						CStarMine();								// 0x10006c30
		virtual			~CStarMine();								// 0x10006cc0

		static CStarMine*	Create(ObjectCreateStruct *pStruct);						// 0x10006be0
		static CStarMine*	Spawn(HOBJECT hOwner, HOBJECT hTarget, DVector *pPos);		// 0x10006d20

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10007040
		virtual void	InitialUpdate(int nType);					// 0x100070f0
		virtual void	Update();									// 0x10007210
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100076e0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x10007820

		void			Destroy(bool bEffect);				// 0x10007770
		ObjectRef		GetNearestPlayer();					// 0x10007850

		float			m_fNextBeam;			// +0x6c
		float			m_fHealth;				// +0x70
		SoundPlayer		m_Sound;				// +0x74
		bool			m_bHover;				// +0x1b4: it is at its height, and moves up and down
		float			m_fHoverAngle;			// +0x1b8
};

#endif  // __STARMINE_H__
