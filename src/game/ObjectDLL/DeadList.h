// DeadList.h -- the list of the dead monsters. (The names are ours.)
//
// object.lto. The code is in the ranges of CBaseMonster and CharMgr:
// 0x1006d780 to 0x1006d910, 0x10071400, 0x10077320, 0x1007d6d0 to 0x1007da00.

#ifndef __DEADLIST_H__
#define __DEADLIST_H__

#include "cpp_server_de.h"

extern ServerDE	*g_pServerDE;

// An object that a pool gives.
class PoolItem
{
	public:

						PoolItem()		{m_bUsed = false; m_pNextFree = 0;}

		virtual void	Init() = 0;
		virtual void	Term()			{Init();}		// 0x1006d8b0

		bool			m_bUsed;			// +0x04
		PoolItem		*m_pNextFree;		// +0x08
};

// Objects that the program makes at one time and then uses many times.
template<class T>
class Pool
{
	public:

						Pool(int nMax)
		{
			m_pItems = 0;
			m_pFree = 0;
			m_nMax = 0;
			Create(nMax);
		}

						~Pool()
		{
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
			m_nMax = 0;
		}

		void			AddFree(T *pItem)
		{
			if(pItem)
			{
				pItem->m_bUsed = false;
				pItem->m_pNextFree = m_pFree;
				m_pFree = pItem;
			}
		}

		void			Create(int nMax)
		{
			m_pItems = new T[nMax];
			if(m_pItems)
			{
				m_nMax = nMax;
				m_pFree = 0;
				for(int i=0; i < m_nMax; i++)
					AddFree(&m_pItems[i]);
			}
			else
			{
				m_nMax = 0;
				m_pFree = 0;
			}
		}

		void			FreeAll()
		{
			for(int i=0; i < m_nMax; i++)
			{
				if(m_pItems[i].m_bUsed == true)
					AddFree(&m_pItems[i]);
			}
		}

		void			Free(T *pItem)					// 0x10077320
		{
			if(pItem - m_pItems < m_nMax)
			{
				pItem->Term();
				AddFree(pItem);
			}
		}

		T*				Alloc()							// 0x10077370
		{
			if(!m_pFree)
				return 0;

			T *pItem = m_pFree;
			m_pFree = (T*)pItem->m_pNextFree;
			pItem->Init();
			pItem->m_bUsed = true;
			return pItem;
		}

		int				m_nMax;				// +0x00
		T				*m_pItems;			// +0x04
		T				*m_pFree;			// +0x08
};

// The size is 0x1c.
class DeadNode : public PoolItem
{
	public:

						DeadNode()		{Clear();}

		void			Clear()
		{
			m_hObject = 0;
			m_fTime = 0.0f;
			m_pPrev = 0;
			m_pNext = 0;
		}

		virtual void	Init()			{Clear();}		// 0x1006d8a0

		void			Save(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x1007d660
		void			Load(HMESSAGEREAD hRead, DDWORD dwParam);			// 0x1007d690

		HOBJECT			m_hObject;			// +0x0c
		float			m_fTime;			// +0x10
		DeadNode		*m_pPrev;			// +0x14
		DeadNode		*m_pNext;			// +0x18
};

#define MAX_DEAD	16

// The first node is the newest. The size is 0x18.
class DeadList : public Pool<DeadNode>
{
	public:

						DeadList() : Pool<DeadNode>(MAX_DEAD)
		{
			m_pHead = 0;
			m_pTail = 0;
			FreeAll();
		}

		DeadNode*		Find(HOBJECT hObject)
		{
			for(DeadNode *pNode=m_pHead; pNode; pNode=pNode->m_pNext)
			{
				if(pNode->m_hObject == hObject)
					return pNode;
			}
			return 0;
		}

		void			Remove(DeadNode *pNode)			// 0x10071400
		{
			DeadNode *pPrev = pNode->m_pPrev;
			DeadNode *pNext = pNode->m_pNext;

			if(pPrev)
				pPrev->m_pNext = pNext;
			if(pNext)
				pNext->m_pPrev = pPrev;
			if(pNode == m_pHead)
				m_pHead = pNext;
			if(pNode == m_pTail)
				m_pTail = pPrev;
			Free(pNode);
			m_nItems--;
		}

		void			Remove(HOBJECT hObject)
		{
			for(DeadNode *pNode=m_pHead; pNode; pNode=pNode->m_pNext)
			{
				if(pNode->m_hObject == hObject)
				{
					Remove(pNode);
					return;
				}
			}
		}

		// If the list is full, the oldest monster leaves it. Gives this monster.
		HOBJECT			Add(HOBJECT hObject, bool bCheck)	// 0x1007d6d0
		{
			if(bCheck == true && hObject)
			{
				if(Find(hObject))
					return 0;
			}

			return AddNode(hObject, g_pServerDE->GetTime());
		}

		HOBJECT			AddNode(HOBJECT hObject, float fTime)
		{
			HOBJECT hOld = 0;
			if(m_nItems >= MAX_DEAD && m_pTail)
			{
				hOld = m_pTail->m_hObject;
				Remove(m_pTail);
			}

			DeadNode *pNode = Alloc();
			if(pNode)
			{
				pNode->m_hObject = hObject;
				pNode->m_fTime = fTime;
				pNode->m_pPrev = 0;
				pNode->m_pNext = m_pHead;
				if(m_pHead)
					m_pHead->m_pPrev = pNode;
				else
					m_pTail = pNode;
				m_pHead = pNode;
				m_nItems++;
			}
			return hOld;
		}

		void			Clear()
		{
			DeadNode *pNode = m_pHead;
			while(pNode)
			{
				DeadNode *pNext = pNode->m_pNext;
				Free(pNode);
				pNode = pNext;
			}
			m_pHead = 0;
			m_pTail = 0;
			m_nItems = 0;
		}

		void			AddSaveObject(ObjectList *pList);					// 0x1007d7a0
		void			Save(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x1007d7f0
		void			Load(HMESSAGEREAD hRead, DDWORD dwParam);			// 0x1007d830

		DeadNode		*m_pHead;			// +0x0c
		DeadNode		*m_pTail;			// +0x10
		int				m_nItems;			// +0x14
};

extern DeadList	g_DeadList;				// 0x10156ed8

#endif  // __DEADLIST_H__
