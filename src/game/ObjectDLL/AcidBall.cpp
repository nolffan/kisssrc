// AcidBall.cpp -- CAcidBall, the acid that CGasbag shoots.
//
// object.lto 0x10063500 to 0x10063e40.

#include <math.h>
#include "AcidBall.h"
#include "Gasbag.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Random.h"
#include "Sound.h"
#include "../Shared/MsgIds.h"

#define MAX_TOUCHES		2			// after this many touches, the ball goes away
#define MIN_SPEED		50.0f		// a slower ball goes away

BEGIN_CLASS(CAcidBall)
END_CLASS_DEFAULT_FLAGS(CAcidBall, CBaseProjectile, NULL, NULL, CF_HIDDEN)

char	*g_AcidHitSounds[] =				// 0x101340e0
{
	"sounds/monsters/gasbag/gasbagacidhit1.wav",
	"sounds/monsters/gasbag/gasbagacidhit2.wav",
	"sounds/monsters/gasbag/gasbagacidhit3.wav",
};

IMPLEMENT_CREATE(CAcidBall)


CAcidBall::CAcidBall(DBYTE nType) : CBaseProjectile(nType)
{
	m_fDamage = g_fAcidBallDamage;
	m_fSpeed = 450.0f;
	m_fLifeTime = 6.0f;
}


void CAcidBall::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseProjectile::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags = 0x1016000;
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename("models/creatures/acidball.abc");
		pCreate->SetSkinName("skins/creatures/gas_gibs.dtx");
		*pCreate->m_pFlags |= FLAG_VISIBLE;
	}
}


void CAcidBall::InitialUpdate(int nType)
{
	CBaseProjectile::InitialUpdate(nType);

	if(nType != 3)
	{
		m_nTouches = 0;
		m_bRemove = false;

		ObjectMessage msg(this);
		msg.WriteByte(0x14);
		msg.SetSFXMessage();
	}
}


// Does the damage. True: the ball hit an object that gets damage.
bool CAcidBall::HitObject(HOBJECT hObject)
{
	// The acid does no damage to the other monsters of this type.
	if(CGasbag::FromHandle(HOBJECT(hObject)))
		return true;

	DVector vVel, vPos;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	VEC_NORM(vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	DamageInfo damage(RandomSpread(m_fDamage, 0.5f), &vVel, &vPos, m_hObject, m_hOwner, 0, 8);

	CGasbag *pOwner = CGasbag::FromHandle(m_hOwner.m_hObject);
	if(pOwner)
	{
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(HOBJECT(hObject));
		if(pPlayer)
		{
			int nState = pPlayer->m_nState;
			pPlayer->Unknown20(&damage);

			// The owner must know if this hit killed the player.
			if(nState == PLAYERSTATE_ALIVE && (pPlayer->m_nState == PLAYERSTATE_DYING || pPlayer->m_nState == PLAYERSTATE_DEAD))
				pOwner->m_bKilledPlayer = true;
			else
				pOwner->m_bKilledPlayer = false;
			return true;
		}

		CBaseClass *pObject = CBaseClass::FromHandle(HOBJECT(hObject));
		if(pObject)
			pObject->Unknown20(&damage);
		return true;
	}

	CBaseClass *pObject = CBaseClass::FromHandle(HOBJECT(hObject));
	if(pObject)
	{
		pObject->Unknown20(&damage);
		return true;
	}
	return false;
}


void CAcidBall::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
		return;
	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
		return;
	if(info.m_hObject == m_hOwner)
		return;

	if((g_pServerDE->GetObjectFlags(info.m_hObject) & FLAG_SOLID) && HitObject(info.m_hObject) == true)
		m_bRemove = true;

	if(++m_nTouches > MAX_TOUCHES)
		m_bRemove = true;
	if(m_bRemove == true)
	{
		Remove(true);
		return;
	}

	DVector vVel;
	DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
	if(!(dwFlags & FLAG_GRAVITY))
	{
		SoundInfo sound;
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		sound.Play3D(g_AcidHitSounds[RandomInt(0, 2)], &vPos, 0, SOUNDRADIUS_LARGE, 0);
	}

	g_pServerDE->GetVelocity(m_hObject, &vVel);
	if(VEC_MAG(vVel) < MIN_SPEED)
	{
		dwFlags &= ~(FLAG_SOLID | FLAG_TOUCH_NOTIFY);
		g_pServerDE->SetObjectFlags(m_hObject, dwFlags);
		VEC_MULSCALAR(vVel, info.m_vStopVel, -1.0f);
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
		Remove(true);
		return;
	}

	// The ball goes back from the surface.
	DVector vNew = vVel;
	DVector vInto;
	float fDot = VEC_DOT(vVel, info.m_Plane.m_Normal);
	VEC_MULSCALAR(vInto, info.m_Plane.m_Normal, fDot);
	DVector vDouble;
	VEC_MULSCALAR(vDouble, vInto, 2.0f);
	VEC_SUB(vNew, vVel, vDouble);
	VEC_MULSCALAR(vVel, info.m_vStopVel, -1.0f);
	VEC_ADD(vNew, vNew, vVel);
	g_pPhysicsLT->SetVelocity(m_hObject, &vNew);
}


void CAcidBall::Remove(bool bEffect)
{
	if(bEffect == true)
	{
		HMESSAGEWRITE hMessage = g_pServerDE->StartMessage(0, MID_SFX);
		g_pServerDE->WriteToMessageObject(hMessage, 0);
		g_pServerDE->WriteToMessageByte(hMessage, 0x15);

		DVector vPos, vDir;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		g_pPhysicsLT->GetVelocity(m_hObject, &vDir);
		VEC_NORM(vDir);
		VEC_MULSCALAR(vDir, vDir, -1.0f);

		// The effect starts a small distance back on the path.
		DVector vBack;
		VEC_MULSCALAR(vBack, vDir, 2.0f);
		VEC_ADD(vPos, vPos, vBack);
		g_pServerDE->WriteToMessageCompPosition(hMessage, &vPos);
		g_pServerDE->WriteToMessageCompVector(hMessage, &vDir);
		g_pServerDE->EndMessage(hMessage);
	}

	g_pServerDE->RemoveObject(m_hObject);
}


void CAcidBall::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseProjectile::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageDWord(hWrite, m_nTouches);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRemove);
}


void CAcidBall::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseProjectile::LoadObject(hRead, dwParam);

	m_nTouches = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bRemove = g_pServerDE->ReadFromMessageByte(hRead);
}
