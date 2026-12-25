// BaseStargrave.cpp -- CBaseStargrave, the base of the objects of the Stargrave boss.
//
// object.lto 0x10001000 to 0x10001140. CStargrave gives this class as its
// parent, but its C++ base is CBaseAI.

#include "BaseStargrave.h"


BEGIN_CLASS(CBaseStargrave)
END_CLASS_DEFAULT_FLAGS(CBaseStargrave, CBaseClass, NULL, NULL, 0)


CBaseStargrave::CBaseStargrave(DBYTE nType) : CBaseClass(nType)
{
}


CBaseStargrave::~CBaseStargrave()
{
}
