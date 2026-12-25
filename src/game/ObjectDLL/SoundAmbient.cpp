// SoundAmbient.cpp -- CSoundAmbient, a sound of the level.
//
// object.lto 0x10042520 to 0x10042e90.

#include "SoundAmbient.h"
#include "CacheList.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "VecMath.h"


BEGIN_CLASS(CSoundAmbient)
	ADD_STRINGPROP_FLAG(sound_name, "sounds/", 0)
	ADD_BOOLPROP_FLAG(ambient, 1, 0)
	ADD_BOOLPROP_FLAG(looping, 1, 0)
	ADD_REALPROP_FLAG(random_time_lower, 20.0f, 0)
	ADD_REALPROP_FLAG(random_time_upper, 40.0f, 0)
	ADD_REALPROP_FLAG(falloff_inner, 128.0f, PF_RADIUS)
	ADD_REALPROP_FLAG(falloff_outer, 512.0f, PF_RADIUS)
	ADD_BOOLPROP_FLAG(initially_on, 1, 0)
END_CLASS_DEFAULT_FLAGS(CSoundAmbient, CBaseClass, NULL, NULL, 0)


static NamedList<CSoundAmbient>	s_List(200);		// 0x10153400
static bool		s_bNew;		// 0x1015355c: PreCreate ran, but InitialUpdate did not


static void AddToList(CSoundAmbient *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CSoundAmbient *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CSoundAmbient* CSoundAmbient::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CSoundAmbient *pItem)
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x101533f8


CSoundAmbient::CSoundAmbient()
{
	m_bAmbient = true;
	m_bLoop = true;
	m_bOn = true;
	m_fRandomLower = 20.0f;
	m_fRandomUpper = 40.0f;
	m_fInnerRadius = 128.0f;
	m_fOuterRadius = 512.0f;
}


CSoundAmbient::~CSoundAmbient()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CSsoundAmbient object \"%s\"", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
}


void CSoundAmbient::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		s_bNew = true;

		PropReader prop;
		prop.GetString32(m_Name, "Name");
		m_Name.ToLower();
		prop.GetString256(m_SoundName, "sound_name");
		prop.GetByte((DBYTE*)&m_bAmbient, "ambient");

		prop.GetFloat(&m_fInnerRadius, "falloff_inner");
		prop.GetFloat(&m_fOuterRadius, "falloff_outer");
		if(m_fInnerRadius < 10.0f)
			m_fInnerRadius = 10.0f;
		if(m_fInnerRadius > 10000.0f)
			m_fInnerRadius = 10000.0f;
		if(m_fInnerRadius > m_fOuterRadius)
			SetFloat(m_fOuterRadius, m_fInnerRadius);
		if(m_fOuterRadius > 10000.0f)
			m_fOuterRadius = 10000.0f;

		prop.GetByte((DBYTE*)&m_bLoop, "looping");

		prop.GetFloat(&m_fRandomLower, "random_time_lower");
		prop.GetFloat(&m_fRandomUpper, "random_time_upper");
		if(m_fRandomLower < 1.0f)
			m_fRandomLower = 1.0f;
		if(m_fRandomLower > 999.0f)
			m_fRandomLower = 999.0f;
		if(m_fRandomLower > m_fRandomUpper)
			SetFloat(m_fRandomUpper, m_fRandomLower);
		if(m_fRandomUpper > 999.0f)
			m_fRandomUpper = 999.0f;

		prop.GetByte((DBYTE*)&m_bOn, "initially_on");
	}

	g_CacheList.Add(FT_SOUND, m_SoundName);
}


void CSoundAmbient::InitialUpdate(int nType)
{
	s_bNew = false;
	CBaseClass::InitialUpdate(nType);
	AddToList(this);

	if(nType != 3)
	{
		if(m_bOn == true)
			SetNextUpdate(0.001f);
		else
			g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
	}
}


char* CSoundAmbient::GetName()
{
	return m_Name;
}


void CSoundAmbient::Stop()
{
	if(m_bOn)
	{
		m_bOn = false;
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
		m_Sound.Stop();
	}
}


void CSoundAmbient::Start()
{
	if(m_bOn != true)
	{
		m_bOn = true;
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
		SetNextUpdate(0.001f);
	}
}


void CSoundAmbient::PlaySound()
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	if(m_bAmbient == true)
		m_Sound.PlayAmbient(m_SoundName, &vPos, m_fInnerRadius, m_fOuterRadius, m_bLoop);
	else
		m_Sound.Play3D(m_SoundName, &vPos, m_fInnerRadius, m_fOuterRadius, m_bLoop);
}


void CSoundAmbient::Update()
{
	PlaySound();

	if(m_bLoop == true)
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
	else
		SetRandomUpdate();
}


void CSoundAmbient::SetRandomUpdate()
{
	SetNextUpdate(Random(m_fRandomLower, m_fRandomUpper));
}


void CSoundAmbient::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_SoundName);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAmbient);
	SaveFloat(hWrite, m_fInnerRadius);
	SaveFloat(hWrite, m_fOuterRadius);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLoop);
	SaveFloat(hWrite, m_fRandomLower);
	SaveFloat(hWrite, m_fRandomUpper);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
}


void CSoundAmbient::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_SoundName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bAmbient = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fInnerRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fOuterRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bLoop = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fRandomLower = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fRandomUpper = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) != 0;

	if(m_bOn == true)
		PlaySound();
}
