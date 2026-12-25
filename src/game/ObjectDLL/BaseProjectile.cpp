// BaseProjectile.cpp -- CBaseProjectile, the base of what the monsters throw.
//
// object.lto 0x10077390 to 0x10077b10.

#include <math.h>
#include "BaseProjectile.h"
#include "Damage.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "Print.h"
#include "SaveLoad.h"

BEGIN_CLASS(CBaseProjectile)
END_CLASS_DEFAULT(CBaseProjectile, CBaseClass, NULL, NULL)


CBaseProjectile::CBaseProjectile(DBYTE nType) : CBaseClass(nType)
{
	m_fDamage = 10.0f;
	m_fSpeed = 50.0f;
	m_fLifeTime = 6.0f;
	m_hOwner.Clear();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseProjectile::PreCreate   [0x100775a0]
// ----------------------------------------------------------------------- //

void CBaseProjectile::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType != 3)
	{
		pCreate->SetFilename("Models/Creatures/CannonBall.abc");
		pCreate->SetSkinName("Skins/Creatures/BallBuster.dtx");
		*pCreate->m_pFlags = 0x16009;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseProjectile::InitialUpdate   [0x10077650]
// ----------------------------------------------------------------------- //

void CBaseProjectile::InitialUpdate(int nType)
{
	if(nType != 3)
	{
		g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
		m_fEndTime = g_pServerDE->GetTime() + 6.0f;
		g_pServerDE->SetNextUpdate(m_hObject, m_fLifeTime);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseProjectile::TouchNotify   [0x100776a0]
// ----------------------------------------------------------------------- //

void CBaseProjectile::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
	{
		DebugPrintf("CBaseProjectile::TouchNotify: NULL object");
		return;
	}
	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
	{
		DebugPrintf("CBaseProjectile::TouchNotify: invalid plane");
		return;
	}
	if(info.m_hObject == m_hOwner)
		return;

	if(g_pServerDE->GetObjectFlags(info.m_hObject) & FLAG_SOLID)
	{
		HOBJECT hTouched = info.m_hObject;
		CBaseClass *pObject = CBaseClass::FromHandle(hTouched);
		if(pObject)
		{
			DVector vVel, vPos;
			g_pServerDE->GetVelocity(m_hObject, &vVel);
			VEC_NORM(vVel);
			g_pServerDE->GetObjectPos(m_hObject, &vPos);

			DamageInfo damage(m_fDamage, vVel, vPos, m_hObject, m_hOwner, 0, 1);
			pObject->Unknown20(&damage);

			hTouched = info.m_hObject;
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(hTouched);
			if(pPlayer)
			{
				DebugPrintf("Changing player velocity");
				VEC_MULSCALAR(vVel, vVel, 0.5f);
				pPlayer->AddVelocity(&vVel);
			}
		}
	}

	SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_GRAVITY);

	DVector vVel;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	if(VEC_MAG(vVel) < 50.0f)
	{
		VEC_INIT(vVel);
	}
	else
	{
		float fDot = VEC_DOT(vVel, info.m_Plane.m_Normal) * 0.3f;
		if(fDot <= -100.0f)
		{
			DVector vBounce;
			VEC_MULSCALAR(vBounce, info.m_Plane.m_Normal, fDot);
			VEC_SUB(vVel, vVel, vBounce);
		}
		VEC_MULSCALAR(vVel, vVel, 0.5f);
	}
	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
}


void CBaseProjectile::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fDamage);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner);
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fLifeTime);
	SaveFloat(hWrite, m_fEndTime);
}


void CBaseProjectile::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_fDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadRef(hRead, &m_hOwner);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLifeTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fEndTime = g_pServerDE->ReadFromMessageFloat(hRead);
}
