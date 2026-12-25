// Leak.cpp -- CLeak, particles that come out of a hole.
//
// object.lto 0x1003d780 to 0x1003e210.

#include "Leak.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "TriggerBrushDamage.h"
#include "VecMath.h"


BEGIN_CLASS(CLeak)
	ADD_VECTORPROP_VAL_FLAG(aim_at, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(velocity, 100.0f, 0)
	ADD_REALPROP_FLAG(max_angle, 30.0f, 0)
	ADD_STRINGPROP_FLAG(damage_brush_name, "", 0)
	ADD_REALPROP_FLAG(time_separation, 0.05f, 0)
	ADD_REALPROP_FLAG(particle_lifetime, 1.0f, 0)
	ADD_REALPROP_FLAG(end_vel_rise, 20.0f, 0)
	ADD_STRINGPROP_FLAG(sprite_name, "", 0)
	ADD_REALPROP_FLAG(scale, 0.25f, 0)
	ADD_BOOLPROP_FLAG(start_on, 1, 0)
	ADD_BOOLPROP_FLAG(saturation_blend, 1, 0)
END_CLASS_DEFAULT_FLAGS(CLeak, CBaseClass, NULL, NULL, 0)


// The code of the special effect: a leak.
#define SFX_LEAK				0x4c			// name ours


static NamedList<CLeak>	s_List(64);		// 0x10152b60
static bool		s_bNew;		// 0x10152d28: PreCreate ran, but InitialUpdate did not


static void AddToList(CLeak *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CLeak *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CLeak* CLeak::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CLeak *pItem)
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x10152b58


CLeak::CLeak()
{
	m_bOn = true;
}


CLeak::~CLeak()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CLeak object \"%s\"", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
}


void CLeak::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		s_bNew = true;

		PropReader prop;
		prop.GetString32(m_DamageBrushName, "damage_brush_name");
		prop.GetString256(m_Name, "Name");
		m_Name.ToLower();
		prop.GetByte((DBYTE*)&m_bOn, "start_on");
		*pCreate->m_pFlags |= FLAG_FORCECLIENTUPDATE;
	}
}


void CLeak::InitialUpdate(int nType)
{
	s_bNew = false;
	AddToList(this);
	CBaseClass::InitialUpdate(nType);
	SetClipToFlags(0);
	SetClipFlags(0);

	if(nType == 3)
		return;

	float fVelocity = 100.0f;
	float fMaxAngle = DEG_TO_RAD(30.0f);
	float fSeparation = 0.05f;
	float fRise = 20.0f;
	float fLifetime = 1.0f;
	float fScale = 0.25f;
	DVector vPos, vDir;
	VEC_INIT(vPos);
	VEC_SET(vDir, 0.0f, 1.0f, 0.0f);
	FixedString<256> sprite;
	bool bBlend = true;

	if(nType == 1)
	{
		PropReader prop;
		DVector vAim;

		prop.GetVector(&vPos, "Pos");
		prop.GetVector(&vAim, "aim_at");
		VEC_SUB(vDir, vAim, vPos);
		NormalizeVector(vDir);

		prop.GetFloat(&fVelocity, "velocity");
		if(fVelocity < 1.0f)
			fVelocity = 1.0f;

		prop.GetFloat(&fMaxAngle, "max_angle");
		if(fMaxAngle < 0.0f)
			fMaxAngle = 0.0f;
		else if(fMaxAngle > 90.0f)
			fMaxAngle = 90.0f;
		fMaxAngle = DEG_TO_RAD(fMaxAngle);

		prop.GetFloat(&fSeparation, "time_separation");
		if(fSeparation < 0.005f)
			fSeparation = 0.005f;

		prop.GetFloat(&fLifetime, "particle_lifetime");
		if(fLifetime < 0.001f)
			fLifetime = 0.001f;
		else if(fLifetime > 5.0f)
			fLifetime = 5.0f;

		prop.GetFloat(&fRise, "end_vel_rise");
		if(fRise < -1000.0f)
			fRise = -1000.0f;
		else if(fRise > 1000.0f)
			fRise = 1000.0f;

		prop.GetString256(sprite, "sprite_name");

		prop.GetFloat(&fScale, "scale");
		if(fScale < 0.01f)
			fScale = 0.01f;
		else if(fScale > 10.0f)
			fScale = 10.0f;

		prop.GetByte((DBYTE*)&bBlend, "saturation_blend");

		// The box contains the leak and the point to aim at.
		DVector vMin, vMax;
		VEC_SUB(vMax, vAim, vPos);
		vMax.x = (float)fabs(vMax.x);
		vMax.y = (float)fabs(vMax.y);
		vMax.z = (float)fabs(vMax.z);
		VEC_MULSCALAR(vMin, vMax, -1.0f);
		if(vMax.x < vMin.x + 1.0f)
			vMax.x = vMin.x + 1.0f;
		if(vMax.y < vMin.y + 1.0f)
			vMax.y = vMin.y + 1.0f;
		if(vMax.z < vMin.z + 1.0f)
			vMax.z = vMin.z + 1.0f;
		SetObjectDims(m_hObject, &vMin, &vMax, 0);
	}

	{
		ObjectMessage msg(this);
		msg.WriteByte(SFX_LEAK);
		msg.WriteVector(vPos);
		msg.WriteVector(vDir);
		msg.WriteFloat(fVelocity);
		msg.WriteFloat(fMaxAngle);
		msg.WriteFloat(fSeparation);
		msg.WriteFloat(fLifetime);
		msg.WriteFloat(fRise);
		msg.WriteString(sprite);
		msg.WriteFloat(fScale);
		msg.WriteByte(bBlend);
	}

	SendState();
}


void CLeak::Update()
{
	if(m_bOn == true)
		Start();
	else
		Stop();
}


void CLeak::SendState()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, m_bOn ? 1 : 0);
}


void CLeak::Start()
{
	m_bOn = true;
	SetDamageBrush();
	SendState();
}


void CLeak::Stop()
{
	m_bOn = false;
	SetDamageBrush();
	SendState();
}


void CLeak::SetDamageBrush()
{
	if(m_DamageBrushName.m_Text[0])
	{
		CTriggerBrushDamage *pBrush = CTriggerBrushDamage::Find(m_DamageBrushName);
		if(!pBrush)
			PrintAll("CLeak could not find damage brush with name \"%s\"", m_DamageBrushName.m_Text);
		else if(m_bOn == true)
			pBrush->Enable();
		else
			pBrush->Disable();
	}
}


char* CLeak::GetName()
{
	return m_Name;
}


void CLeak::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_DamageBrushName);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
}


void CLeak::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_DamageBrushName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
