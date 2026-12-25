// WeaponType.h -- the data of the weapons. Not complete.
//
// object.lto 0x10053a90 to 0x10062000. The names are ours.

#ifndef __WEAPONTYPE_H__
#define __WEAPONTYPE_H__

#include "cpp_server_de.h"

// The size is 0x108.
class WeaponType
{
	public:

		void		ClearCounts();							// 0x10053a90
		float		GetDamage();							// 0x10053ad0
		float		GetDamage(float fMin, float fMax);		// 0x10053af0
		bool		IsBlocked(DVector vFrom, DVector vTo, float fDistance);	// 0x10053b20
		void		Cache();								// 0x10053eb0

		DBYTE		m_Unknown00[0x108];
};

extern WeaponType	g_DemonWeapon2;				// 0x10155cd8

// Sends the instant effect of an explosion. (0x100601e0)
void	SendExplosion(int nType, DVector vPos, DVector vNormal);

#endif  // __WEAPONTYPE_H__
