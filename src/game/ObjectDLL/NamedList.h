// NamedList.h -- a list of the objects of one class, to find them by name. (The names are ours.)
//
// The list does not own the objects.

#ifndef __NAMEDLIST_H__
#define __NAMEDLIST_H__

#include <string.h>

// An array of pointers with a fixed size.
template<class T>
class NamedListBase
{
	public:

		NamedListBase()
		{
			m_nMax = 0;
			m_nItems = 0;
			m_pItems = 0;
		}

		~NamedListBase()							// 0x1003bfb0
		{
			m_nItems = 0;
			if(m_pItems)
			{
				delete m_pItems;
				m_pItems = 0;
			}
		}

		int		m_nMax;			// +0x00
		int		m_nItems;		// +0x04
		T		**m_pItems;		// +0x08
};

template<class T>
class NamedList : public NamedListBase<T>
{
	public:

		NamedList(int nMax)
		{
			if(nMax < 1)
				nMax = 1;
			else if(nMax > 10000)
				nMax = 10000;

			m_nMax = nMax;
			m_pItems = new T*[m_nMax];
			memset(m_pItems, 0, m_nMax * sizeof(T*));
			m_nItems = 0;
		}

		T*		Get(int i)		{return m_pItems[i];}

		void	Clear()			{m_nItems = 0;}

		void	Add(T *pItem)
		{
			if(pItem && m_nItems < m_nMax)
			{
				m_pItems[m_nItems] = pItem;
				m_nItems++;
			}
		}

		int		Find(T *pItem)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(pItem == m_pItems[i])
					return i;
			}
			return -1;
		}

		// The last item goes to the place of the item.
		void	RemoveAt(int i)
		{
			if(i >= 0 && i < m_nItems)
			{
				m_pItems[i] = m_pItems[m_nItems-1];
				m_nItems--;
			}
		}

		void	Remove(T *pItem)
		{
			if(pItem)
			{
				int i = Find(pItem);
				if(i != -1)
					RemoveAt(i);
			}
		}

		T*		FindName(char *pName, bool (*pCompare)(char *pName, T *pItem))
		{
			if(pCompare)
			{
				for(int i=0; i < m_nItems; i++)
				{
					if(pCompare(pName, m_pItems[i]) == true)
						return m_pItems[i];
				}
			}
			return 0;
		}
};

#endif  // __NAMEDLIST_H__
