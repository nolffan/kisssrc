// JumpStart.h -- CJumpStart, a place where a player or a monster can jump far.
//
// object.lto 0x1008ede0 to 0x1008f290. The names of the members are ours.

#ifndef __JUMPSTART_H__
#define __JUMPSTART_H__

#include "BaseClass.h"

#define JUMPTARGET_LEN	127

// The size is 0xfc.
class CJumpStart : public CBaseClass
{
	public:

						CJumpStart();									// 0x1008eed0
						~CJumpStart();	// 0x1008ef30

		DECLARE_GAMECLASS(CJumpStart)									// 0x1008ee50

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1008ef40
		virtual void	InitialUpdate(int nType);						// 0x1008f060
		virtual void	Update();										// 0x1008f130

		bool			IsInside(DVector *pPos);						// 0x1008f1d0

		float			m_fRadius;				// +0x54
		float			m_fArcCos;				// +0x58
		DVector			m_vForward;				// +0x5c
		char			m_JumpTarget[JUMPTARGET_LEN];	// +0x68
		long			m_nDoubleJumpChance;	// +0xe8
		DVector			m_vTarget;				// +0xec
		bool			m_bInvalid;				// +0xf8
};

#endif  // __JUMPSTART_H__
