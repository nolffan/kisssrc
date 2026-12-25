// WeaponType.h -- the data of the weapons.
//
// object.lto 0x10053a90 to 0x10063f20. The names are ours.

#ifndef __WEAPONTYPE_H__
#define __WEAPONTYPE_H__

#include "GameEngine.h"
#include "ItemTypes.h"

// The end of the lists of models, animations, sprites and sounds.
#define WEAPONLIST_END		((char*)-1)

struct WeaponAnim
{
	char			*m_pName;
	int				m_nIndex;			// -1 if the index is not known
};

// The size is 0x58.
struct WeaponModel
{
	char			*m_pModel;			// +0x00
	char			*m_pSkin;			// +0x04
	WeaponAnim		m_Anims[10];		// +0x08
};

// The size is 0x104. Most of the vectors are for the client: the server does not read them.
class WeaponType
{
	public:

					WeaponType();								// 0x10053340
					~WeaponType();								// 0x1009c0e0

		void		ClearAnims();								// 0x10053a90
		float		GetDamage();								// 0x10053ad0
		float		GetDamage(float fMin, float fMax);			// 0x10053af0
		bool		IsBlocked(DVector vFrom, DVector vTo, HOBJECT hTarget);	// 0x10053b20
		void		Cache();									// 0x10053eb0

		int			m_nID;				// +0x00: an ItemID
		int			m_nAmmo;			// +0x04: an ItemID
		int			m_nCharacter;		// +0x08: the character that can use it, or -1
		bool		m_Unknown0c;
		int			m_Unknown10;
		DVector		m_Unknown14;
		DVector		m_Unknown20;		// possibly the scale of the model
		DVector		m_Unknown2c;
		DVector		m_Unknown38;
		float		m_Unknown44;
		int			m_Unknown48;		// not set by all types
		float		m_Unknown4c;
		DVector		m_Unknown50;		// possibly a color
		DVector		m_Unknown5c;		// not set by all types
		DVector		m_Unknown68;		// not set by all types
		float		m_Unknown74;
		DVector		m_Unknown78;		// possibly a color
		DVector		m_Unknown84;
		float		m_Unknown90;
		DVector		m_Unknown94;
		DVector		m_Unknowna0;
		DVector		m_Unknownac;
		float		m_Unknownb8;
		int			m_Unknownbc;
		int			m_nSlot;			// +0xc0: 1 to 6, the place in the order of the player. 0: no place
		int			m_Unknownc4;		// not set by all types
		int			m_nAmmoPerShot;		// +0xc8
		int			m_nShots;			// +0xcc: the rays of a shot, or the steps of a swing
		float		m_fStepTime;		// +0xd0: not set by all types
		DVector		m_vSpread;			// +0xd4: degrees
		float		m_fRange;			// +0xe0: not set by all types
		float		m_fReach;			// +0xe4: for the weapons that hit; not set by all types
		float		m_fMinDamage;		// +0xe8
		float		m_fMaxDamage;		// +0xec
		bool		m_Unknownf0;
		bool		m_Unknownf1;
		float		m_fRefireTime;		// +0xf4
		WeaponModel	*m_pModels;			// +0xf8
		char		**m_pSprites;		// +0xfc
		char		**m_pSounds;		// +0x100
};

// Each type has a class with a constructor only.
struct BeastClawsType : public WeaponType	{BeastClawsType();};	// 0x10053f80, 0x20082df0
struct DracoType : public WeaponType		{DracoType();};			// 0x10054cc0, 0x20083700
struct FistsType : public WeaponType		{FistsType();};			// 0x100561b0, 0x20086470
struct GalaxionType : public WeaponType		{GalaxionType();};		// 0x100569b0, 0x200868c0
struct MagmaCannonType : public WeaponType	{MagmaCannonType();};	// 0x10058d00, 0x20088c60
struct PunisherType : public WeaponType		{PunisherType();};		// 0x10059e70
struct ScourgeType : public WeaponType		{ScourgeType();};		// 0x1005ab10, 0x2008b7c0
struct SpiritLanceType : public WeaponType	{SpiritLanceType();};	// 0x1005b590, 0x2008e650
struct StargazeType : public WeaponType		{StargazeType();};		// 0x1005c880, 0x2008fff0
struct ThornBladeType : public WeaponType	{ThornBladeType();};	// 0x1005e080
struct TwisterType : public WeaponType		{TwisterType();};		// 0x1005ed90, 0x20093d70
struct WindBladeType : public WeaponType	{WindBladeType();};		// 0x100605d0, 0x20097600
struct ZeroCannonType : public WeaponType	{ZeroCannonType();};	// 0x100622f0, 0x20098b30

extern BeastClawsType	g_BeastClaws;		// 0x10155ba0
extern DracoType		g_Draco;			// 0x10155cd8
extern FistsType		g_Fists;			// 0x10155de0
extern GalaxionType		g_Galaxion;			// 0x10155f18
extern MagmaCannonType	g_MagmaCannon;		// 0x10156020
extern PunisherType		g_Punisher;			// 0x10156128
extern ScourgeType		g_Scourge;			// 0x10156230
extern SpiritLanceType	g_SpiritLance;		// 0x10156338
extern StargazeType		g_Stargaze;			// 0x10156470
extern ThornBladeType	g_ThornBlade;		// 0x10156578
extern TwisterType		g_Twister;			// 0x10156680
extern WindBladeType	g_WindBlade;		// 0x101567b8
extern ZeroCannonType	g_ZeroCannon;		// 0x101568c0

#endif  // __WEAPONTYPE_H__
