// CannonBall.cpp -- CCannonBall, which CBallBuster shoots.
//
// object.lto 0x1007c540 to 0x1007cf00.

#include <math.h>
#include "BallBuster.h"
#include "CannonBall.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "VectorNorm.h"

#define MAX_HITS	2		// after this many hits, the ball does no damage

BEGIN_CLASS(CCannonBall)
END_CLASS_DEFAULT(CCannonBall, CBaseProjectile, NULL, NULL)


IMPLEMENT_CREATE(CCannonBall)


CCannonBall::CCannonBall(DBYTE nType) : CBaseProjectile(nType)
{
	m_fDamage = g_fCannonBallDamage;
	m_fFadeStart = 0.0f;
	m_fStartTime = 0.0f;
	m_bStopped = false;
	m_nHits = 0;
	m_bFirstUpdate = true;
	m_fAlpha = 1.0f;
	m_fSpeed = 1750.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCannonBall::PreCreate   [0x1007c680]
// ----------------------------------------------------------------------- //

void CCannonBall::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseProjectile::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename("Models/Creatures/CannonBall.abc");
		pCreate->SetSkinName("Skins/Creatures/CannonBall.dtx");
		*pCreate->m_pFlags = 0x1016001;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCannonBall::InitialUpdate   [0x1007c740]
// ----------------------------------------------------------------------- //

void CCannonBall::InitialUpdate(int nType)
{
	CBaseProjectile::InitialUpdate(nType);

	if(nType != 3)
	{
		ObjectMessage msg(this);
		msg.WriteByte(4);
		msg.WriteByte(1);
		msg.SetSFXMessage();
		m_fStartTime = g_pServerDE->GetTime();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCannonBall::Update   [0x1007c7d0]
// ----------------------------------------------------------------------- //

void CCannonBall::Update()
{
	float fTime = g_pServerDE->GetTime();
	if(m_bFirstUpdate == true)
	{
		m_fFadeStart = fTime;
		m_bFirstUpdate = false;
	}

	fTime -= m_fFadeStart;
	m_fAlpha = 1.0f - fTime * (1.0f/3.0f);
	if(fTime >= 3.0f)
	{
		Remove(true);
		return;
	}

	g_pServerDE->SetObjectColor(m_hObject, 0.0f, 0.0f, 0.0f, m_fAlpha);
	g_pServerDE->SetNextUpdate(m_hObject, 0.05f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCannonBall::HitObject   [0x1007c850]
// ----------------------------------------------------------------------- //

void CCannonBall::HitObject(HOBJECT hObject)
{
	HOBJECT hTemp = hObject;
	if(CBallBuster::FromHandle(hTemp))
		return;

	DVector vVel, vDir, vPos;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	float fSpeed = VEC_MAG(vVel);
	float fScale = 1.0f / fSpeed;
	VEC_MULSCALAR(vDir, vVel, fScale);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	float fDamage = fSpeed / m_fSpeed * m_fDamage;
	if(fDamage < 1.0f)
		fDamage = 0.0f;
	DamageInfo damage(fDamage, vDir, vPos, m_hObject, m_hOwner, 0, 1);

	CPlayerObj *pPlayer;
	CBallBuster *pOwner = CBallBuster::FromHandle(m_hOwner.m_hObject);
	if(pOwner)
	{
		pOwner->DamageObject(hObject, &damage);
		hTemp = hObject;
		pPlayer = CPlayerObj::FromHandle(hTemp);
	}
	else
	{
		hTemp = hObject;
		CBaseClass *pObject = CBaseClass::FromHandle(hTemp);
		if(!pObject)
			return;
		pObject->Unknown20(&damage);
		hTemp = hObject;
		pPlayer = CPlayerObj::FromHandle(hTemp);
	}

	if(pPlayer)
	{
		VEC_SET(vVel, vVel.x * 0.5f, 100.0f, vVel.z * 0.5f);
		pPlayer->AddVelocity(&vVel);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCannonBall::TouchNotify   [0x1007ca60]
// ----------------------------------------------------------------------- //

void CCannonBall::TouchNotify(ObjectRef hObject, float fForce)
{
	if(m_bStopped == true)
		return;

	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);
	if(!info.m_hObject)
		return;
	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
		return;
	if(info.m_hObject == m_hOwner)
		return;

	DVector vPos;
	if(g_pServerDE->GetObjectFlags(info.m_hObject) & FLAG_SOLID)
	{
		if(m_nHits < MAX_HITS)
			HitObject(info.m_hObject);
	}
	else if(m_nHits < MAX_HITS)
	{
		SoundInfo sound;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		sound.Play3D("sounds/monsters/ballbuster/ballhit2.wav", &vPos, 0, 1, 0);
		m_nHits++;
	}

	DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
	if(!(dwFlags & FLAG_GRAVITY))
	{
		SoundInfo sound;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		sound.Play3D("sounds/monsters/ballbuster/ballhit1.wav", &vPos, 0, 2, 0);
	}
	dwFlags |= FLAG_GRAVITY;
	g_pServerDE->SetObjectFlags(m_hObject, dwFlags);

	DVector vVel;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	float fTime = g_pServerDE->GetTime();
	float fSpeed = VEC_MAG(vVel);
	if(fSpeed < 50.0f || (fSpeed < 500.0f && fTime - m_fStartTime > 6.0f))
	{
		m_bStopped = true;
		g_pServerDE->SetObjectFlags(m_hObject, dwFlags & ~(FLAG_TOUCH_NOTIFY | FLAG_SOLID));
		VEC_MULSCALAR(vVel, info.m_vStopVel, -1.0f);
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
		g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
		return;
	}

	Normalize(&vVel);
	float fDot = VEC_DOT(vVel, info.m_Plane.m_Normal);
	DVector vBounce, vNew;
	VEC_MULSCALAR(vBounce, info.m_Plane.m_Normal, fDot);
	VEC_ADD(vBounce, vBounce, vBounce);
	VEC_SUB(vNew, vVel, vBounce);
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	fSpeed *= 0.45f;
	VEC_MULSCALAR(vNew, vNew, fSpeed);
	g_pPhysicsLT->SetVelocity(m_hObject, &vNew);
}


void CCannonBall::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseProjectile::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFirstUpdate);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStopped);
	SaveFloat(hWrite, m_fAlpha);
	SaveFloat(hWrite, m_fFadeStart);
	SaveFloat(hWrite, m_fStartTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown78);
}


void CCannonBall::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseProjectile::LoadObject(hRead, dwParam);
	LoadBool(hRead, &m_bFirstUpdate);
	LoadBool(hRead, &m_bStopped);
	m_fAlpha = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fFadeStart = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fStartTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown78 = g_pServerDE->ReadFromMessageByte(hRead);
}
