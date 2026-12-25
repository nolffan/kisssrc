// Spark.cpp -- CSpark, an object that makes sparks.
//
// object.lto 0x1004bd50 to 0x1004c4c0.

#include <string.h>
#include "Spark.h"
#include "../Shared/MsgIds.h"
#include "BossCommon.h"
#include "CacheList.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "Sound.h"


BEGIN_CLASS(CSpark)
	ADD_BOOLPROP_FLAG(StartOn, 0, 0)
	ADD_REALPROP_FLAG(MinSparkTime, 1.0f, 0)
	ADD_REALPROP_FLAG(MaxSparkTime, 5.0f, 0)
	ADD_STRINGPROP_FLAG(SpriteName, "sprites/weapons/magmacannon/magmatrail.spr", 0)
END_CLASS_DEFAULT_FLAGS(CSpark, CBaseClass, NULL, NULL, 0)


static char		*s_Sounds[] =				// 0x101306b0
{
	"sounds/environment/spark1.wav",
	"sounds/environment/spark2.wav",
};
#define NUM_SPARK_SOUNDS		2

static NamedList<CSpark>	s_List(32);		// 0x10154540


static void AddToList(CSpark *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CSpark *pItem)		// 0x1004c490
{
	if(pName && pItem)
		return stricmp(pName, pItem->m_Name) == 0;
	return false;
}


CSpark* CSpark::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static ResetFunction	s_Reset(ClearList);		// 0x10154538


CSpark::CSpark(DBYTE nType) : CBaseClass(nType)
{
	m_bOn = false;
	strncpy(m_Sprite, "sprites/weapons/magmacannon/magmatrail.spr", sizeof(m_Sprite)-1);
	m_Sprite[sizeof(m_Sprite)-1] = 0;
	m_fMinTime = 1.0f;
	m_fMaxTime = 5.0f;
	m_bStartOn = false;
}


CSpark::~CSpark()
{
}


void CSpark::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;

	if(nType == 1 || nType == 2)
	{
		PropReader prop;
		char *pText;
		prop.GetByte((DBYTE*)&m_bStartOn, "StartOn");
		prop.GetFloat(&m_fMinTime, "MinSparkTime");
		prop.GetFloat(&m_fMaxTime, "MaxSparkTime");

		prop.GetString(&pText, "SpriteName");
		if(pText)
		{
			strncpy(m_Sprite, pText, sizeof(m_Sprite)-1);
			m_Sprite[sizeof(m_Sprite)-1] = 0;
		}
		else
			PrintAll("CSpark has no sprite name!");

		prop.GetString(&pText, "Name");
		if(pText)
		{
			strncpy(m_Name, pText, sizeof(m_Name)-1);
			m_Name[sizeof(m_Name)-1] = 0;
		}
		else
			PrintAll("CSpark has no name!");
	}

	g_CacheList.Add(FT_SOUND, s_Sounds[0]);
	g_CacheList.Add(FT_SOUND, s_Sounds[1]);
	g_CacheList.Add(FT_SPRITE, m_Sprite);
}


void CSpark::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	AddToList(this);

	if(nType == 3)
		return;

	DRotation rot;
	DVector vUp, vRight;
	g_pServerDE->GetObjectRotation(m_hObject, &rot);
	g_pServerDE->GetRotationVectors(&rot, &vUp, &vRight, &m_vDir);
	VEC_MULSCALAR(m_vDir, m_vDir, -1.0f);

	if(m_bStartOn == true)
	{
		m_bOn = true;
		SetNextUpdate(Random(m_fMinTime, m_fMaxTime));
	}
	else
	{
		SetNextUpdate(0.0f);
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
	}
}


void CSpark::Update()
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	StartSparks(m_hObject, m_Sprite, &vPos, &m_vDir);

	int nSound = RandomInt(0, NUM_SPARK_SOUNDS-1);
	SoundInfo sound;
	sound.Play3D(s_Sounds[nSound], &vPos, 0, SOUNDRADIUS_MEDIUM, 0);

	SetNextUpdate(Random(m_fMinTime, m_fMaxTime));
}


// A trigger starts and stops the sparks.
DDWORD CSpark::ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead)
{
	if(messageID == MID_TRIGGER)
	{
		if(!m_bOn)
		{
			m_bOn = true;
			g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
			SetNextUpdate(0.001f);
		}
		else
		{
			m_bOn = false;
			g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
			SetNextUpdate(0.0f);
		}
	}

	return CBaseClass::ObjectMessageFn(hSender, messageID, hRead);
}


void CSpark::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
	SaveFloat(hWrite, m_fMinTime);
	SaveFloat(hWrite, m_fMaxTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStartOn);
	g_pServerDE->WriteToMessageString(hWrite, m_Sprite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
}


void CSpark::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fMinTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMaxTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bStartOn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	strcpy(m_Sprite, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
}
