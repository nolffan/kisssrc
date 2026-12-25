// WeaponItem.h -- weaponItem_t and the weapons that a player can pick up.
//
// object.lto 0x100ce6b0 to 0x100cf510. The names of the classes and of the
// properties are in the retail binary. The other names are ours.

#ifndef __WEAPONITEM_H__
#define __WEAPONITEM_H__

#include "PickupItem.h"

class weaponItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ce7b0
};


class magmaCannonItem_t : public weaponItem_t
{
	public:

		DECLARE_GAMECLASS(magmaCannonItem_t)		// 0x100ce930

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ce980
};


class zeroCannonItem_t : public weaponItem_t
{
	public:

		DECLARE_GAMECLASS(zeroCannonItem_t)		// 0x100ceb00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ceb50
};


class scourgeItem_t : public weaponItem_t
{
	public:

		DECLARE_GAMECLASS(scourgeItem_t)		// 0x100cecd0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ced20
};


class windbladeItem_t : public weaponItem_t
{
	public:

		DECLARE_GAMECLASS(windbladeItem_t)		// 0x100ceea0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ceef0
};


class galaxionItem_t : public weaponItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cf070
};


class stargazeItem_t : public weaponItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cf1f0
};


class dracoItem_t : public weaponItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cf370
};


class spiritlanceItem_t : public weaponItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cf4f0
};

#endif  // __WEAPONITEM_H__
