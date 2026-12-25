// WaterLeak.cpp -- CWaterLeak, water that comes out of a hole.
//
// object.lto 0x1004e190 to 0x1004ea10.

#include <math.h>
#include "WaterLeak.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "VecMath.h"


BEGIN_CLASS(CWaterLeak)
	ADD_VECTORPROP_VAL_FLAG(aim_at, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(velocity, 100.0f, 0)
	ADD_REALPROP_FLAG(max_angle, 1.0f, 0)
	ADD_VECTORPROP_VAL_FLAG(point_on_floor, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_BOOLPROP_FLAG(start_on, 1, 0)
END_CLASS_DEFAULT_FLAGS(CWaterLeak, CBaseClass, NULL, NULL, 0)


// The code of the special effect: the water.
#define SFX_WATERLEAK			0x46			// name ours

static NamedList<CWaterLeak>	s_List(200);		// 0x10154870
static bool		s_bNew;		// 0x10154960: PreCreate ran, but InitialUpdate did not


static void AddToList(CWaterLeak *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CWaterLeak *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CWaterLeak* CWaterLeak::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CWaterLeak *pItem)
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x10154868


CWaterLeak::CWaterLeak()
{
	m_fVelocity = 100.0f;
	m_fMaxAngle = 1.0f;
	m_bOn = true;
}


CWaterLeak::~CWaterLeak()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CWaterLeak object \"%s\"", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
}


void CWaterLeak::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		s_bNew = true;

		PropReader prop;
		DVector vAim, vFloor;
		prop.GetVector(&m_vPos, "Pos");
		prop.GetVector(&vAim, "aim_at");
		prop.GetFloat(&m_fVelocity, "velocity");
		prop.GetFloat(&m_fMaxAngle, "max_angle");
		prop.GetVector(&vFloor, "point_on_floor");
		m_vDir.x = vAim.x - m_vPos.x;
		m_vDir.y = vAim.y - m_vPos.y;
		m_vDir.z = vAim.z - m_vPos.z;
		NormalizeVector(m_vDir);
		m_fFloor = vFloor.y;
		prop.GetByte((DBYTE*)&m_bOn, "start_on");
		prop.GetString256(m_Name, "Name");
		m_Name.ToLower();

		if(m_fMaxAngle < 0.0f)
			m_fMaxAngle = 0.0f;
		if(m_fMaxAngle > MATH_CIRCLE)
			m_fMaxAngle = MATH_CIRCLE;
		if(m_fVelocity < 0.0f)
			m_fVelocity = 0.0f;
		if(m_fVelocity > 1024.0f)
			m_fVelocity = 1024.0f;

		*pCreate->m_pFlags |= FLAG_FORCECLIENTUPDATE;
	}
}


void CWaterLeak::InitialUpdate(int nType)
{
	s_bNew = false;
	AddToList(this);

	// The box goes down to the floor.
	DVector vPos, vMin, vMax;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	float fHeight = vPos.y - m_fFloor;
	VEC_SET(vMax, fHeight * 0.5f, fHeight, fHeight * 0.5f);
	vMax.x = (float)fabs(vMax.x);
	vMax.y = (float)fabs(vMax.y);
	vMax.z = (float)fabs(vMax.z);
	VEC_MULSCALAR(vMin, vMax, -1.0f);
	SetObjectDims(m_hObject, &vMin, &vMax, 0);

	SendState();
	SetClipFlags(0);
	SetClipToFlags(0);

	{
		ObjectMessage msg(this);
		msg.WriteByte(SFX_WATERLEAK);
		msg.WriteVector(m_vPos);
		msg.WriteVector(m_vDir);
		msg.WriteFloat(m_fVelocity);
		msg.WriteFloat(m_fMaxAngle);
		msg.WriteFloat(m_fFloor);
	}

	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CWaterLeak::SendState()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, m_bOn ? 1 : 0);
}


void CWaterLeak::Start()
{
	m_bOn = true;
	SendState();
}


void CWaterLeak::Stop()
{
	m_bOn = false;
	SendState();
}


char* CWaterLeak::GetName()
{
	return m_Name;
}


void CWaterLeak::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	SaveFloat(hWrite, m_fVelocity);
	SaveFloat(hWrite, m_fMaxAngle);
	SaveFloat(hWrite, m_fFloor);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
}


void CWaterLeak::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	m_fVelocity = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMaxAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fFloor = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
