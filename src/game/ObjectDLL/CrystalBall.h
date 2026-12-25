// CrystalBall.h -- CrystalBall, the ball of Raven.
//
// object.lto 0x10038c10 to 0x10038ec0. The names of the functions and of the members are ours.

#ifndef __CRYSTALBALL_H__
#define __CRYSTALBALL_H__

#include "BaseClass.h"

// The size is 0x54.
class CrystalBall : public CBaseClass
{
	public:

						CrystalBall(DBYTE nType=OT_NORMAL);		// 0x10038c80
		virtual			~CrystalBall()	{}

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10038ca0
		virtual void	InitialUpdate(int nType);							// 0x10038e10
		virtual void	Update();											// 0x10038e30
};

#endif  // __CRYSTALBALL_H__
