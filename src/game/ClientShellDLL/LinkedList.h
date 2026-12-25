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
					break;
			}
			if(!pNode)
				return 0;
			return pNode->m_pItem;
		}

		Node	*m_pHead;		// +0x00
		int		m_nItems;		// +0x04
};

#endif  // __LINKEDLIST_H__
