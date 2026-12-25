// ObjectCache.cpp -- objects that the client does not delete, but uses again.
//
// cshell.dll 0x200da030 to 0x200daac0. The names are ours.

#include <string.h>
#include "ObjectCache.h"

ObjectHook	*g_pObjectHook;



HLOCALOBJ FreeSprites::Make()
{
	ObjectCreateStruct createStruct;
	INIT_OBJECTCREATESTRUCT(createStruct);

	createStruct.m_ObjectType = OT_SPRITE;
	strncpy(createStruct.m_Filename, "sprites/default.spr", MAX_CS_FILENAME_LEN);
	createStruct.m_Filename[MAX_CS_FILENAME_LEN] = 0;
	return MakeObject(&createStruct);
}


CachedObject* FreeSprites::Get(ObjectCreateStruct *pStruct)
{
	return TakeFirst();
}


// RETAIL BUG: the type is not OT_MODEL.
HLOCALOBJ FreeModels::Make()
{
	ObjectCreateStruct createStruct;
	INIT_OBJECTCREATESTRUCT(createStruct);

	createStruct.m_ObjectType = OT_SPRITE;
	strncpy(createStruct.m_Filename, "models/default.abc", MAX_CS_FILENAME_LEN);
	createStruct.m_Filename[MAX_CS_FILENAME_LEN] = 0;
	return MakeObject(&createStruct);
}


CachedObject* FreeModels::Get(ObjectCreateStruct *pStruct)
{
	return TakeFirst();
}


HLOCALOBJ FreeLines::Make()
{
	ObjectCreateStruct createStruct;
	INIT_OBJECTCREATESTRUCT(createStruct);

	createStruct.m_ObjectType = OT_LINESYSTEM;
	return MakeObject(&createStruct);
}


CachedObject* FreeLines::Get(ObjectCreateStruct *pStruct)
{
	return TakeFirst();
}


HLOCALOBJ ObjectCache::Create(ObjectCreate *pCreate)
{
	CachedObject *pItem;

	switch(pCreate->m_pStruct->m_ObjectType)
	{
		case OT_MODEL:
			pItem = m_Models.Get(pCreate);
			if(!pItem)
				break;
			return Use(pItem);
		case OT_SPRITE:
			pItem = m_Sprites.Get(pCreate);
			if(!pItem)
				break;
			return Use(pItem);
		case OT_LINESYSTEM:
			pItem = m_Lines.Get(pCreate);
			if(!pItem)
				break;
			return Use(pItem);
		default:
			return CreateObject(pCreate);
	}
	return 0;
}


void CachedList::Add(CachedObject *pItem)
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


HLOCALOBJ ObjectCache::Create(ObjectCreateStruct *pStruct)
{
	CachedObject *pItem;

	switch(pStruct->m_ObjectType)
	{
		case OT_MODEL:
			pItem = m_Models.Get(pStruct);
			if(!pItem)
				break;
			return Use(pItem);
		case OT_SPRITE:
			pItem = m_Sprites.Get(pStruct);
			if(!pItem)
				break;
			return Use(pItem);
		case OT_LINESYSTEM:
			pItem = m_Lines.Get(pStruct);
			if(!pItem)
				break;
			return Use(pItem);
		default:
			return MakeObject(pStruct);
	}
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ObjectCache::Delete   [0x200da930]
//
//	NOTE:		RETAIL BUG: if the list has one object, it takes that one
//				and does not compare the handle.
// ----------------------------------------------------------------------- //

int ObjectCache::Delete(HLOCALOBJ hObject)
{
	CachedList *pList = m_pUsed->GetList(hObject);
	CachedObject *pItem = pList->m_pFirst;
	if(pItem)
	{
		if(!pItem->m_pNext)
			pList->m_pFirst = 0;
		else
			pItem = pList->Remove(hObject);
	}

	if(pItem)
	{
		switch(g_pClientDE->GetObjectType(pItem->m_hObject))
		{
			case OT_MODEL:
				m_Models.Add(pItem);
				return 0;
			case OT_SPRITE:
				m_Sprites.Add(pItem);
				return 0;
			case OT_LINESYSTEM:
				m_Lines.Add(pItem);
				return 0;
		}
	}
	else
		g_pClientDE->DeleteObject(hObject);
	return 1;
}


CachedObject* CachedList::Remove(HLOCALOBJ hObject)
{
	CachedObject *pPrev = 0;
	CachedObject *pItem;

	for(pItem = m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		if(pItem->m_hObject == hObject)
			break;
		pPrev = pItem;
	}

	if(m_pFirst && pItem)
	{
		if(!pPrev)
			m_pFirst = pItem->m_pNext;
		else
			pPrev->m_pNext = pItem->m_pNext;
	}
	return pItem;
}
