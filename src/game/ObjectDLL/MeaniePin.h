// MeaniePin.h -- CMeaniePin, the pin that CMeanieBeanie throws.
//
// object.lto 0x10092d20 to 0x10093590. The names of the members are ours.

#ifndef __MEANIEPIN_H__
#define __MEANIEPIN_H__

#include "BaseProjectile.h"

// The size is 0x7c.
class CMeaniePin : public CBaseProjectile
{
	public:

						CMeaniePin(DBYTE nType=OT_MODEL);				// 0x10092de0
						~CMeaniePin()	{Remove(true);}					// 0x10092e50

		static CMeaniePin*	Create(ObjectCreateStruct *pStruct);		// 0x10092d90

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10092eb0
		virtual void	InitialUpdate(int nType);						// 0x10092f60
		virtual void	Update();										// 0x10093060
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100930d0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10093240
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100931c0

		void			Explode();										// 0x100932b0
		void			DamageArea();									// 0x10093320

		float			m_fExplodeEnd;		// +0x68
		float			m_Unknown6c;
		bool			m_bExploded;		// +0x70
		float			m_fRadius;			// +0x74
		float			m_fExplodeTime;		// +0x78
};

#endif  // __MEANIEPIN_H__
