// OtherParts.h -- small parts of classes that the menus use, and that other files must have.
//
// Remove a class from this file when its own header is in the tree. The names are ours.

#ifndef __OTHERPARTS_H__
#define __OTHERPARTS_H__

#include "ClientGlobals.h"

// 0x200b73d0. The size is 0x10c.
class CameraSway
{
	public:

		DBYTE			m_Unknown000[0x108];
		bool			m_bStop;				// +0x108: true while the menus are open
};

// 0x2009f5b0. The size is 0x11c.
class HudMgr
{
	public:

		void			ReadKeys();				// 0x2009fa30
};

// 0x2009d890. The size is 0x80.
class WeaponMgr
{
	public:

		void			ReadSlots();			// 0x2009ed40
};

#endif  // __OTHERPARTS_H__
