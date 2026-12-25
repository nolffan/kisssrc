// ObjectFlags.h -- inline helpers for the flags of an object. (The names are ours.)
//
// The handle is a parameter of a small inline function. This gives the
// registers of the retail code: a direct call of the engine's function, or a
// member function that reads m_hObject, does not.

#ifndef __OBJECTFLAGS_H__
#define __OBJECTFLAGS_H__

#include "cpp_server_de.h"
#include "ObjectCalls.h"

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

inline void		SetObjectDims(HOBJECT hObject, DVector *pMin, DVector *pMax, DDWORD dwFlags)
{
	g_pServerDE->Physics()->SetObjectDims(hObject, pMin, pMax, dwFlags);
}

// The animation that plays.
inline HMODELANIM	GetCurAnim(HOBJECT hObject)
{
	return g_pServerDE->GetModelAnimation(hObject);
}

// The size of the model in an animation.
inline void		GetDimsOfAnim(HOBJECT hObject, DVector *pMin, DVector *pMax, HMODELANIM hAnim)
{
	g_pServerDE->GetModelAnimUserDims(hObject, pMin, pMax, hAnim);
}

inline char*	GetNameOf(HOBJECT hObject)
{
	return g_pServerDE->GetObjectName(hObject);
}

inline void		SetUpdateOf(HOBJECT hObject, float fTime)
{
	g_pServerDE->SetNextUpdate(hObject, fTime);
}

inline DBOOL	GetNodePos(HOBJECT hObject, char *pNode, DVector *pPos, DRotation *pRot)
{
	return g_pServerDE->GetModelNodeTransform(hObject, pNode, pPos, pRot);
}

#endif  // __OBJECTFLAGS_H__
