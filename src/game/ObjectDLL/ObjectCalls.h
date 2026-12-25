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

inline HMODELANIM	GetModelAnim(HOBJECT hObject)						{return g_pServerDE->GetModelAnimation(hObject);}
inline void		SetModelAnim(HOBJECT hObject, HMODELANIM hAnim)		{g_pServerDE->SetModelAnimation(hObject, hAnim);}

inline bool		GetColor(HOBJECT hObject, float *r, float *g, float *b, float *a)
{
	return g_pServerDE->GetObjectColor(hObject, r, g, b, a) ? true : false;
}

inline void		SetColor(HOBJECT hObject, float r, float g, float b, float a)
{
	g_pServerDE->SetObjectColor(hObject, r, g, b, a);
}

// Keeps the color.
inline void		SetAlphaOf(HOBJECT hObject, float fAlpha)
{
	float r, g, b, a;
	if(GetColor(hObject, &r, &g, &b, &a))
		SetColor(hObject, r, g, b, fAlpha);
}

inline void		CopyVec(DVector *pDest, DVector *pSrc)				{*pDest = *pSrc;}
inline void		CopyRot(DRotation *pDest, DRotation *pSrc)			{*pDest = *pSrc;}
inline void		SetVec(DVector *pDest, float x, float y, float z)	{pDest->x = x; pDest->y = y; pDest->z = z;}
inline void		SetVecAll(DVector *pDest, float f)					{pDest->x = pDest->y = pDest->z = f;}

#endif  // __OBJECTCALLS_H__
