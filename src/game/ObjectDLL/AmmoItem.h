// AmmoItem.h -- ammoItem_t and the four types of ammo.
//
// object.lto 0x100c7550 to 0x100c8020. The names of the classes and of the
// properties are in the retail binary. The other names are ours.

#ifndef __AMMOITEM_H__
#define __AMMOITEM_H__

#include "PickupItem.h"

// The size is 0xf0.
class ammoItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c75d0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100c7800
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100c7790

		void			SetModel(ObjectCreate *pCreate);			// 0x100c76f0

		bool			m_bSmall;				// +0xe8
		bool			m_bMedium;				// +0xe9
		bool			m_bLarge;				// +0xea
		long			m_nCustomAmount;		// +0xec
};


class waterAmmoItem_t : public ammoItem_t
{
	public:

		DECLARE_GAMECLASS(waterAmmoItem_t)		// 0x100c79d0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c7a20
};


class fireAmmoItem_t : public ammoItem_t
{
	public:

		DECLARE_GAMECLASS(fireAmmoItem_t)		// 0x100c7bb0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c7c00
};


class airAmmoItem_t : public ammoItem_t
{
	public:

		DECLARE_GAMECLASS(airAmmoItem_t)		// 0x100c7db0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c7e00
};


class earthAmmoItem_t : public ammoItem_t
{
	public:

		DECLARE_GAMECLASS(earthAmmoItem_t)		// 0x100c7f90

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100c7fe0
};

#endif  // __AMMOITEM_H__
