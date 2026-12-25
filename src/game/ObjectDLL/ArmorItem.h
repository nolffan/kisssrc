// ArmorItem.h -- armorItem_t and the pieces of armor.
//
// object.lto 0x100c8020 to 0x100c8e10. The names of the classes and of the
// properties are in the retail binary. The other names are ours.

#ifndef __ARMORITEM_H__
#define __ARMORITEM_H__

#include "PickupItem.h"

// The size is 0xec.
class armorItem_t : public pickupItem_t
{
	public:

						armorItem_t()		{m_bReallyGiveArmor = false;}

		DECLARE_GAMECLASS(armorItem_t)		// 0x100c8170

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c81f0
		virtual void	InitialUpdate(int nType);					// 0x100c8240
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100c8340

		bool			m_bReallyGiveArmor;		// +0xe8
};


class gauntletsArmorItem_t : public armorItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c8500
		virtual void	Update();									// 0x100c8520
};


class bootsArmorItem_t : public armorItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c86c0
		virtual void	Update();									// 0x100c86e0
};


class beltArmorItem_t : public armorItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c8880
		virtual void	Update();									// 0x100c88a0
};


class breastplateArmorItem_t : public armorItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c8a40
		virtual void	Update();									// 0x100c8a60
};


class shoulderplatesArmorItem_t : public armorItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c8c00
		virtual void	Update();									// 0x100c8c20
};


class maskArmorItem_t : public armorItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c8dc0
		virtual void	Update();									// 0x100c8de0
};

#endif  // __ARMORITEM_H__
