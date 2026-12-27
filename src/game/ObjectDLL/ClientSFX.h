// ClientSFX.h -- ClientSFX, the base of the objects that only the clients show.
//
// object.lto 0x100d6b30 to 0x100d6c40.

#ifndef __CLIENTSFX_H__
#define __CLIENTSFX_H__

#include "BaseClass.h"

// The size is 0x54.
class ClientSFX : public CBaseClass
{
	public:

						ClientSFX(DBYTE nType=0);		// 0x100d6c20
		virtual			~ClientSFX()	{}	// 0x100f7f70
};

#endif  // __CLIENTSFX_H__
