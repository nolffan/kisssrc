// Starburst.cpp -- CStarburst, a projectile that follows its target.
//
// object.lto 0x10001aa0 to 0x10002120. The names are ours, but for the name of the class.

#include "Starburst.h"
#include "BossCommon.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"


BEGIN_CLASS(CStarburst)
END_CLASS_DEFAULT_FLAGS(CStarburst, CBaseClass, NULL, NULL, CF_HIDDEN)


CStarburst::CStarburst()
{
	m_fSpeed = 1000.0f;
	m_fDamage = 25.0f;
	m_fLastTime = g_pServerDE->GetTime();
	m_hTarget.Clear();
	m_hOwner.Clear();
}


CStarburst::~CStarburst()
{
}


void CStarburst::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 3)
		return;

	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = FLAG_SOLID | FLAG_TOUCH_NOTIFY | FLAG_FORCECLIENTUPDATE;
}


void CStarburst::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
	m_fEndTime = g_pServerDE->GetTime() + 6.0f;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CStarburst::Update()
{
	float fTime = g_pServerDE->GetTime();
	float fDelta = fTime - m_fLastTime;
	m_fLastTime = fTime;

	if(fTime > m_fEndTime || !m_hTarget.m_hObject)
	{
		// Retail does not return here.
		g_pServerDE->RemoveObject(m_hObject);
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
	VEC_SUB(vTo, vTarget, vPos);
	VEC_NORM(vTo);

	TurnDirection(&vVel, &vTo, MATH_HALFPI, fDelta, &vNew);
	VEC_MULSCALAR(vNew, vNew, fSpeed);
	g_pServerDE->Physics()->SetVelocity(m_hObject, &vNew);
	g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
}


void CStarburst::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;

	g_pServerDE->GetLastCollision(&info);

	if(info.m_hObject && (info.m_Plane.m_Normal.x != 0.0f || info.m_Plane.m_Normal.y != 0.0f || info.m_Plane.m_Normal.z != 0.0f))
	{
		if(info.m_hObject != m_hOwner.m_hObject && (g_pServerDE->GetObjectFlags(info.m_hObject) & FLAG_SOLID))
		{
			HOBJECT hHit = info.m_hObject;
			CBaseClass *pObject = CBaseClass::FromHandle(hHit);
			if(pObject)
			{
				DVector vDir, vPos;

				g_pServerDE->GetVelocity(m_hObject, &vDir);
				VEC_NORM(vDir);
				g_pServerDE->GetObjectPos(m_hObject, &vPos);

				DamageInfo damage(m_fDamage, vDir, vPos, m_hObject, m_hOwner, 0, 1);
				pObject->Unknown20(&damage);

				hHit = info.m_hObject;
				CPlayerObj *pPlayer = CPlayerObj::FromHandle(hHit);
				if(pPlayer)
				{
					VEC_MULSCALAR(vDir, vDir, 0.5f);
					pPlayer->AddVelocity(&vDir);
				}
			}
		}
	}
}
