// LinkedList.h -- a list of pointers. The list does not own the items. (The names are ours.)

#ifndef __LINKEDLIST_H__
#define __LINKEDLIST_H__

// The size is 8.
template<class T>
class LinkedList
{
	public:

		struct Node
		{
			Node()		{m_pNext = 0;}

			T			*m_pItem;			// +0x00
			Node		*m_pNext;			// +0x04
		};

		LinkedList()
		{
			m_pHead = 0;
			m_nItems = 0;
		}

		~LinkedList()		{Clear();}		// 0x2000cc50 (KeyTrigger)

		// At the start of the list.
		void Add(T *pItem)					// 0x2000cff0 (KeyTrigger)
		{
			Node *pNode = new Node;
			pNode->m_pItem = pItem;
			pNode->m_pNext = m_pHead;
			m_pHead = pNode;
			m_nItems++;
		}

		void AddLast(T *pItem)
		{
			if(!m_pHead)
			{
				Add(pItem);
				return;
			}

			Node *pNew = new Node;
			pNew->m_pItem = pItem;
			Node *pLast = 0;
			for(Node *pNode=m_pHead; pNode; pNode=pNode->m_pNext)
				pLast = pNode;
			pLast->m_pNext = pNew;
			pNew->m_pNext = 0;
			m_nItems++;
		}

		// The function gives less than 0 if the first item is before the second.
		void AddSorted(T *pItem, int (*pfnCompare)(T*, T*))	// 0x2001f5d0 (ListItem)
		{
			Node *pNew = 0;

			if(!m_pHead)
			{
				Add(pItem);
				return;
			}

			pNew = new Node;
			pNew->m_pItem = pItem;
			if(pfnCompare(pItem, m_pHead->m_pItem) < 0)
			{
				pNew->m_pNext = m_pHead;
				m_pHead = pNew;
				m_nItems++;
				return;
			}

			Node *pPrev = m_pHead;
			for(Node *pNode=m_pHead->m_pNext; pNode; pNode=pNode->m_pNext)
			{
				if(pfnCompare(pNode->m_pItem, pItem) > 0)
				{
					pNew->m_pNext = pPrev->m_pNext;
					pPrev->m_pNext = pNew;
					m_nItems++;
					return;
				}
				pPrev = pNode;
			}
			pPrev->m_pNext = pNew;
			pNew->m_pNext = 0;
			m_nItems++;
		}

		void Remove(Node *pRemove)
		{
			Node *pPrev = 0;
			Node *pNode = m_pHead;
			while(pNode)
			{
				if(pNode == pRemove)
					break;
				pPrev = pNode;
				pNode = pNode->m_pNext;
			}
			if(!pNode)
				return;

			Node *pNext = pNode->m_pNext;
			if(pPrev)
				pPrev->m_pNext = pNext;
			else
				m_pHead = pNext;
			m_nItems--;
			delete pNode;
		}

		void Clear()						// 0x2000d030 (KeyTrigger)
		{
			while(m_pHead)
			{
				Node *pNext = m_pHead->m_pNext;
				delete m_pHead;
				m_pHead = pNext;
			}
			m_nItems = 0;
		}

		T* GetFirst()						// 0x2000cc90
		{
			if(!m_pHead)
				return 0;
			return m_pHead->m_pItem;
		}

		T* GetNext(T *pItem)				// 0x2000cca0
		{
			for(Node *pNode=m_pHead; pNode; pNode=pNode->m_pNext)
			{
				if(pNode->m_pItem == pItem)
				{
					if(!pNode->m_pNext)
						return 0;
					return pNode->m_pNext->m_pItem;
				}
			}
			return 0;
		}

		T* GetItem(int nItem)
		{
			Node *pNode = m_pHead;
			for(int i=0; pNode; i++)
			{
				if(i == nItem)
					return pNode->m_pItem;
				pNode = pNode->m_pNext;
			}
			return 0;
		}

		int GetCount()
		{
			int nCount = 0;
			for(Node *pNode=m_pHead; pNode; pNode=pNode->m_pNext)
				nCount++;
			return nCount;
		}

		// CompareItems gives 0 if two items are the same.
		T* Find(T *pKey)
		{
			for(Node *pNode=m_pHead; pNode; pNode=pNode->m_pNext)
			{
				if(CompareItems(pKey, pNode->m_pItem) == 0)
					return pNode->m_pItem;
			}
			return 0;
		}

		Node	*m_pHead;		// +0x00
		int		m_nItems;		// +0x04
};

#endif  // __LINKEDLIST_H__
