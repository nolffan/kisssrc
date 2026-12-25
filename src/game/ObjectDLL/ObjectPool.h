// ObjectPool.h -- a fixed number of items, and the list of those in use. (The names are ours.)

#ifndef __OBJECTPOOL_H__
#define __OBJECTPOOL_H__

#include "SafeRef.h"

extern ServerDE	*g_pServerDE;

class PoolItem
{
	public:

						PoolItem()			{m_bUsed = false; m_pNextFree = 0;}

		void			SetFree(PoolItem *pNext)	{m_pNextFree = pNext; m_bUsed = false;}

		virtual void	Init()=0;
		virtual void	Term()=0;

		bool			m_bUsed;			// +0x04
		PoolItem		*m_pNextFree;		// +0x08
};

// An object that is in a volume, or that a volume touched not long ago. The size is 0x1c.
class TouchItem : public PoolItem
{
	public:

						TouchItem()			{Init();}

		virtual void	Init()				// 0x100364c0
		{
			m_hObject.Set((HOBJECT)0);
			m_fFirstTime = 0.0f;
			m_fLastTime = 0.0f;
		}

		virtual void	Term()				{m_hObject.Set((HOBJECT)0);}		// 0x10031460

		void			Save(HMESSAGEWRITE hWrite, DDWORD dwParam);		// 0x10036050
		void			Load(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100360a0

		bool			IsOld(float fTime, float fExpire)
		{
			return !m_hObject.m_hObject || fTime - m_fLastTime > fExpire;
		}

		// Tells if there is no object, or (if bCheckDead is true) if it is dead.
		bool			IsGone(bool bCheckDead)
		{
			if(m_hObject.m_hObject)
			{
				if(bCheckDead != true)
					return false;

				CBaseClass *pObject = CBaseClass::FromHandle(m_hObject.m_hObject);
				if(!pObject || pObject->Unknown24() != true)
					return false;
			}

			return true;
		}

		SafeRef			m_hObject;			// +0x0c
		float			m_fFirstTime;		// +0x10
		float			m_fLastTime;		// +0x14
		TouchItem		*m_pNext;			// +0x18
};

template<class T>
class FreePool
{
	public:

		FreePool(int nMax)
		{
			m_pItems = 0;
			m_nMax = 0;
			m_pFree = 0;
			Create(nMax);
		}

		~FreePool()			{Destroy();}

		void	Destroy()
		{
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
			m_nMax = 0;
		}

		bool	Create(int nMax)
		{
			Destroy();

			m_pItems = new T[nMax];
			if(m_pItems)
			{
				m_nMax = nMax;
				m_pFree = 0;
				for(int i=0; i < m_nMax; i++)
					Free(&m_pItems[i]);
				return true;
			}

			m_nMax = 0;
			m_pFree = 0;
			return false;
		}

		T*		Alloc();			// 0x10077370

		void	Free(T *pItem)
		{
			if(pItem)
			{
				pItem->SetFree(m_pFree);
				m_pFree = pItem;
			}
		}

		void	Release(T *pItem)
		{
			if(pItem - m_pItems < m_nMax)
			{
				pItem->Term();
				Free(pItem);
			}
		}

		int		m_nMax;				// +0x00
		T		*m_pItems;			// +0x04
		T		*m_pFree;			// +0x08
};

template<class T>
T* FreePool<T>::Alloc()
{
	T *pItem = m_pFree;
	if(!pItem)
		return 0;

	m_pFree = (T*)pItem->m_pNextFree;
	pItem->Init();
	pItem->m_bUsed = true;
	return pItem;
}

// The size is 0x10.
class TouchPool : public FreePool<TouchItem>
{
	public:

		TouchPool(int nMax) : FreePool<TouchItem>(nMax)		{m_pHead = 0;}

		int			GetCount()
		{
			int nCount = 0;
			for(TouchItem *pItem = m_pHead; pItem; pItem = pItem->m_pNext)
				nCount++;
			return nCount;
		}

		TouchItem*	Get(int nItem)
		{
			int i = 0;
			for(TouchItem *pItem = m_pHead; pItem; pItem = pItem->m_pNext)
			{
				if(i == nItem)
					return pItem;
				i++;
			}
			return 0;
		}

		TouchItem*	Find(HOBJECT hObject)
		{
			for(int i=0; i < GetCount(); i++)
			{
				TouchItem *pItem = Get(i);
				if(pItem->m_hObject.m_hObject == hObject)
					return pItem;
			}
			return 0;
		}

		void		Insert(TouchItem *pItem)
		{
			pItem->m_pNext = m_pHead;
			m_pHead = pItem;
		}

		// Removes the items that are too old. Gives true if it removes an item.
		bool		Purge(float fTime, float fExpire, bool bRemoveDead)
		{
			bool bRemoved = false;
			TouchItem *pPrev = 0;
			TouchItem *pItem = m_pHead;

			while(pItem)
			{
				TouchItem *pNext = pItem->m_pNext;

				if(pItem->IsOld(fTime, fExpire) == true || pItem->IsGone(bRemoveDead) == true)
				{
					if(pPrev)
						pPrev->m_pNext = pNext;
					else
						m_pHead = pNext;

					Release(pItem);
					bRemoved = true;
				}
				else
					pPrev = pItem;

				pItem = pNext;
			}

			return bRemoved;
		}

		// NOTE:	If there is no free item, retail gets one from the old items.
		//			But it does not write the object to that item.
		TouchItem*	Add(HOBJECT hObject, float fTime, float fExpire)
		{
			TouchItem *pItem = m_pFree ? Alloc() : 0;
			if(pItem)
			{
				pItem->m_hObject.Set(hObject);
				pItem->m_fLastTime = fTime;
				pItem->m_fFirstTime = fTime;
				Insert(pItem);
				return pItem;
			}

			if(Purge(g_pServerDE->GetTime(), fExpire, true) == true)
			{
				if(m_pFree)
				{
					pItem = Alloc();
					if(pItem)
						Insert(pItem);
				}
			}

			return pItem;
		}

		void		Save(HMESSAGEWRITE hWrite, DDWORD dwParam);		// 0x10036110
		void		Load(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100361d0

		TouchItem	*m_pHead;		// +0x0c
};

#endif  // __OBJECTPOOL_H__
