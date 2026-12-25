// LeveleffectBatwing.cpp -- CLeveleffectBatwing, a group of bats that follows a path.
//
// object.lto 0x1003b1c0 to 0x1003bf20.

#include <math.h>
#include "LeveleffectBatwing.h"
#include "CharMgr.h"
#include "Damage.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"
#include "VecMath.h"


BEGIN_CLASS(CLeveleffectBatwing)
	ADD_STRINGPROP_FLAG(path_name, "", 0)
	ADD_LONGINTPROP_FLAG(num_bats, 50, 0)
END_CLASS_DEFAULT_FLAGS(CLeveleffectBatwing, CBaseClass, NULL, NULL, 0)


#define MAX_BATWING_FRAME_TIME	0.2f
#define BATWING_SPEED			300.0f
#define BAT_HEALTH				15.0f

// The code of the special effect: the bats.
#define SFX_BATWING				0x51			// name ours


static NamedList<CLeveleffectBatwing>	s_List(50);		// 0x101529e8
static bool		s_bNew;		// 0x10152a6c: PreCreate ran, but InitialUpdate did not


static void AddToList(CLeveleffectBatwing *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CLeveleffectBatwing *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CLeveleffectBatwing* CLeveleffectBatwing::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CLeveleffectBatwing *pItem)
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x101529e0


CLeveleffectBatwing::CLeveleffectBatwing()
{
	m_bAlive = true;
	m_nBats = 100;
	m_bPathRead = false;
	m_pPath = 0;
	m_bMoving = true;
	m_nPoint = 1;
	m_fTime = 0.0f;
	m_fPartTime = 0.0f;
	m_fRadius = 0.0f;
	m_bLoaded = false;
}


CLeveleffectBatwing::~CLeveleffectBatwing()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CLeveleffectBatwing object \"%s\"", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
	m_Sound.Stop();
}


void CLeveleffectBatwing::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		s_bNew = true;
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags |= FLAG_FORCECLIENTUPDATE | FLAG_GOTHRUWORLD;

		PropReader prop;
		prop.GetString32(m_PathName, "path_name");
		prop.GetLong(&m_nBats, "num_bats");
		if(m_nBats < 1)
			m_nBats = 1;
		if(m_nBats > 100)
			m_nBats = 100;
		prop.GetString32(m_Name, "Name");

		m_Bar.m_nLevel = 1;
		m_Bar.m_fMax = (float)m_nBats * BAT_HEALTH;
		CopyString(m_Bar.m_Name, "Batwings", sizeof(m_Bar.m_Name)-1);
		m_Bar.m_fTime = 4.0f;
	}
}


void CLeveleffectBatwing::InitialUpdate(int nType)
{
	s_bNew = false;
	CBaseClass::InitialUpdate(nType);
	AddToList(this);

	if(nType != 3)
	{
		{
			ObjectMessage msg(this);
			msg.WriteByte(SFX_BATWING);
		}

		SetNextUpdate(0.001f);
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0);
		g_pPhysicsLT->SetClipFlags(m_hObject, 0x40);
		SetDims();
		SendBats();
		m_Sound.PlayLoop("sounds\\monsters\\batwing\\batfly.wav", m_hObject, 0, 1);
	}
}


void CLeveleffectBatwing::Update()
{
	if(!m_bAlive)
		return;

	if(!m_bPathRead)
	{
		m_pPath = CCinematicPath::Find(m_PathName);
		if(!m_pPath)
			PrintAll("Could not find path with name \"%s\" for batwing hazard.", m_PathName.m_Text);
		if(m_pPath && m_pPath->GetNumPoints() < 3)
		{
			PrintAll("Batwing path must have at least 3 points.  \"%s\".", m_PathName.m_Text);
			m_pPath = 0;
		}
		if(m_pPath && !m_bLoaded)
			StartPath();
		m_bPathRead = true;
		m_bLoaded = false;
	}

	if(!m_pPath)
		return;

	SetNextUpdate(0.001f);
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_BATWING_FRAME_TIME)
		fTime = MAX_BATWING_FRAME_TIME;

	if(m_bMoving == true)
	{
		while(fTime + m_fTime >= m_fPartTime)
			NextPoint();
		m_fTime = fTime + m_fTime;
	}

	DVector vPos;
	m_Curve.GetPos(m_fTime, &vPos);
	g_pServerDE->SetObjectPos(m_hObject, &vPos);
	Bite(fTime, &vPos);
}


void CLeveleffectBatwing::Unknown20(DamageInfo *pDamage)
{
	KillBats((int)(pDamage->m_fDamage * (1.0f / BAT_HEALTH)));
}


