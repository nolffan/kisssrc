// BladeDisc.cpp -- CBladeDisc, which CBladeMaster throws. It turns to its target.
//
// object.lto 0x10077b90 to 0x100788f0.

#include <math.h>
#include "BladeDisc.h"
#include "BladeMaster.h"
#include "IndexFile.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Print.h"
#include "Random.h"
#include "SaveLoad.h"
#include "../Shared/MsgIds.h"

#define MODEL_BLADEDISC		"models/creatures/bladedisc.abc"
#define SKIN_BLADEDISC		"skins/creatures/bladedisc.dtx"

BEGIN_CLASS(CBladeDisc)
END_CLASS_DEFAULT_FLAGS(CBladeDisc, CBaseProjectile, NULL, NULL, CF_HIDDEN)

static char	*s_DiscSounds[] =						// 0x101355a0
{
	"sounds/monsters/blademaster/blade.wav",
	"sounds/monsters/blademaster/bladehit.wav"
};

IMPLEMENT_CREATE(CBladeDisc)


CBladeDisc::CBladeDisc(DBYTE nType) : CBaseProjectile(nType)
{
	m_fDamage = g_fBladeDiscDamage;
	m_fSpeed = g_fBladeDiscSpeed;
	m_fLastTime = 0.0f;
	m_bStopped = false;
	m_Unknown68 = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeDisc::PreCreate   [0x10077d70]
// ----------------------------------------------------------------------- //

void CBladeDisc::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseProjectile::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename(MODEL_BLADEDISC);
		pCreate->SetSkinName(SKIN_BLADEDISC);
		*pCreate->m_pFlags = 0x1014001;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeDisc::InitialUpdate   [0x10077e30]
// ----------------------------------------------------------------------- //

void CBladeDisc::InitialUpdate(int nType)
{
	CBaseProjectile::InitialUpdate(nType);

	if(nType != 3)
	{
		DVector vMin, vMax;
		VEC_SET(vMin, -4.0f, -4.0f, -4.0f);
		VEC_SET(vMax, 4.0f, 4.0f, 4.0f);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
		m_Sound.PlayLoop(s_DiscSounds[0], m_hObject, 0, SOUNDRADIUS_MEDIUM);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeDisc::Update   [0x10077ed0]
//	PURPOSE:	Turns to the target.
// ----------------------------------------------------------------------- //

void CBladeDisc::Update()
{
	float fTime = g_pServerDE->GetTime();
	if(fTime >= m_fEndTime)
	{
		Remove(true);
		return;
	}

	if(m_hTarget && !m_bStopped)
	{
		DVector vTarget, vPos, vDir, vVel;
		float fDelta = fTime - m_fLastTime;
		m_fLastTime = fTime;

		g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		VEC_SUB(vTarget, vTarget, vPos);
		VEC_COPY(vDir, vTarget);
		VEC_NORM(vDir);

		g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
		VEC_NORM(vVel);
		TurnToTarget(&vVel, &vDir, &m_vUp, g_fBladeDiscTurnRate, fDelta);
		VEC_MULSCALAR(vVel, vVel, m_fSpeed);
		g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeDisc::TouchNotify   [0x10078090]
// ----------------------------------------------------------------------- //

void CBladeDisc::TouchNotify(ObjectRef hObject, float fForce)
{
	if(m_bStopped == true)
		return;

	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
	{
		DebugPrintf("CBladeDisc::TouchNotify: NULL object");
		return;
	}
	if(info.m_hObject == m_hOwner)
		return;

	DVector vVel, vPos;
	DDWORD dwFlags = g_pServerDE->GetObjectFlags(info.m_hObject);
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	VEC_NORM(vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	if(dwFlags & FLAG_SOLID)
	{
		DamageInfo damage(RandomSpread(m_fDamage, 0.5f, 1.5f), vVel, vPos, m_hObject, m_hOwner, 0, 0x10);
		CBladeMaster *pOwner = CBladeMaster::FromHandle(m_hOwner.m_hObject);
		if(pOwner)
		{
			CPlayerObj *pPlayer = CPlayerObj::Get(info.m_hObject);
			if(pPlayer)
			{
				DVector vPush;
				pOwner->DamagePlayer(pPlayer, &damage);
				VEC_MULSCALAR(vPush, vVel, 50.0f);
				pPlayer->AddVelocity(&vPush);
			}
			else
			{
				CBaseClass *pObject = CBaseClass::Get(info.m_hObject);
				if(pObject)
					pObject->Unknown20(&damage);
			}
		}
		else
		{
			CBaseClass *pObject = CBaseClass::Get(info.m_hObject);
			if(pObject)
				pObject->Unknown20(&damage);
		}

		ObjectMessage msg(0);
		msg.WriteObject(m_hObject);
		msg.WriteByte(0x22);
		msg.WriteByte(g_pSpriteIndices->Find("sprites/beams/bladetrail.spr"));
		msg.WriteCompPos(vPos);
		msg.WriteCompVector(vVel);
		msg.SendToAll(MID_SFX);
		Remove(true);
		m_Sound.Stop();
		SoundInfo sound;
		sound.Play3D(s_DiscSounds[1], &vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
	else if(info.m_hObject == g_pServerDE->GetWorldObject())
	{
		// It stays in the wall for a short time.
		g_pServerDE->Physics()->SetVelocity(m_hObject, &g_vZero);
		g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
		g_pServerDE->SetObjectFlags(m_hObject, g_pServerDE->GetObjectFlags(m_hObject) & ~FLAG_TOUCH_NOTIFY);
		m_fEndTime = g_pServerDE->GetTime() + 2.9f;
		g_pServerDE->SetNextUpdate(m_hObject, 3.0f);
		m_bStopped = true;

		ObjectMessage msg(0);
		msg.WriteObject(m_hObject);
		msg.WriteByte(0x21);
		msg.WriteCompPos(vPos);
		msg.SendToAll(MID_SFX);
		m_Sound.Stop();
		SoundInfo sound;
		sound.Play3D(s_DiscSounds[1], &vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeDisc::Launch   [0x10078550]
// ----------------------------------------------------------------------- //

void CBladeDisc::Launch(DVector *pDir)
{
	DVector vVel, vSide;

	if(pDir->y > 0.99f)
	{
		VEC_SET(vSide, 1.0f, 0.0f, 0.0f);
	}
	else
	{
		VEC_SET(vSide, pDir->z, 0.0f, -pDir->x);
	}
	VEC_NORM(vSide);
	VEC_CROSS(m_vUp, vSide, *pDir);
	VEC_NORM(m_vUp);

	VEC_MULSCALAR(vVel, *pDir, m_fSpeed);
	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);

	ObjectMessage msg(this);
	msg.WriteByte(0x20);
	msg.SetSFXMessage();
}


void CBladeDisc::Remove(bool bEffect)		// 0x100786b0
{
	m_Sound.Stop();
	g_pServerDE->RemoveObject(m_hObject);
}


void CBladeDisc::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x100786e0
{
	CBaseProjectile::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown68);
	SaveFloat(hWrite, m_fLastTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStopped);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vUp);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTarget);
	m_Sound.Save(hWrite);
}


void CBladeDisc::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x10078760
{
	CBaseProjectile::LoadObject(hRead, dwParam);
	LoadBool(hRead, &m_Unknown68);
	m_fLastTime = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bStopped);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vUp);
	LoadRef(hRead, &m_hTarget);
	m_Sound.Load(hRead);
}
