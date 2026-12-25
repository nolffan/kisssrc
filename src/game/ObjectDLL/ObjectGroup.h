// ObjectGroup.h -- the named groups of objects. (The names are ours.)
//
// object.lto 0x100dc650 to 0x100dcba0.

#ifndef __OBJECTGROUP_H__
#define __OBJECTGROUP_H__

#include <string.h>
#include "cpp_server_de.h"

template<class T>
class PtrListBase
{
	public:

		PtrListBase()
		{
			m_nMax = 0;
			m_nItems = 0;
			m_pItems = 0;
		}

		~PtrListBase()
		{
			m_nItems = 0;
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
		}

		int		m_nMax;			// +0x00
		int		m_nItems;		// +0x04
		T		**m_pItems;		// +0x08
};


// An array of pointers with a fixed size, from 1 to 10000.
template<class T>
class PtrList : public PtrListBase<T>
{
	public:

		PtrList(int nMax)
		{
			if(nMax < 1)
				nMax = 1;
			else if(nMax > 10000)
				nMax = 10000;

			m_nMax = nMax;
			m_pItems = new T*[nMax];
			memset(m_pItems, 0, m_nMax * sizeof(T*));
			m_nItems = 0;
		}

		T*		Get(int i)		{return m_pItems[i];}

		bool AddItem(T *pItem)
		{
			if(m_nItems >= m_nMax)
				return false;

			m_pItems[m_nItems] = pItem;
			m_nItems++;
			return true;
		}

		int FindItem(T *pItem)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(pItem == m_pItems[i])
					return i;
			}
			return -1;
		}

		// The last item goes to the place of the removed item.
		void RemoveItem(int i)
		{
			if(i >= 0 && i < m_nItems)
			{
				m_pItems[i] = m_pItems[m_nItems-1];
				m_nItems--;
			}
		}

		T* Find(char *pName, bool (*pfnMatch)(char *pName, T *pItem))
		{
			if(pfnMatch)
			{
				for(int i=0; i < m_nItems; i++)
				{
					if(pfnMatch(pName, m_pItems[i]) == true)
						return m_pItems[i];
				}
			}
			return 0;
		}
};


// An array of pointers with a fixed size. It owns its items.
template<class T>
class OwnerPtrList
{
	public:

		T*		Get(int i)		{return m_pItems[i];}

		bool AddItem(T *pItem)
		{
			if(m_nItems >= m_nMax)
				return false;

			m_pItems[m_nItems] = pItem;
			m_nItems++;
			return true;
		}

		int FindItem(T *pItem)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(pItem == m_pItems[i])
					return i;
			}
			return -1;
		}

		// The last item goes to the place of the removed item.
		void RemoveItem(int i)
		{
			if(i >= 0 && i < m_nItems)
			{
				m_pItems[i] = m_pItems[m_nItems-1];
				m_nItems--;
			}
		}

		OwnerPtrList()
		{
			m_nMax = 0;
			m_nItems = 0;
			m_pItems = 0;
		}

		OwnerPtrList(int nMax)
		{
			m_nItems = 0;
			m_pItems = 0;
			SetMax(nMax);
		}

		~OwnerPtrList()
		{
			DeleteAll();
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
		}

		void SetMax(int nMax)
		{
			m_nMax = nMax;
			m_pItems = new T*[m_nMax];
			memset(m_pItems, 0, m_nMax * sizeof(T*));
			m_nItems = 0;
		}

		// Replaces the array. It does not delete the items.
		void Create(int nMax)
		{
			m_nMax = nMax;
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
			SetMax(m_nMax);
		}

		T* Find(char *pName, bool (*pfnMatch)(char *pName, T *pItem))
		{
			if(pfnMatch)
			{
				for(int i=0; i < m_nItems; i++)
				{
					if(pfnMatch(pName, m_pItems[i]) == true)
						return m_pItems[i];
				}
			}
			return 0;
		}

		void DeleteAll()			// 0x10100cb0 (ObjectGroup), 0x100dac30 (Marker)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(m_pItems[i])
				{
					delete m_pItems[i];
					m_pItems[i] = 0;
				}
			}
			m_nItems = 0;
		}

		int		m_nMax;			// +0x00
		int		m_nItems;		// +0x04
		T		**m_pItems;		// +0x08
};


// An array that becomes larger when it is full, to a limit of 128 items.
template<class T>
class GrowArray
{
	public:

