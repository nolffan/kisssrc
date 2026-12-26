//------------------------------------------------------------------
//
//	FILE	  : changeflags.h
//
//	PURPOSE	  : The change flags of an object: SObjData::m_ChangeFlags,
//              ObjInfo::m_ChangeFlags, and the header of an object in
//              an update packet. The server and the client use them.
//
//	NOTE	  : The names of the 1.x engines where they agree. The KISS
//              names are after the texts of the client's
//              PrintPacketDebugInfo.
//
//------------------------------------------------------------------

#ifndef __CHANGEFLAGS_H__
#define __CHANGEFLAGS_H__


	#define CF_NEWOBJECT		(1<<0)
	#define CF_POSITION			(1<<1)
	#define CF_ROTATION			(1<<2)
	#define CF_FLAGS			(1<<3)
	#define CF_USERFLAGS_LO		(1<<4)	// KISS: the low word of m_UserFlags (server 0x10027f36)
	#define CF_MODELINFO		(1<<5)	// also the sprite clipper poly
	#define CF_COLORINFO		(1<<6)
	#define CF_OTHER			(1<<7)	// Not a flag: the header has a second byte.
	#define CF_ATTACHMENTS		(1<<8)	// also the hidden nodes
	#define CF_TELEPORT			(1<<9)
	#define CF_USERFLAGS_HI		(1<<10)	// KISS: the high word of m_UserFlags (server 0x10027f61)
	#define CF_SCALE			(1<<11)	// KISS (1.0: 1<<4)
	#define CF_FLAGS2			(1<<12)	// KISS: m_Flags2 and m_UserFlags2 (server 0x10028230)
	#define CF_DIMS				(1<<13)	// KISS (server 0x10024170)
	#define CF_CLIPFLAGS		(1<<14)	// KISS (server 0x1002422a)

	// ObjInfo::m_ChangeFlags: the client has the object (3.x name).
	#define CF_SENTINFO			0x8000	// KISS (1.0: 0x1000)

	#define CF_OTHERFLAGMASK	0x7F00	// The flags of the second byte.


#endif  // __CHANGEFLAGS_H__
