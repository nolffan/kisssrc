// DoorRotatingStayOpen.cpp -- CDoorRotatingStayOpen, a door that turns and stays open.
//
// object.lto 0x1002b6e0 to 0x1002c120.

#include "DoorRotatingStayOpen.h"
#include "NamedList.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "VecMath.h"


#define MAX_DOOR_FRAME_TIME		0.2f


BEGIN_CLASS(CDoorRotatingStayOpen)
	ADD_REALPROP_FLAG(open_angle, 90.0f, 0)
	ADD_REALPROP_FLAG(open_time, 0.5f, 0)
END_CLASS_DEFAULT_FLAGS(CDoorRotatingStayOpen, CDoor, NULL, NULL, 0)


static NamedList<CDoorRotatingStayOpen>	s_List(100);		// 0x10150d50
static bool		s_bNew;		// 0x10150dd4: PreCreate ran, but InitialUpdate did not


static void AddToList(CDoorRotatingStayOpen *pDoor)
{
	s_List.Add(pDoor);
}


inline bool CompareName(char *pName, CDoorRotatingStayOpen *pDoor)		// 0x1002cf30
{
	if(pName && pDoor)
		return stricmp(pName, pDoor->GetName()) == 0;
	return false;
}


CDoorRotatingStayOpen* CDoorRotatingStayOpen::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CDoorRotatingStayOpen *pDoor)
{
	s_List.Remove(pDoor);
}


static ResetFunction	s_Reset(ClearList);		// 0x10150d48


CDoorRotatingStayOpen::CDoorRotatingStayOpen()
{
}


CDoorRotatingStayOpen::~CDoorRotatingStayOpen()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CDoorRotatingStayOpen object \"%s\", might be because there are no brushes.", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
}


void CDoorRotatingStayOpen::PreCreate(ObjectCreate *pCreate, int nType)
{
	CDoor::PreCreate(pCreate, nType);
	s_bNew = true;

	if(nType == 1)
	{
		PropReader prop;

		prop.GetFloat(&m_fOpenAngle, "open_angle");
		m_fOpenAngle = DEG_TO_RAD(m_fOpenAngle);
		prop.GetFloat(&m_fOpenTime, "open_time");
		prop.GetVector(&m_vPivot, "Pos");
	}

	if(m_fOpenTime < 0.001f)
		m_fOpenTime = 0.001f;
	if(m_fOpenAngle < -MATH_PI)
		m_fOpenAngle = -MATH_PI;
	if(m_fOpenAngle > MATH_PI)
		m_fOpenAngle = MATH_PI;
}


void CDoorRotatingStayOpen::InitialUpdate(int nType)
{
	s_bNew = false;
	AddToList(this);
	CDoor::InitialUpdate(nType);

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	VEC_SUB(m_vDir, vPos, m_vPivot);
	m_fDist = NormalizeVector(m_vDir);
	m_vSide.x = m_vDir.z;
	m_vSide.y = m_vDir.y;
	m_vSide.z = -m_vDir.x;
	Close();
}


void CDoorRotatingStayOpen::Update()
{
	CDoor::Update();
	SetNextUpdate(0.001f);

	if(m_nState == DOOR_CLOSED)
		return;

	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_DOOR_FRAME_TIME)
		fTime = MAX_DOOR_FRAME_TIME;

	m_fMoveTime += fTime;
	if(m_fOpenTime < m_fMoveTime)
		SetFloat(m_fMoveTime, m_fOpenTime);

	SetAngle(m_fMoveTime / m_fOpenTime * m_fOpenAngle);

	if(m_nState != DOOR_OPEN && m_fMoveTime >= m_fOpenTime)
		SetState(DOOR_OPEN);
}


void CDoorRotatingStayOpen::SetAngle(float fAngle)
{
	Rotation rot;
	rot.SetEuler(fAngle, 0.0f, 0.0f);
	g_pServerDE->SetObjectRotation(m_hObject, &rot);

	float fCos = (float)cos(fAngle);
	float fSin = (float)sin(fAngle);
	DVector vPos;
	vPos.x = fCos * m_vDir.x + fSin * m_vSide.x;
	vPos.y = fCos * m_vDir.y + fSin * m_vSide.y;
	vPos.z = fCos * m_vDir.z + fSin * m_vSide.z;
	vPos *= m_fDist;
	VEC_ADD(vPos, vPos, m_vPivot);
	g_pServerDE->SetObjectPos(m_hObject, &vPos);
}


void CDoorRotatingStayOpen::Unknown18(DDWORD p1)
{
	if(!m_bPlayerUse)
		return;

	if(IsLocked() == true)
	{
		TryLocked((CBaseClass*)p1);
		return;
	}

	Open();

	if(m_DoubleDoorName.m_Text[0])
	{
		CDoorRotatingStayOpen *pDoor = Find(m_DoubleDoorName);
		if(!pDoor)
			PrintAll("Could not find double door for door \"%s\" with name \"%s\"", m_Name.m_Text, m_DoubleDoorName.m_Text);
		else
			pDoor->Open();
	}
}


char* CDoor::GetName()
{
	return m_Name;
}


void CDoorRotatingStayOpen::Open()
{
	if(m_nState == DOOR_CLOSED)
	{
		m_fMoveTime = 0.0f;
		SetState(DOOR_OPENING);
	}
}


void CDoorRotatingStayOpen::Close()
{
	SetAngle(0.0f);
	SetState(DOOR_CLOSED);
}


void CDoorRotatingStayOpen::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CDoor::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fOpenTime);
	SaveFloat(hWrite, m_fOpenAngle);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPivot);
	SaveFloat(hWrite, m_fDist);
	SaveFloat(hWrite, m_fMoveTime);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vSide);
}


void CDoorRotatingStayOpen::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CDoor::LoadObject(hRead, dwParam);
	m_fOpenTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fOpenAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPivot);
	m_fDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMoveTime = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vSide);
}
