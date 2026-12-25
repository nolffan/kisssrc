// Switch.cpp -- CSwitch, the base of the switches.
//
// object.lto 0x100444b0 to 0x100450f0.

#include "Switch.h"
#include "BoundingBox.h"
#include "FormatString.h"
#include "LevelVars.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "Sound.h"


BEGIN_CLASS(CSwitch)
	ADD_BOOLPROP_FLAG(player_use, 1, 0)
	ADD_STRINGPROP_FLAG(lock_name, "", 0)
	ADD_REALPROP_FLAG(lock_lower_value, 1.0f, 0)
	ADD_REALPROP_FLAG(lock_upper_value, 1.0f, 0)
	ADD_STRINGPROP_FLAG(command1, "", 0)
	ADD_STRINGPROP_FLAG(command2, "", 0)
	ADD_STRINGPROP_FLAG(command3, "", 0)
	ADD_STRINGPROP_FLAG(command4, "", 0)
	ADD_VECTORPROP_VAL_FLAG(box_corner1, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(box_corner2, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_BOOLPROP_FLAG(trigger_when_damaged, 0, 0)
	ADD_STRINGPROP_FLAG(sound_name, "", 0)
END_CLASS_DEFAULT_FLAGS(CSwitch, CBaseClass, NULL, NULL, CF_HIDDEN)


#define MAX_SWITCH_FRAME_TIME	0.2f

#define USERFLAG2_CANUSE		0x80000000		// name ours


static NamedList<CSwitch>	s_List(200);		// 0x10153618
static bool		s_bNew;		// 0x10153804: PreCreate ran, but InitialUpdate did not


static void AddToList(CSwitch *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CSwitch *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CSwitch* CSwitch::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CSwitch *pItem)
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x10153610
static int				s_nNextScript;			// 0x10153808


CSwitch::CSwitch(int nUnused)
{
	m_pScript = new ScriptCommands;
	m_nState = SWITCH_OFF;
	m_bPlayerUse = true;
	m_pBox = 0;
	m_fLockLower = m_fLockUpper = 1.0f;
	VEC_INIT(m_vBoxCorner1);
	VEC_INIT(m_vBoxCorner2);
	m_bBoxCreated = false;
	m_bTriggerWhenDamaged = false;
}


CSwitch::~CSwitch()
{
	if(m_pBox)
	{
		g_pServerDE->RemoveObject(m_pBox->m_hObject);
		m_pBox = 0;
	}

	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}

	if(s_bNew == true)
	{
		PrintAll("Invalid CSwitch object \"%s\", might be because there are no brushes.", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
}


DBYTE CSwitch::Unknown25()
{
	return m_bPlayerUse && m_nState == SWITCH_OFF;
}


void CSwitch::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		s_bNew = true;

		PropReader prop;

		prop.GetString32(m_Name, "Name");
		m_Name.ToLower();

		FixedString<256> command;
		prop.GetString256(command, "command1");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command2");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command3");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command4");
		m_pScript->AddCommand(command);

		prop.GetByte(&m_bPlayerUse, "player_use");
		prop.GetString32(m_LockName, "lock_name");
		prop.GetFloat(&m_fLockLower, "lock_lower_value");
		prop.GetFloat(&m_fLockUpper, "lock_upper_value");
		prop.GetVector(&m_vBoxCorner1, "box_corner1");
		prop.GetVector(&m_vBoxCorner2, "box_corner2");
		prop.GetByte((DBYTE*)&m_bTriggerWhenDamaged, "trigger_when_damaged");
		prop.GetString256(m_SoundName, "sound_name");

		pCreate->m_pStruct->m_ObjectType = OT_WORLDMODEL;
		strncpy(pCreate->m_pFilename, pCreate->m_pName, MAX_CS_FILENAME_LEN);
		pCreate->m_pFilename[MAX_CS_FILENAME_LEN] = 0;
		pCreate->SetSkinName("");

		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_SOLID | FLAG_GOTHRUWORLD;
		*pCreate->m_pNextUpdate = 0.001f;
	}
}


