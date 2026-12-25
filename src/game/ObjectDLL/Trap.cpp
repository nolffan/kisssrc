// Trap.cpp -- CTrap, the base class of the traps.
//
// object.lto 0x1004d6c0 to 0x1004d7a0.

#include "Trap.h"


BEGIN_CLASS(CTrap)
END_CLASS_DEFAULT_FLAGS(CTrap, CBaseClass, NULL, NULL, 0)


CTrap::CTrap(DBYTE nType) : CBaseClass(nType)
{
	m_bOn = false;
}


CTrap::~CTrap()
{
}


void CTrap::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
}


void CTrap::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
}
