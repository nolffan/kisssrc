// ClientObject.h -- a handle of an object of the client, and how to make and delete the object.
//
// cshell.dll 0x200b95d0 to 0x200b9900. The names are ours.

#ifndef __CLIENTOBJECT_H__
#define __CLIENTOBJECT_H__

#include "ClientGlobals.h"

// A handle that a function takes by value. The size is 4.
class ObjectRef
{
	public:

					ObjectRef()							{m_hObject = 0;}
					ObjectRef(HLOCALOBJ hObject)		{m_hObject = hObject;}			// 0x2007b5e0
					ObjectRef(const ObjectRef &other)	{m_hObject = other.m_hObject;}	// 0x2005ebf0
					operator HLOCALOBJ()				{return m_hObject;}

		void		Delete();									// 0x20072a40

		HLOCALOBJ	m_hObject;			// +0x00
};

// A handle that is a member of a class. The size is 4.
//
// Use it as a handle, and not m_hObject: only then the compiler makes the
// retail code, because this changes what the compiler expands inline.
class ObjectHandle
{
	public:

					ObjectHandle()						{m_hObject = 0;}		// 0x200b98f0
					ObjectHandle(HLOCALOBJ hObject)		{m_hObject = hObject;}
					operator HLOCALOBJ()				{return m_hObject;}

		void		AddFlags(DDWORD dwFlags)
		{
			DDWORD dwOld = g_pClientDE->GetObjectFlags(m_hObject);
			g_pClientDE->SetObjectFlags(m_hObject, dwOld | dwFlags);
		}

		void		RemoveFlags(DDWORD dwFlags)
		{
			DDWORD dwOld = g_pClientDE->GetObjectFlags(m_hObject);
			g_pClientDE->SetObjectFlags(m_hObject, dwOld & ~dwFlags);
		}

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

// Deletes the object, but keeps the handle.
inline void ObjectRef::Delete()
{
	if(g_pObjectHook)
		g_pObjectHook->OnDelete(*this);
	g_pClientDE->DeleteObject(m_hObject);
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

inline void SetObjectScale(HLOCALOBJ hObject, float x, float y, float z)
{
	DVector vScale(x, y, z);
	g_pClientDE->SetObjectScale(hObject, &vScale);
}

inline void SetObjectAlpha(HLOCALOBJ hObject, float fAlpha)
{
	float r, g, b, a;
	g_pClientDE->GetObjectColor(hObject, &r, &g, &b, &a);
	a = fAlpha;
	g_pClientDE->SetObjectColor(hObject, r, g, b, a);
}

// The test of the handle must not be in the inline function. Then the compiler
// does not keep the handle in a register, as in retail.
inline void DeleteHooked(HLOCALOBJ &hObject)
{
	if(g_pObjectHook)
		g_pObjectHook->OnDelete(ObjectRef(hObject));
	g_pClientDE->DeleteObject(hObject);
	hObject = 0;
}

// The same with the test. Retail uses it after a test of the handle.
inline void DestroyObject(HLOCALOBJ &hObject)
{
	if(hObject)
	{
		if(g_pObjectHook)
			g_pObjectHook->OnDelete(ObjectRef(hObject));
		g_pClientDE->DeleteObject(hObject);
		hObject = 0;
	}
}

#define DELETE_OBJECT(object)	{if((object).m_hObject) DeleteHooked((object).m_hObject);}

#endif  // __CLIENTOBJECT_H__
