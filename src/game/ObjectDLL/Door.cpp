// Door.cpp -- CDoor, the base of all doors.
//
// object.lto 0x10028a60 to 0x10029bd0.

#include <stdarg.h>
#include <stdio.h>
#include "Door.h"
#include "IndexFile.h"
#include "LevelVars.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "VecMath.h"


#define MAX_DOOR_FRAME_TIME		0.2f

#define USERFLAG2_CANUSE		0x80000000		// name ours


BEGIN_CLASS(CDoor)
	ADD_BOOLPROP_FLAG(player_use, 0, 0)
	ADD_STRINGPROP_FLAG(double_door_name, "", 0)
	ADD_STRINGPROP_FLAG(lock_name, "", 0)
	ADD_REALPROP_FLAG(lock_lower_value, 1.0f, 0)
	ADD_REALPROP_FLAG(lock_upper_value, 1.0f, 0)
	ADD_STRINGPROP_FLAG(sound_profile, "", 0)
	ADD_STRINGPROP_FLAG(open_command1, "", 0)
	ADD_STRINGPROP_FLAG(open_command2, "", 0)
	ADD_STRINGPROP_FLAG(open_command3, "", 0)
	ADD_STRINGPROP_FLAG(open_command4, "", 0)
	ADD_BOOLPROP_FLAG(play_open_script_once, 1, 0)
	ADD_STRINGPROP_FLAG(portal_name, "", 0)
	ADD_BOOLPROP_FLAG(noclip_when_not_closed, 0, 0)
	ADD_BOOLPROP_FLAG(crushing, 0, 0)
	ADD_LONGINTPROP_FLAG(map_message_id, 0, 0)
	ADD_BOOLPROP_FLAG(ticket, 0, 0)
END_CLASS_DEFAULT_FLAGS(CDoor, CBaseClass, NULL, NULL, 0)


static bool		s_bCrushing;		// 0x10150ba4
static int		s_nNextScript;		// 0x10150ba8

extern char		*g_LockedVoices[][13];	// 0x10149260: for each character


IMPLEMENT_GAMECLASS(CDoor)			// 0x10028b50


static char* FormatName(char *pBuf, char *pFormat, ...);


CDoor::CDoor() : CBaseClass(OT_WORLDMODEL)
{
	m_nState = DOOR_CLOSED;
	m_bPlayerUse = false;
	m_fLockUpper = 1.0f;
	m_fLockLower = 1.0f;
	m_LockedSoundTime.Reset();
	m_LockedSoundTime.Add(0.5f);
	m_LockedVoiceTime.Reset();
	m_LockedVoiceTime.Add(60.0f);
	m_pSound = 0;
	m_pOpenScript = new ScriptCommands;
	m_bOpenScriptOnce = true;
	m_bOpenScriptPlayed = false;
	m_bNoClip = false;
	m_nMapMessage = 0;
	m_bTicket = false;
}


CDoor::~CDoor()
{
	if(m_pSound)
	{
		delete m_pSound;
		m_pSound = 0;
	}

	if(m_pOpenScript)
	{
		delete m_pOpenScript;
		m_pOpenScript = 0;
	}
}


void CDoor::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	pCreate->m_pStruct->m_ObjectType = OT_WORLDMODEL;

	if(nType == 1)
	{
		PropReader prop;

		prop.GetByte(&m_bPlayerUse, "player_use");
		prop.GetString32(m_LockName, "lock_name");
		prop.GetFloat(&m_fLockLower, "lock_lower_value");
		prop.GetFloat(&m_fLockUpper, "lock_upper_value");
		if(m_fLockLower > m_fLockUpper)
			SetFloat(m_fLockUpper, m_fLockLower);

		prop.GetString128(m_Name, "Name");
		m_Name.ToLower();
		prop.GetString128(m_DoubleDoorName, "double_door_name");

		FixedString<256> profile;
		prop.GetString256(profile, "sound_profile");
		if(profile.m_Text[0])
		{
			m_pSound = CreateSoundState(m_hObject, profile);
			if(!m_pSound)
				PrintAll("Could not find sound profile \"%s\" for door \"%s\"", profile.m_Text, m_Name.m_Text);
			else
				CacheSoundProfile(profile);
		}

		FixedString<256> command;
		prop.GetString256(command, "open_command1");
		m_pOpenScript->AddCommand(command);
		prop.GetString256(command, "open_command2");
		m_pOpenScript->AddCommand(command);
		prop.GetString256(command, "open_command3");
		m_pOpenScript->AddCommand(command);
		prop.GetString256(command, "open_command4");
		m_pOpenScript->AddCommand(command);

		prop.GetByte((DBYTE*)&m_bOpenScriptOnce, "play_open_script_once");
		prop.GetString256(m_PortalName, "portal_name");
		prop.GetByte((DBYTE*)&m_bNoClip, "noclip_when_not_closed");
		prop.GetByte((DBYTE*)&s_bCrushing, "crushing");
		prop.GetBool(&m_bTicket, "ticket");
		prop.GetLong(&m_nMapMessage, "map_message_id");
		if(m_bTicket && m_nMapMessage == 0)
			m_nMapMessage = 6;

		strncpy(pCreate->m_pFilename, pCreate->m_pName, MAX_CS_FILENAME_LEN);
		pCreate->m_pFilename[MAX_CS_FILENAME_LEN] = 0;
		pCreate->SetSkinName("");

		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_SOLID | FLAG_BOXPHYSICS;
		*pCreate->m_pNextUpdate = 0.001f;
	}
}


