// ShellParts.h -- the parts of the client shell that have no header of their own yet.
//
// Each class here has only the members that the files of the shell use. The
// names are ours. When the full class is written, its header replaces the
// class here.

#ifndef __SHELLPARTS_H__
#define __SHELLPARTS_H__

#include "ClientGlobals.h"

#ifndef __CLIENTOBJECT_H__
// A handle that functions take by value. The size is 4.
class ObjectRef
{
	public:

					ObjectRef()							{m_hObject = 0;}
					ObjectRef(HLOCALOBJ hObject)		{m_hObject = hObject;}
					ObjectRef(const ObjectRef &other)	{m_hObject = other.m_hObject;}

		HLOCALOBJ	m_hObject;
};

// Something that must know when the client deletes an object.
class ObjectHook
{
	public:

		virtual void	OnDelete(ObjectRef object) = 0;
};

extern ObjectHook	*g_pObjectHook;		// 0x201c5d64
extern HLOCALOBJ	g_hMadeObject;		// 0x201d91e0: what MakeObject made last

// The same as CreateObject. It has its own variable.
inline HLOCALOBJ MakeObject(ObjectCreateStruct *pStruct)
{
	g_TickCounters.Start(g_nCreateTicks);
	g_hMadeObject = g_pClientDE->CreateObject(pStruct);
	g_TickCounters.Stop(g_nCreateTicks);
	return g_hMadeObject;
}
#endif

#ifndef __WEAPONMGR_H__
// 0x2009d890. The size is 0x80.
class WeaponMgr
{
	public:

		DBYTE		m_Unknown00[0x6c];
		DVector		m_vAimPoint;		// +0x6c: what the crosshair is on
		DBYTE		m_Unknown78[8];
};
#endif

// To delete an object that the hook must know about.
inline void DeleteHooked(HLOCALOBJ &hObject)
{
	if(g_pObjectHook)
		g_pObjectHook->OnDelete(ObjectRef(hObject));
	g_pClientDE->DeleteObject(hObject);
	hObject = 0;
}

#endif  // __SHELLPARTS_H__
