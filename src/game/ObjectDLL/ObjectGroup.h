// ObjectGroup.h -- the named groups of objects. (The names are ours.)
//
// object.lto 0x100dc650 to 0x100dcba0.

#ifndef __OBJECTGROUP_H__
#define __OBJECTGROUP_H__

#include <string.h>
#include "cpp_server_de.h"

// An array of pointers with a fixed size.
template<class T>
class PtrList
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

		PtrList(int nMax)
		{
			m_nItems = 0;
			m_pItems = 0;
			SetMax(nMax);
		}

		~PtrList()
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
			m_Unknown4 = 0;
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

		T		*m_pItems;		// +0x00
		int		m_Unknown4;		// +0x04
		int		m_nItems;		// +0x08
		int		m_nMax;			// +0x0c
};


// The size is 0x54.
class ObjectGroup : public GrowArray<HOBJECT>
{
	public:

				ObjectGroup()	{m_Unknown50 = 0;}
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

		char	m_Name[64];		// +0x10
		int		m_Unknown50;	// +0x50
};


class ObjectGroupMgr : public PtrList<ObjectGroup>
{
	public:

						ObjectGroupMgr() : PtrList<ObjectGroup>(96)	{}
						~ObjectGroupMgr()							{DeleteAll();}

		ObjectGroup*	AddGroup(char *pName);	// 0x100dcad0
		void			RemoveObjects(ObjectList *pList);	// 0x100dca60: not written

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
};

extern ObjectGroupMgr	*g_pObjectGroupMgr;		// 0x10164264

#endif  // __OBJECTGROUP_H__