void CSwitch::InitialUpdate(int nType)
{
	s_bNew = false;
	AddToList(this);
	CBaseClass::InitialUpdate(nType);

	if(nType == 3)
		return;

	char name[FORMATSTRING_LEN];
	FormatString(name, " (CSwitch :%d)", s_nNextScript);
	s_nNextScript++;
	m_pScript->SetName(name);
	if(m_pScript->HasCommands() == true)
	{
		if(!m_pScript->CreateScript())
			PrintAll("Error creating script for switch %s", name);
	}

	SetClipToFlags(0);
	SetClipFlags(2);
	m_bUseFlag = !Unknown25();		// Thus the first update sets the flag.
	SetNextUpdate(0.001f);
}


void CSwitch::Update()
{
	if(!m_bBoxCreated)
	{
		m_bBoxCreated = true;
		m_pBox = CreateUseBox(&m_vBoxCorner1, &m_vBoxCorner2, m_hObject, 0x2000);
	}

	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_SWITCH_FRAME_TIME)
		fTime = MAX_SWITCH_FRAME_TIME;
	Move(fTime);

	SetNextUpdate(0.001f);

	bool bUse = Unknown25() != 0;
	if(bUse != m_bUseFlag)
		SetUseFlag(bUse);
}


void CSwitch::SetUseFlag(bool bUse)
{
	HOBJECT hObject;
	if(m_pBox)
		hObject = m_pBox->m_hObject;
	else
		hObject = m_hObject;

	DDWORD dwFlags = GetUserFlags2(hObject);
	if(bUse)
		SetUserFlags2(hObject, dwFlags | USERFLAG2_CANUSE);
	else
		SetUserFlags2(hObject, dwFlags & ~USERFLAG2_CANUSE);
	m_bUseFlag = bUse;
}


void CSwitch::Unknown20(DamageInfo *pDamage)
{
	if(m_bTriggerWhenDamaged)
	{
		if(!m_LockName.m_Text[0] || IsLevelVarInRange(m_LockName, m_fLockLower, m_fLockUpper))
		{
			if(m_nState == SWITCH_OFF)
				TurnOn();
		}
	}
}


void CSwitch::Unknown18(DDWORD p1)
{
	if(m_bPlayerUse)
	{
		if(!m_LockName.m_Text[0] || IsLevelVarInRange(m_LockName, m_fLockLower, m_fLockUpper))
		{
			if(m_nState == SWITCH_OFF)
				TurnOn();
		}
	}
}


void CSwitch::TurnOn()
{
	if(m_nState == SWITCH_OFF)
	{
		SetState(SWITCH_TURNING_ON);

		if(m_SoundName.m_Text[0])
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(m_hObject, &vPos);
			SoundInfo sound;
			sound.Play3D(m_SoundName, &vPos, 2, 1, 0);
		}
	}
}


void CSwitch::TurnOff()
{
	SetState(SWITCH_TURNING_OFF);
}


void CSwitch::SetOff()
{
	SetState(SWITCH_OFF);
}


void CSwitch::SetOn()
{
	SetState(SWITCH_ON);
}


void CSwitch::SetState(int nState)
{
	if(nState == m_nState)
		return;

	m_nState = nState;
	if(nState == SWITCH_ON)
		m_pScript->Play();
	else if(nState == SWITCH_TURNING_ON)
		StartOn();
	else if(nState == SWITCH_TURNING_OFF)
		StartOff();
	else if(nState == SWITCH_OFF)
		EndOff();
}


// The box tells the switch that it goes away.
void CSwitch::Unknown19(DDWORD p1)
{
	if((CBaseClass*)p1 == m_pBox)
		m_pBox = 0;
}


void CSwitch::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nState);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPlayerUse);
	g_pServerDE->WriteToMessageString(hWrite, m_LockName);
	SaveFloat(hWrite, m_fLockLower);
	SaveFloat(hWrite, m_fLockUpper);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vBoxCorner1);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vBoxCorner2);
	g_pServerDE->WriteToMessageByte(hWrite, m_bTriggerWhenDamaged);
	g_pServerDE->WriteToMessageString(hWrite, m_SoundName);
	m_pScript->Save(hWrite);
}


void CSwitch::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nState = g_pServerDE->ReadFromMessageByte(hRead);
	m_bPlayerUse = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_LockName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fLockLower = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLockUpper = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vBoxCorner1);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vBoxCorner2);
	m_bTriggerWhenDamaged = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_SoundName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_pScript->Load(hRead);
}


char* CSwitch::GetName()
{
	return m_Name;
}
