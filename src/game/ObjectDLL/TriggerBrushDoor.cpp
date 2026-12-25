// TriggerBrushDoor.cpp -- CTriggerBrushDoor, a volume that opens or closes a door.
//
// object.lto 0x1002f530 to 0x1002fae0.

#include "TriggerBrushDoor.h"
#include "DoorSliding.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "StrCopy.h"


BEGIN_CLASS(CTriggerBrushDoor)
	ADD_STRINGPROP_FLAG(door_name, "", 0)
	ADD_BOOLPROP_FLAG(open_when_enter, 1, 0)
	ADD_BOOLPROP_FLAG(open_when_leave, 0, 0)
	ADD_BOOLPROP_FLAG(close_when_enter, 0, 0)
	ADD_BOOLPROP_FLAG(close_when_leave, 0, 0)
END_CLASS_DEFAULT_FLAGS(CTriggerBrushDoor, CTriggerBrush, NULL, NULL, CF_HIDDEN)


CTriggerBrushDoor::CTriggerBrushDoor()
{
	m_hDoor = 0;
	m_bOpenOnEnter = true;
	m_bOpenOnLeave = false;
	m_bCloseOnEnter = false;
	m_bCloseOnLeave = false;
	m_bSearched = false;
}


CTriggerBrushDoor::~CTriggerBrushDoor()
{
}


void CTriggerBrushDoor::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);

	*pCreate->m_pContainerCode = CC_TRIGGERDOOR;

	if(nType == 1)
	{
		PropReader prop;
		prop.GetString128(m_DoorName, "door_name");
		prop.GetByte(&m_bOpenOnEnter, "open_when_enter");
		prop.GetByte(&m_bOpenOnLeave, "open_when_leave");
		prop.GetByte(&m_bCloseOnEnter, "close_when_enter");
		prop.GetByte(&m_bCloseOnLeave, "close_when_leave");
	}
}


void CTriggerBrushDoor::InitialUpdate(int nType)
{
	CTriggerBrush::InitialUpdate(nType);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CTriggerBrushDoor::FindDoor()
{
	if(m_bSearched)
		return;

	m_bSearched = true;

	CDoorSliding *pDoor = CDoorSliding::Find(m_DoorName);
	if(pDoor)
		m_hDoor = pDoor->m_hObject;
}


void CTriggerBrushDoor::Update()
{
	FindDoor();
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CTriggerBrushDoor::Enter(HOBJECT &hObject)
{
	if(!IsPlayer(hObject))
		return;

	CDoorSliding *pDoor = CDoorSliding::FromHandle(m_hDoor);
	if(pDoor)
	{
		if(m_bOpenOnEnter == 1)
			pDoor->Open();
		else if(m_bCloseOnEnter == 1)
			pDoor->Close();
	}
}


void CTriggerBrushDoor::Leave(HOBJECT &hObject)
{
	if(!IsPlayer(hObject))
		return;

	CDoorSliding *pDoor = CDoorSliding::FromHandle(m_hDoor);
	if(pDoor)
	{
		if(m_bOpenOnLeave == 1)
			pDoor->Open();
		else if(m_bCloseOnLeave == 1)
			pDoor->Close();
	}
}


void CTriggerBrushDoor::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_DoorName);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpenOnEnter);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpenOnLeave);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCloseOnEnter);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCloseOnLeave);
}


void CTriggerBrushDoor::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	m_DoorName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bOpenOnEnter = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOpenOnLeave = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bCloseOnEnter = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bCloseOnLeave = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_hDoor = 0;
	m_bSearched = false;
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
}
