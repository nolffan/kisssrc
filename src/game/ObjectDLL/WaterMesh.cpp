// WaterMesh.cpp -- CWaterMeshSaveGameObject, the state of the flowing water, and the object that saves it.
//
// object.lto 0x10039520 to 0x10039f60, and 0x1003a2d0.

#include "WaterMesh.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "SaveLoad.h"
#include "../Shared/MsgIds.h"


BEGIN_CLASS(CWaterMeshSaveGameObject)
END_CLASS_DEFAULT_FLAGS(CWaterMeshSaveGameObject, CSaveGameObject, NULL, NULL, CF_HIDDEN)


WaterMeshList	g_WaterMeshes;


WaterMesh* WaterMeshList::Add(char *pName)
{
	WaterMesh *pMesh = Find(pName);
	if(pMesh)
		return pMesh;

	pMesh = new WaterMesh;
	if(!pMesh)
		return 0;

	pMesh->m_Name.Set(pName);
	AddItem(pMesh);
	return pMesh;
}


void WaterMeshList::Clear()
{
	DeleteAll();
}


void WaterMeshList::Show(char *pName)
{
	if(pName)
	{
		WaterMesh *pMesh = Find(pName);
		if(pMesh)
		{
			pMesh->m_bVisible = true;

			LMessage *pMsg = CreateMessage();
			if(pMsg)
			{
				pMsg->WriteByte(SFX_WATERMESH);
				pMsg->WriteByte(WATERMESH_SHOW);
				pMsg->WriteString(pName);
				g_pServerDE->SendToClient(*pMsg, MID_EFFECT_UPDATE, NULL, MESSAGE_GUARANTEED);
				pMsg->Release();
			}
		}
	}
}


void WaterMeshList::Hide(char *pName)
{
	if(pName)
	{
		WaterMesh *pMesh = Find(pName);
		if(pMesh)
		{
			pMesh->m_bVisible = false;

			LMessage *pMsg = CreateMessage();
			if(pMsg)
			{
				pMsg->WriteByte(SFX_WATERMESH);
				pMsg->WriteByte(WATERMESH_HIDE);
				pMsg->WriteString(pName);
				g_pServerDE->SendToClient(*pMsg, MID_EFFECT_UPDATE, NULL, MESSAGE_GUARANTEED);
				pMsg->Release();
			}
		}
	}
}


void WaterMeshList::SetKeyframe(char *pName, DDWORD nKeyframe, float fTime)
{
	if(pName)
	{
		WaterMesh *pMesh = Find(pName);
		if(pMesh)
		{
			pMesh->m_nKeyframe = nKeyframe;

			LMessage *pMsg = CreateMessage();
			if(pMsg)
			{
				pMsg->WriteByte(SFX_WATERMESH);
				pMsg->WriteByte(WATERMESH_KEYFRAME);
				pMsg->WriteString(pName);
				pMsg->WriteDWord(nKeyframe);
				pMsg->WriteFloat(fTime);
				g_pServerDE->SendToClient(*pMsg, MID_EFFECT_UPDATE, NULL, MESSAGE_GUARANTEED);
				pMsg->Release();
			}
		}
	}
}


void WaterMeshList::SetText(char *pName, char *pText)
{
	if(pName && pText)
	{
		WaterMesh *pMesh = Find(pName);
		if(pMesh)
		{
			pMesh->m_Unknown10.Set(pText);

			LMessage *pMsg = CreateMessage();
			if(pMsg)
			{
				pMsg->WriteByte(SFX_WATERMESH);
				pMsg->WriteByte(WATERMESH_TEXT);
				pMsg->WriteString(pName);
				pMsg->WriteString(pText);
				g_pServerDE->SendToClient(*pMsg, MID_EFFECT_UPDATE, NULL, MESSAGE_GUARANTEED);
				pMsg->Release();
			}
		}
	}
}


void WaterMeshList::AddSaveObjects(ObjectList *pList)
{
	for(int i=0; i < m_nItems; i++)
	{
		ObjectCreate create((DBYTE)OT_NORMAL);
		CWaterMeshSaveGameObject *pObject = CWaterMeshSaveGameObject::Create(&create);
		if(pObject)
		{
			pObject->m_pMesh = Get(i);
			g_pServerDE->AddObjectToList(pList, pObject->m_hObject);
		}
	}
}


CWaterMeshSaveGameObject* CWaterMeshSaveGameObject::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CWaterMeshSaveGameObject");
	return (CWaterMeshSaveGameObject*)g_pServerDE->CreateObject(hClass, pStruct);
}


CWaterMeshSaveGameObject::CWaterMeshSaveGameObject()
{
	m_pMesh = 0;
}


void CWaterMeshSaveGameObject::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	if(m_pMesh)
	{
		g_pServerDE->WriteToMessageString(hWrite, m_pMesh->m_Name);
		g_pServerDE->WriteToMessageString(hWrite, m_pMesh->m_Unknown10);
		g_pServerDE->WriteToMessageDWord(hWrite, m_pMesh->m_nKeyframe);
		g_pServerDE->WriteToMessageByte(hWrite, m_pMesh->m_bVisible);
	}
}


void CWaterMeshSaveGameObject::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	WaterMesh mesh;
	mesh.m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	mesh.m_Unknown10.Set(g_pServerDE->ReadFromMessageString(hRead));
	mesh.m_nKeyframe = g_pServerDE->ReadFromMessageDWord(hRead);
	mesh.m_bVisible = g_pServerDE->ReadFromMessageByte(hRead) != 0;

	m_pMesh = g_WaterMeshes.Add(mesh.m_Name);
	if(m_pMesh)
	{
		m_pMesh->m_Name = mesh.m_Name;
		m_pMesh->m_Unknown10 = mesh.m_Unknown10;
		m_pMesh->m_nKeyframe = mesh.m_nKeyframe;
		m_pMesh->m_bVisible = mesh.m_bVisible;
		SetNextUpdate(0.001f);
	}
}


// After a load, this tells the clients the state of the mesh.
void CWaterMeshSaveGameObject::Update()
{
	if(m_pMesh)
	{
		if(!m_pMesh->m_bVisible)
			g_WaterMeshes.Hide(m_pMesh->m_Name);
		if(m_pMesh->m_nKeyframe)
			g_WaterMeshes.SetKeyframe(m_pMesh->m_Name, m_pMesh->m_nKeyframe, 0.0f);
		if(m_pMesh->m_Unknown10.m_Text[0])
			g_WaterMeshes.SetText(m_pMesh->m_Name, m_pMesh->m_Unknown10);
		g_pServerDE->RemoveObject(m_hObject);
	}
}
