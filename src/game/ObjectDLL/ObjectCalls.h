// ObjectCalls.h -- inline helpers for the engine's functions of an object. (The names are ours.)
//
// The handle is a parameter of a small inline function, as in ObjectFlags.h.
// Some retail functions have the registers that this gives, and some have
// those of a direct call.

#ifndef __OBJECTCALLS_H__
#define __OBJECTCALLS_H__

#include "cpp_server_de.h"

extern ServerDE	*g_pServerDE;

inline void		SetNext(HOBJECT hObject, float fTime)				{g_pServerDE->SetNextUpdate(hObject, fTime);}
inline HMODELANIM	GetAnim(HOBJECT hObject, char *pName)			{return g_pServerDE->GetAnimIndex(hObject, pName);}
inline void		GetPos(HOBJECT hObject, DVector *pPos)				{g_pServerDE->GetObjectPos(hObject, pPos);}
inline void		SetPos(HOBJECT hObject, DVector *pPos)				{g_pServerDE->SetObjectPos(hObject, pPos);}
inline void		GetRot(HOBJECT hObject, DRotation *pRot)			{g_pServerDE->GetObjectRotation(hObject, pRot);}
inline void		SetRot(HOBJECT hObject, DRotation *pRot)			{g_pServerDE->SetObjectRotation(hObject, pRot);}
inline void		Remove(HOBJECT hObject)								{g_pServerDE->RemoveObject(hObject);}

#endif  // __OBJECTCALLS_H__
