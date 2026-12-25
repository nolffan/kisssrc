// LevelEffectLightning.cpp -- CLevelEffectLightning, a lightning between two points.
//
// object.lto 0x1003ed60 to 0x1003f3c0.

#include "LevelEffectLightning.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PropReader.h"
#include "Random.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "VecMath.h"


BEGIN_CLASS(CLevelEffectLightning)
	ADD_VECTORPROP_VAL_FLAG(destination, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(on_time_min, 0.2f, 0)
	ADD_REALPROP_FLAG(on_time_max, 0.2f, 0)
END_CLASS_DEFAULT_FLAGS(CLevelEffectLightning, CBaseClass, NULL, NULL, 0)


#define MAX_LIGHTNING_FRAME_TIME	0.2f

// The code of the special effect: the lightning of a level.
#define SFX_LEVELLIGHTNING			0x53		// name ours


static NamedList<CLevelEffectLightning>	s_List(200);		// 0x10152d70


static void AddToList(CLevelEffectLightning *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CLevelEffectLightning *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CLevelEffectLightning* CLevelEffectLightning::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


// throw(): retail has no exception frame in the destructor.
static void RemoveFromList(CLevelEffectLightning *pItem) throw()
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x10152d68


CLevelEffectLightning::CLevelEffectLightning()
{
	m_bOn = false;
	m_bAlwaysOn = false;
}


CLevelEffectLightning::~CLevelEffectLightning()
{
	RemoveFromList(this);
}


void CLevelEffectLightning::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		*pCreate->m_pFlags |= FLAG_FORCECLIENTUPDATE;

		PropReader prop;
		prop.GetString16(m_Name, "Name");
		prop.GetVector(&m_vPos, "Pos");
		prop.GetVector(&m_vDest, "destination");
		prop.GetFloat(&m_fOnTimeMax, "on_time_max");
		prop.GetFloat(&m_fOnTimeMin, "on_time_min");
		if(m_fOnTimeMin < 0.01f)
			m_fOnTimeMin = 0.01f;
		if(m_fOnTimeMin > m_fOnTimeMax)
			SetFloat(m_fOnTimeMax, m_fOnTimeMin);
		if(m_fOnTimeMax > 9999.0f)
			m_fOnTimeMax = 9999.0f;

		if(!m_Name.m_Text[0])
			m_bAlwaysOn = true;
	}
}


void CLevelEffectLightning::InitialUpdate(int nType)
{
	if(!m_bAlwaysOn)
		AddToList(this);
	CBaseClass::InitialUpdate(nType);

	if(nType != 3)
	{
		{
			ObjectMessage msg(this);
			msg.WriteByte(SFX_LEVELLIGHTNING);
			msg.WriteVector(m_vDest);
		}

		SetNextUpdate(0.001f);
		if(m_bAlwaysOn == true)
			Start();
	}
}


void CLevelEffectLightning::Update()
{
	if(m_bOn && m_bAlwaysOn != true)
	{
		float fTime = g_pServerDE->GetFrameTime();
		if(fTime > MAX_LIGHTNING_FRAME_TIME)
			fTime = MAX_LIGHTNING_FRAME_TIME;
		m_fTimeLeft -= fTime;

		if(m_fTimeLeft <= 0.0f)
			Stop();
		else
			SetNextUpdate(0.001f);
	}
}


void CLevelEffectLightning::Start()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, 1);
	m_fTimeLeft = Random(m_fOnTimeMin, m_fOnTimeMax);
	m_bOn = true;
	SetNextUpdate(0.001f);
}


void CLevelEffectLightning::Stop()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, 0);
	m_bOn = false;
}


char* CLevelEffectLightning::GetName()
{
	return m_Name;
}


void CLevelEffectLightning::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDest);
	SaveFloat(hWrite, m_fOnTimeMin);
	SaveFloat(hWrite, m_fOnTimeMax);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
	SaveFloat(hWrite, m_fTimeLeft);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAlwaysOn);
}


void CLevelEffectLightning::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDest);
	m_fOnTimeMin = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fOnTimeMax = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fTimeLeft = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAlwaysOn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
