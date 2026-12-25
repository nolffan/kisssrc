// SaveGameObject.cpp -- CSaveGameObject, the base of the objects that only save data.
//
// object.lto 0x100f91a0 to 0x100f92e0.

#include "SaveGameObject.h"


BEGIN_CLASS(CSaveGameObject)
END_CLASS_DEFAULT_FLAGS(CSaveGameObject, CBaseClass, NULL, NULL, CF_HIDDEN)


CSaveGameObject::CSaveGameObject() : CBaseClass(OT_NORMAL)
{
}


CSaveGameObject::~CSaveGameObject()
{
}


void CSaveGameObject::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
}


void CSaveGameObject::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
}
