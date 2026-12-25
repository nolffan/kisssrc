// CameraSway.h -- the movement and the color of the camera. Partial.
//
// The class (cshell.dll 0x200b73d0) belongs to another part: only what the
// effects use is here. The names are ours.

#ifndef __CAMERASWAY_H__
#define __CAMERASWAY_H__

#include "cpp_clientshell_de.h"

// The size is 0x10c.
class CameraSway
{
	public:

		void			AddFlash(DVector vColor, float fTime);	// 0x200b75e0

		DDWORD			m_Unknown0[67];
};

#endif  // __CAMERASWAY_H__
