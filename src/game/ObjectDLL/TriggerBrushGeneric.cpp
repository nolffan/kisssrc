// TriggerBrushGeneric.cpp -- CTriggerBrush_Generic, a volume that sends a trigger message to a group.
//
// object.lto 0x1002fae0 to 0x10030380.

#include "TriggerBrushGeneric.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "SaveLoad.h"
#include "MsgIds.h"


BEGIN_CLASS(CTriggerBrush_Generic)
	ADD_STRINGPROP_FLAG(EnterTargetGroup, "", 0)
	ADD_STRINGPROP_FLAG(ExitTargetGroup, "", 0)
	ADD_BOOLPROP_FLAG(TriggerOnEnter, 1, 0)
	ADD_BOOLPROP_FLAG(TriggerOnExit, 0, 0)
	ADD_BOOLPROP_FLAG(TriggerOnce, 1, 0)
	ADD_REALPROP_FLAG(RetriggerTime, 3.0f, 0)
END_CLASS_DEFAULT_FLAGS(CTriggerBrush_Generic, CTriggerBrush, NULL, NULL, 0)


CTriggerBrush_Generic::CTriggerBrush_Generic()
{
	m_bOnEnter = true;
	m_bOnExit = false;
	m_pEnterGroup = 0;
	m_pExitGroup = 0;
	m_bOnce = true;
	m_fRetriggerTime = 3.0f;
	m_bInvalid = false;
	m_bEntered = false;
	m_bExited = false;
}


CTriggerBrush_Generic::~CTriggerBrush_Generic()
{
}


void CTriggerBrush_Generic::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);

	*pCreate->m_pContainerCode = CC_EXITTRIGGER;

	if(nType == 1)
	{
		PropReader prop;
		char *pName;

		prop.GetString(&pName, "EnterTargetGroup");
		if(pName && strlen(pName) > GROUPNAME_LEN)
		{
			PrintAll("EnterTargetGroup name for % s exceeds %i characters in length. Trigger removed.", pCreate->m_pName, GROUPNAME_LEN);
			m_bInvalid = true;
		}
		strncpy(m_EnterGroup, pName, GROUPNAME_LEN-1);
		m_EnterGroup[GROUPNAME_LEN-1] = 0;

		prop.GetString(&pName, "ExitTargetGroup");
		if(pName && strlen(pName) > GROUPNAME_LEN)
		{
			PrintAll("ExitTargetGroup name for % s exceeds %i characters in length.  Trigger removed.", pCreate->m_pName, GROUPNAME_LEN);
			m_bInvalid = true;
		}
		strncpy(m_ExitGroup, pName, GROUPNAME_LEN-1);
		m_ExitGroup[GROUPNAME_LEN-1] = 0;

		prop.GetByte(&m_bOnEnter, "TriggerOnEnter");
		prop.GetByte(&m_bOnExit, "TriggerOnExit");
		prop.GetByte(&m_bOnce, "TriggerOnce");
		prop.GetFloat(&m_fRetriggerTime, "RetriggerTime");
	}
}


void CTriggerBrush_Generic::InitialUpdate(int nType)
{
	CTriggerBrush::InitialUpdate(nType);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void TriggerGroup(ObjectGroup **ppGroup, char *pName, HOBJECT &hObject);


void CTriggerBrush_Generic::Enter(HOBJECT &hObject)
{
	if(m_bOnce == 1 && m_bEntered == true)
		return;

	if(m_bInvalid == true)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	if(CPlayerObj::IsClass(hObject) && m_bOnEnter == 1)
	{
		TriggerGroup(&m_pEnterGroup, m_EnterGroup, hObject);
		m_bEntered = true;
	}
}


void CTriggerBrush_Generic::Leave(HOBJECT &hObject)
{
	if(m_bOnce == 1 && m_bExited == true)
		return;

	if(m_bInvalid == true)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	if(CPlayerObj::IsClass(hObject) && m_bOnExit == 1)
	{
		TriggerGroup(&m_pExitGroup, m_ExitGroup, hObject);
		m_bExited = true;
	}
}


// Sends the trigger message to each object of the group. 0x100300a0.
void TriggerGroup(ObjectGroup **ppGroup, char *pName, HOBJECT &hObject)
{
	CBaseClass *pObject = CBaseClass::FromHandle(hObject);
	if(!pObject)
		return;

	if(!*ppGroup)
	{
		*ppGroup = g_pObjectGroupMgr->FindGroup(pName);
		if(!*ppGroup)
			return;
	}

	HOBJECT hTarget = (*ppGroup)->GetFirst();
	while(hTarget)
	{
		HMESSAGEWRITE hMsg = g_pServerDE->StartMessageToObject(pObject, hTarget, MID_TRIGGER);
		g_pServerDE->WriteToMessageObject(hMsg, hObject);
		g_pServerDE->EndMessage(hMsg);
		hTarget = (*ppGroup)->GetNext();
	}
}


// NOTE:	Retail writes m_bOnEnter and m_bOnExit two times. It does not write
//			m_bEntered and m_bExited.
void CTriggerBrush_Generic::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_EnterGroup);
	g_pServerDE->WriteToMessageString(hWrite, m_ExitGroup);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnEnter);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnExit);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnce);
	SaveFloat(hWrite, m_fRetriggerTime);
#ifdef KISSSRC_MODERN
	g_pServerDE->WriteToMessageByte(hWrite, m_bInvalid);
	// (the first bit is what retail saves here)
	g_pServerDE->WriteToMessageByte(hWrite, (m_bOnEnter ? 1 : 0) | (m_bEntered ? 2 : 0));
	g_pServerDE->WriteToMessageByte(hWrite, (m_bOnExit ? 1 : 0) | (m_bExited ? 2 : 0));
#else
	g_pServerDE->WriteToMessageByte(hWrite, m_bInvalid);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnEnter);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnExit);
#endif
}


void CTriggerBrush_Generic::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	strcpy(m_EnterGroup, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_ExitGroup, g_pServerDE->ReadFromMessageString(hRead));
	m_bOnEnter = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOnExit = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOnce = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fRetriggerTime = g_pServerDE->ReadFromMessageFloat(hRead);
#ifdef KISSSRC_MODERN
	m_bInvalid = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bEntered = (g_pServerDE->ReadFromMessageByte(hRead) & 2) != 0;
	m_bExited = (g_pServerDE->ReadFromMessageByte(hRead) & 2) != 0;
#else
	m_bInvalid = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOnEnter = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOnExit = g_pServerDE->ReadFromMessageByte(hRead) != 0;
#endif
}
