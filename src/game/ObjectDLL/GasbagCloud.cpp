// GasbagCloud.cpp -- the gas of CGasbag.
//
// object.lto 0x10086e50 to 0x10087b80.

#include <math.h>
#include "Gasbag.h"
#include "GasbagCloud.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "SaveLoad.h"

BEGIN_CLASS(CGasbagCloud)
END_CLASS_DEFAULT(CGasbagCloud, CBaseClass, NULL, NULL)

BEGIN_CLASS(CGasbagContainer)
END_CLASS_DEFAULT(CGasbagContainer, CBaseClass, NULL, NULL)

IMPLEMENT_CREATE(CGasbagCloud)


CGasbagCloud::CGasbagCloud(DBYTE nType) : CBaseClass(nType)
{
	m_fNextDamage = 0.0f;
	m_bFade = false;
	m_bFadeStart = true;
}


CGasbagCloud::~CGasbagCloud()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbagCloud::PreCreate   [0x100870c0]
// ----------------------------------------------------------------------- //

void CGasbagCloud::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType != 3)
	{
		pCreate->SetFilename("sprites/particles/acidball.spr");
		float fScale = Random(0.2f, 0.25f);

		DVector vScale, vMin, vMax;
		VEC_SET(vScale, fScale, fScale, fScale);
		VEC_SET(vMin, -8.0f, -8.0f, -8.0f);
		VEC_SET(vMax, 8.0f, 8.0f, 8.0f);
		g_pServerDE->SetObjectDims(m_hObject, &vMin, &vMax);

		*pCreate->m_pScale = vScale;
		*pCreate->m_pFlags = 0x10001;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbagCloud::InitialUpdate   [0x100871b0]
// ----------------------------------------------------------------------- //

void CGasbagCloud::InitialUpdate(int nType)
{
	if(nType != 3)
	{
		g_pServerDE->SetForceIgnoreLimit(m_hObject, 0.0f);
		g_pServerDE->SetNextUpdate(m_hObject, 0.05f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbagCloud::Update   [0x100871f0]
//
//	PURPOSE:	The cloud becomes slower and larger. Then it goes away in 3 seconds.
// ----------------------------------------------------------------------- //

void CGasbagCloud::Update()
{
	DVector vVel, vScale, vMin, vMax;
	float fTime = g_pServerDE->GetTime();

	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	VEC_MULSCALAR(vVel, vVel, 0.75f);
	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);

	g_pServerDE->GetObjectScale(m_hObject, &vScale);
	VEC_MULSCALAR(vScale, vScale, 1.05f);
	g_pServerDE->ScaleObject(m_hObject, &vScale);

	g_pPhysicsLT->GetObjectDims(m_hObject, &vMin, &vMax);
	VEC_MULSCALAR(vMin, vMin, 1.05f);
	VEC_MULSCALAR(vMax, vMax, 1.05f);
	g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	g_pServerDE->SetNextUpdate(m_hObject, 0.05f);

	if(!m_bFade && VEC_MAG(vVel) < 5.0f)
	{
		m_bFade = true;
		m_bFadeStart = true;
	}

	if(m_bFade == true)
	{
		if(m_bFadeStart == true)
		{
			m_bFadeStart = false;
			m_fFadeStart = fTime;
		}

		fTime -= m_fFadeStart;
		if(fTime < 3.0f)
			g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 1.0f - fTime * (1.0f/3.0f));
		else
			g_pServerDE->RemoveObject(m_hObject);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbagCloud::TouchNotify   [0x10087400]
// ----------------------------------------------------------------------- //

void CGasbagCloud::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);
	if(!info.m_hObject || info.m_hObject == m_hOwner)
		return;

	float fTime = g_pServerDE->GetTime();
	if(fTime < m_fNextDamage)
		return;

	CPlayerObj *pPlayer = CPlayerObj::Get(info.m_hObject);
	if(!pPlayer)
		return;

	DVector vPos;
	float fDamage = RandomSpread(g_fGasbagCloudDamage, 0.5f);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	DamageInfo damage(fDamage, g_vZero, vPos, m_hObject, m_hOwner, 0, 8);

	CGasbag *pOwner = CGasbag::FromHandle(m_hOwner.m_hObject);
	if(pOwner)
		pOwner->DamageObject(info.m_hObject, &damage);
	else
		pPlayer->Unknown20(&damage);
	m_fNextDamage = fTime + 1.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbagCloud::CreateAt   [0x100875c0]
//
//	PURPOSE:	Makes a cloud that goes away from the position.
// ----------------------------------------------------------------------- //

CGasbagCloud* CGasbagCloud::CreateAt(DVector *pPos, HOBJECT hOwner)
{
	ObjectCreate create;
	CGasbagCloud *pCloud = CGasbagCloud::Create(&create);

	if(pCloud)
	{
		DVector vPos, vDir, vVel;

		vPos.x = Random(0.0f, 10.0f) + pPos->x - 5.0f;
		vPos.y = Random(0.0f, 10.0f) + pPos->y - 5.0f;
		vPos.z = Random(0.0f, 10.0f) + pPos->z - 5.0f;
		VEC_SUB(vDir, vPos, *pPos);
		VEC_NORM(vDir);
		vVel.x = Random(75.0f, 150.0f) * vDir.x;
		vVel.y = Random(75.0f, 150.0f) * vDir.y;
		vVel.z = Random(75.0f, 150.0f) * vDir.z;
		g_pServerDE->SetObjectPos(pCloud->m_hObject, &vPos);
		g_pServerDE->Physics()->SetVelocity(pCloud->m_hObject, &vVel);
		pCloud->m_hOwner.Set(hOwner);
	}
	return pCloud;
}


void CGasbagCloud::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fNextDamage);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFade);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFadeStart);
	SaveFloat(hWrite, m_fFadeStart);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner);
}


void CGasbagCloud::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_fNextDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bFade);
	LoadBool(hRead, &m_bFadeStart);
	m_fFadeStart = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadRef(hRead, &m_hOwner);
}


CGasbagContainer::CGasbagContainer() : CBaseClass(OT_NORMAL)
{
	m_fNextDamage = 0.0f;
}


CGasbagContainer::~CGasbagContainer()
{
}


void CGasbagContainer::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags = 0x210000;
	}
}


void CGasbagContainer::InitialUpdate(int nType)
{
	if(nType != 3)
	{
		DVector vMin, vMax;
		VEC_SET(vMin, -32.0f, -32.0f, -32.0f);
		VEC_SET(vMax, 32.0f, 32.0f, 32.0f);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		g_pServerDE->SetNextUpdate(m_hObject, 3.0f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbagContainer::TouchNotify   [0x10087940]
// ----------------------------------------------------------------------- //

void CGasbagContainer::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);
	if(!info.m_hObject || info.m_hObject == m_hOwner)
		return;

	float fTime = g_pServerDE->GetTime();
	if(fTime < m_fNextDamage)
		return;

	CPlayerObj *pPlayer = CPlayerObj::Get(info.m_hObject);
	if(!pPlayer)
		return;

	DVector vPos;
	float fDamage = RandomSpread(2.0f, 0.5f);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	DamageInfo damage(fDamage, g_vZero, vPos, m_hObject, m_hOwner, 0, 8);

	CGasbag *pOwner = CGasbag::Get(m_hOwner);
	if(pOwner)
		pOwner->DamageObject(info.m_hObject, &damage);
	else
		pPlayer->Unknown20(&damage);
	m_fNextDamage = fTime + 1.0f;
}


void CGasbagContainer::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fNextDamage);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner);
}


void CGasbagContainer::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_fNextDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hOwner);
}
