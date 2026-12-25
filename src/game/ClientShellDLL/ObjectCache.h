// ObjectCache.h -- objects that the client does not delete, but uses again.
//
// cshell.dll 0x200da030 to 0x200daac0. The names are ours. Nothing makes an
// ObjectCache: no code writes g_pObjectHook, which is a pointer to one.

#ifndef __OBJECTCACHE_H__
#define __OBJECTCACHE_H__

#include <math.h>
#include "ClientGlobals.h"
#include "ObjectCreate.h"
#include "ShellParts.h"

// An object, and the next one of the list.
struct CachedObject
{
					CachedObject()		{m_hObject = 0; m_pNext = 0;}
					~CachedObject()
	{
		if(m_hObject)
			g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
	}

	HLOCALOBJ		m_hObject;				// +0x00
	CachedObject	*m_pNext;				// +0x04
};

class CachedList
{
	public:

						CachedList()		{m_pFirst = 0;}
						~CachedList()							// 0x200da0c0
		{
			CachedObject *pNext;
			for(CachedObject *pItem = m_pFirst; pItem; pItem = pNext)
			{
				pNext = pItem->m_pNext;
				delete pItem;
			}
			m_pFirst = 0;
		}

		void			Add(CachedObject *pItem);				// 0x200da740
		CachedObject*	Remove(HLOCALOBJ hObject);				// 0x200daa70: NULL if it is not in the list

		CachedObject	*m_pFirst;			// +0x00
};

// The lists of the objects in use. The handle gives the number of the list.
struct CachedTable
{
	CachedList*		GetList(HLOCALOBJ hObject)
	{
		float fPart = (float)((DDWORD)hObject & 0xffff) * 0.618034f;
		fPart = fPart - (float)floor(fPart);
		return &m_pLists[(int)(fPart * (float)m_nLists)];
	}

	CachedList		*m_pLists;				// +0x00
	int				m_nLists;				// +0x04
};

// The free objects of one type. The size is 0x08.
class FreeObjects
{
	public:

		virtual CachedObject*	Get(ObjectCreateStruct *pStruct) = 0;	// NULL if there is no free object

		void			Add(CachedObject *pItem)
		{
			if(!m_pFirst)
			{
				pItem->m_pNext = 0;
				m_pFirst = pItem;
			}
			else
			{
				pItem->m_pNext = m_pFirst;
				m_pFirst = pItem;
			}
		}

		CachedObject*	TakeFirst()
		{
			if(!m_pFirst)
				return 0;
			CachedObject *pItem = m_pFirst;
			m_pFirst = pItem->m_pNext;
			return pItem;
		}

		CachedObject	*m_pFirst;			// +0x04
};

class FreeSprites : public FreeObjects
{
	public:

		HLOCALOBJ				Make();									// 0x200da110
		virtual CachedObject*	Get(ObjectCreateStruct *pStruct);		// 0x200da270
};

class FreeModels : public FreeObjects
{
	public:

		HLOCALOBJ				Make();									// 0x200da290
		virtual CachedObject*	Get(ObjectCreateStruct *pStruct);		// 0x200da3f0
};

class FreeLines : public FreeObjects
{
	public:

		HLOCALOBJ				Make();									// 0x200da410
		virtual CachedObject*	Get(ObjectCreateStruct *pStruct);		// 0x200da550
};

class ObjectCache
{
	public:

		HLOCALOBJ		Create(ObjectCreate *pCreate);					// 0x200da570
		HLOCALOBJ		Create(ObjectCreateStruct *pStruct);			// 0x200da770
		int				Delete(HLOCALOBJ hObject);						// 0x200da930: 0 if it keeps the object

	private:

		HLOCALOBJ		Use(CachedObject *pItem)
		{
			CachedList *pList = m_pUsed->GetList(pItem->m_hObject);
			if(!pList->m_pFirst)
			{
				pItem->m_pNext = 0;
				pList->m_pFirst = pItem;
			}
			else
				pList->Add(pItem);
			return pItem->m_hObject;
		}

		FreeModels		m_Models;			// +0x00
		FreeSprites		m_Sprites;			// +0x08
		FreeLines		m_Lines;			// +0x10
		CachedTable		*m_pUsed;			// +0x18
};

#endif  // __OBJECTCACHE_H__
