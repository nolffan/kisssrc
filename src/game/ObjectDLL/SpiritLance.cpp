// SpiritLance.cpp -- the lance of the Beast King.
//
// object.lto 0x1005b550 to 0x1005c840. The names are ours.

#include "SpiritLance.h"
#include "BallBuster.h"
#include "ClassName.h"
#include "ExternalData.h"
#include "PlayerObj.h"
#include "Trace.h"
#include "ServerShell.h"
#include "SphereList.h"
#include "VectorNorm.h"

// From the external data.
static float	s_fDamageRadius = 2.0f;		// 0x10132a0c
static float	s_fMinDamage = 100.0f;			// 0x10132a10: in deathmatch
static float	s_fMaxDamage = 250.0f;			// 0x10132a14: in deathmatch


SpiritLanceWeapon::SpiritLanceWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_SpiritLance;
	SetPlayer(pPlayer);
	m_Unknown80 = 0.0f;
	m_Unknown14c = 0;

	g_ExternalData.GetFloat("SpiritLance", "DamageRadius", &s_fDamageRadius);
	g_ExternalData.GetFloat("SpiritLance", "DeathmatchMinDamage", &s_fMinDamage);
	g_ExternalData.GetFloat("SpiritLance", "DeathmatchMaxDamage", &s_fMaxDamage);
}


bool SpiritLanceWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	m_Counter.Start();
	Fire(&pAttack->m_Aim, m_pPlayer->m_hObject);
	m_Counter.Stop();
	return true;
}


// The lance goes through all objects to the world. The objects near its line
// get the damage.
void SpiritLanceWeapon::Fire(AimFrame *pAim, HOBJECT hIgnore)
{
	bool bImpact = true;

	TraceInfo hit;
	DVector vDir = pAim->m_vForward;
	DVector vPos = pAim->m_vPos;
	hit.TraceDir(vPos, vDir, 4000.0f, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY, FilterWorld, hIgnore, 0x4043);

	float fWidth = s_fDamageRadius * 1.5f;
	vPos = hit.m_vPoint;

	float fHalf = hit.m_fDist * 0.5f;
	DVector vMiddle = pAim->m_vForward * fHalf + pAim->m_vPos;
	SphereList list(&vMiddle, fHalf * 1.2f);
	HOBJECT hObject = 0;
	while(list.GetNextObject(&hObject))
	{
		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(!pObject || pObject->m_hObject == hIgnore)
			continue;

		// The position of the object from the line.
		DVector vObject;
		g_pServerDE->GetObjectPos(pObject->m_hObject, &vObject);
		DVector vFrom = vObject - pAim->m_vPos;
		float fRight = VEC_DOT(vFrom, pAim->m_vRight);
		if(fRight < 0.0f)
			fRight = -fRight;
		float fUp = VEC_DOT(vFrom, pAim->m_vUp);
		if(fUp < 0.0f)
			fUp = -fUp;
		float fForward = VEC_DOT(vFrom, pAim->m_vForward);
		DVector vNear = pAim->m_vForward * fForward + pAim->m_vPos;

		DVector vMin, vMax;
		g_pServerDE->Physics()->GetObjectDims(pObject->m_hObject, &vMin, &vMax);
		fRight -= (vMin.x > vMax.x) ? vMin.x : vMax.x;
		float fHeight = (vMin.y > vMax.y) ? vMin.y : vMax.y;

		DVector vCheck = pAim->m_vForward * fForward;
		VEC_ADD(vCheck, vCheck, pAim->m_vPos);
		if(fRight > fWidth)
			continue;
		if(fUp - fHeight > fWidth)
			continue;
		if(g_SpiritLance.IsBlocked(pAim->m_vPos, vCheck, hObject))
			continue;
		if(g_SpiritLance.IsBlocked(vObject, vNear, hObject))
			continue;

		float fDamage;
		if(!g_pServerShell->m_GameInfo.m_nType)
			fDamage = m_pType->GetDamage();
		else
			fDamage = m_pType->GetDamage(s_fMinDamage, s_fMaxDamage);

		CBallBuster *pBall = CBallBuster::FromObject(pObject);
		if(pBall)
		{
			AimFrame aim = *pAim;
			aim.m_vPos = vPos;
			if(pBall->ReflectShot(&aim))
			{
				Fire(&aim, pBall->m_hObject);
				bImpact = false;
				vPos = aim.m_vPos;
				continue;
			}
		}

		if(fDamage != 0.0f)
		{
			m_Counter.OnHit(pObject);
			DamageInfo damage(fDamage, pAim->m_vForward, vPos, 0, m_pPlayer->m_hObject, 4, 0);
			DoDamage(pObject, &damage);
		}
	}

	if(bImpact)
		Explode(vPos - pAim->m_vForward, hIgnore);

	HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&pAim->m_vPos, m_pPlayer->m_hClient, DTRUE);
	g_pServerDE->WriteToMessageByte(hMessage, 0x40);
	g_pServerDE->WriteToMessageByte(hMessage, 7);
	g_pServerDE->WriteToMessageVector(hMessage, &pAim->m_vPos);
	g_pServerDE->WriteToMessageVector(hMessage, &pAim->m_vForward);
	g_pServerDE->EndMessage(hMessage);
}


void SpiritLanceWeapon::Explode(DVector vPos, HOBJECT hIgnore)
{
	float fRange = s_fDamageRadius * 4.0f;
	HOBJECT hPlayer = m_pPlayer->m_hObject;
	SphereList list(&vPos, s_fDamageRadius * 2.0f);
	HOBJECT hObject = 0;
	while(list.GetNextObject(&hObject))
	{
		DVector vObject;
		g_pServerDE->GetObjectPos(hObject, &vObject);

		DVector vDir;
		vDir = vObject - vPos;
		float fDist = VEC_MAG(vDir);
		if(fDist > fRange)
			fDist = fRange - 1.0f;
		Normalize(&vDir);
		if(g_SpiritLance.IsBlocked(vPos, vObject, hObject))
			continue;

		float fScale = 1.0f - fDist / fRange;
		DamageInfo damage((g_SpiritLance.m_fMaxDamage - g_SpiritLance.m_fMinDamage) * fScale * fScale + g_SpiritLance.m_fMinDamage,
							vDir, vObject, hPlayer, hPlayer, 0x20, 1);

		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(!pObject)
			continue;

		CPlayerObj *pTarget = CPlayerObj::FromHandle(hObject);
		CBaseAI *pAI = CBaseAI::FromHandle(hObject);
		if(pAI)
		{
			// The game does not use the results.
			pAI->Unknown28();
			pAI->Unknown24();
		}
		IsClassName("CBossCharacter", hObject);

		m_Counter.OnHit(pObject);
		DoDamage(pObject, &damage);

		if(pObject->Unknown21())
		{
			if(pTarget)
			{
				DVector vPush = vDir * 2000.0f * fScale;
				if(vPush.y < 0.01f)
					vPush.y = 0.01f;
				pTarget->AddVelocity(&vPush);
			}
			else
			{
				DVector vVel;
				g_pServerDE->Physics()->GetVelocity(pObject->m_hObject, &vVel);
				vVel += vDir * 500.0f * fScale;
				g_pServerDE->Physics()->SetVelocity(pObject->m_hObject, &vVel);
			}
		}
	}
}
