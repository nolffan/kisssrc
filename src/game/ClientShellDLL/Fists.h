// Fists.h -- the fists, which are the weapon without a weapon.
//
// cshell.dll 0x20086750 to 0x20086870. The names are ours.

#ifndef __FISTS_H__
#define __FISTS_H__

#include "ClientWeapon.h"

// The size is 0x31c.
class FistsWeapon : public ClientWeapon
{
	public:

						FistsWeapon(CClientShell *pShell);				// 0x20086750
		virtual			~FistsWeapon()	{}								// 0x200867d0

		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x200867e0
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x20086800
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x20086820
};

#endif  // __FISTS_H__
