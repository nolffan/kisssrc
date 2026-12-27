// EffectPool.h -- a pool that keeps a list of the items in use.
//
// The names are ours.

#ifndef __EFFECTPOOL_H__
#define __EFFECTPOOL_H__

#include "Pool.h"
#include "EffectObject.h"

// An item of a pool of the client. Each file has its own copies of the two functions.
class EffectItem
{
	public:

						EffectItem()		{m_bUsed = false; m_pNextFree = 0;}

		virtual void	Init()				{}
		virtual void	Term()				{}

		bool			m_bUsed;			// +0x04
		EffectItem		*m_pNextFree;		// +0x08
};

// An item that can be in the list of an ActivePool.
class ActiveItem : public EffectItem
{
	public:

						ActiveItem()		{m_pNextActive = 0;}

		ActiveItem		*m_pNextActive;		// +0x0c
};

// The effect of an object. These effects have no virtual destructor.
class PoolEffect : public ActiveItem
{
	public:

		virtual void	Update(float fTime)	{}
		virtual bool	IsDone()			{return false;}

		HLOCALOBJ		m_hObject;			// +0x10
};

// A pool with a list of the items in use. The size is 0x18.
template<class T>
class ActivePool : public Pool<T>
{
	public:

						ActivePool(int nMax)
		{
			m_nMaxActive = nMax;
			m_nActive = 0;
			Create(nMax);
			m_pActive = 0;
		}

						~ActivePool()		{FreeAll();}

		T*				Alloc()
		{
			if(m_nActive > m_nMaxActive)
				return 0;

			T *pItem = 0;
			if(m_pFree)
				pItem = Pool<T>::Alloc();
			if(!pItem)
				return 0;
			if(!m_pActive)
			{
				m_pActive = pItem;
				pItem->m_pNextActive = 0;
			}
			else
			{
				pItem->m_pNextActive = m_pActive;
				m_pActive = pItem;
			}
			m_nActive++;
			return pItem;
		}

		// It returns false if the item is not in use or is not of this pool.
		bool			Free(T *pItem)
		{
			T *pPrev = 0;
			T *pCur = m_pActive;

			if(!pItem)
				return true;

			if(pItem >= m_pItems && pItem - m_pItems < m_nMax)
			{
				while(pCur)
				{
					if(pCur == pItem)
					{
						if(!pPrev)
							m_pActive = (T*)pCur->m_pNextActive;
						else
							pPrev->m_pNextActive = pCur->m_pNextActive;
						m_nActive--;
						Pool<T>::Free(pCur);
						return true;
					}
					pPrev = pCur;
					pCur = (T*)pCur->m_pNextActive;
				}
			}
			return false;
		}

		// The same, if the caller knows the item before pItem (NULL for the first item).
		void			FreeNext(T *pItem, T *pPrev)
		{
			if(!pPrev)
				m_pActive = (T*)pItem->m_pNextActive;
			else
				pPrev->m_pNextActive = pItem->m_pNextActive;
			m_nActive--;
			Pool<T>::Free(pItem);
		}

		void			FreeAll()
		{
			T *pItem = m_pActive;
			while(pItem)
			{
				T *pNext = (T*)pItem->m_pNextActive;
				FreeInUse(pItem);
				pItem = pNext;
			}
			m_nActive = 0;
			m_pActive = 0;
		}

		T				*m_pActive;			// +0x0c
		int				m_nActive;			// +0x10
		int				m_nMaxActive;		// +0x14
};

#endif  // __EFFECTPOOL_H__
