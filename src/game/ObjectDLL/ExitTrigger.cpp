// ExitTrigger.cpp -- CExitTrigger, a volume that sends the player to the next level.
//
// object.lto 0x1002cf60 to 0x1002d7e0.

#include "ExitTrigger.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "ServerShell.h"
#include "TravelData.h"
#include "../Shared/MsgIds.h"


BEGIN_CLASS(CExitTrigger)
	ADD_STRINGPROP_FLAG(NextWorld, "", 0)
	ADD_STRINGPROP_FLAG(StartPointName, "", 0)
END_CLASS_DEFAULT_FLAGS(CExitTrigger, CTriggerBrush, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CExitTrigger)		// 0x1002d0e0


CExitTrigger::CExitTrigger()
{
	m_bInvalid = false;
}


CExitTrigger::~CExitTrigger()
{
}


void CExitTrigger::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);

	*pCreate->m_pContainerCode = CC_EXITTRIGGER;

	if(nType == 1)
	{
		PropReader prop;
		char *pWorld;
		char *pStart;

		prop.GetString(&pWorld, "NextWorld");
		if(pWorld && strlen(pWorld) > PATHNAME_LEN)
		{
			PrintAll("ExitTrigger NextWorld name for %s exceeds %i characters in length", pCreate->m_pName, PATHNAME_LEN);
			m_bInvalid = true;
		}
		else if(!pWorld)
		{
			PrintAll("ExitTrigger must specifiy a next world!");
			m_bInvalid = true;
		}
		else
			CopyPath(m_Exit.m_NextWorld, pWorld);

		// The property of the class has a different name: StartPointName.
		prop.GetString(&pStart, "StartPoint");
		if(pStart && strlen(pStart) > PATHNAME_LEN)
		{
			PrintAll("ExitTrigger StartPoint name for %s exceeds %i characters in length", pCreate->m_pName, PATHNAME_LEN);
			m_bInvalid = true;
		}
		else
			CopyPath(m_Exit.m_StartPoint, pStart);
	}

	if(g_pServerShell && g_pServerShell->m_GameInfo.m_nType)
		m_bInvalid = true;
}


void CExitTrigger::InitialUpdate(int nType)
{
	CTriggerBrush::InitialUpdate(nType);

	if(m_bInvalid == true)
	{
		g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
		return;
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CExitTrigger::Update()
{
	if(m_bInvalid == true)
		g_pServerDE->RemoveObject(m_hObject);
}


DDWORD CExitTrigger::ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead)
{
	switch(messageID)
	{
		case MID_TRIGGER:
		{
			HOBJECT hObject = g_pServerDE->ReadFromMessageObject(hRead);
			Enter(hObject);
			return 1;
		}
	}

	return CTriggerBrush::ObjectMessageFn(hSender, messageID, hRead);
}


void CExitTrigger::Enter(HOBJECT &hObject)
{
	if(g_pServerShell->m_GameInfo.m_nType)
		return;

	if(m_bInvalid == true)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	m_Exit.Go(hObject);
}


void CExitTrigger::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	m_Exit.Save(hWrite);
	g_pServerDE->WriteToMessageByte(hWrite, m_bInvalid);
}


void CExitTrigger::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	m_Exit.Load(hRead);
	m_bInvalid = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}


inline CPlayerObj* GetPlayer(HOBJECT hObject)
{
	return CPlayerObj::FromHandle(hObject);
}


void LevelExit::Go(HOBJECT hPlayer)
{
	Go(hPlayer, g_pServerShell->m_Level, m_NextWorld);
}


void LevelExit::Go(HOBJECT hPlayer, char *pWorld, char *pNextWorld)
{
	CPlayerObj *pPlayer = GetPlayer(hPlayer);
	if(!pPlayer)
		return;

	if(stricmp(pNextWorld, "menu") == 0)
	{
		ExitToMenu(0);
		return;
	}

	if(stricmp(pNextWorld, "endgame") == 0)
	{
		ExitToMenu(1);
		return;
	}

	CopyPath(g_TravelData.m_World, pWorld);
	CopyPath(g_TravelData.m_NextWorld, pNextWorld);
	CopyPath(g_TravelData.m_StartPoint, m_StartPoint);

	g_TravelData.m_Unknown198 = pPlayer->m_Unknown254;
	g_TravelData.SetUnknown1c8(pPlayer->m_Unknown26c);
	g_TravelData.SetUnknown1c4(pPlayer->m_Unknown268);
	g_TravelData.m_UserFlags = g_pServerDE->GetObjectUserFlags(pPlayer->m_hObject) & 0xffc00000;

	HMESSAGEWRITE hMsg = g_pServerDE->StartMessage(0, MID_PLAYER_EXITLEVEL);
	g_TravelData.Write(hMsg);
	g_pServerDE->WriteToMessageByte(hMsg, g_pServerShell->m_nLoadType);
	g_pServerDE->EndMessage(hMsg);
}


void LevelExit::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageString(hWrite, m_NextWorld);
	g_pServerDE->WriteToMessageString(hWrite, m_StartPoint);
}


void LevelExit::Load(HMESSAGEREAD hRead)
{
	strcpy(m_NextWorld, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_StartPoint, g_pServerDE->ReadFromMessageString(hRead));
}
