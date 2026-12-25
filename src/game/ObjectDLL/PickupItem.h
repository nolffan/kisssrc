// PickupItem.h -- pickupItem_t, the base of the items, and the items that are not weapons, ammo or armor.
//
// object.lto 0x100cb490 to 0x100ce6b0. The names of the classes and of the
// properties are in the retail binary. The other names are ours.

#ifndef __PICKUPITEM_H__
#define __PICKUPITEM_H__

#include "BaseClass.h"
#include "ItemTypes.h"
#include "Timer.h"

class CPlayerObj;

// The effect of an item. The second byte gives the type.
#define SFX_ITEM			0x41

// What put the item into the level.
#define NUM_ITEMSOURCES		4
#define ITEMSOURCE_NONE		5

// The number of the items from each source. (The names are ours.)
class ItemCounts
{
	public:

		void		Clear()
		{
			m_nAll = 0;
			m_nSource[0] = m_nSource[1] = m_nSource[2] = m_nSource[3] = 0;
		}
		void		Save(HMESSAGEWRITE hWrite);			// 0x100d8210
		void		Load(HMESSAGEREAD hRead);			// 0x100d8260

		int			m_nSource[NUM_ITEMSOURCES];			// +0x00
		int			m_nAll;								// +0x10: the sum
};
extern ItemCounts	g_ItemCounts;					// 0x1015bcc8

// The number of the items in the level that are not ammo or health.
extern int	g_nLevelItems;							// 0x1015b694
extern int	g_nLevelItemsTaken;						// 0x1015b698

// The respawn times of a multiplayer game. -1 if the item's own time is used.
extern float	g_fWeaponRespawnTime;				// 0x1013e5c0
extern float	g_fAmmoRespawnTime;					// 0x1013e5c4
extern float	g_fArmorRespawnTime;				// 0x1013e5c8
extern float	g_fPickupRespawnTime;				// 0x1013e5cc
extern float	g_fPowerupRespawnTime;				// 0x1013e5d0

// A function for an item that works when the player gets it.
typedef bool (*ItemUseFn)(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot);

extern ItemUseFn	g_ItemUseFns[NUM_ITEMS];		// 0x1013e818

struct ItemName
{
				ItemName()		{m_Name[0] = 0;}

		void	Set(char *pName)
		{
			if(pName && pName[0])
			{
				strncpy(m_Name, pName, sizeof(m_Name)-1);
				m_Name[sizeof(m_Name)-1] = 0;
			}
			else
				m_Name[0] = 0;
		}

	char		m_Name[32];
};

// The size is 0xe8.
class pickupItem_t : public CBaseClass
{
	public:

						pickupItem_t(DBYTE nType=OT_MODEL);			// 0x100cb740
		virtual			~pickupItem_t();							// 0x100cb820

		DECLARE_GAMECLASS(pickupItem_t)		// 0x100cb5a0

		char*			GetName();									// 0x100cb840

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cb850
		virtual void	InitialUpdate(int nType);					// 0x100cba40
		virtual void	Update();									// 0x100cbf10
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100cc120
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100cc930
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100cc7d0

		// Gives the item to the player. False if the player cannot use it.
		virtual bool	GiveTo(ObjectRef hObject, int nCount);		// 0x100cc530

		void			Respawn();									// 0x100cc080
		void			TouchPlayer(CPlayerObj *pPlayer);			// 0x100cc180
		void			Bounce(ObjectRef hObject, float fForce);	// 0x100cc2b0
		void			Remove(bool bForce);						// 0x100cc570
		void			SetRespawnPos(DVector *pPos);				// 0x100cc680
		void			SetRespawnSequence(bool bOn);				// 0x100cc6b0
		void			SendPickup(CPlayerObj *pPlayer);			// 0x100cc700
		void			SetLifetime(float fTime);					// 0x100cc780
		void			SetSource(int nSource);						// 0x100cc7a0

