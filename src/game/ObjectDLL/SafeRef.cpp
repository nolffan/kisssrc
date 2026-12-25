// SafeRef.cpp -- a handle that follows an object when the object gets a new handle.
//
// object.lto 0x100f9320 to 0x100f9670. The names are ours.

#include <math.h>
#include "SafeRef.h"

#define SAFEREF_TABLE_SIZE	4096

#define SAFE_DELETE(p)	{if(p) {delete (p); (p) = 0;}}

struct SafeRefNode
{
	SafeRef			*m_pRef;
	HOBJECT			m_hObject;
	SafeRefNode		*m_pNext;
};

static SafeRefNode	*g_SafeRefs[SAFEREF_TABLE_SIZE];		// 0x101696a0


static inline int HashHandle(HOBJECT hObject)
{
	float fHash = ((DDWORD)hObject & 0xffff) * 0.618034f;
	return (int)((fHash - (float)floor(fHash)) * (float)SAFEREF_TABLE_SIZE);
}


void ClearSafeRefs()
{
	for(int i=0; i < SAFEREF_TABLE_SIZE; i++)
	{
		while(g_SafeRefs[i])
		{
			SafeRefNode *pNext = g_SafeRefs[i]->m_pNext;
			SAFE_DELETE(g_SafeRefs[i]);
			g_SafeRefs[i] = pNext;
		}
	}
}


void SafeRef::Set(CBaseClass *pObject)
{
	HOBJECT hObject = pObject->m_hObject;

	if(hObject != m_hObject)
	{
		Unlink();
		m_hObject = hObject;
		Link();
	}
}


void SafeRef::Link()
{
	HOBJECT hObject = m_hObject;

	if(hObject)
	{
		int i = HashHandle(hObject);
		SafeRefNode *pNode = new SafeRefNode;
		pNode->m_pRef = this;
		pNode->m_hObject = hObject;
		pNode->m_pNext = g_SafeRefs[i];
		g_SafeRefs[i] = pNode;
	}
}


void SafeRef::Unlink()
{
	HOBJECT hObject = m_hObject;

	if(hObject)
	{
		int i = HashHandle(hObject);
		SafeRefNode *pNode = g_SafeRefs[i];
		if(pNode)
		{
			if(pNode->m_pRef == this && pNode->m_hObject == hObject)
			{
				SafeRefNode *pNext = pNode->m_pNext;
				delete pNode;
				g_SafeRefs[i] = pNext;
				return;
			}

			while(pNode->m_pNext)
			{
				if(pNode->m_pNext->m_pRef == this && pNode->m_pNext->m_hObject == hObject)
				{
					SafeRefNode *pNext = pNode->m_pNext->m_pNext;
					SAFE_DELETE(pNode->m_pNext);
					pNode->m_pNext = pNext;
					return;
				}
				pNode = pNode->m_pNext;
			}
		}
	}
}