inline DBYTE	GetPriority(HOBJECT hObject)					{return g_pServerDE->GetBlockingPriority(hObject);}
inline void		SetPriority(HOBJECT hObject, DBYTE nPriority)	{g_pServerDE->SetBlockingPriority(hObject, nPriority);}


void CDoor::InitialUpdate(int nType)
{
	SetPriority(m_hObject, GetPriority(m_hObject) + 1);

	if(m_pSound)
		m_pSound->SetObject(m_hObject);

	char name[64];
	FormatName(name, "(CDoor :%d)", s_nNextScript);
	s_nNextScript++;
	m_pOpenScript->SetName(name);
	if(m_pOpenScript->HasCommands() == true)
	{
		if(!m_pOpenScript->CreateScript())
			PrintAll("Error creating script for door %s", m_Name.m_Text);
	}

	SetClipFlags(3);
	if(s_bCrushing == true)
		SetClipToFlags(2);
	else
		SetClipToFlags(0);

	if(m_PortalName.m_Text[0])
	{
		DDWORD dwFlags = 0;
		g_pServerDE->GetPortalFlags(m_PortalName, &dwFlags);
		dwFlags &= ~PORTAL_OPEN;
		g_pServerDE->SetPortalFlags(m_PortalName, dwFlags);
	}

	SetUseFlag(Unknown25());
}


void CDoor::Update()
{
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_DOOR_FRAME_TIME)
		fTime = MAX_DOOR_FRAME_TIME;

	m_LockedVoiceTime.Add(fTime);
	m_LockedSoundTime.Add(fTime);

	if(m_pSound)
		m_pSound->Update(fTime);

	bool bUse = Unknown25();
	if(bUse != m_bUseFlag)
		SetUseFlag(bUse);
}


void CDoor::SetUseFlag(bool bUse)
{
	HOBJECT hObject = m_hObject;
	if(bUse)
		SetUserFlags2(hObject, GetUserFlags2(hObject) | USERFLAG2_CANUSE);
	else
		SetUserFlags2(hObject, GetUserFlags2(hObject) & ~USERFLAG2_CANUSE);
	m_bUseFlag = bUse;
}


DBYTE CDoor::Unknown25()
{
	return m_bPlayerUse;
}


inline DBOOL IsInRange(char *pName, float fLow, float fHigh)
{
	return IsLevelVarInRange(pName, fLow, fHigh);
}


bool CDoor::IsLocked()
{
	if(!m_LockName.m_Text[0])
		return false;
	return IsInRange(m_LockName, m_fLockLower, m_fLockUpper)== 0;
}


void CDoor::TryLocked(CBaseClass *pUser)
{
	CPlayerObj *pPlayer = GetPlayer(pUser->m_hObject);

	if(m_LockedSoundTime.m_fTime >= 0.5f)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);

		char *pSound = "sounds\\environment\\noticket.wav";
		if(!m_bTicket)
			pSound = "sounds\\environment\\doorlocked.wav";

		SoundInfo sound;
		sound.Play3D(pSound, &vPos, 2, 1, 0);
		m_LockedSoundTime.Reset();

		if(pPlayer)
			PrintColor(pPlayer->m_hClient, 0, 3.0f, g_pMapMessages->GetName(m_nMapMessage));
	}

	if(m_LockedVoiceTime.m_fTime >= 60.0f)
	{
		if(pPlayer)
			pPlayer->PlayVoice(g_LockedVoices[pPlayer->m_nCharacter][0]);
		m_LockedVoiceTime.Reset();
	}
}


void CDoor::StartSound()
{
	if(m_pSound)
		m_pSound->Start();
}


void CDoor::EndSound()
{
	if(m_pSound)
		m_pSound->End();
}


