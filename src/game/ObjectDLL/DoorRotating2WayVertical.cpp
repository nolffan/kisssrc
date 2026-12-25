// DoorRotating2WayVertical.cpp -- CDoorRotating2WayVertical, a door that opens away from the player.
//
// object.lto 0x10029be0 to 0x1002b290.

#include "DoorRotating2WayVertical.h"
#include "NamedList.h"
#include "ObjectFlags.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "VecMath.h"


#define MAX_DOOR_FRAME_TIME		0.2f


BEGIN_CLASS(CDoorRotating2WayVertical)
	ADD_VECTORPROP_VAL_FLAG(pivot1, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(pivot1_angle, 90.0f, 0)
	ADD_VECTORPROP_VAL_FLAG(pivot2, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(pivot2_angle, 90.0f, 0)
	ADD_REALPROP_FLAG(open_time, 0.5f, 0)
	ADD_REALPROP_FLAG(player_distance, 512.0f, 0)
END_CLASS_DEFAULT_FLAGS(CDoorRotating2WayVertical, CDoor, NULL, NULL, 0)


static NamedList<CDoorRotating2WayVertical>	s_List(100);		// 0x10150bb8
static bool		s_bNew;		// 0x10150ccc: PreCreate ran, but InitialUpdate did not


static void AddToList(CDoorRotating2WayVertical *pDoor)
{
	s_List.Add(pDoor);
}


inline bool CompareName(char *pName, CDoorRotating2WayVertical *pDoor)		// 0x1002cf30
{
	if(pName && pDoor)
		return stricmp(pName, pDoor->GetName()) == 0;
	return false;
}


CDoorRotating2WayVertical* CDoorRotating2WayVertical::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CDoorRotating2WayVertical *pDoor)
{
	s_List.Remove(pDoor);
}


static ResetFunction	s_Reset(ClearList);		// 0x10150bb0


// Finds the nearest player. It gives the position.
DBOOL	GetNearestPlayer(DVector *pPos);		// 0x1007d400


CDoorRotating2WayVertical::CDoorRotating2WayVertical()
{
	m_fAngle2 = MATH_HALFPI;
	m_fAngle1 = MATH_HALFPI;
	m_bValid = false;
	m_bSide = true;
	m_fPlayerDistSqr = 512.0f * 512.0f;
}


CDoorRotating2WayVertical::~CDoorRotating2WayVertical()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CDoorRotating2WayVertical object \"%s\", might be because there are no brushes.", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
}


void CDoorRotating2WayVertical::PreCreate(ObjectCreate *pCreate, int nType)
{
	CDoor::PreCreate(pCreate, nType);
	s_bNew = true;

	if(nType == 1)
	{
		PropReader prop;

		prop.GetVector(&m_vPos, "Pos");
		prop.GetVector(&m_vPivot1, "pivot1");
		prop.GetVector(&m_vPivot2, "pivot2");
		prop.GetFloat(&m_fAngle1, "pivot1_angle");
		prop.GetFloat(&m_fAngle2, "pivot2_angle");
		m_fAngle1 = DEG_TO_RAD(m_fAngle1);
		m_fAngle2 = DEG_TO_RAD(m_fAngle2);
		prop.GetFloat(&m_fOpenTime, "open_time");

		float fDist = 512.0f;
		prop.GetFloat(&fDist, "player_distance");
		if(fDist < 1.0f)
			fDist = 1.0f;
		else if(fDist > 9999999.0f)
			fDist = 9999999.0f;
		m_fPlayerDistSqr = fDist * fDist;
	}

	if(m_fOpenTime < 0.001f)
		m_fOpenTime = 0.001f;
	if(m_fAngle1 < 0.0f)
		m_fAngle1 = 0.0f;
	if(m_fAngle1 > MATH_PI)
		m_fAngle1 = MATH_PI;
	if(m_fAngle2 < 0.0f)
		m_fAngle2 = 0.0f;
	if(m_fAngle2 > MATH_PI)
		m_fAngle2 = MATH_PI;
}


