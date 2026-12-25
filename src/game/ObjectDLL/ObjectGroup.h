// ObjectGroup.h -- the named groups of objects. (The names are ours.)
//
// object.lto 0x100dc650 to 0x100dcba0.

#ifndef __OBJECTGROUP_H__
#define __OBJECTGROUP_H__

#include <string.h>
#include "cpp_server_de.h"
#include "PtrList.h"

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