		void			SetRespawnTime(float fTime)
		{
			if(fTime != -1.0f)
				m_fRespawnTime = fTime;
		}

		ItemType		*m_pType;				// +0x54
		ItemName		m_Name;					// +0x58
		DBYTE			m_bRemoveIfOwned;		// +0x78: a weapon, on the first update
		bool			m_bWaitRespawn;			// +0x79
		float			m_fRespawnLeft;			// +0x7c
		bool			m_bSpawnImmediately;	// +0x80
		bool			m_bRespawnOnTimer;		// +0x81
		bool			m_bRespawnSequence;		// +0x82
		bool			m_bStopped;				// +0x83
		bool			m_bStopNext;			// +0x84
		bool			m_bFromLevel;			// +0x85
		Timer			m_Timer88;				// +0x88
		Timer			m_LifeTimer;			// +0x9c
		float			m_fLastTime;			// +0xb0
		bool			m_bRespawn;				// +0xb4
		float			m_fRespawnTime;			// +0xb8
		long			m_nCount;				// +0xbc
		DBYTE			m_Unknownc0[0xc];
		DVector			m_vRespawnPos;			// +0xcc
		bool			m_bRespawnSameSpot;		// +0xd8
		int				m_nSource;				// +0xdc
		float			m_fRemoveTime;			// +0xe0
		bool			m_bRemoveAtTime;		// +0xe4
};

// The list of all items.
void			AddPickupItem(pickupItem_t *pItem);			// 0x100cb660
pickupItem_t*	FindPickupItem(char *pName);				// 0x100cb690
void			RemovePickupItem(pickupItem_t *pItem);		// 0x100cb6f0


// The size is 0xf8.
class healthItem_t : public pickupItem_t
{
	public:

						healthItem_t();								// 0x100cce10

		DECLARE_GAMECLASS(healthItem_t)		// 0x100ccd90

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cce40
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100cd0f0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100cd0b0

		void			SetModel(ObjectCreate *pCreate);			// 0x100ccf50

		long			m_bSmall;				// +0xe8
		long			m_bMedium;				// +0xec
		long			m_bLarge;				// +0xf0
		long			m_nCustomAmount;		// +0xf4
};


// The black diamond. (ITEM_BLACKDIAMOND)
class powerShardItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cd230
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100cd2a0
};


class bloodRoseItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cd4c0
};


// The angel charm. (ITEM_ANGELCHARM)
class invulnerabilityItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cd650
};


struct ItemFilename
{
				ItemFilename()		{m_Name[0] = 0;}

		void	Set(char *pName)
		{
			if(pName && pName[0])
			{
				strncpy(m_Name, pName, sizeof(m_Name)-1);
				m_Name[sizeof(m_Name)-1] = 0;
			}
			else
				m_Name[0] = 0;
		}

	char		m_Name[256];
};

// The size is 0x1e8.
class pamphletItem_t : public pickupItem_t
{
	public:

						pamphletItem_t();							// 0x100cd830

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cd860
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100cda50
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100cda20
		virtual bool	GiveTo(ObjectRef hObject, int nCount);		// 0x100cd8c0

		ItemFilename	m_Filename;				// +0xe8
};


class rageOrbItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cdc10
};


class purifierItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cddb0
};


class chaosHeartItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100cdf60
};


class hawkEyesItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ce100
};


class crystalBallItem_t : public pickupItem_t
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ce2a0
};


class ultimateWeaponItem_t : public pickupItem_t
{
	public:

		DECLARE_GAMECLASS(ultimateWeaponItem_t)		// 0x100ce3c0, 0x100ce440

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ce490
		virtual void	InitialUpdate(int nType);					// 0x100ce4b0
};


// The functions of g_ItemUseFns that are in other files.
bool	UseArmor(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot);			// 0x100c8310
bool	UseJackInTheBox(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot);	// 0x100c9000
bool	UsePickupTrigger(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot);	// 0x100cb0a0

#endif  // __PICKUPITEM_H__
