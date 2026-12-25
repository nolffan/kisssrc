// EffectObject.h -- the part of ObjectRef that the special effects use.
//
// ObjectRef belongs to ClientObject.h of the weapons, which has all of its
// functions. This file has the same guard, so that a source file gets only one
// of the two. The names are ours.

#ifndef __CLIENTOBJECT_H__
#define __CLIENTOBJECT_H__

#include "ClientGlobals.h"

// The size is 4. Many functions take it by value.
class ObjectRef
{
	public:

					ObjectRef()							{m_hObject = 0;}				// 0x200b98f0
					ObjectRef(HLOCALOBJ hObject)		{m_hObject = hObject;}			// 0x2007b5e0
					ObjectRef(const ObjectRef &other)	{m_hObject = other.m_hObject;}	// 0x2005ebf0

		HLOCALOBJ	m_hObject;			// +0x00
};

// A handle that is a member of a class. ClientObject.h has the rest of it.
class ObjectHandle
{
	public:

		// These are for a model.
		void		HideNode(char *pName, bool bHide);		// 0x200b95d0
		char*		FindNode(char *pName);					// 0x200b96c0: the name in the model, or NULL
		void		SetScale(float fScale);					// 0x200b9820

		HLOCALOBJ	m_hObject;			// +0x00
};

// Something that must know when the client deletes an object. Only slot 0 is known.
class ObjectHook
{
	public:

		virtual void	OnDelete(ObjectRef object) = 0;
};

extern ObjectHook	*g_pObjectHook;		// 0x201c5d64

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

inline void SetObjectAlpha(HLOCALOBJ hObject, float fAlpha)
{
	float r, g, b, a;
	g_pClientDE->GetObjectColor(hObject, &r, &g, &b, &a);
	a = fAlpha;
	g_pClientDE->SetObjectColor(hObject, r, g, b, a);
}

extern HLOCALOBJ	g_hMadeObject;		// 0x201d91e0: what MakeObject made last

// The same as CreateObject. It has its own variable.
inline HLOCALOBJ MakeObject(ObjectCreateStruct *pStruct)
{
	g_TickCounters.Start(g_nCreateTicks);
	g_hMadeObject = g_pClientDE->CreateObject(pStruct);
	g_TickCounters.Stop(g_nCreateTicks);
	return g_hMadeObject;
}

#endif  // __CLIENTOBJECT_H__
