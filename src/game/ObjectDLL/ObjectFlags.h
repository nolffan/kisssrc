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

// The parameters make the compiler copy the numbers with the FPU, as retail does.
inline void		SetColor(HOBJECT hObject, float r, float g, float b, float a)
{
	g_pServerDE->SetObjectColor(hObject, r, g, b, a);
}

inline DBOOL	GetColor(HOBJECT hObject, float *r, float *g, float *b, float *a)
{
	return g_pServerDE->GetObjectColor(hObject, r, g, b, a);
}

inline void		SetObjectDims(HOBJECT hObject, DVector *pMin, DVector *pMax, DDWORD dwFlags)
{
	g_pServerDE->Physics()->SetObjectDims(hObject, pMin, pMax, dwFlags);
}

inline HMODELANIM	GetAnim(HOBJECT hObject, char *pName)
{
	return g_pServerDE->GetAnimIndex(hObject, pName);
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
