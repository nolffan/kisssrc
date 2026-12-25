// Trap.h -- CTrap, the base class of the traps.
//
// object.lto 0x1004d6c0 to 0x1004d7a0. The names of the functions and of the members are ours.

#ifndef __TRAP_H__
#define __TRAP_H__

#include "BaseClass.h"

// The size is 0x58.
class CTrap : public CBaseClass
{
	public:

						CTrap(DBYTE nType=OT_WORLDMODEL);		// 0x1004d730
		virtual			~CTrap();								// 0x1004d770

		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004b4f0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004b4d0

		bool			m_bOn;					// +0x54
};

#endif  // __TRAP_H__
