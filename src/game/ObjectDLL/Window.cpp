// Window.cpp -- CWindow, a brush that can break into shards.
//
// object.lto 0x10047ad0 to 0x10048a80.

#include "Window.h"
#include "Damage.h"
#include "FormatName.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectGroup.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "MsgIds.h"


BEGIN_CLASS(CWindow)
	ADD_VECTORPROP_VAL_FLAG(floor_point, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(shatter_center, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(shard_size, 64.0f, 0)
	ADD_STRINGPROP_FLAG(break_sound, "", 0)
	ADD_BOOLPROP_FLAG(break_when_damaged, 1, 0)
	ADD_BOOLPROP_FLAG(ignore_player_damage, 0, 0)
	ADD_BOOLPROP_FLAG(treat_as_opaque, 0, 0)
	ADD_STRINGPROP_FLAG(command1, "", 0)
	ADD_STRINGPROP_FLAG(command2, "", 0)
	ADD_STRINGPROP_FLAG(command3, "", 0)
	ADD_STRINGPROP_FLAG(command4, "", 0)
	ADD_STRINGPROP_FLAG(use_command1, "", 0)
	ADD_STRINGPROP_FLAG(use_command2, "", 0)
	ADD_STRINGPROP_FLAG(use_command3, "", 0)
	ADD_STRINGPROP_FLAG(use_command4, "", 0)
	ADD_BOOLPROP_FLAG(play_use_script_once, 1, 0)
END_CLASS_DEFAULT_FLAGS(CWindow, CBaseClass, NULL, NULL, 0)


#define USERFLAG2_CANUSE		0x80000000		// name ours

// The code of the special effect: a brush breaks.
#define SFX_SHATTER				0x4b			// name ours


IMPLEMENT_GAMECLASS(CWindow)		// 0x10047b40
IMPLEMENT_FROMOBJECT(CWindow)	// 0x10047b40


static NamedList<CWindow>	s_List(100);		// 0x10153a10
static bool		s_bNew;		// 0x10153c8c: PreCreate ran, but InitialUpdate did not


static void AddToList(CWindow *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CWindow *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CWindow* CWindow::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CWindow *pItem)
{
	s_List.Remove(pItem);
}


static PreStart	s_Reset(ClearList);		// 0x10153a08
static int				s_nNextScript;			// 0x10153c90


CWindow::CWindow() : CBaseClass(OT_WORLDMODEL)
{
	m_bBroken = false;
	m_bHidden = false;
	m_bBreakWhenDamaged = true;
	m_bIgnorePlayerDamage = false;
	m_pBreakScript = new ScriptCommands;
	m_pUseScript = new ScriptCommands;
	m_bUseScriptOnce = true;
	m_bUsed = false;
}


CWindow::~CWindow()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CWindow object \"%s\", might be because there are no brushes.", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);

	if(m_pBreakScript)
	{
		delete m_pBreakScript;
		m_pBreakScript = 0;
	}

	if(m_pUseScript)
	{
		delete m_pUseScript;
		m_pUseScript = 0;
	}
}


void CWindow::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		s_bNew = true;

		strncpy(pCreate->m_pFilename, pCreate->m_pName, MAX_CS_FILENAME_LEN);
		pCreate->m_pFilename[MAX_CS_FILENAME_LEN] = 0;
		pCreate->SetSkinName("");
		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_SOLID | FLAG_GOTHRUWORLD;

		PropReader prop;
		DVector vFloor;

		prop.GetVector(&vFloor, "floor_point");
		m_fFloorHeight = vFloor.y;
		prop.GetFloat(&m_fShardSize, "shard_size");
		if(m_fShardSize < 10.0f)
			m_fShardSize = 10.0f;
		if(m_fShardSize > 99999.0f)
			m_fShardSize = 99999.0f;
		prop.GetVector(&m_vShatterCenter, "shatter_center");
		prop.GetString256(m_Name, "Name");
		m_Name.ToLower();
		prop.GetByte((DBYTE*)&m_bBreakWhenDamaged, "break_when_damaged");
		prop.GetByte((DBYTE*)&m_bIgnorePlayerDamage, "ignore_player_damage");
		prop.GetByte((DBYTE*)&m_bOpaque, "treat_as_opaque");

		FixedString<256> command;
		prop.GetString256(command, "command1");
		m_pBreakScript->AddCommand(command);
		prop.GetString256(command, "command2");
		m_pBreakScript->AddCommand(command);
		prop.GetString256(command, "command3");
		m_pBreakScript->AddCommand(command);
		prop.GetString256(command, "command4");
		m_pBreakScript->AddCommand(command);
		prop.GetString256(command, "use_command1");
		m_pUseScript->AddCommand(command);
		prop.GetString256(command, "use_command2");
		m_pUseScript->AddCommand(command);
		prop.GetString256(command, "use_command3");
		m_pUseScript->AddCommand(command);
		prop.GetString256(command, "use_command4");
		m_pUseScript->AddCommand(command);
		prop.GetByte((DBYTE*)&m_bUseScriptOnce, "play_use_script_once");
		prop.GetString256(m_BreakSound, "break_sound");
	}
}


