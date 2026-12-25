// DoorSliding.cpp -- CDoorSliding, a door that moves along a line.
//
// object.lto 0x1002c120 to 0x1002cf60.

#include <math.h>
#include "DoorSliding.h"
#include "NamedList.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"


BEGIN_CLASS(CDoorSliding)
	ADD_VECTORPROP_VAL_FLAG(open_position, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_REALPROP_FLAG(open_time, 1.0f, 0)
	ADD_BOOLPROP_FLAG(Accelerative, 0, 0)
	ADD_BOOLPROP_FLAG(Stay Open, 0, 0)
END_CLASS_DEFAULT_FLAGS(CDoorSliding, CDoor, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CDoorSliding)		// 0x1002c330


static NamedList<CDoorSliding>	s_List(100);		// 0x10150de0
static bool		s_bNew;		// 0x10150eac: PreCreate ran, but InitialUpdate did not


static void AddToList(CDoorSliding *pDoor)
{
	s_List.Add(pDoor);
}


inline bool CompareName(char *pName, CDoorSliding *pDoor)		// 0x1002cf30
{
	if(pName && pDoor)
		return stricmp(pName, pDoor->GetName()) == 0;
	return false;
}


CDoorSliding* CDoorSliding::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CDoorSliding *pDoor)
{
	s_List.Remove(pDoor);
}


static ResetFunction	s_Reset(ClearList);		// 0x10150dd8


CDoorSliding::CDoorSliding()
{
	VEC_INIT(m_vOpenPos);
	VEC_INIT(m_vPos);
	m_fOpenTime = 1.0f;
	m_fMoveDist = 0.0f;
	VEC_INIT(m_vMove);
	m_fMoveTime = 0.0f;
	m_bAccelerative = false;
}


CDoorSliding::~CDoorSliding()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CDoorSliding object \"%s\", might be because there are no brushes.", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);
}


void CDoorSliding::PreCreate(ObjectCreate *pCreate, int nType)
{
	CDoor::PreCreate(pCreate, nType);
	s_bNew = true;

	if(nType == 1)
	{
		PropReader prop;

		prop.GetVector(&m_vPos, "Pos");
		prop.GetVector(&m_vOpenPos, "open_position");
		prop.GetFloat(&m_fOpenTime, "open_time");
		prop.GetByte((DBYTE*)&m_bAccelerative, "Accelerative");
		prop.GetBool(&m_bStayOpen, "Stay Open");
	}
}


void CDoorSliding::InitialUpdate(int nType)
{
	s_bNew = false;
	AddToList(this);
	CDoor::InitialUpdate(nType);
	SetNextUpdate(0.001f);

	DVector vPos, vMin, vMax;
	g_pServerDE->Physics()->GetObjectDims(m_hObject, &vMin, &vMax);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	DVector vDiff;
	VEC_SUB(vDiff, vPos, m_vPos);
	VEC_ADD(m_vOpenPos, m_vOpenPos, vDiff);
	VEC_ADD(m_vPos, m_vPos, vDiff);
	VEC_SUB(m_vMove, m_vOpenPos, m_vPos);
	m_fMoveDist = VEC_MAGSQR(m_vMove);
	if(m_fMoveDist > 0.001f)
		m_fMoveDist = (float)sqrt(m_fMoveDist);
	else
	{
		m_fMoveDist = 0.0f;
		VEC_INIT(m_vMove);
	}

	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vPos, 0);
}


void CDoorSliding::Update()
{
	CDoor::Update();
	SetNextUpdate(0.001f);

	float fTime = g_pServerDE->GetFrameTime();
	if(m_nState == DOOR_CLOSED || m_nState == DOOR_OPEN)
		return;

	fTime += m_fMoveTime;
	m_fMoveTime = fTime;

	if(m_nState == DOOR_OPENING)
	{
		float fDuration = m_fOpenTime;
		if(fTime >= fDuration)
		{
			SetState(DOOR_OPEN);
			return;
		}

		float fFraction = GetFraction(fDuration, fTime, m_bAccelerative);
		DVector vPos;
		vPos.x = fFraction * m_vMove.x + m_vPos.x;
		vPos.y = fFraction * m_vMove.y + m_vPos.y;
		vPos.z = fFraction * m_vMove.z + m_vPos.z;
		g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 0);
	}
	else if(m_nState == DOOR_CLOSING)
	{
		float fDuration = m_fOpenTime;
		if(fTime >= fDuration)
		{
			SetState(DOOR_CLOSED);
			return;
		}

		float fFraction = 1.0f - GetFraction(fDuration, fTime, m_bAccelerative);
		DVector vPos;
		vPos.x = fFraction * m_vMove.x + m_vPos.x;
		vPos.y = fFraction * m_vMove.y + m_vPos.y;
		vPos.z = fFraction * m_vMove.z + m_vPos.z;
		g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 0);
	}
}