void CDoorRotating2WayVertical::InitialUpdate(int nType)
{
	s_bNew = false;
	AddToList(this);
	CDoor::InitialUpdate(nType);
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
	SetupPivots();
	m_bUsePivot2 = false;
	m_bUsePivot1 = false;
	SetNextUpdate(0.001f);
}


void CDoorRotating2WayVertical::Update()
{
	if(!m_bValid)
		return;

	CDoor::Update();
	SetNextUpdate(0.001f);

	if(m_nState == DOOR_CLOSED)
	{
		g_pServerDE->SetObjectPos(m_hObject, &m_vPos);
		Rotation rot;
		g_pServerDE->SetObjectRotation(m_hObject, &rot);
		return;
	}

	if(m_nState == DOOR_OPENING || m_nState == DOOR_OPEN)
	{
		if(IsPlayerFar() == true)
		{
			SetState(DOOR_CLOSING);
			if(m_DoubleDoorName.m_Text[0])
			{
				CDoorRotating2WayVertical *pDoor = Find(m_DoubleDoorName);
				if(!pDoor)
					PrintAll("Could not find double door for door \"%s\" with name \"%s\"", m_Name.m_Text, m_DoubleDoorName.m_Text);
				else
					pDoor->SetState(DOOR_CLOSING);
			}
		}
	}

	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_DOOR_FRAME_TIME)
		fTime = MAX_DOOR_FRAME_TIME;

	m_fMoveTime += (m_nState == DOOR_CLOSING) ? -fTime : fTime;
	if(m_fMoveTime < 0.0f)
		m_fMoveTime = 0.0f;
	if(m_fOpenTime < m_fMoveTime)
		SetFloat(m_fMoveTime, m_fOpenTime);

	if(m_nState == DOOR_CLOSING && m_fMoveTime <= 0.0f)
	{
		SetState(DOOR_CLOSED);
		return;
	}

	float fFraction = m_fMoveTime / m_fOpenTime;

	if(m_bUsePivot1 == true)
	{
		float fAngle = fFraction * m_fAngle1;
		if(fAngle < 0.0f)
			fAngle = 0.0f;
		if(m_fAngle1 < fAngle)
			SetFloat(fAngle, m_fAngle1);

		if(m_nState == DOOR_OPENING && fAngle >= m_fAngle1)
			SetState(DOOR_OPEN);
		if(m_nState == DOOR_CLOSING && fAngle == 0.0f)
			SetState(DOOR_CLOSED);

		float fCos = (float)cos(fAngle);
		float fSin = (float)sin(fAngle);
		DVector vPos;
		vPos.y = m_vPos.y;
		vPos.x = fSin * m_vSide1.x + fCos * m_vDir1.x;
		vPos.z = fSin * m_vSide1.z + fCos * m_vDir1.z;
		vPos.x *= m_fDist1;
		vPos.z *= m_fDist1;
		vPos.x += m_vPivot1.x;
		vPos.z += m_vPivot1.z;
		g_pServerDE->SetObjectPos(m_hObject, &vPos);

		fAngle = m_bSide ? fAngle : -fAngle;
		Rotation rot;
		rot.SetEuler(fAngle, 0.0f, 0.0f);
		g_pServerDE->SetObjectRotation(m_hObject, &rot);
	}
	else
	{
		float fAngle = fFraction * m_fAngle2;
		if(fAngle < 0.0f)
			fAngle = 0.0f;
		if(m_fAngle2 < fAngle)
			SetFloat(fAngle, m_fAngle2);

		if(m_nState == DOOR_OPENING && fAngle >= m_fAngle2)
			SetState(DOOR_OPEN);
		if(m_nState == DOOR_CLOSING && fAngle == 0.0f)
			SetState(DOOR_CLOSED);

		float fCos = (float)cos(fAngle);
		float fSin = (float)sin(fAngle);
		DVector vPos;
		vPos.y = m_vPos.y;
		vPos.x = fSin * m_vSide2.x + fCos * m_vDir2.x;
		vPos.z = fSin * m_vSide2.z + fCos * m_vDir2.z;
		vPos.x *= m_fDist2;
		vPos.z *= m_fDist2;
		vPos.x += m_vPivot2.x;
		vPos.z += m_vPivot2.z;
		g_pServerDE->SetObjectPos(m_hObject, &vPos);

		fAngle = (m_bSide == true) ? -fAngle : fAngle;
		Rotation rot;
		rot.SetEuler(fAngle, 0.0f, 0.0f);
		g_pServerDE->SetObjectRotation(m_hObject, &rot);
	}
}