void CLeveleffectBatwing::KillBats(int nBats)
{
	m_nBats -= nBats;
	if(m_nBats < 0)
		m_nBats = 0;
	SendBats();
	SetDims();

	if(m_nBats <= 0)
	{
		m_bAlive = false;
		m_Sound.Stop();
		ShowDamageBar(&m_hObject, 0.0f, &m_Bar);
		HideDamageBar(&m_hObject);
	}
	else
		ShowDamageBar(&m_hObject, (float)m_nBats * BAT_HEALTH, &m_Bar);
}


void CLeveleffectBatwing::StartPath()
{
	if(!m_pPath)
		return;

	DVector vPos0, vPos1, vPos2;
	m_pPath->GetPointPos(0, &vPos0);
	m_pPath->GetPointPos(1, &vPos1);
	m_pPath->GetPointPos(2, &vPos2);
	m_Curve.Start(BATWING_SPEED, &vPos0, &vPos1, &vPos2);
	m_nPoint = 1;
	m_fTime = 0.0f;
	m_fPartTime = m_Curve.GetLength() * (1.0f / BATWING_SPEED);
}


void CLeveleffectBatwing::NextPoint()
{
	if(!m_pPath)
		return;

	m_nPoint++;
	if(m_nPoint >= m_pPath->GetNumPoints())
		m_nPoint = 0;
	m_fTime -= m_fPartTime;

	int nNext = m_nPoint + 1;
	if(nNext >= m_pPath->GetNumPoints())
		nNext = 0;

	DVector vPos;
	m_pPath->GetPointPos(nNext, &vPos);
	m_Curve.Next(BATWING_SPEED, &vPos);
	m_fPartTime = m_Curve.GetLength() * (1.0f / BATWING_SPEED);
}


void CLeveleffectBatwing::SendBats()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, m_nBats);
}


void CLeveleffectBatwing::SetDims()
{
	int nBats = m_nBats;

	m_fRadius = 0.0f;
	if(nBats < 1)
		m_fRadius = 0.0f;
	else if(nBats <= 27)
		m_fRadius = 16.0f;
	else
		m_fRadius = (float)pow(nBats, 0.333333f) * 16.0f;

	DVector vMin, vMax;
	vMax.x = vMax.y = vMax.z = m_fRadius;
	vMin.x = vMin.y = vMin.z = -m_fRadius;
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);
}


void CLeveleffectBatwing::Bite(float fTime, DVector *pPos)
{
	DVector vPlayer, vDiff;
	GetPlayerPos(&vPlayer);
	VEC_SUB(vDiff, *pPos, vPlayer);
	if(m_fRadius * 1.5f < VectorLength(vDiff))
		return;

	HOBJECT hPlayer = 0;
	GetPlayerObject(&hPlayer);
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer)
	{
		DamageInfo damage((float)m_nBats * fTime * 0.25f, g_vZero, vPlayer, m_hObject, m_hObject, 1, 1);
		pPlayer->Unknown20(&damage);
	}
}


void CLeveleffectBatwing::KillAll()
{
	KillBats(m_nBats);
}


char* CLeveleffectBatwing::GetName()
{
	return m_Name;
}


void CLeveleffectBatwing::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_PathName);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAlive);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nBats);
	g_pServerDE->WriteToMessageByte(hWrite, m_bMoving);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPoint);
	SaveFloat(hWrite, m_fTime);
	SaveFloat(hWrite, m_fPartTime);
	SaveFloat(hWrite, m_fRadius);
	m_Curve.Save(hWrite);
	m_Sound.Save(hWrite);
	g_pServerDE->WriteToMessageDWord(hWrite, m_Bar.m_nLevel);
	SaveFloat(hWrite, m_Bar.m_fMax);
	g_pServerDE->WriteToMessageString(hWrite, m_Bar.m_Name);
	SaveFloat(hWrite, m_Bar.m_fTime);
}


void CLeveleffectBatwing::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_PathName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bAlive = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_nBats = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bMoving = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_nPoint = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fPartTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Curve.Load(hRead);
	m_Sound.Load(hRead);
	m_bPathRead = false;
	m_bLoaded = true;
	m_Bar.m_nLevel = g_pServerDE->ReadFromMessageDWord(hRead);
	m_Bar.m_fMax = g_pServerDE->ReadFromMessageFloat(hRead);
	CopyString(m_Bar.m_Name, g_pServerDE->ReadFromMessageString(hRead), sizeof(m_Bar.m_Name)-1);
	m_Bar.m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
}
