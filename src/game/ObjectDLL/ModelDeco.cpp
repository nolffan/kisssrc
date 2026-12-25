// ModelDeco.cpp -- CModelDeco, a model that a player can use.
//
// object.lto 0x10040450 to 0x10040c00.

#include "ModelDeco.h"
#include "BoundingBox.h"
#include "FormatName.h"
#include "ObjectFlags.h"
#include "Print.h"
#include "PropReader.h"
#include "SaveLoad.h"
#include "ScriptObject.h"
#include "Switch.h"


BEGIN_CLASS(CModelDeco)
	ADD_VECTORPROP_VAL_FLAG(box_corner1, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(box_corner2, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_STRINGPROP_FLAG(use_command1, "", 0)
	ADD_STRINGPROP_FLAG(use_command2, "", 0)
	ADD_STRINGPROP_FLAG(use_command3, "", 0)
	ADD_STRINGPROP_FLAG(use_command4, "", 0)
	ADD_BOOLPROP_FLAG(play_use_script_once, 1, 0)
	ADD_BOOLPROP_FLAG(damaged_by_weapons, 0, 0)
	ADD_STRINGPROP_FLAG(damage_script_obj, "", 0)
END_CLASS_DEFAULT_FLAGS(CModelDeco, CModel, NULL, NULL, 0)


#define USERFLAG2_CANUSE		0x80000000		// name ours

static int		s_nNextScript;			// 0x10153138


CModelDeco::CModelDeco()
{
	m_pUseScript = new ScriptCommands;
	m_bUseScriptOnce = true;
	m_pBox = 0;
	m_vBoxCorner1.x = m_vBoxCorner1.y = m_vBoxCorner1.z = 0.0f;
	m_vBoxCorner2.x = m_vBoxCorner2.y = m_vBoxCorner2.z = 0.0f;
	m_bUsed = false;
	m_bBoxCreated = false;
	m_bDamagedByWeapons = false;
}


CModelDeco::~CModelDeco()		// 0x100405a0
{
	if(m_pBox)
	{
		g_pServerDE->RemoveObject(m_pBox->m_hObject);
		m_pBox = 0;
	}

	if(m_pUseScript)
	{
		delete m_pUseScript;
		m_pUseScript = 0;
	}
}


void CModelDeco::PreCreate(ObjectCreate *pCreate, int nType)
{
	CModel::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader prop;
		FixedString<256> command;
		prop.GetString256(command, "use_command1");
		m_pUseScript->AddCommand(command);
		prop.GetString256(command, "use_command2");
		m_pUseScript->AddCommand(command);
		prop.GetString256(command, "use_command3");
		m_pUseScript->AddCommand(command);
		prop.GetString256(command, "use_command4");
		m_pUseScript->AddCommand(command);

		prop.GetByte((DBYTE*)&m_bUseScriptOnce, "play_use_script_once");
		prop.GetVector(&m_vBoxCorner1, "box_corner1");
		prop.GetVector(&m_vBoxCorner2, "box_corner2");
		prop.GetString32(m_DamageScript, "damage_script_obj");
		prop.GetByte((DBYTE*)&m_bDamagedByWeapons, "damaged_by_weapons");
	}
}


void CModelDeco::InitialUpdate(int nType)
{
	CModel::InitialUpdate(nType);

	char name[64];
	FormatName(name, " (CModelDeco use:%d)", s_nNextScript);
	s_nNextScript++;
	m_pUseScript->SetName(name);
	if(m_pUseScript->HasCommands() == true)
	{
		if(!m_pUseScript->CreateScript())
			PrintAll("Error creating use script for CModelDeco %s", GetNameOf(m_hObject));
	}

	m_bUseFlag = !Unknown25();		// Thus the first update sets the flag.
	SetNextUpdate(0.001f);
}


void CModelDeco::Update()
{
	CModel::Update();

	if(!m_bBoxCreated)
	{
		m_bBoxCreated = true;
		m_pBox = CreateUseBox(&m_vBoxCorner1, &m_vBoxCorner2, m_hObject, 0x2044);
	}

	bool bUse = Unknown25() != 0;
	if(bUse != m_bUseFlag)
		SetUseFlag(bUse);
}


void CModelDeco::SetUseFlag(bool bUse)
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


void CModelDeco::Unknown20(DamageInfo *pDamage)
{
	if(m_bDamagedByWeapons && m_DamageScript.m_Text[0])
	{
		CScriptObject *pScript = CScriptObject::Find(m_DamageScript);
		if(!pScript)
			PrintAll("Could not find script object with name \"%s\" in CModelDeco.", m_DamageScript.m_Text);
		else
			pScript->Start();
	}
}


bool CModelDeco::Unknown22()
{
	return !m_DamageScript.IsEmpty();
}


void CModelDeco::Unknown18(DDWORD p1)
{
	if(m_bUsed == true && m_bUseScriptOnce == true)
		return;

	m_pUseScript->Play();
	m_bUsed = true;
}


// The box tells the model that it goes away.
void CModelDeco::Unknown19(DDWORD p1)
{
	if((CBaseClass*)p1 == m_pBox)
		m_pBox = 0;
}


DBYTE CModelDeco::Unknown25()
{
	if(!m_pUseScript->IsCreated())
		return false;
	if(m_bUsed == true && m_bUseScriptOnce == true)
		return false;
	return true;
}


void CModelDeco::Hide()
{
	CModel::Hide();
	SetClipFlags(0x2000);
	if(m_pBox)
	{
		g_pServerDE->RemoveObject(m_pBox->m_hObject);
		m_pBox = 0;
	}
}


// The next update makes the box again.
void CModelDeco::Show()
{
	CModel::Show();
	SetNextUpdate(0.001f);
	m_bBoxCreated = false;
}


void CModelDeco::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CModel::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vBoxCorner1);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vBoxCorner2);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUseScriptOnce);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDamagedByWeapons);
	g_pServerDE->WriteToMessageString(hWrite, m_DamageScript);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUsed);
	m_pUseScript->Save(hWrite);
}


void CModelDeco::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CModel::LoadObject(hRead, dwParam);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vBoxCorner1);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vBoxCorner2);
	m_bUseScriptOnce = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bDamagedByWeapons = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_DamageScript.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bUsed = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_pUseScript->Load(hRead);
}
