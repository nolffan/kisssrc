// LightFlare.h -- LightFlare, a flare of a light.
//
// object.lto 0x10048d10 to 0x100491a0. The names of the functions and of the members are ours.

#ifndef __LIGHTFLARE_H__
#define __LIGHTFLARE_H__

#include "BaseClass.h"

// The size is 0x60.
class LightFlare : public CBaseClass
{
	public:

						LightFlare(DBYTE nType=OT_SPRITE);		// 0x10048d80
		virtual			~LightFlare();							// 0x10048dd0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10048e00
		virtual void	InitialUpdate(int nType);							// 0x10049060
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10049170
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10030d10

		bool			m_bFade;				// +0x54: fade in and out
		bool			m_bBlink;				// +0x55
		float			m_fTimeOn;				// +0x58
		float			m_fTimeOff;				// +0x5c
};

#endif  // __LIGHTFLARE_H__
