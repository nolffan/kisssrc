// MeaniePin.cpp -- CMeaniePin, the pin that CMeanieBeanie throws.
//
// object.lto 0x10092d20 to 0x10093590.

#include <math.h>
#include "Damage.h"
#include "MeaniePin.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Random.h"
#include "SaveLoad.h"
#include "SphereList.h"

void	AddExplosion(DVector *pPos);	// 0x100da3c0 (name ours)

BEGIN_CLASS(CMeaniePin)
END_CLASS_DEFAULT(CMeaniePin, CBaseProjectile, NULL, NULL)


IMPLEMENT_CREATE(CMeaniePin)


CMeaniePin::CMeaniePin(DBYTE nType) : CBaseProjectile(nType)
{
	m_bExploded = false;
	m_fExplodeEnd = 0.0f;
	m_Unknown6c = 0.0f;
	m_fDamage = 75.0f;
	m_fSpeed = 1000.0f;
	m_fLifeTime = 6.0f;
	m_fRadius = 192.0f;
	m_fExplodeTime = 1.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeaniePin::PreCreate   [0x10092eb0]
// ----------------------------------------------------------------------- //

void CMeaniePin::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseProjectile::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->SetFilename("Models/Creatures/pin.abc");
		pCreate->SetSkinName("Skins/Creatures/pin.dtx");
		*pCreate->m_pFlags = 0x16001;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeaniePin::InitialUpdate   [0x10092f60]
// ----------------------------------------------------------------------- //

void CMeaniePin::InitialUpdate(int nType)
{
	CBaseProjectile::InitialUpdate(nType);

	if(nType != 3)
	{
		g_pPhysicsLT->SetClipFlags(m_hObject, 0);
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x6003);

		DVector vSpin;
		vSpin.x = Random(0.0f, MATH_CIRCLE) + MATH_PI;
		vSpin.y = Random(0.0f, MATH_PI) + MATH_HALFPI;
		vSpin.z = 0.0f;
		if(RandomInt(0, 99) < 50)
			vSpin.y *= -1.0f;

		ObjectMessage msg(this);
		msg.WriteByte(0x33);
		msg.WriteVector(vSpin);
		msg.SetSFXMessage();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeaniePin::Update   [0x10093060]
// ----------------------------------------------------------------------- //

void CMeaniePin::Update()
{
	if(m_bExploded == true)
	{
		if(g_pServerDE->GetTime() >= m_fExplodeEnd)
		{
			Remove(true);
			return;
		}
		DamageArea();
		g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
	}
#ifdef KISSSRC_MODERN
	else
#else
	else if(g_pServerDE->GetTime() <= m_fEndTime)	// Retail does this: a late update does not remove the pin.
#endif
		Remove(true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeaniePin::TouchNotify   [0x100930d0]
// ----------------------------------------------------------------------- //

void CMeaniePin::TouchNotify(ObjectRef hObject, float fForce)
{
	if(m_bExploded == true)
		return;

	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);
	if(!info.m_hObject)
		return;
	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
		return;
	if(info.m_hObject == m_hOwner)
		return;

	Explode();
	SetFlags(m_hObject, GetFlags(m_hObject) & ~(FLAG_VISIBLE | FLAG_TOUCH_NOTIFY));
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	g_pServerDE->SetVelocity(m_hObject, &g_vZero);
}


void CMeaniePin::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseProjectile::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fExplodeEnd);
	SaveFloat(hWrite, m_Unknown6c);
	g_pServerDE->WriteToMessageByte(hWrite, m_bExploded);
	SaveFloat(hWrite, m_fRadius);
	SaveFloat(hWrite, m_fExplodeTime);
}


void CMeaniePin::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseProjectile::LoadObject(hRead, dwParam);
	m_fExplodeEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown6c = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bExploded);
	m_fRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fExplodeTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeaniePin::Explode   [0x100932b0]
// ----------------------------------------------------------------------- //

void CMeaniePin::Explode()
{
	DVector vPos;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	AddExplosion(&vPos);
	m_Unknown6c = 0.0f;
	float fTime = g_pServerDE->GetTime();
	m_bExploded = true;
	m_fExplodeEnd = fTime + m_fExplodeTime;
	DamageArea();
	g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeaniePin::DamageArea   [0x10093320]
//
//	PURPOSE:	Damages the objects near the explosion. The damage decreases with time.
// ----------------------------------------------------------------------- //

void CMeaniePin::DamageArea()
{
	DVector vPos;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	SphereList list(&vPos, m_fRadius);
	if(!list.m_pList || !list.m_pList->m_nInList)
		return;

	float fDamage = (m_fExplodeEnd - g_pServerDE->GetTime()) / m_fExplodeTime * m_fDamage;
	while(list.GetNext())
	{
		HOBJECT hObject = list.m_pLink->m_hObject;
		if(hObject == m_hOwner)
			continue;

		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(pObject && pObject->Unknown22() == true)
		{
			DVector vObjPos;
			g_pServerDE->GetObjectPos(hObject, &vObjPos);

			DamageInfo damage;
			VEC_INIT(damage.m_vPos);
			damage.m_hInflictor = 0;
			damage.m_hAttacker = 0;
			damage.m_nType = 0;
			damage.m_Unknown28 = 0;
			damage.m_bKillInvulnerable = false;
			damage.m_Unknown30 = 0;
			VEC_SUB(damage.m_vDir, vObjPos, vPos);
			float fDist = VEC_MAG(damage.m_vDir);
			float fScale = 1.0f / fDist;
			VEC_MULSCALAR(damage.m_vDir, damage.m_vDir, fScale);
			damage.m_fDamage = 1.0f - fDist / m_fRadius;
			if(damage.m_fDamage > 0.0f)
			{
				damage.m_fDamage *= fDamage;
				damage.m_vPos = vObjPos;
				damage.m_hInflictor = m_hObject;
				damage.m_hAttacker = m_hOwner;
				damage.m_nType = 0x20;
				damage.m_Unknown28 = 0x10;
				pObject->Unknown20(&damage);
			}
		}
	}
}