		GrowArray()
		{
			m_nCur = 0;
			m_pItems = new T[4];
			m_pItems[0] = 0;
			m_nMax = 4;
			m_nItems = 0;
		}

		int Find(T item)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(m_pItems[i] == item)
					return i;
			}
			return -1;
		}

		bool Contains(T item)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(m_pItems[i] == item)
					return true;
			}
			return false;
		}

		void RemoveAt(int i)
		{
			if(m_nItems <= 1)
				m_pItems[0] = 0;
			else
			{
				for(; i < m_nItems; i++)
					m_pItems[i] = m_pItems[i+1];
			}
			m_nItems--;
		}

		void Remove(T item)
		{
			if(!m_pItems)
				return;

			int i = Find(item);
			if(i != -1)
				RemoveAt(i);
		}

		T GetFirst()
		{
			m_nCur = 0;
			return m_pItems ? m_pItems[0] : 0;
		}

		T GetNext()
		{
			m_nCur++;
			if(m_nCur >= m_nItems)
				return 0;
			return m_pItems ? m_pItems[m_nCur] : 0;
		}

		bool Grow()
		{
			if(m_nMax >= 128)
				return false;

			m_nMax += 4;
			T *pNew = new T[m_nMax];
			memset(pNew, 0, m_nMax * sizeof(T));
			for(int i=0; i < m_nItems; i++)
				pNew[i] = m_pItems[i];
			if(m_pItems)
				delete[] m_pItems;
			m_pItems = pNew;
			return true;
		}

		bool Add(T item)
		{
			if(m_nItems >= m_nMax)
			{
				if(!Grow())
					return false;
			}

			m_pItems[m_nItems] = item;
			m_nItems++;
			return true;
		}

		bool AddUnique(T item)
		{
			if(!item || Contains(item))
				return false;
			return Add(item);
		}

		T		*m_pItems;		// +0x00
		int		m_nCur;			// +0x04: for GetFirst and GetNext
		int		m_nItems;		// +0x08
		int		m_nMax;			// +0x0c
};


// The size is 0x54.
class ObjectGroup : public GrowArray<HOBJECT>
{
	public:

				ObjectGroup()	{m_hTrigger = 0;}
				~ObjectGroup()	{if(m_pItems) delete[] m_pItems;}	// 0x100fda10

		char*	GetName()		{return m_Name;}

		void	SetName(char *pName)
		{
			if(!pName)
				m_Name[0] = 0;
			else
			{
				strncpy(m_Name, pName, sizeof(m_Name)-1);
				m_Name[sizeof(m_Name)-1] = 0;
			}
		}

		bool	AddDead();		// 0x100dc710 (name ours): one more object to the count of the CGroupTrigger
		bool	RemoveDead();	// 0x100dc750 (name ours): one less

		void	Save(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x100dc790
	static void	Load(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100dc820

	char	m_Name[64];		// +0x10
		HOBJECT	m_hTrigger;		// +0x50: the CGroupTrigger of the group
};


class ObjectGroupMgr : public OwnerPtrList<ObjectGroup>
{
	public:

						ObjectGroupMgr() : OwnerPtrList<ObjectGroup>(96)	{}
						~ObjectGroupMgr()							{DeleteAll();}

		ObjectGroup*	AddGroup(char *pName);	// 0x100dcad0
		void			AddSaveObjects(ObjectList *pList);	// 0x100dca60

		ObjectGroup* FindGroup(char *pName)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(stricmp(Get(i)->GetName(), pName) == 0)
					return Get(i);
			}
			return 0;
		}

		void RemoveObject(HOBJECT hObject)
		{
			for(int i=m_nItems-1; i >= 0; i--)
			{
				if(m_pItems[i]->Contains(hObject))
					m_pItems[i]->Remove(hObject);
			}
		}

		bool AddObject(HOBJECT hObject, char *pName)
		{
			ObjectGroup *pGroup = FindGroup(pName);
			if(!pGroup)
			{
				pGroup = AddGroup(pName);
				if(!pGroup)
					return false;
			}

			return pGroup->Add(hObject);
		}

		void SetTrigger(char *pName, HOBJECT hTrigger)
		{
			ObjectGroup *pGroup = FindGroup(pName);
			if(!pGroup)
				pGroup = AddGroup(pName);
			if(pGroup)
				pGroup->m_hTrigger = hTrigger;
		}
};

extern ObjectGroupMgr	*g_pObjectGroupMgr;		// 0x10164264

#endif  // __OBJECTGROUP_H__