// These give a vector that is normal to v, in the plane of x and z.
inline void GetRightSide(DVector &vSide, DVector &v)
{
	vSide.x = v.z;
	vSide.y = v.y;
	vSide.z = -v.x;
}


inline void GetLeftSide(DVector &vSide, DVector &v)		// 0x1002b270
{
	vSide.x = -v.z;
	vSide.y = v.y;
	vSide.z = v.x;
}


void CDoorRotating2WayVertical::SetupPivots()
{
	DVector vPivots;
	vPivots.y = 0.0f;
	vPivots.x = m_vPivot2.x - m_vPivot1.x;
	vPivots.z = m_vPivot2.z - m_vPivot1.z;
	float fDist = NormalizeVector(vPivots);

	m_vDir1.y = 0.0f;
	m_vDir1.x = m_vPos.x - m_vPivot1.x;
	m_vDir1.z = m_vPos.z - m_vPivot1.z;
	m_fDist1 = NormalizeVector(m_vDir1);

	m_vDir2.y = 0.0f;
	m_vDir2.x = m_vPos.x - m_vPivot2.x;
	m_vDir2.z = m_vPos.z - m_vPivot2.z;
	m_fDist2 = NormalizeVector(m_vDir2);

	if(m_fDist1 >= 0.01f && m_fDist2 >= 0.01f)
	{
		if(fDist < 0.01f)
		{
			m_vDir2 = m_vDir1;
			GetRightSide(m_vSide1, m_vDir1);
			GetLeftSide(m_vSide2, m_vDir2);
			m_bSide = true;
		}
		else if(-m_vDir1.z * vPivots.x + m_vDir1.y * vPivots.y + m_vDir1.x * vPivots.z > 0.0f)
		{
			GetLeftSide(m_vSide1, m_vDir1);
			GetRightSide(m_vSide2, m_vDir2);
			m_bSide = false;
		}
		else
		{
			GetRightSide(m_vSide1, m_vDir1);
			GetLeftSide(m_vSide2, m_vDir2);
			m_bSide = true;
		}

		m_bValid = true;
		return;
	}

	PrintAll("Invalid CDoorRotating2WayVertical: pivot points and door position cannot be on top of eachother.");
	SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_VISIBLE);
	SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_SOLID);
}


void CDoorRotating2WayVertical::Unknown18(DDWORD p1)
{
	CBaseClass *pUser = (CBaseClass*)p1;
	if(!pUser || !m_bValid || !m_bPlayerUse)
		return;

	if(IsLocked() == true)
	{
		TryLocked(pUser);
		return;
	}

	if(m_nState == DOOR_CLOSED)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(pUser->m_hObject, &vPos);
		OpenAway(&vPos);

		if(m_DoubleDoorName.m_Text[0])
		{
			CDoorRotating2WayVertical *pDoor = Find(m_DoubleDoorName);
			if(!pDoor)
				PrintAll("Could not find double door for door \"%s\" with name \"%s\"", m_Name.m_Text, m_DoubleDoorName.m_Text);
			else
				pDoor->OpenAway(&vPos);
		}
	}
}


void CDoorRotating2WayVertical::OpenFrom(DVector *pPos)
{
	if(m_nState == DOOR_CLOSED)
	{
		OpenAway(pPos);

		if(m_DoubleDoorName.m_Text[0])
		{
			CDoorRotating2WayVertical *pDoor = Find(m_DoubleDoorName);
			if(!pDoor)
				PrintAll("Could not find double door for door \"%s\" with name \"%s\"", m_Name.m_Text, m_DoubleDoorName.m_Text);
			else
				pDoor->OpenAway(pPos);
		}
	}
}


