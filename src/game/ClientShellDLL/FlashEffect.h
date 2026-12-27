// FlashEffect.h -- a copy of a model that flashes three times, again and again.
//
// cshell.dll 0x2007a9d0 to 0x2007b2a0. The names are ours. The server sends it
// for the projectile of the grapple (Grapple.cpp of the server).

#ifndef __FLASHEFFECT_H__
#define __FLASHEFFECT_H__

#include "EffectDecls.h"

#define SFX_FLASH			0x45

#define MAX_FLASH_EFFECTS	10

// The size is 0x3c.
class FlashEffect
{
	public:

						FlashEffect(ObjectRef object);				// 0x2007acd0
		virtual			~FlashEffect();								// 0x2007b010
		virtual void	Update(float fTime);						// 0x2007b0a0

		ObjectHandle		m_hObject;					// +0x04
		ObjectHandle		m_hModel;					// +0x08
		ObjectHandle		m_hLight;					// +0x0c
		Timer			m_Timer;					// +0x10
		Timer			m_FlashTimer;				// +0x24
		int				m_nFlashes;					// +0x38: until the pause
};

class FlashEffectCreator : public SfxCreator
{
	public:

						FlashEffectCreator()	{m_List.Create(MAX_FLASH_EFFECTS);}	// 0x2007aa40
						~FlashEffectCreator();	// 0x2007aad0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2007ab30
		virtual void	Update(float fTime);						// 0x2007abd0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2007ac10
		virtual void	Clear()					{m_List.DeleteAll();}	// 0x2007ac90

		OwnerPtrList<FlashEffect>	m_List;			// +0x04, ~: 0x2007b250
};

#endif  // __FLASHEFFECT_H__
