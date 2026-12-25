// PickupTrigger.h -- CPickupTrigger, an item that runs a script.
//
// object.lto 0x100ca700 to 0x100cb200. The names of the class and of the
// properties are in the retail binary. The other names are ours.

#ifndef __PICKUPTRIGGER_H__
#define __PICKUPTRIGGER_H__

#include "PickupItem.h"
#include "StrCopy.h"

// An item type that has its own strings. The size is 0x520.
class CustomItemType : public ItemType
{
	public:

		CustomItemType()
		{
			Clear();
			m_Unknown04 = 0;
			m_pName = m_Name;
			m_pModel = m_Model;
			m_pSkin = m_Skin;
			m_pSound = m_Sound;
			m_Unknown18 = 0xff;
		}

		void				Save(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100ca700
		void				Load(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100ca7a0

		FixedString<256>	m_Unknown20;		// +0x20
		FixedString<256>	m_Name;				// +0x120
		FixedString<256>	m_Model;			// +0x220
		FixedString<256>	m_Skin;				// +0x320
		FixedString<256>	m_Sound;			// +0x420
};


// The size is 0xf0.
class CPickupTrigger : public pickupItem_t
{
	public:

						CPickupTrigger();							// 0x100cac30
						~CPickupTrigger();							// 0x100cacc0

		DECLARE_GAMECLASS(CPickupTrigger)		// 0x100cabb0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cadd0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100cb110
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100cb0d0

		CustomItemType	*m_pCustom;				// +0xe8
		class ScriptCommands	*m_pScript;				// +0xec
};

#endif  // __PICKUPTRIGGER_H__
