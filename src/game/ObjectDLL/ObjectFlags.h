// ObjectFlags.h -- inline helpers for the flags of an object. (The names are ours.)
//
// The handle is a parameter of a small inline function. This gives the
// registers of the retail code: a direct call of the engine's function, or a
// member function that reads m_hObject, does not.

#ifndef __OBJECTFLAGS_H__
#define __OBJECTFLAGS_H__

#include "cpp_server_de.h"

extern ServerDE	*g_pServerDE;

inline DDWORD	GetFlags(HOBJECT hObject)			{return g_pServerDE->GetObjectFlags(hObject);}
inline DDWORD	GetFlags2(HOBJECT hObject)			{return g_pServerDE->GetObjectFlags2(hObject);}
inline DDWORD	GetUserFlags(HOBJECT hObject)		{return g_pServerDE->GetObjectUserFlags(hObject);}
inline DDWORD	GetUserFlags2(HOBJECT hObject)		{return g_pServerDE->GetObjectUserFlags2(hObject);}

inline void		SetFlags(HOBJECT hObject, DDWORD dwFlags)		{g_pServerDE->SetObjectFlags(hObject, dwFlags);}
inline void		SetFlags2(HOBJECT hObject, DDWORD dwFlags)		{g_pServerDE->SetObjectFlags2(hObject, dwFlags);}
inline void		SetUserFlags(HOBJECT hObject, DDWORD dwFlags)	{g_pServerDE->SetObjectUserFlags(hObject, dwFlags);}
inline void		SetUserFlags2(HOBJECT hObject, DDWORD dwFlags)	{g_pServerDE->SetObjectUserFlags2(hObject, dwFlags);}

// Use this where retail loads the time with fld.
inline void		SetNextUpdate(HOBJECT hObject, float fTime)		{g_pServerDE->SetNextUpdate(hObject, fTime);}

// SetModelFilenames of the engine, as the game calls it. All callers in the
// game give a fourth parameter, the environment map or NULL, but the header of
// the engine does not have it.
typedef DRESULT	(*SetModelFilesFn)(HOBJECT hObject, char *pModel, char *pSkin, char *pEnvMap);
inline void		SetModelFiles(HOBJECT hObject, char *pModel, char *pSkin, char *pEnvMap)
{
	((SetModelFilesFn)g_pServerDE->SetModelFilenames)(hObject, pModel, pSkin, pEnvMap);
}

#endif  // __OBJECTFLAGS_H__
