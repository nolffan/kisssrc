// Grapple.h -- the things that a player can grapple.
//
// object.lto 0x100dbd60 to 0x100dc5d0. The names of the members are ours.

#ifndef __GRAPPLE_H__
#define __GRAPPLE_H__

#include "BaseClass.h"
#include "Timer.h"

// The size is 0x80.
class grapple_t : public CBaseClass
{
	public:

						grapple_t(DBYTE nType=OT_MODEL);				// 0x100dbea0
		virtual			~grapple_t();	// 0x100dbf30

		void			PreCreate(ObjectCreate *pCreate, int nType);	// 0x100dbf40
		void			InitialUpdate(int nType);						// 0x100dc020
		DBYTE			Unknown26()						{return true;}	// 0x100dbf00

		bool			m_bFlash;				// +0x54: the property FlashObject
		Timer			m_Timer1;				// +0x58: not used
		Timer			m_Timer2;				// +0x6c: not used
};

class hookGrapple_t : public grapple_t
{
	public:

		void			PreCreate(ObjectCreate *pCreate, int nType);	// 0x100dc1f0
};

class ringGrapple_t : public grapple_t
{
	public:

		void			PreCreate(ObjectCreate *pCreate, int nType);	// 0x100dc390
};

class rootGrapple_t : public grapple_t
{
	public:

		void			PreCreate(ObjectCreate *pCreate, int nType);	// 0x100dc540
};

#endif  // __GRAPPLE_H__
