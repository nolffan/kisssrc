// TriggerBrushSecret.cpp -- CTriggerBrush_Secret, the volume of a secret area.
//
// object.lto 0x10030a70 to 0x10030d70.

#include "TriggerBrushSecret.h"
#include "CacheList.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "Print.h"
#include "Sound.h"
#include "LevelStats.h"
#include "../Shared/MsgIds.h"


char*	GetTableString(int nId);		// 0x10102040 (name ours)


BEGIN_CLASS(CTriggerBrush_Secret)
END_CLASS_DEFAULT_FLAGS(CTriggerBrush_Secret, CTriggerBrush, NULL, NULL, 0)


CTriggerBrush_Secret::CTriggerBrush_Secret()
{
	m_bFound = false;
}


CTriggerBrush_Secret::~CTriggerBrush_Secret()
{
}


void CTriggerBrush_Secret::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);
	*pCreate->m_pContainerCode = CC_TRIGGERSECRET;
	g_CacheList.Add(FT_SOUND, "sounds/pickups/secret.wav");
}


void CTriggerBrush_Secret::InitialUpdate(int nType)
{
	CTriggerBrush::InitialUpdate(nType);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);

	if(nType != 3)
		g_LevelStats.m_nMaxSecrets++;
}


void CTriggerBrush_Secret::Enter(HOBJECT &hObject)
{
	if(m_bFound == true)
		return;

	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject);
	if(!pPlayer)
		return;

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	SoundInfo sound;
	sound.PlayLocal("sounds/pickups/secret.wav", 0, 0);

	g_LevelStats.m_nFoundSecrets++;
	HCLIENT hClient = pPlayer->m_hClient;
	PrintColor2(hClient, 1, 3.0f, GetTableString(4));
	m_bFound = true;
}


DDWORD CTriggerBrush_Secret::ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead)
{
	if(messageID == MID_TRIGGER)
	{
		HOBJECT hObject = g_pServerDE->ReadFromMessageObject(hRead);
		Enter(hObject);
	}

	return CTriggerBrush::ObjectMessageFn(hSender, messageID, hRead);
}


void CTriggerBrush_Secret::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFound);
}


void CTriggerBrush_Secret::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	*(DBYTE*)&m_bFound = g_pServerDE->ReadFromMessageByte(hRead);
}
