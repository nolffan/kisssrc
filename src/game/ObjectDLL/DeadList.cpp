// DeadList.cpp -- the save and the load of the list of the dead monsters.
//
// object.lto 0x1007d510 to 0x1007d970. CDeadMonsterListSaveGameObject is in the retail
// binary. The other names are ours.

#include "DeadList.h"
#include "ObjectCreate.h"
#include "SaveGameObject.h"
#include "SaveLoad.h"

// The object that puts the list in a saved game. The size is 0x54.
class CDeadMonsterListSaveGameObject : public CSaveGameObject
{
	public:

						CDeadMonsterListSaveGameObject();			// 0x1007d5d0
		virtual			~CDeadMonsterListSaveGameObject();			// 0x1007d610

		static CDeadMonsterListSaveGameObject*	Create(ObjectCreateStruct *pStruct);	// 0x1007d580

		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1007d640
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1007d620
};

BEGIN_CLASS(CDeadMonsterListSaveGameObject)
END_CLASS_DEFAULT_FLAGS(CDeadMonsterListSaveGameObject, CSaveGameObject, NULL, NULL, CF_HIDDEN)

IMPLEMENT_CREATE(CDeadMonsterListSaveGameObject)


CDeadMonsterListSaveGameObject::CDeadMonsterListSaveGameObject()
{
}


CDeadMonsterListSaveGameObject::~CDeadMonsterListSaveGameObject()
{
}


void CDeadMonsterListSaveGameObject::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_DeadList.Save(hWrite, dwParam);
}


void CDeadMonsterListSaveGameObject::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	g_DeadList.Load(hRead, dwParam);
}


void DeadNode::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hObject);
	SaveFloat(hWrite, m_fTime);
}


void DeadNode::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hObject = hObject;
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


void DeadList::AddSaveObjects(ObjectList *pList)
{
	ObjectCreate create((DBYTE)OT_NORMAL);
	CDeadMonsterListSaveGameObject *pObject = CDeadMonsterListSaveGameObject::Create(&create);
	if(pObject && pObject->m_hObject)
		g_pServerDE->AddObjectToList(pList, pObject->m_hObject);
}


void DeadList::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageDWord(hWrite, m_nItems);
	for(DeadNode *pNode = m_pHead; pNode; pNode = pNode->m_pNext)
		pNode->Save(hWrite, dwParam);
}


void DeadList::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	Clear();

	int nItems = g_pServerDE->ReadFromMessageDWord(hRead);
	for(int i=0; i < nItems; i++)
	{
		DeadNode node;
		node.Load(hRead, dwParam);
		if(node.m_hObject)
			AddNode(node.m_hObject, node.m_fTime);
	}
}
