// StumpFireball.h -- CStumpFireball, which CStump throws.
//
// object.lto 0x100a9b90 to 0x100aa350. The names of the members are ours.

#ifndef __STUMPFIREBALL_H__
#define __STUMPFIREBALL_H__

#include "BaseProjectile.h"

// The size is 0x6c.
class CStumpFireball : public CBaseProjectile
{
	public:

						CStumpFireball(DBYTE nType=OT_MODEL);			// 0x100a9c50
						~CStumpFireball();	// 0x100a9ca0

		static CStumpFireball*	Create(ObjectCreateStruct *pStruct);	// 0x100a9c00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100a9cb0
		virtual void	InitialUpdate(int nType);						// 0x100a9cf0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100a9d90
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100aa320
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100aa2f0

		virtual void	Remove(bool bEffect);							// 0x100aa170

		void			Launch(DVector *pDir);							// 0x100aa050

		bool			m_Unknown68;
};

extern float	g_fStumpFireballDamage;		// 0x1015922c
extern float	g_fStumpFireballSpeed;		// 0x1013a580

#endif  // __STUMPFIREBALL_H__
