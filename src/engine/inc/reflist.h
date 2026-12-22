//------------------------------------------------------------------
//
//	FILE	  : reflist.h
//
//	PURPOSE	  : ObjRefList: the list of the references to an object
//              (Model::m_ObjectRefs). When the object goes away, the
//              list calls the functions of each reference.
//
//	NOTE	  : KISS: new. LithTech 1.0 has a DLink and a struct bank
//              for this (objectmgr.cpp of Shogo). All the names are
//              ours. The addresses are KISS addresses. nreflist.cpp
//              is between netmgr.cpp and objectmgr.cpp in both
//              binaries.
//
//------------------------------------------------------------------

#ifndef __REFLIST_H__
#define __REFLIST_H__

	#include "bdefs.h"


	class ObjRefList;
	struct ObjRef;

	// a1: 0 = the object goes away.
	typedef DRESULT (*ObjRefFn)(ObjRefList *pList, ObjRef *pRef, DDWORD a1, void *a2);

	// The type of a reference: its function and the next type.
	struct ObjRefType
	{
		ObjRefFn		m_Fn;			// +0x00
		ObjRefType		*m_pNext;		// +0x04
	};

	// A reference.
	struct ObjRef
	{
		ObjRef()
		{
			m_pType = NULL;
			m_pUser = NULL;
			m_pNext = NULL;
		}

		ObjRefType		*m_pType;		// +0x00
		void			*m_pUser;		// +0x04
		ObjRef			*m_pNext;		// +0x08
	};


	class ObjRefList
	{
	public:

				ObjRefList();					// Client 0x1cedf80, server 0x1001cb4e
				~ObjRefList();					// Client 0x1cedf90, server 0x1001cb5c

		BOOL	Init(void *pUser);				// Client 0x1cedfa0, server 0x1001cb61
		void	Term();							// Client 0x1cedfc0, server 0x1001cb71

		// Calls the functions of all the references.
		DRESULT	Notify(DDWORD a1, void *a2);	// Client 0x1cedfe0, server 0x1001cb89

		void	Remove(ObjRef *pRef);			// Client 0x1cee030

		// The first reference with this type, or NULL.
		ObjRef*	Find(ObjRefType *pType);		// Client 0x1cee060

	public:

		ObjRef			*m_pHead;		// +0x00
		void			*m_pUser;		// +0x04
	};


	// lfileref.cpp (Client only): the references of the client files.
	extern ObjRefType	g_FileObjRefType;							// Client 0x1d430a0
	ObjRef*		CreateObjRef(ObjRefType *pType, void *pUser);		// Client 0x1cdac80
	DRESULT		AddObjRef(ObjRefList *pList, ObjRef *pRef);			// Client 0x1cdaca0


#endif  // __REFLIST_H__