void CWindow::InitialUpdate(int nType)
{
	s_bNew = false;
	AddToList(this);

	if(nType == 1)
	{
		char breakName[64], useName[64];
		FormatName(breakName, "(CWindow break:%d)", s_nNextScript);
		FormatName(useName, "(CWindow use:%d)", s_nNextScript);
		s_nNextScript++;
		m_pBreakScript->SetName(breakName);
		m_pUseScript->SetName(useName);

		if(m_pBreakScript->HasCommands() == true)
		{
			if(!m_pBreakScript->CreateScript())
				PrintAll("Error creating break script for window %s", m_Name.m_Text);
		}

		if(m_pUseScript->HasCommands() == true)
		{
			if(!m_pUseScript->CreateScript())
				PrintAll("Error creating use script for window %s", m_Name.m_Text);
		}
	}

	g_pPhysicsLT->SetClipToFlags(m_hObject, 0);
	if(m_bOpaque == true)
		g_pPhysicsLT->SetClipFlags(m_hObject, 1);
	else
		g_pPhysicsLT->SetClipFlags(m_hObject, 0x4000);

	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);

	HOBJECT hObject = m_hObject;
	DDWORD dwFlags = GetUserFlags2(hObject);
	if(Unknown23())
		SetUserFlags2(hObject, dwFlags | USERFLAG2_CANUSE);
	else
		SetUserFlags2(hObject, dwFlags & ~USERFLAG2_CANUSE);
}


void CWindow::Unknown20(DamageInfo *pDamage)
{
	if(!m_bBreakWhenDamaged)
		return;

	if(m_bIgnorePlayerDamage == true)
	{
		if(GetPlayer(pDamage->m_hInflictor) || GetPlayer(pDamage->m_hAttacker))
			return;
	}

	Break();
}


void CWindow::Break()
{
	if(m_bBroken == true || m_bHidden == true)
		return;

	m_bBroken = true;
	SetFlags(m_hObject, GetFlags(m_hObject) & ~(FLAG_VISIBLE | FLAG_SOLID));
	g_pPhysicsLT->SetClipFlags(m_hObject, 0);
	m_pBreakScript->Play();

	if(m_BreakSound.m_Text[0])
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		SoundInfo sound;
		sound.Play3D(m_BreakSound, &vPos, 2, 1, 0);
	}

	ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_GroupName);
	if(pGroup)
		pGroup->AddDead();

	ObjectMessage msg(this);
	msg.WriteObject(m_hObject);
	msg.WriteByte(SFX_SHATTER);
	msg.WriteVector(g_vZero);
	msg.WriteVector(g_vUnitX);
	msg.WriteFloat(m_fFloorHeight);
	msg.WriteFloat(m_fShardSize);
	msg.WriteVector(m_vShatterCenter);
	msg.SendToAll(MID_SFX);
}


void CWindow::Restore()
{
	SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_VISIBLE | FLAG_SOLID);
	g_pPhysicsLT->SetClipFlags(m_hObject, 0x4000);
	m_bBroken = false;
	m_bHidden = false;

	ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_GroupName);
	if(pGroup)
		pGroup->RemoveDead();
}


void CWindow::Hide()
{
	if(m_bBroken != true)
	{
		m_bHidden = true;
		SetFlags(m_hObject, GetFlags(m_hObject) & ~(FLAG_VISIBLE | FLAG_SOLID));
		g_pPhysicsLT->SetClipFlags(m_hObject, 0);
	}
}


void CWindow::Show()
{
	if(m_bBroken != true)
	{
		SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_VISIBLE | FLAG_SOLID);
		g_pPhysicsLT->SetClipFlags(m_hObject, 0x4000);
		m_bHidden = false;
	}
}


void CWindow::Unknown18(DDWORD p1)
{
	if(m_bUsed == true && m_bUseScriptOnce == true)
		return;

	m_pUseScript->Play();
	m_bUsed = true;
}


bool CWindow::Unknown22()
{
	if(!m_bBreakWhenDamaged)
		return false;
	return (m_bBroken == true) ? false : true;
}


bool CWindow::Unknown23()
{
	if(!m_bBreakWhenDamaged)
		return false;
	if(m_bBroken == true)
		return false;
	return (m_bIgnorePlayerDamage == true) ? false : true;
}


void CWindow::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bHidden);
	SaveFloat(hWrite, m_fFloorHeight);
	SaveFloat(hWrite, m_fShardSize);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vShatterCenter);
	g_pServerDE->WriteToMessageByte(hWrite, m_bBreakWhenDamaged);
	g_pServerDE->WriteToMessageByte(hWrite, m_bIgnorePlayerDamage);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpaque);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUseScriptOnce);
	g_pServerDE->WriteToMessageString(hWrite, m_BreakSound);
	g_pServerDE->WriteToMessageByte(hWrite, m_bBroken);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUsed);
	m_pBreakScript->Save(hWrite);
	m_pUseScript->Save(hWrite);
}


void CWindow::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bHidden = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fFloorHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fShardSize = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vShatterCenter);
	m_bBreakWhenDamaged = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bIgnorePlayerDamage = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bOpaque = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bUseScriptOnce = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_BreakSound.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bBroken = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bUsed = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_pBreakScript->Load(hRead);
	m_pUseScript->Load(hRead);
}


char* CWindow::GetName()
{
	return m_Name;
}
