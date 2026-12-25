// BrainShot.cpp -- CBrainShot, a projectile of the Nightmare Child that follows its target.
//
// object.lto 0x10008bf0 to 0x10009770. The names are ours, but for the name of the class.

#include "BrainShot.h"
#include "BossCommon.h"
#include "NightmareFetus.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "Random.h"


BEGIN_CLASS(CBrainShot)
END_CLASS_DEFAULT_FLAGS(CBrainShot, CBaseClass, NULL, NULL, CF_HIDDEN)


CBrainShot* CBrainShot::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CBrainShot");
	return (CBrainShot*)g_pServerDE->CreateObject(hClass, pStruct);
}


CBrainShot::CBrainShot()
{
	m_fSpeed = 1000.0f;
	m_fDamage = 25.0f;
	m_fLastTime = g_pServerDE->GetTime();
	m_hTarget.Clear();
	m_hOwner.Clear();
	m_fTurnRate = MATH_HALFPI;
}


CBrainShot::~CBrainShot()
{
}


CBrainShot* CBrainShot::Spawn(HOBJECT hOwner, HOBJECT hUnknown58, HOBJECT hTarget, DVector *pPos,
	float fSpeed, float fDamage, float fTurnRate, char *pSprite, bool bLead)
{
	ObjectCreate create;

	*create.m_pPos = *pPos;

	CBrainShot *pShot = Create(&create);
	if(!pShot)
		return 0;

	DVector vSpin;
	vSpin.x = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	vSpin.y = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	vSpin.z = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	AddSpriteTrail(pShot, &vSpin, pSprite, 0.75f);

	pShot->m_hTarget.Set(hTarget);
	pShot->m_fSpeed = fSpeed;
	pShot->m_fDamage = fDamage;
	pShot->m_hOwner.Set(hOwner);
	pShot->m_hUnknown58 = hUnknown58;
	pShot->m_fTurnRate = fTurnRate;
	pShot->m_pSprite = pSprite;
	pShot->m_bLead = bLead;

	DVector vTarget;
	g_pServerDE->GetObjectPos(hTarget, &vTarget);
	if(bLead == true)
	{
		DVector vTargetVel, vMove;
		g_pServerDE->GetVelocity(hTarget, &vTargetVel);
		float fTime = VEC_DIST(*pPos, vTarget) / fSpeed;
		VEC_MULSCALAR(vMove, vTargetVel, fTime);
		VEC_ADD(vTarget, vMove, vTarget);
	}

	DVector vVel;
	VEC_SUB(vVel, vTarget, *pPos);
	VEC_NORM(vVel);
	VEC_MULSCALAR(vVel, vVel, fSpeed);
	g_pServerDE->Physics()->SetVelocity(pShot->m_hObject, &vVel);

	SoundInfo sound;
	sound.Play3D("sounds/monsters/nightmare/attackshoot.wav", pPos, 2, 1, 0);
	pShot->StartSound();
	return pShot;
}


void CBrainShot::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 3)
		return;

	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = FLAG_SOLID | FLAG_TOUCH_NOTIFY | FLAG_FORCECLIENTUPDATE;
}


void CBrainShot::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
	m_fEndTime = g_pServerDE->GetTime() + 6.0f;

	DVector vSpin;
	vSpin.x = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	vSpin.y = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	vSpin.z = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	AddSpriteTrail(this, &vSpin, "sprites/beams/bladetrail.spr", 0.5f);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CBrainShot::Update()
{
	float fTime = g_pServerDE->GetTime();
	float fDelta = fTime - m_fLastTime;
	m_fLastTime = fTime;

	if(fTime > m_fEndTime || !m_hTarget.m_hObject)
	{
		Destroy();
		return;
	}

	DVector vVel, vPos, vTarget, vTo, vNew;

	g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
	float fSpeed = VEC_MAG(vVel);
	float fInv = 1.0f / fSpeed;
	vVel.x *= fInv;
	vVel.y *= fInv;
	vVel.z *= fInv;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
	if(m_bLead == true)
	{
		DVector vTargetVel, vMove;
		g_pServerDE->GetVelocity(m_hTarget, &vTargetVel);
		float fMoveTime = VEC_DIST(vPos, vTarget) / fSpeed;
		VEC_MULSCALAR(vMove, vTargetVel, fMoveTime);
		VEC_ADD(vTarget, vMove, vTarget);
	}

	VEC_SUB(vTo, vTarget, vPos);
	VEC_NORM(vTo);
	TurnDirection(&vVel, &vTo, m_fTurnRate, fDelta, &vNew);
	VEC_MULSCALAR(vNew, vNew, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vNew);
	g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
}


void CBrainShot::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;

	g_pServerDE->GetLastCollision(&info);

	if(info.m_hObject && (info.m_Plane.m_Normal.x != 0.0f || info.m_Plane.m_Normal.y != 0.0f || info.m_Plane.m_Normal.z != 0.0f))
	{
		if(!m_hUnknown58)
		{
			CNightmareFetus *pFetus = CNightmareFetus::FromHandle(m_hOwner.m_hObject);
			if(pFetus && pFetus->IsPart(info.m_hObject))
			{
				g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
				return;
			}
		}

		if(info.m_hObject == m_hOwner.m_hObject)
		{
			g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
			return;
		}

		DDWORD dwFlags = GetFlags(info.m_hObject);
		if(info.m_hObject != g_pServerDE->GetWorldObject())
		{
			if(!(dwFlags & FLAG_SOLID))
				return;

			HOBJECT hHit = info.m_hObject;
			CBaseClass *pObject = CBaseClass::FromHandle(hHit);
			if(!pObject)
				return;

			DVector vDir, vPos;
			g_pServerDE->GetVelocity(m_hObject, &vDir);
			VEC_NORM(vDir);
			g_pServerDE->GetObjectPos(m_hObject, &vPos);

			DamageInfo damage(Random(m_fDamage * 0.5f, m_fDamage), vDir, vPos, m_hObject, m_hOwner, 0, 1);
			pObject->Unknown20(&damage);

			hHit = info.m_hObject;
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(hHit);
			if(pPlayer)
			{
				VEC_MULSCALAR(vDir, vDir, 0.5f);
				pPlayer->AddVelocity(&vDir);
			}
		}
		Destroy();
	}
}


void CBrainShot::Destroy()
{
	DVector vPos;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	AddBurst(&vPos, m_pSprite, 2.0f, 1);
	if(m_hOwner.m_hObject && !m_hUnknown58)
	{
		CNightmareFetus *pFetus = CNightmareFetus::FromHandle(m_hOwner.m_hObject);
		if(pFetus)
			pFetus->OnShotRemoved();
	}
	m_Sound.Stop();

	SoundInfo sound;
	sound.Play3D("sounds/monsters/nightmare/attackhit.wav", &vPos, 2, 1, 0);
	g_pServerDE->RemoveObject(m_hObject);
}


void CBrainShot::StartSound()
{
	m_Sound.PlayLoop("sounds/monsters/nightmare/shotloop.wav", m_hObject, 0, 1);
}
