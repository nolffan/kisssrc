// BossWalker.cpp -- BossWalker, which moves the body of a boss to a position.
//
// object.lto 0x10019a00 to 0x1001a370. The class has no name in the binary.
// All names are ours.

#include "BossWalker.h"
#include "Rotation.h"
#include "SaveLoad.h"


BossWalker::BossWalker()
{
	m_pObject = 0;
	m_vVel.x = m_vVel.y = m_vVel.z = 0.0f;
	m_fTime = 0.0f;
	m_bUnknown5c = true;
	m_bArrived = true;
	m_fSpeed = 1.0f;
	m_fTurnRate = 1.0f;
	m_fUnknown54 = 1.0f;
	m_fAccel = 1.0f;
	m_bGravity = true;
}


BossWalker::~BossWalker()
{
}


BossWalker* BossWalker::Create(CBaseClass *pObject)
{
	if(!pObject)
		return 0;

	BossWalker *pWalker = new BossWalker;
	pWalker->m_pObject = pObject;
	g_pServerDE->Physics()->GetVelocity(pObject->m_hObject, &pWalker->m_vVel);
	return pWalker;
}


void BossWalker::SetParams(float fSpeed, float fTurnRate, float fUnknown54, float fAccel)
{
	m_fSpeed = fSpeed;
	m_fTurnRate = fTurnRate;
	m_fUnknown54 = fUnknown54;
	m_fAccel = fAccel;
}


void BossWalker::SetGravity(bool bGravity)
{
	m_bGravity = bGravity;
}


void BossWalker::Update(float fTime)
{
	if(!m_pObject)
		return;

	m_fTime += fTime;

	DVector vPos;
	Direction vForward;
	Rotation rRot;
	g_pServerDE->GetObjectPos(m_pObject->m_hObject, &vPos);
	g_pServerDE->GetObjectRotation(m_pObject->m_hObject, &rRot);
	rRot.GetForward(&vForward);
	if(vForward.y != 0.0f)
	{
		vForward.y = 0.0f;
		vForward.Normalize();
	}

	if(m_bArrived == true)
	{
		if(m_bLookAt == true)
			m_vGoal = m_vLookAt;
		else
		{
			m_vGoal.x = vPos.x + vForward.x;
			m_vGoal.y = vPos.y + vForward.y;
			m_vGoal.z = vPos.z + vForward.z;
		}
	}

	float fSpeedY = m_vVel.y;
	m_vVel.y = 0.0f;
	float fSpeed = m_vVel.Normalize();

	float fNewSpeedY, fDrop;
	if(!m_bGravity)
	{
		fDrop = 0.0f;
		fNewSpeedY = 0.0f;
	}
	else if(!IsOnGround())
		fDrop = ChangeSpeed(fTime, 1200.0f, fSpeedY, -99999.0f, &fNewSpeedY);
	else
	{
		fNewSpeedY = 0.0f;
		fDrop = 1.0f;
	}

	Direction vTo;
	DVector vDir;
	vTo.x = m_vGoal.x - vPos.x;
	vTo.y = 0.0f;
	vTo.z = m_vGoal.z - vPos.z;
	vTo.Normalize();
	TurnDirection(&vForward, &vTo, m_fTurnRate, fTime, &vDir);
	if(m_bTurnFirst == true && VEC_DOT(vTo, vForward) > 0.99f)
		m_bTurnFirst = false;

	float fGoalSpeed;
	if(m_bArrived != true && m_bTurnFirst != true)
		fGoalSpeed = m_fSpeed;
	else
		fGoalSpeed = 0.0f;

	float fNewSpeed;
	DVector vNew;
	float fDist = ChangeSpeed(fTime, m_fAccel, fSpeed, fGoalSpeed, &fNewSpeed);
	vNew.x = vDir.x * fDist + vPos.x;
	vNew.y = vDir.y * fDist + vPos.y;
	vNew.z = vDir.z * fDist + vPos.z;
	vNew.y -= fDrop;
	g_pServerDE->Physics()->MoveObject(m_pObject->m_hObject, &vNew, 0);

	m_vVel.x = vDir.x * fNewSpeed;
	m_vVel.y = vDir.y * fNewSpeed;
	m_vVel.z = vDir.z * fNewSpeed;
	m_vVel.y = fNewSpeedY;
	g_pServerDE->Physics()->SetVelocity(m_pObject->m_hObject, &g_vZero);

	rRot.Align(&vDir, &g_vUp);
	g_pServerDE->SetObjectRotation(m_pObject->m_hObject, &rRot);

	if(!m_bArrived)
	{
		if(m_GoalPlane.m_Normal.x * vPos.x + m_GoalPlane.m_Normal.y * vPos.y + m_GoalPlane.m_Normal.z * vPos.z
			+ m_GoalPlane.m_Dist > 0.0f)
			m_bArrived = true;
	}
}


bool BossWalker::IsArrived()
{
	return m_bArrived;
}


void BossWalker::SetGoal(DVector *pGoal)
{
	m_vGoal = *pGoal;
	m_bArrived = false;
	m_bLookAt = false;

	DVector vPos;
	Direction vForward, vDir;
	Rotation rRot;
	g_pServerDE->GetObjectPos(m_pObject->m_hObject, &vPos);
	g_pServerDE->GetObjectRotation(m_pObject->m_hObject, &rRot);
	rRot.GetForward(&vForward);
	if(vForward.y != 0.0f)
		vForward.NormalizeXZ();

	vDir.x = m_vGoal.x - vPos.x;
	vDir.z = m_vGoal.z - vPos.z;
	float fDist = vDir.x*vDir.x + vDir.z*vDir.z;
	if(fDist < 0.0001f)
	{
		m_bArrived = true;
		return;
	}
	vDir.y = 0.0f;
	fDist = (float)sqrt(fDist);
	float fScale = 1.0f / fDist;
	vDir.x *= fScale;
	vDir.z *= fScale;
	if(fDist < 1.0f)
	{
		m_bArrived = true;
		return;
	}

	float fAngle = (float)acos(VEC_DOT(vDir, vForward));
	float fLimit = fDist * m_fUnknown54 * (1.0f/256.0f);
	if(fLimit < m_fUnknown54)
		fLimit = m_fUnknown54;
	if(fAngle > fLimit)
		m_bTurnFirst = true;
	else
		m_bTurnFirst = false;

	m_GoalPlane.m_Normal = vDir;
	m_GoalPlane.m_Dist = -VEC_DOT(vDir, m_vGoal);
}


void BossWalker::LookAt(DVector *pPos)
{
	m_bLookAt = true;
	m_vLookAt = *pPos;
}


bool BossWalker::IsOnGround()
{
	CollisionInfo info;

	g_pServerDE->Physics()->GetStandingOn(m_pObject->m_hObject, &info);
	return info.m_hObject != 0;
}


void BossWalker::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageByte(hWrite, m_bTurnFirst);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vGoal);
	SaveFloat(hWrite, m_GoalPlane.m_Dist);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vVel);
	SaveFloat(hWrite, m_fTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bArrived);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLookAt);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vLookAt);
	g_pServerDE->WriteToMessageByte(hWrite, m_bGravity);
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fTurnRate);
	SaveFloat(hWrite, m_fUnknown54);
	SaveFloat(hWrite, m_fAccel);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUnknown5c);
}


void BossWalker::Load(HMESSAGEREAD hRead)
{
	m_bTurnFirst = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vGoal);
	m_GoalPlane.m_Dist = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vVel);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bArrived = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bLookAt = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vLookAt);
	m_bGravity = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTurnRate = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fUnknown54 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAccel = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bUnknown5c = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
