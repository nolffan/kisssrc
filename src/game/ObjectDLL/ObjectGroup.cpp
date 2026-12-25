// ObjectGroup.cpp -- the named groups of objects.
//
// object.lto 0x100dc650 to 0x100dcba0. The functions that save and load the
// groups (0x100dc650 to 0x100dcac8) are not written yet.

#include "ObjectGroup.h"
#include "GroupTrigger.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "SaveGameObject.h"

ObjectGroupMgr	*g_pObjectGroupMgr;


// The object that saves a group. The size is 0x58.
class CObjectGroupSaveGameObject : public CSaveGameObject
{
	public:

		DECLARE_GAMECLASS(CObjectGroupSaveGameObject)

						CObjectGroupSaveGameObject();						// 0x100dc9d0
						~CObjectGroupSaveGameObject();						// 0x100dca10

		void			LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100dca40
		void			SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100dca20

		ObjectGroup		*m_pGroup;			// +0x54
};

BEGIN_CLASS(CObjectGroupSaveGameObject)
END_CLASS_DEFAULT_FLAGS(CObjectGroupSaveGameObject, CSaveGameObject, NULL, NULL, CF_HIDDEN)

IMPLEMENT_CREATE(CObjectGroupSaveGameObject)


bool ObjectGroup::AddDead()			// 0x100dc710
{
	if(!m_hTrigger)
		return false;

	HOBJECT hTrigger = m_hTrigger;
	CGroupTrigger *pTrigger = CGroupTrigger::FromHandle(hTrigger);
	if(!pTrigger)
		return false;

	pTrigger->m_nCount++;
	if(pTrigger->m_nCount >= pTrigger->m_nTriggerCount)
		pTrigger->Trigger();
	return true;
}


bool ObjectGroup::RemoveDead()			// 0x100dc750
{
	if(!m_hTrigger)
		return false;

	HOBJECT hTrigger = m_hTrigger;
	CGroupTrigger *pTrigger = CGroupTrigger::FromHandle(hTrigger);
	if(!pTrigger)
		return false;

	pTrigger->m_nCount--;
	if(pTrigger->m_nCount < 0)
		pTrigger->m_nCount = 0;
	return true;
}


void ObjectGroup::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageString(hWrite, m_Name);

	if(m_hTrigger)
	{
		g_pServerDE->WriteToMessageByte(hWrite, 1);
		g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTrigger);
	}
	else
		g_pServerDE->WriteToMessageByte(hWrite, 0);

	g_pServerDE->WriteToMessageDWord(hWrite, m_nItems);
	for(int i=0; i < m_nItems; i++)
		g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_pItems[i]);
}


void ObjectGroup::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	char name[64];
	strcpy(name, g_pServerDE->ReadFromMessageString(hRead));

	ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(name);
	if(!pGroup)
		pGroup = g_pObjectGroupMgr->AddGroup(name);

	if(g_pServerDE->ReadFromMessageByte(hRead))
	{
		HOBJECT hTrigger = 0;
		g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hTrigger);
		if(pGroup)
			pGroup->m_hTrigger = hTrigger;
	}

	int nObjects = g_pServerDE->ReadFromMessageDWord(hRead);
	for(int i=0; i < nObjects; i++)
	{
		HOBJECT hObject = 0;
		g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
		if(pGroup)
			pGroup->AddUnique(hObject);
	}
}


CObjectGroupSaveGameObject::CObjectGroupSaveGameObject()
{
	m_pGroup = 0;
}


CObjectGroupSaveGameObject::~CObjectGroupSaveGameObject()
{
}


void CObjectGroupSaveGameObject::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	if(m_pGroup)
		m_pGroup->Save(hWrite, dwParam);
}


void CObjectGroupSaveGameObject::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	ObjectGroup::Load(hRead, dwParam);
}


void ObjectGroupMgr::AddSaveObjects(ObjectList *pList)
{
	for(int i=0; i < m_nItems; i++)
	{
		ObjectCreate create((DBYTE)OT_NORMAL);
		CObjectGroupSaveGameObject *pObject = CObjectGroupSaveGameObject::Create(&create);
		if(pObject)
		{
			pObject->m_pGroup = m_pItems[i];
			g_pServerDE->AddObjectToList(pList, pObject->m_hObject);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ObjectGroupMgr::AddGroup   [0x100dcad0]
// ----------------------------------------------------------------------- //

ObjectGroup* ObjectGroupMgr::AddGroup(char *pName)
{
	ObjectGroup *pGroup = new ObjectGroup;
	if(!pGroup)
		return 0;

	pGroup->SetName(pName);

	if(!AddItem(pGroup))
	{
		PrintAll("Unable to add group %s. You have too many groups in this level!", pName);
		return 0;
	}

	return pGroup;
}
