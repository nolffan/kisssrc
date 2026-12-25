// LinkList.h -- a linked list of pointers. (The names are ours.)

#ifndef __LINKLIST_H__
#define __LINKLIST_H__

template<class T>
struct LinkNode
{
				LinkNode()				{m_pNext = 0;}

	T			*m_pItem;		// +0x00
	LinkNode	*m_pNext;		// +0x04
};

// A list that does not own the items.
template<class T>
class LinkList
{
	public:

		// Less than 0 if the first item comes before the second.
		typedef int	(*CompareFn)(T *pItem1, T *pItem2);

					LinkList()			{m_pFirst = 0; m_nItems = 0;}
					~LinkList()			{RemoveAll();}

		void		RemoveAll()
		{
			while(m_pFirst)
			{
				LinkNode<T> *pNext = m_pFirst->m_pNext;
				delete m_pFirst;
				m_pFirst = pNext;
			}
			m_nItems = 0;
		}

		void		Add(T *pItem)
		{
			LinkNode<T> *pNode = new LinkNode<T>;
			pNode->m_pItem = pItem;
			pNode->m_pNext = m_pFirst;
			m_pFirst = pNode;
			m_nItems++;
		}

		// Keeps the list in order.
		void		Insert(T *pItem, CompareFn pCompare)		// 0x20055970
		{
			if(!m_pFirst)
			{
				Add(pItem);
				return;
			}

			LinkNode<T> *pNode = new LinkNode<T>;
			pNode->m_pItem = pItem;
			if(pCompare(pItem, m_pFirst->m_pItem) < 0)
			{
				pNode->m_pNext = m_pFirst;
				m_pFirst = pNode;
				m_nItems++;
				return;
			}

			LinkNode<T> *pPrev = m_pFirst;
			for(LinkNode<T> *pNext = m_pFirst->m_pNext; pNext; pNext = pNext->m_pNext)
			{
				if(pCompare(pNext->m_pItem, pItem) > 0)
				{
					pNode->m_pNext = pPrev->m_pNext;
					pPrev->m_pNext = pNode;
					m_nItems++;
					return;
				}
				pPrev = pNext;
			}
			pPrev->m_pNext = pNode;
			pNode->m_pNext = 0;
			m_nItems++;
		}

		LinkNode<T>	*m_pFirst;		// +0x00
		int			m_nItems;		// +0x04
};

// A list that owns the items.
template<class T>
class OwnerLinkList : public LinkList<T>
{
	public:

					~OwnerLinkList()	{DeleteAll();}

		void		DeleteAll()
		{
			while(m_pFirst)
			{
				LinkNode<T> *pNext = m_pFirst->m_pNext;
				if(m_pFirst->m_pItem)
				{
					delete m_pFirst->m_pItem;
					m_pFirst->m_pItem = 0;
				}
				delete m_pFirst;
				m_pFirst = pNext;
			}
			m_nItems = 0;
		}
};

#endif  // __LINKLIST_H__
