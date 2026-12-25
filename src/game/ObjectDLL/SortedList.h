// SortedList.h -- a sorted list of pointers. (The names are ours.)

#ifndef __SORTEDLIST_H__
#define __SORTEDLIST_H__

template<class T>
class SortedList
{
	public:

		typedef int		(*CompareFn)(T **ppItem1, T **ppItem2);
		typedef int		(*CompareNameFn)(T *pItem, char *pName);

					SortedList()		{m_nItems = 0; m_pItems = 0;}
					~SortedList()		{Clear();}

		void Clear()
		{
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
			m_nItems = 0;
		}

		void DeleteAll()
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(m_pItems[i])
				{
					delete m_pItems[i];
					m_pItems[i] = 0;
				}
			}
			Clear();
		}

		T* Get(int i)
		{
			if(i >= 0 && i < m_nItems)
				return m_pItems[i];
			return 0;
		}

		T* Find(char *pName, CompareNameFn pCompare)
		{
			if(!pName || !pCompare)
				return 0;
			if(m_nItems < 1)
				return 0;

			int nLow = 0;
			int nHigh = m_nItems - 1;
			while(nHigh - nLow > 5)
			{
				int nMid = (nHigh + nLow) / 2;
				int nResult = pCompare(m_pItems[nMid], pName);
				if(nResult == -1)
					nHigh = nMid - 1;
				else if(nResult == 1)
					nLow = nMid + 1;
				else if(nResult == 0)
					return m_pItems[nMid];
			}

			for(int i=nLow; i <= nHigh; i++)
			{
				if(pCompare(m_pItems[i], pName) == 0)
					return m_pItems[i];
			}
			return 0;
		}

		void Insert(T *pItem, CompareFn pCompare)
		{
			if(!pItem || !pCompare)
				return;

			T **pNew = new T*[m_nItems + 1];
			for(int i=0; i < m_nItems; i++)
			{
				if(pCompare(&m_pItems[i], &pItem) == 1)
					break;
				pNew[i] = m_pItems[i];
			}
			pNew[i] = pItem;
			for(; i < m_nItems; i++)
				pNew[i+1] = m_pItems[i];

			if(m_pItems)
				delete[] m_pItems;
			m_pItems = pNew;
			m_nItems++;
		}

		int			m_nItems;		// +0x00
		T			**m_pItems;		// +0x04
};

#endif  // __SORTEDLIST_H__
