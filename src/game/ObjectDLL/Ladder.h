// Ladder.h -- CLadder, a volume that a player can climb.
//
// object.lto 0x10032660 to 0x100329b0. The names of the functions and of the members are ours.

#ifndef __LADDER_H__
#define __LADDER_H__

#include "Volume.h"

// The size is 0x228.
class CLadder : public CVolume
{
	public:

						CLadder();			// 0x10032810
		virtual			~CLadder();		// 0x10032870

		DECLARE_GAMECLASS(CLadder)			// 0x10032790

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10032880
		virtual void	InitialUpdate(int nType);							// 0x10032920
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10032980
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10032950
		virtual void	ApplyGravity(ContainerPhysics *pPhysics)	{}		// 0x100d3d40

		DBYTE			m_nDir;				// +0x224: the yaw, 0 to 255
};

#endif  // __LADDER_H__
