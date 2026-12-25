// RotatingObject.cpp -- CRotatingObject, the base class of the brushes that turn.
//
// object.lto 0x1004b410 to 0x1004b510.

#include "RotatingObject.h"


BEGIN_CLASS(CRotatingObject)
END_CLASS_DEFAULT_FLAGS(CRotatingObject, CBaseClass, NULL, NULL, 0)


CRotatingObject::CRotatingObject(DBYTE nType) : CBaseClass(nType)
{
}


CRotatingObject::~CRotatingObject()
{
}


void CRotatingObject::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
}


void CRotatingObject::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
}
