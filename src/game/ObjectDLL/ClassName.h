// ClassName.h -- inline helpers for the class of an object. (The names are ours.)

#ifndef __CLASSNAME_H__
#define __CLASSNAME_H__

#include "cpp_server_de.h"

extern ServerDE	*g_pServerDE;

// The object is of the class, or of a class that comes from it.
inline bool IsClassName(char *pName, HOBJECT hObject)
{
	HCLASS hClass = g_pServerDE->GetClass(pName);
	HCLASS hObjClass = g_pServerDE->GetObjectClass(hObject);
	bool bIsClass = false;
	if(hClass)
		bIsClass = (g_pServerDE->IsKindOf(hObjClass, hClass) == DTRUE);
	return bIsClass;
}

// The dimensions of an animation. -1: the current animation.
inline void GetAnimDims(HOBJECT hObject, DVector *pMin, DVector *pMax, HMODELANIM hAnim)
{
	if(hAnim == ((HMODELANIM)-1))
		g_pServerDE->GetModelAnimUserDims(hObject, pMin, pMax, g_pServerDE->GetModelAnimation(hObject));
	else
		g_pServerDE->GetModelAnimUserDims(hObject, pMin, pMax, hAnim);
}

#endif  // __CLASSNAME_H__
