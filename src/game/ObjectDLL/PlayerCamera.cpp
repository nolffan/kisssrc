// PlayerCamera.cpp -- the debug camera of a player.
//
// object.lto 0x100fc690 to 0x100fcbd0. The names are ours.

#include "../Shared/MsgIds.h"
#include "CharMgr.h"
#include "ObjectMessage.h"
#include "PlayerCamera.h"
#include "PlayerObj.h"
#include "Print.h"

extern ServerDE	*g_pServerDE;

class CBaseMonster;
CBaseMonster*	MonsterFromHandle(HOBJECT &hObject);	// 0x1006d910

static HOBJECT	s_hDebugTarget;		// 0x1016da8c
extern bool		g_Unknown1016da90;


PlayerCamera::PlayerCamera()
{
	m_hTarget = 0;
	m_bOn = true;
	m_nView = CAMERA_FIRSTPERSON;
	m_bFixedPos = false;
	m_vPos.z = 0.0f;
	m_vPos.y = 0.0f;
	m_vPos.x = 0.0f;
	g_Unknown1016da90 = false;
	s_hDebugTarget = 0;
}


void PlayerCamera::NextMonster(HCLIENT hClient)
{
	HOBJECT hObject;

	if(!hClient || !m_bOn)
		return;

	if(!m_hTarget || !(hObject = g_pCharMgr->GetNext(m_hTarget, CHAR_TYPE2)))
	{
		hObject = g_pCharMgr->GetFirst(CHAR_TYPE2);
		if(!hObject)
		{
			ConsolePrintf("No monsters.");
			return;
		}
	}

	HOBJECT hMonster = hObject;
	if(MonsterFromHandle(hMonster))
	{
		SetTarget(hClient, hObject, 0);
		s_hDebugTarget = m_hTarget;
	}
}


void PlayerCamera::Toggle(HCLIENT hClient)
{
	ConsolePrintf("Toggling debug camera...");

	if(m_nView < 4)
	{
		ObjectMessage msg(0);
		msg.WriteByte(MID_PLAYER_LOADCLIENT);
		msg.WriteByte(CAMERA_FIRSTPERSON);
		msg.SendToClient(hClient, MID_CONFIRM_COMMAND);
		m_nView = CAMERA_FIRSTPERSON;
		ConsolePrintf("Returning to first person...");
	}
	else if(s_hDebugTarget)
	{
		SetTarget(hClient, s_hDebugTarget, 0);
		ConsolePrintf("Targetting debug object...");
	}
}


void PlayerCamera::NextView(HCLIENT hClient)
{
	if(!m_bOn)
		return;

	if(m_nView < 4)
	{
		int nView = m_nView + 1;
		if(nView >= 4)
			m_nView = CAMERA_FIRSTPERSON;
		else
			m_nView = nView;
	}
	else
		m_nView = 0;

	ObjectMessage msg(0);
	msg.WriteByte(MID_PLAYER_LOADCLIENT);
	msg.WriteByte((DBYTE)m_nView);
	msg.SendToClient(hClient, MID_CONFIRM_COMMAND);
}


void PlayerCamera::FindTarget(HCLIENT hClient)
{
	if(FindPlayer(hClient))
	{
		DebugPrintf("Reacquiring camera target...");
		SetTarget(hClient, m_hTarget, m_nView);
	}
}


void PlayerCamera::UpdateViewPos(HCLIENT hClient, HOBJECT hPlayer)
{
	DVector vPos;

	if(m_bFixedPos == true)
		vPos = m_vPos;
	else if(m_nView < 4)
	{
		if(m_hTarget)
		{
			DVector vTarget;
			g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
			g_pServerDE->SetClientViewPos(hClient, &vTarget);
		}
		return;
	}
	else
		g_pServerDE->GetObjectPos(hPlayer, &vPos);

	g_pServerDE->SetClientViewPos(hClient, &vPos);
}


void PlayerCamera::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTarget);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nView);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFixedPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageByte(hWrite, g_Unknown1016da90);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, s_hDebugTarget);
}


inline HOBJECT LoadObject(HMESSAGEREAD hRead)
{
	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	return hObject;
}


void PlayerCamera::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_hTarget = LoadObject(hRead);
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_nView = g_pServerDE->ReadFromMessageByte(hRead);
	m_bFixedPos = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_Unknown1016da90 = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	s_hDebugTarget = LoadObject(hRead);
}


void PlayerCamera::SetTarget(HCLIENT hClient, HOBJECT hTarget, int nView)
{
	m_hTarget = hTarget;
	m_nView = nView;

	ObjectMessage msg(0);
	DVector vPos;
	g_pServerDE->GetObjectPos(hTarget, &vPos);
	msg.WriteObject(hTarget);
	msg.WriteCompPos(vPos);
	msg.WriteByte((DBYTE)nView);
	msg.SendToClient(hClient, MID_PLAYERCAM_TARGET);
	g_pServerDE->SetClientViewPos(hClient, &vPos);
}
