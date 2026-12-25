// MoveMgr.h -- the movement of the player: the client moves the player and tells the server. Partial.
//
// The class (cshell.dll 0x200ba5a0 to 0x200be7d0) belongs to another file: only
// what the effects use is here. The names are ours.

#ifndef __MOVEMGR_H__
#define __MOVEMGR_H__

#include "ClientGlobals.h"

class MoveMgr
{
	public:

		void			MoveTo(DVector *pPos);						// 0x200bcb50

		DDWORD			m_Unknown00[14];
		HLOCALOBJ		m_hObject;			// +0x38: the object that the client moves
};

#endif  // __MOVEMGR_H__
