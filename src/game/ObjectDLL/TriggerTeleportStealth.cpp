// TriggerTeleportStealth.cpp -- CTriggerTeleportStealth, a volume that moves the player.
// The player does not see it.
//
// object.lto 0x10030d70 to 0x10031100.

#include "TriggerTeleportStealth.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "../Shared/MsgIds.h"


BEGIN_CLASS(CTriggerTeleportStealth)
	ADD_VECTORPROP_VAL_FLAG(destination, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_BOOLPROP_FLAG(trigger_once, 0, 0)
END_CLASS_DEFAULT_FLAGS(CTriggerTeleportStealth, CTriggerBrush, NULL, NULL, 0)


static void SendTeleport(DVector &vOffset)		// 0x10030ef0
{
	LMessage *pMsg = CreateMessage();
	if(pMsg)
	{
		pMsg->WriteVector(vOffset);
		g_pServerDE->SendToClient(*pMsg, MID_TELEPORT_PLAYER, 0, MESSAGE_GUARANTEED);
		pMsg->Release();
	}
}


CTriggerTeleportStealth::CTriggerTeleportStealth()
{
	m_bTriggered = false;
	m_bOnce = false;
}


CTriggerTeleportStealth::~CTriggerTeleportStealth()
{
}


void CTriggerTeleportStealth::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);

	*pCreate->m_pContainerCode = CC_TRIGGERTELEPORT;

	if(nType == 1)
	{
		PropReader prop;
		DVector vDest;
		DVector vPos;

		prop.GetByte(&m_bOnce, "trigger_once");
		prop.GetVector(&vDest, "destination");
		prop.GetVector(&vPos, "Pos");
		VEC_SUB(m_vOffset, vDest, vPos);
	}
}


void CTriggerTeleportStealth::InitialUpdate(int nType)
{
	CTriggerBrush::InitialUpdate(nType);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CTriggerTeleportStealth::Enter(HOBJECT &hObject)
{
	if(m_bTriggered == true && m_bOnce == 1)
		return;

	if(IsPlayer(hObject))
	{
		SendTeleport(m_vOffset);
		m_bTriggered = true;
	}
}


void CTriggerTeleportStealth::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnce);
	g_pServerDE->WriteToMessageByte(hWrite, m_bTriggered);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vOffset);
}


void CTriggerTeleportStealth::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	m_bOnce = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bTriggered = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vOffset);
}
