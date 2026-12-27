// SafeRef.cpp -- a handle that follows an object when the object gets a new handle.
//
// object.lto 0x100f92e0 to 0x100f9670. The names are ours.

#include <math.h>
#include <string.h>
#include "SafeRef.h"

#define SAFEREF_TABLE_SIZE	4096

#define SAFE_DELETE(p)	{if(p) {delete (p); (p) = 0;}}

struct SafeRefNode
{
	SafeRef			*m_pRef;
	HOBJECT			m_hObject;
	SafeRefNode		*m_pNext;
};

// The table of all references. The names are ours.
class SafeRefTable
{
	public:

					SafeRefTable()			// 0x100f92f0
					{
						memset(m_pNodes, 0, sizeof(m_pNodes));
					}

					~SafeRefTable()			// 0x100f9320
					{
						for(int i=0; i < SAFEREF_TABLE_SIZE; i++)
						{
							while(m_pNodes[i])
							{
								SafeRefNode *pNext = m_pNodes[i]->m_pNext;
								SAFE_DELETE(m_pNodes[i]);
								m_pNodes[i] = pNext;
							}
						}
					}

		SafeRefNode	*m_pNodes[SAFEREF_TABLE_SIZE];
};

static SafeRefTable	s_Table;			// 0x101696a0


static inline int HashHandle(HOBJECT hObject)
{
	float fHash = ((DDWORD)hObject & 0xffff) * 0.618034f;
	return (int)((fHash - (float)floor(fHash)) * (float)SAFEREF_TABLE_SIZE);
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
		pNode->m_pNext = s_Table.m_pNodes[i];
		s_Table.m_pNodes[i] = pNode;
	}
}


void SafeRef::Unlink()
{
	HOBJECT hObject = m_hObject;

	if(hObject)
	{
		int i = HashHandle(hObject);
		SafeRefNode *pNode = s_Table.m_pNodes[i];
		if(pNode)
		{
			if(pNode->m_pRef == this && pNode->m_hObject == hObject)
			{
				SafeRefNode *pNext = pNode->m_pNext;
				delete pNode;
				s_Table.m_pNodes[i] = pNext;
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


// Removes the first node of the object from the table, and gives its reference.
inline SafeRef* TakeSafeRef(HOBJECT hObject)
{
	int i = HashHandle(hObject);
	SafeRefNode *pNode = s_Table.m_pNodes[i];
	if(!pNode)
		return 0;

	if(pNode->m_hObject == hObject)
	{
		SafeRef *pRef = pNode->m_pRef;
		SafeRefNode *pNext = pNode->m_pNext;
		delete pNode;
		s_Table.m_pNodes[i] = pNext;
		return pRef;
	}

	while(pNode->m_pNext)
	{
		if(pNode->m_pNext->m_hObject == hObject)
		{
			SafeRef *pRef = pNode->m_pNext->m_pRef;
			SafeRefNode *pNext = pNode->m_pNext->m_pNext;
			SAFE_DELETE(pNode->m_pNext);
			pNode->m_pNext = pNext;
			return pRef;
		}
		pNode = pNode->m_pNext;
	}
	return 0;
}


void SafeRef::Replace(HOBJECT hOld, HOBJECT hNew)
{
	if(!hOld || hOld == hNew)
		return;

	SafeRef *pRef;
	while((pRef = TakeSafeRef(hOld)) != 0)
	{
		pRef->m_hObject = hNew;
		pRef->Link();
	}
}
