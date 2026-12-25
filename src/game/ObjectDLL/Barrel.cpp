// Barrel.cpp -- CBarrel, a barrel that explodes.
//
// object.lto 0x1003a440 to 0x1003b0b0.

#include "Barrel.h"
#include "BossCommon.h"
#include "CacheList.h"
#include "Damage.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PropReader.h"
#include "Random.h"
#include "SaveLoad.h"
#include "SphereList.h"
#include "StrCopy.h"
#include "Trace.h"
#include "VecMath.h"


BEGIN_CLASS(CBarrel)
	ADD_STRINGPROP_FLAG(skin_name, "skins\\decos\\barrel_w.dtx", 0)
	ADD_BOOLPROP_FLAG(one_hitpoint, 0, 0)
END_CLASS_DEFAULT_FLAGS(CBarrel, CBaseClass, NULL, NULL, 0)


#define MAX_BARREL_FRAME_TIME	0.2f
#define BARREL_RADIUS			256.0f
#define BARREL_DAMAGE			120.0f
#define USERFLAG2_CANUSE		0x80000000		// name ours

DBOOL	FilterWorld(HOBJECT hObject, void *pUserData);			// 0x10102770: the world and the solid world models


IMPLEMENT_GAMECLASS(CBarrel)		// 0x1003a4b0


CBarrel::CBarrel() : CBaseClass(OT_MODEL), m_bExploding(false), m_fTime(0.0f)
{
	m_fHealth = 16.0f;
}


CBarrel::~CBarrel()
{
}


void CBarrel::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		*pCreate->m_pFlags |= FLAG_VISIBLE | FLAG_SOLID | FLAG_GRAVITY | FLAG_BOXPHYSICS | FLAG_NOLIGHT;

		PropReader prop;
		FixedString<256> skin;
		prop.GetString256(skin, "skin_name");
		pCreate->SetSkinName(skin);

		bool bOneHit;
		prop.GetByte((DBYTE*)&bOneHit, "one_hitpoint");
		if(bOneHit == true)
			m_fHealth = 0.00001f;

		pCreate->SetFilename("models\\decos\\barrel.abc");
	}

	g_CacheList.Add(FT_SPRITE, "sprites/beams/explosion.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/particles/flame1.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/beams/smoketrail.spr");
	g_CacheList.Add(FT_SOUND, "sounds/explosions/explosion1.wav");
}


void CBarrel::InitialUpdate(int nType)
{
	DVector vMin, vMax;
	VEC_SET(vMin, -15.0f, -22.0f, -15.0f);
	VEC_SET(vMax, 15.0f, 22.0f, 15.0f);
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 1);

	g_pPhysicsLT->SetClipToFlags(m_hObject, 0x6003);
	g_pPhysicsLT->SetClipFlags(m_hObject, 0x42);
	m_bActive = true;
	SetNextUpdate(10.0f);

	HOBJECT hObject = m_hObject;
	DDWORD dwFlags = GetUserFlags2(hObject);
	if(Unknown23())
		SetUserFlags2(hObject, dwFlags | USERFLAG2_CANUSE);
	else
		SetUserFlags2(hObject, dwFlags & ~USERFLAG2_CANUSE);
}


void CBarrel::Update()
{
	if(m_bActive == true)
	{
		if(!m_bExploding)
		{
			g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
			m_bActive = false;
			return;
		}
	}
	else if(!m_bExploding)
		return;

	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > MAX_BARREL_FRAME_TIME)
		fTime = MAX_BARREL_FRAME_TIME;
	m_fTime += fTime;
	if(m_fTime >= m_fDelay)
		Explode();

	SetNextUpdate(0.001f);
}


void CBarrel::Unknown20(DamageInfo *pDamage)
{
	if(m_bExploding == true)
		return;

	m_fHealth -= pDamage->m_fDamage;
	Push(&pDamage->m_vDir, pDamage->m_fDamage);

	if(m_fHealth <= 0.0f)
		StartExplosion();
	else
	{
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
		m_bActive = true;
		SetNextUpdate(10.0f);
	}
}


void CBarrel::Push(DVector *pDir, float fDamage)
{
	DVector vVel;
	g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
	float fSpeed = VectorLength(vVel);

	float fForce = fDamage + 400.0f;
	if(fForce < 400.0f)
		fForce = 400.0f;
	else if(fForce > 1000.0f)
		fForce = 1000.0f;

	DVector vForce;
	VEC_MULSCALAR(vForce, *pDir, fForce);

	float fMaxSpeed = fSpeed > 1000.0f ? fSpeed : 1000.0f;
	VEC_ADD(vVel, vVel, vForce);

	float fNewSpeed = NormalizeVector(vVel);
	if(fNewSpeed > fMaxSpeed)
		fNewSpeed = fMaxSpeed;
	VEC_MULSCALAR(vVel, vVel, fNewSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
}


void CBarrel::StartExplosion()
{
	if(m_bExploding != true)
	{
		m_bExploding = true;
		m_fTime = 0.0f;
		m_fDelay = RandomOffset(0.2f, -0.4f);
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_ACTIVE);
		SetNextUpdate(0.001f);
	}
}


void CBarrel::Explode()
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	SphereList list(&vPos, BARREL_RADIUS);
	HOBJECT hObject = 0;
	ObjectLink *pLink;
	while((pLink = list.GetNext()) != 0)
	{
		hObject = pLink->m_hObject;
		DVector vObject;
		g_pServerDE->GetObjectPos(hObject, &vObject);

		TraceInfo trace;
		TraceLine(vPos, vObject, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY, FilterWorld, m_hObject, 3, &trace);
		if(trace.m_fFraction < 1.0f)
			continue;

		Direction vDir;
		VEC_SUB(vDir, vObject, vPos);
		float fDamage = (1.0f - vDir.Normalize() * (1.0f / BARREL_RADIUS)) * BARREL_DAMAGE;
		if(fDamage < 1.0f)
			fDamage = 1.0f;
		else if(fDamage > BARREL_DAMAGE)
			fDamage = BARREL_DAMAGE;

		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(!pObject)
			continue;
		if(!pObject->Unknown22())
			continue;

		DamageInfo damage(fDamage, vDir, vObject, m_hObject, m_hObject, 0x20, 1);
		pObject->Unknown20(&damage);
	}

	g_pServerDE->RemoveObject(m_hObject);
	AddExplosion(&vPos);
	g_pPhysicsLT->SetClipFlags(m_hObject, 0);
}


void CBarrel::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bExploding);
	SaveFloat(hWrite, m_fHealth);
	SaveFloat(hWrite, m_fDelay);
	g_pServerDE->WriteToMessageByte(hWrite, m_bActive);
	SaveFloat(hWrite, m_fTime);
}


void CBarrel::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_bExploding = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDelay = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bActive = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
}
