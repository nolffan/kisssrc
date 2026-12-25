// NullObject.cpp -- CNullObject, an object without a function.
//
// object.lto 0x10049490 to 0x10049530.

#include "NullObject.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CNullObject)
END_CLASS_DEFAULT_FLAGS(CNullObject, CBaseClass, NULL, NULL, 0)


void CNullObject::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	*pCreate->m_pUnknown04 |= 2;
}
