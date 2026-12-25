// Pool.h -- objects that the program makes at one time and then uses many times.
//
// The names are ours.

#ifndef __POOL_H__
#define __POOL_H__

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

						Pool()
		{
			m_nMax = 0;
			m_pItems = 0;
			m_pFree = 0;
		}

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
				pItem->m_pNextFree = m_pFree;
				pItem->m_bUsed = false;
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

		// The same. Some functions need this sequence of the code to be identical.
		void			SetNextFree(T *pItem, T *pNext)	{pItem->m_pNextFree = pNext;}
		void			FreeInUse(T *pItem)
		{
			if(pItem - m_pItems < m_nMax)
			{
				pItem->Term();
				if(pItem)
				{
					SetNextFree(pItem, m_pFree);
					pItem->m_bUsed = false;
					m_pFree = pItem;
				}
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

#endif  // __POOL_H__
