// TriggerBrushDamage.cpp -- CTriggerBrushDamage, a volume that hurts the player.
//
// object.lto 0x1002eb70 to 0x1002f530.

#include "TriggerBrushDamage.h"
#include "CharMgr.h"
#include "Damage.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "StrCopy.h"


BEGIN_CLASS(CTriggerBrushDamage)
	ADD_BOOLPROP_FLAG(damage_over_time, 1, 0)
	ADD_REALPROP_FLAG(damage, 10.0f, 0)
	ADD_BOOLPROP_FLAG(Kill Invulnerable, 0, 0)
END_CLASS_DEFAULT_FLAGS(CTriggerBrushDamage, CTriggerBrush, NULL, NULL, 0)


static NamedList<CTriggerBrushDamage>	s_List(200);	// 0x101511e8
static bool		s_bCreating;						// 0x10151290


static void AddToList(CTriggerBrushDamage *pTrigger)		// 0x1002ed80
{
	s_List.Add(pTrigger);
}


inline bool CompareName(char *pName, CTriggerBrushDamage *pTrigger)		// 0x1002f500
{
	if(pName && pTrigger)
		return stricmp(pName, pTrigger->GetName()) == 0;
	return false;
}


CTriggerBrushDamage* CTriggerBrushDamage::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()										// 0x1002ee10
{
	s_List.Clear();
}


static void RemoveFromList(CTriggerBrushDamage *pTrigger)	// 0x1002ee20
{
	s_List.Remove(pTrigger);
}


static PreStart	s_Reset(ClearList);			// 0x101511e0


CTriggerBrushDamage::CTriggerBrushDamage()
{
	m_bInside = false;
	m_bDone = false;
	m_bKillInvulnerable = false;
	m_bOverTime = true;
	m_fLastTime = 0.0f;
	m_bEnabled = true;
	m_fDamage = 10.0f;
}


CTriggerBrushDamage::~CTriggerBrushDamage()
{
	if(s_bCreating == true)
	{
		PrintAll("Invalid CTriggerBrushDamage object \"%s\", might be because there are no brushes.", (char*)m_Name);
		s_bCreating = false;
	}

	RemoveFromList(this);
}


void CTriggerBrushDamage::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);

	s_bCreating = true;
	*pCreate->m_pContainerCode = CC_TRIGGERDAMAGE;

	if(nType == 1)
	{
		PropReader prop;
		prop.GetByte(&m_bOverTime, "damage_over_time");
		prop.GetFloat(&m_fDamage, "damage");
		prop.GetString32(m_Name, "Name");
		m_Name.ToLower();
		prop.GetBool(&m_bKillInvulnerable, "Kill Invulnerable");
	}
}


void CTriggerBrushDamage::InitialUpdate(int nType)
{
	s_bCreating = false;
	AddToList(this);
	CTriggerBrush::InitialUpdate(nType);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CTriggerBrushDamage::Update()
{
	if(!m_bInside || !m_bEnabled)
	{
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
		return;
	}

	if(!m_bOverTime)
	{
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
		if(m_bDone == true)
			return;

		Damage(m_fDamage);
		m_bDone = true;
	}
	else
	{
		float fTime = g_pServerDE->GetTime();
		float fDelta = fTime - m_fLastTime;
		m_fLastTime = fTime;
		Damage(fDelta * m_fDamage);
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
}


void CTriggerBrushDamage::Enter(HOBJECT &hObject)
{
	if(m_bDone == true && !m_bOverTime)
		return;

	if(IsPlayer(hObject))
	{
		m_bInside = true;
		m_fLastTime = g_pServerDE->GetTime();
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
}


void CTriggerBrushDamage::Leave(HOBJECT &hObject)
{
	if(IsPlayer(hObject))
	{
		m_bInside = false;
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
	}
}


void CTriggerBrushDamage::Damage(float fDamage)
{
	HOBJECT hPlayer = 0;
	GetPlayerObject(&hPlayer);

	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(!pPlayer)
		return;

	DVector vPos;
	g_pServerDE->GetObjectPos(pPlayer->m_hObject, &vPos);

	DamageInfo info;
	info.m_fDamage = fDamage;
	info.m_vDir = g_vZero;
	info.m_vPos = vPos;
	info.m_hInflictor = m_hObject;
	info.m_hAttacker = m_hObject;
	info.m_bKillInvulnerable = m_bKillInvulnerable;
	info.m_nType = 0x400;
	info.m_Unknown28 = 1;
	info.m_Unknown30 = 0;
	pPlayer->Unknown20(&info);
}


void CTriggerBrushDamage::Enable()
{
	m_bEnabled = true;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
	m_fLastTime = g_pServerDE->GetTime();
}


void CTriggerBrushDamage::Disable()
{
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
	m_bEnabled = false;
}


void CTriggerBrushDamage::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
#ifdef KISSSRC_MODERN
	// (the first bit is what retail saves here)
	g_pServerDE->WriteToMessageByte(hWrite, (m_bOverTime ? 1 : 0) | (m_bKillInvulnerable ? 2 : 0));
#else
	g_pServerDE->WriteToMessageByte(hWrite, m_bOverTime);
#endif
	SaveFloat(hWrite, m_fDamage);
	SaveFloat(hWrite, m_fLastTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDone);
	g_pServerDE->WriteToMessageByte(hWrite, m_bInside);
	g_pServerDE->WriteToMessageByte(hWrite, m_bEnabled);
}


void CTriggerBrushDamage::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
#ifdef KISSSRC_MODERN
	DBYTE nBits = g_pServerDE->ReadFromMessageByte(hRead);
	m_bOverTime = (nBits & 1) != 0;
	m_bKillInvulnerable = (nBits & 2) != 0;
#else
	m_bOverTime = g_pServerDE->ReadFromMessageByte(hRead) != 0;
#endif
	m_fDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLastTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bDone = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bInside = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bEnabled = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}


// Retail has this code at 0x10042a70, with that of other classes.
char* CTriggerBrushDamage::GetName()
{
	return m_Name;
}
