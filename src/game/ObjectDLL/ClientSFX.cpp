// ClientSFX.cpp -- ClientSFX, the base of the objects that only the clients show.
//
// object.lto 0x100d6b30 to 0x100d6c40.

#include "ClientSFX.h"


BEGIN_CLASS(ClientSFX)
END_CLASS_DEFAULT_FLAGS(ClientSFX, CBaseClass, NULL, NULL, CF_HIDDEN)


ClientSFX::ClientSFX(DBYTE nType) : CBaseClass(nType)
{
}