void CDoorSliding::Unknown18(DDWORD p1)
{
	if(!m_bPlayerUse)
		return;

	if(IsLocked() == true)
	{
		TryLocked((CBaseClass*)p1);
		return;
	}

	CDoorSliding *pDoor = 0;
	if(m_DoubleDoorName.m_Text[0])
	{
		pDoor = Find(m_DoubleDoorName);
		if(!pDoor)
			PrintAll("Could not find double door for door \"%s\" with name \"%s\"", m_Name.m_Text, m_DoubleDoorName.m_Text);
	}

	if(m_nState == DOOR_OPEN)
	{
		if(!m_bStayOpen)
		{
			Close();
			if(pDoor)
				pDoor->Close();
		}
	}
	else if(m_nState == DOOR_CLOSED)
	{
		Open();
		if(pDoor)
			pDoor->Open();
	}
}


void CDoorSliding::StartOpen()
{
	CDoor::StartOpen();

	float fSpeed = 1.0f / m_fOpenTime;
	m_fMoveTime = 0.0f;
	DVector vVel;
	VEC_MULSCALAR(vVel, m_vMove, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
}


void CDoorSliding::EndOpen()
{
	CDoor::EndOpen();
	m_fMoveTime = 0.0f;
	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vOpenPos, 0);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
}


void CDoorSliding::StartClose()
{
	CDoor::StartClose();

	float fSpeed = -1.0f / m_fOpenTime;
	m_fMoveTime = 0.0f;
	DVector vVel;
	VEC_MULSCALAR(vVel, m_vMove, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
}


void CDoorSliding::EndClose()
{
	CDoor::EndClose();
	m_fMoveTime = 0.0f;
	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vPos, 0);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
}


void CDoorSliding::Reverse()
{
	CDoor::Reverse();
	m_fMoveTime = m_fOpenTime - m_fMoveTime;
}


void CDoorSliding::SetClosed()
{
	CDoor::SetClosed();
	m_fMoveTime = 0.0f;
	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vPos, 0);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
}


void CDoorSliding::SetOpen()
{
	CDoor::SetOpen();
	m_fMoveTime = 0.0f;
	g_pServerDE->Physics()->MoveObject(m_hObject, &m_vOpenPos, 0);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
}


// CVolume::GetFraction has the same code. The linker keeps one of them.
float CDoorSliding::GetFraction(float fDuration, float fTime, DBOOL bAccelerative)
{
	float fFraction = fTime / fDuration;
	if(bAccelerative == true)
		fFraction = ((float)sin(fFraction * 3.14159274f + 4.71238899f) + 1.0f) * 0.5f;
	return fFraction;
}


void CDoorSliding::Open()
{
	SetState(DOOR_OPENING);
}


void CDoorSliding::Close()
{
	SetState(DOOR_CLOSING);
}


void CDoorSliding::ForceOpen()
{
	SetOpen();
}


void CDoorSliding::ForceClosed()
{
	SetClosed();
}


void CDoorSliding::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CDoor::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vOpenPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	SaveFloat(hWrite, m_fOpenTime);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMove);
	SaveFloat(hWrite, m_fMoveDist);
	SaveFloat(hWrite, m_fMoveTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAccelerative);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStayOpen);
}


void CDoorSliding::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CDoor::LoadObject(hRead, dwParam);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vOpenPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	m_fOpenTime = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vMove);
	m_fMoveDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMoveTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAccelerative = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bStayOpen = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
