// NightmareHead.h -- CNightmareHead, the head of the CNightmareFetus.
//
// object.lto 0x1000c0a0 to 0x1000c190 and 0x1000fa20 to 0x1000fde0. The names
// are ours, but for the name of the class.

#ifndef __NIGHTMAREHEAD_H__
#define __NIGHTMAREHEAD_H__

#include "BaseClass.h"

// The size is 0x60.
class CNightmareHead : public CBaseClass
{
	public:

						CNightmareHead();							// 0x1000fa20
		virtual			~CNightmareHead();							// 0x1000fa70

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1000fb00
		virtual void	InitialUpdate(int nType);					// 0x1000fbf0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x1000fc60
		virtual bool	Unknown22();								// 0x1000fc90

		DECLARE_GAMECLASS(CNightmareHead)							// 0x1000c370, 0x1000c3f0

		void			SetAnim(char *pName, bool bLoop);			// 0x1000fcc0

		HOBJECT			m_hFetus;				// +0x54
		HMODELANIM		m_hAnim;				// +0x58
		bool			m_bLoop;				// +0x5c
		bool			m_bRestartAnim;			// +0x5d
};

#endif  // __NIGHTMAREHEAD_H__
