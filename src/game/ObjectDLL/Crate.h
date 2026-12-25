// Crate.h -- CCrate, a window that can have a crate above it.
//
// object.lto 0x1003c0a0 to 0x1003c420. The names of the functions and of the members are ours.

#ifndef __CRATE_H__
#define __CRATE_H__

#include "Window.h"

// The size is 0x37c.
class CCrate : public CWindow
{
	public:

						CCrate();								// 0x1003c1f0
		virtual			~CCrate();								// 0x1003c230

		DECLARE_GAMECLASS(CCrate)
		DECLARE_FROMOBJECT(CCrate)								// 0x1003c190

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1003c240
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1003c3c0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1003c390
		virtual void	Unknown20(DamageInfo *pDamage);						// 0x1003c290

		CCrate*			FindTop(CCrate *pStart);				// 0x1003c2e0

		FixedString<256>	m_AboveName;		// +0x27c
};

#endif  // __CRATE_H__
