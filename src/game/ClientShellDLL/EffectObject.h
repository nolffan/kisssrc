// EffectObject.h -- the special effects delete their objects with these functions.
//
// The names are ours.

#ifndef __EFFECTOBJECT_H__
#define __EFFECTOBJECT_H__

#include "ClientObject.h"

inline void DeleteObjectRef(ObjectRef &object)
{
	if(object.m_hObject)
	{
		if(g_pObjectHook)
			g_pObjectHook->OnDelete(object);
		g_pClientDE->DeleteObject(object.m_hObject);
		object.m_hObject = 0;
	}
}

// The same for a member that is only a handle.
inline void DeleteObjectHandle(HLOCALOBJ &hObject)
{
	DeleteObjectRef(*(ObjectRef*)&hObject);
}

#endif  // __EFFECTOBJECT_H__