inline void SetPortal(char *pName, DDWORD dwSet, DDWORD dwClear)
{
	if(pName[0])
	{
		DDWORD dwFlags = 0;
		g_pServerDE->GetPortalFlags(pName, &dwFlags);
		dwFlags = (dwFlags | dwSet) & ~dwClear;
		g_pServerDE->SetPortalFlags(pName, dwFlags);
	}
}


void CDoor::StartOpen()
{
	StartSound();
	m_nState = DOOR_OPENING;
	if(m_PortalName.m_Text[0])
		SetPortal(m_PortalName, PORTAL_OPEN, 0);

	if(!m_bOpenScriptOnce || !m_bOpenScriptPlayed)
	{
		m_pOpenScript->Play();
		m_bOpenScriptPlayed = true;
	}

	if(m_bNoClip == true)
		SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_SOLID);
}


void CDoor::EndOpen()
{
	EndSound();
	SetPortal(m_PortalName, PORTAL_OPEN, 0);
	m_nState = DOOR_OPEN;
}


void CDoor::StartClose()
{
	StartSound();
	m_nState = DOOR_CLOSING;
}


void CDoor::EndClose()
{
	EndSound();
	SetPortal(m_PortalName, 0, PORTAL_OPEN);
	m_nState = DOOR_CLOSED;
	SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_SOLID);
}


void CDoor::Reverse()
{
	if(m_nState == DOOR_CLOSING)
		m_nState = DOOR_OPENING;
	else if(m_nState == DOOR_OPENING)
		m_nState = DOOR_CLOSING;
}


void CDoor::SetClosed()
{
	if(m_pSound)
		m_pSound->Off();

	SetPortal(m_PortalName, 0, PORTAL_OPEN);
	m_nState = DOOR_CLOSED;
	SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_SOLID);
}


void CDoor::SetOpen()
{
	if(m_pSound)
		m_pSound->Off();

	SetPortal(m_PortalName, PORTAL_OPEN, 0);
	m_nState = DOOR_OPEN;
	if(m_bNoClip == true)
		SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_SOLID);
}


void CDoor::SetState(int nState)
{
	if(nState == m_nState)
		return;

	if(m_nState == DOOR_CLOSED)
	{
		if(nState == DOOR_OPENING)
			StartOpen();
		else if(nState == DOOR_OPEN)
			SetOpen();
	}
	else if(m_nState == DOOR_OPENING)
	{
		if(nState == DOOR_OPEN)
			EndOpen();
		else if(nState == DOOR_CLOSING)
			Reverse();
		else if(nState == DOOR_CLOSED)
			SetClosed();
	}
	else if(m_nState == DOOR_OPEN)
	{
		if(nState == DOOR_CLOSING)
			StartClose();
		else if(nState == DOOR_CLOSED)
			SetClosed();
	}
	else if(m_nState == DOOR_CLOSING)
	{
		if(nState == DOOR_CLOSED)
			EndClose();
		else if(nState == DOOR_OPENING)
			Reverse();
		else if(nState == DOOR_OPEN)
			SetOpen();
	}
}


inline void SaveText(HMESSAGEWRITE hWrite, char *pText)
{
	g_pServerDE->WriteToMessageString(hWrite, pText);
}


void CDoor::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_PortalName);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_DoubleDoorName);
	g_pServerDE->WriteToMessageString(hWrite, m_LockName);
	SaveFloat(hWrite, m_fLockLower);
	SaveFloat(hWrite, m_fLockUpper);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPlayerUse);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpenScriptOnce);
	g_pServerDE->WriteToMessageByte(hWrite, m_bNoClip);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpenScriptPlayed);
	g_pServerDE->WriteToMessageByte(hWrite, m_bTicket);
	m_pOpenScript->Save(hWrite);
	SaveFloat(hWrite, m_LockedSoundTime.m_fTime);
	SaveFloat(hWrite, m_LockedVoiceTime.m_fTime);
	if(!m_pSound)
		SaveText(hWrite, "");
	else
		SaveText(hWrite, m_pSound->GetName());
}


void CDoor::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_PortalName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_DoubleDoorName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_LockName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fLockLower = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLockUpper = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bPlayerUse = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOpenScriptOnce = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bNoClip = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bOpenScriptPlayed = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bTicket = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_pOpenScript->Load(hRead);
	m_LockedSoundTime.m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_LockedVoiceTime.m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);

	FixedString<256> profile;
	profile.Set(g_pServerDE->ReadFromMessageString(hRead));
	if(profile.m_Text[0])
	{
		m_pSound = CreateSoundState(m_hObject, profile);
		CacheSoundProfile(profile);
	}

	if(m_bTicket)
		m_nMapMessage = 6;
}


static char* FormatName(char *pBuf, char *pFormat, ...)		// 0x10029ba0
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(pBuf, 64, pFormat, args);
	va_end(args);
	pBuf[63] = 0;
	return pBuf;
}
