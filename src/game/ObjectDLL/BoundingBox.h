// BoundingBox.h -- CBoundingBox, an invisible box that gives its events to its owner.
//
// object.lto 0x100d5c10 to 0x100d6480. The names of the members are ours.

#ifndef __BOUNDINGBOX_H__
#define __BOUNDINGBOX_H__

#include "BaseClass.h"

// The size is 0x58. The engine keeps this class in memory for all levels.
class CBoundingBox : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CBoundingBox)					// FromHandle 0x100d5df0, Create 0x100d5e70

						CBoundingBox(DBYTE nType=0);	// 0x100d5f10
						~CBoundingBox();				// 0x100d5f50

		void			PreCreate(ObjectCreate *pCreate, int nType);	// 0x100d6190
		void			InitialUpdate(int nType);						// 0x100d61d0
		void			TouchNotify(ObjectRef hObject, float fForce);	// 0x100d6200
		void			LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100d62f0
		void			SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100d62d0
		void			Unknown18(DDWORD p1);							// 0x100d6270
		void			Unknown20(DamageInfo *pDamage);					// 0x100d6240
		DBYTE			Unknown25();									// 0x100d62a0

		void			SetOwner(HOBJECT hOwner)	{m_hOwner = hOwner;}

		HOBJECT			m_hOwner;				// +0x54
};

// The same box, but the engine saves it.
class CBoundingBoxSave : public CBoundingBox
{
	public:

		static CBoundingBoxSave*	Create(ObjectCreateStruct *pStruct);	// 0x100d5ec0

						CBoundingBoxSave(DBYTE nType=0);	// 0x100d6310
						~CBoundingBoxSave();				// 0x100d6350
};

// These functions make a box for an owner. They give NULL if the owner is NULL or the box has no volume.
CBaseClass*		CreateUseBox(DVector *pCorner1, DVector *pCorner2, HOBJECT hOwner, DDWORD dwFlags);	// 0x100d5fd0
CBaseClass*		CreateBox(DVector *pPos, DVector *pMin, DVector *pMax, HOBJECT hOwner, DDWORD dwFlags);	// 0x100d60e0
CBaseClass*		AddHitBox(DVector *pPos, DVector *pMin, DVector *pMax, HOBJECT hOwner, DDWORD dwClipFlags);	// 0x100d63d0

#endif  // __BOUNDINGBOX_H__