void CDoorRotating2WayVertical::Close()
{
	if(m_nState == DOOR_OPENING || m_nState == DOOR_OPEN)
	{
		SetState(DOOR_CLOSING);

		if(m_DoubleDoorName.m_Text[0])
		{
			CDoorRotating2WayVertical *pDoor = Find(m_DoubleDoorName);
			if(!pDoor)
				PrintAll("Could not find double door for door \"%s\" with name \"%s\"", m_Name.m_Text, m_DoubleDoorName.m_Text);
			else
				pDoor->SetState(DOOR_CLOSING);
		}
	}
}


void CDoorRotating2WayVertical::OpenAway(DVector *pPos)
{
	DVector vDir1;
	vDir1.x = m_vPivot1.x - pPos->x;
	vDir1.y = 0.0f;
	vDir1.z = m_vPivot1.z - pPos->z;
	float fDist1 = NormalizeVector(vDir1);

	DVector vDir2;
	vDir2.x = m_vPivot2.x - pPos->x;
	vDir2.y = 0.0f;
	vDir2.z = m_vPivot2.z - pPos->z;
	float fDist2 = NormalizeVector(vDir2);

	if(fDist1 < 0.01f)
		OpenPivot2();
	else if(fDist2 < 0.01f)
		OpenPivot1();
	else if(vDir1.Dot(m_vSide1) < vDir2.Dot(m_vSide2))
		OpenPivot1();
	else
		OpenPivot2();
}


void CDoorRotating2WayVertical::OpenPivot1()
{
	if(m_nState == DOOR_CLOSED)
	{
		m_bUsePivot1 = true;
		m_fMoveTime = 0.0f;
		SetState(DOOR_OPENING);
	}
}


void CDoorRotating2WayVertical::OpenPivot2()
{
	if(m_nState == DOOR_CLOSED)
	{
		m_bUsePivot2 = true;
		m_fMoveTime = 0.0f;
		SetState(DOOR_OPENING);
	}
}


bool CDoorRotating2WayVertical::IsPlayerFar()
{
	DVector vPos;
	GetNearestPlayer(&vPos);
	float fX = vPos.x - m_vPos.x;
	float fZ = vPos.z - m_vPos.z;
	return fX * fX + fZ * fZ > m_fPlayerDistSqr;
}


void CDoorRotating2WayVertical::EndClose()
{
	CDoor::EndClose();
	m_bUsePivot2 = false;
	m_bUsePivot1 = false;
}


void CDoorRotating2WayVertical::SetClosed()
{
	CDoor::SetClosed();
	m_bUsePivot2 = false;
	m_bUsePivot1 = false;
}


void CDoorRotating2WayVertical::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CDoor::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPivot1);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPivot2);
	SaveFloat(hWrite, m_fOpenTime);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir1);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vSide1);
	SaveFloat(hWrite, m_fDist1);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir2);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vSide2);
	SaveFloat(hWrite, m_fDist2);
	SaveFloat(hWrite, m_fAngle1);
	SaveFloat(hWrite, m_fAngle2);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSide);
	SaveFloat(hWrite, m_fPlayerDistSqr);
	g_pServerDE->WriteToMessageByte(hWrite, m_bValid);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUsePivot1);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUsePivot2);
	SaveFloat(hWrite, m_fMoveTime);
}


void CDoorRotating2WayVertical::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CDoor::LoadObject(hRead, dwParam);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPivot1);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPivot2);
	m_fOpenTime = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir1);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vSide1);
	m_fDist1 = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir2);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vSide2);
	m_fDist2 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAngle1 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAngle2 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bSide = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fPlayerDistSqr = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bValid = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bUsePivot1 = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bUsePivot2 = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fMoveTime = g_pServerDE->ReadFromMessageFloat(hRead);
}
