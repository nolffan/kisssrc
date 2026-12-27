// MagmaCannon.cpp -- the magma cannon.
//
// object.lto 0x10058cc0 to 0x10059df0. The names are ours.

#include <stdlib.h>
#include "MagmaCannon.h"
#include "BallBuster.h"
#include "PlayerObj.h"
#include "Random.h"
#include "Trace.h"
#include "ServerShell.h"

#define MAX_MAGMA_SHOTS		20
#define MAX_MAGMA_HITS		4		// the objects that one shot can go through
#define SURF_NOIMPACT		0x8000	// a flag of the texture


MagmaCannonWeapon::MagmaCannonWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_MagmaCannon;
	SetPlayer(pPlayer);
	SetDamageList(m_pType->m_nShots * 2);
}


bool MagmaCannonWeapon::Attack(WeaponAttack *pAttack)
{
	AimFrame save = pAttack->m_Aim;

	if(!PlayerWeapon::Attack(pAttack))
		return false;

	m_Counter.Start();
	if(m_bDamageList && m_DamageList.m_pEntries)
		m_DamageList.Clear();

	if(g_pServerShell->m_GameInfo.m_nType)
	{
		// The client makes the same spread from the seed.
		HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&pAttack->m_Aim.m_vPos, m_pPlayer->m_hClient, DTRUE);
		g_pServerDE->WriteToMessageByte(hMessage, 0x40);
		g_pServerDE->WriteToMessageByte(hMessage, 0x0f);
		DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(m_pPlayer->m_hClient);
		g_pServerDE->WriteToMessageByte(hMessage, nClient);
		g_pServerDE->WriteToMessageVector(hMessage, &pAttack->m_Aim.m_vPos);
		g_pServerDE->WriteToMessageVector(hMessage, &pAttack->m_Aim.m_vForward);
		g_pServerDE->WriteToMessageWord(hMessage, (D_WORD)m_nSeed);
		g_pServerDE->EndMessage(hMessage);
	}

	int seeds[MAX_MAGMA_SHOTS];
	srand(m_nSeed);
	for(int i = 0; i < m_pType->m_nShots; i++)
		seeds[i] = RandomInt(0xffff);

	for(i = 0; i < m_pType->m_nShots; i++)
	{
		srand(seeds[i]);
		DVector vOffset = m_pType->m_Unknown14;
		DVector vSpread = m_pType->m_vSpread;
		DVector vForward = pAttack->m_Aim.m_vForward;
		DVector vRight = pAttack->m_Aim.m_vRight;
		DVector vUp = pAttack->m_Aim.m_vUp;

		float fRight = Random(0.0f, vSpread.x) - vSpread.x * 0.5f;
		float fUp = Random(0.0f, vSpread.y) - vSpread.y * 0.5f;
		g_pServerDE->EulerRotateX(&pAttack->m_Aim.m_rRot, DEG_TO_RAD(fUp * -4.0f));
		g_pServerDE->EulerRotateY(&pAttack->m_Aim.m_rRot, DEG_TO_RAD(fRight * 4.0f));
		g_pServerDE->GetRotationVectors(&pAttack->m_Aim.m_rRot, &pAttack->m_Aim.m_vUp, &pAttack->m_Aim.m_vRight, &pAttack->m_Aim.m_vForward);

		pAttack->m_Aim.Move(vRight * (vOffset.x + fRight));
		pAttack->m_Aim.Move(vUp * (vOffset.y + fUp));
		pAttack->m_Aim.Move(vForward * vOffset.z);

		// Each second shot has an effect.
		Fire(m_pPlayer, pAttack, ~i & 1, m_pPlayer->m_hObject);
		pAttack->m_Aim = save;
	}

	if(m_bDamageList && m_DamageList.m_pEntries)
		m_DamageList.Send();
	m_Counter.Stop();
	return true;
}


void MagmaCannonWeapon::Fire(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags, HOBJECT hIgnore)
{
	HOBJECT hPlayer = pPlayer->m_hObject;
	TraceInfo hit;
	float fLeft = m_pType->m_fRange;
	float fRange = fLeft;
	float fDamageLeft = m_pType->m_fMaxDamage;
	CBaseClass *pHit = 0;
	DBYTE nHitFlags = 0;
	DVector vPos = pAttack->m_Aim.m_vPos;
	CBaseAI *pLastAI = 0;
	CPlayerObj *pLastPlayer = 0;
	int nHits = 0;

	do
	{
		float fDamage = 0.0f;
		DVector vDir = pAttack->m_Aim.m_vForward;
		DamageInfo damage;

		hit.TraceDir(vPos, vDir, fLeft, INTERSECT_OBJECTS | 0x0c, FilterObject, hIgnore, 0x4443);

		if(hit.m_hObject != hIgnore)
		{
			pHit = GetObjectOf(hit.m_hObject);
			if(pHit)
			{
				fDamage = RandomSpread((fDamageLeft - m_pType->m_fMinDamage) * 0.5f, 1.0f) + m_pType->m_fMinDamage;
				fDamageLeft -= fDamage * 0.5f;
				damage.m_fDamage = fDamage;
				damage.m_vDir = pAttack->m_Aim.m_vForward;
				damage.m_vPos = hit.m_vPoint;
				damage.m_hInflictor = 0;
				damage.m_hAttacker = hPlayer;
				damage.m_nType = 4;
				hIgnore = hit.m_hObject;
			}
		}

		vPos = hit.m_vPoint;
		fLeft -= hit.m_fFraction * fRange;
		if(fLeft <= 0.0f || fDamageLeft <= 0.0f)
			break;

		CBaseAI *pAI = CBaseAI::FromHandle(HOBJECT(hit.m_hObject));
		if(pAI)
		{
			nHitFlags |= 1;
			CBallBuster *pBall = CBallBuster::FromObject(pAI);
			if(pBall)
			{
				WeaponAttack attack;
				attack.m_Aim = pAttack->m_Aim;
				attack.m_Aim.m_vPos = hit.m_vPoint;
				if(pBall->ReflectShot(&attack.m_Aim))
				{
					Fire(pPlayer, &attack, 7, pBall->m_hObject);
					goto Next;
				}
			}
		}

		if(fDamage != 0.0f)
		{
			m_Counter.OnHit(pHit);
			DoDamage(pHit, &damage);
		}

Next:
		if(pAI)
			pLastAI = pAI;
		else
		{
			CPlayerObj *pTarget = CPlayerObj::FromHandle(HOBJECT(hit.m_hObject));
			if(!pTarget)
				break;
			pLastPlayer = pTarget;
			nHitFlags |= 1;
		}
		nHits++;
	}
	while(nHits < MAX_MAGMA_HITS);

	// Each second shot makes a splat.
	static int s_nSplat;				// 0x10156124
	if(++s_nSplat % 2 == 0)
	{
		if(pLastAI)
			pLastAI->AddSplat((SplatInfo*)&hit);
		else if(pLastPlayer)
			pLastPlayer->AddSplat((SplatInfo*)&hit);
	}

	// The client makes a mark only on the world.
	HPOLY hPoly = hit.m_hPoly;
	if(hit.m_hObject)
	{
		if(g_pServerDE->GetObjectType(hit.m_hObject) == OT_WORLDMODEL && hit.m_hObject != g_pServerDE->GetWorldObject())
			hPoly = (HPOLY)INVALID_HPOLY;
	}
	DDWORD dwSurface;
	g_pServerDE->GetPolyTextureFlags(hit.m_hPoly, &dwSurface);
	if(dwSurface & SURF_NOIMPACT)
	{
		nHitFlags |= 2;
		hPoly = (HPOLY)INVALID_HPOLY;
	}
	if(hit.m_hObject != g_pServerDE->GetWorldObject())
		hPoly = (HPOLY)INVALID_HPOLY;

	if((nFlags & 1) && !g_pServerShell->m_GameInfo.m_nType)
	{
		HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&pAttack->m_Aim.m_vPos);
		g_pServerDE->WriteToMessageByte(hMessage, 0x40);
		g_pServerDE->WriteToMessageByte(hMessage, 0);
		DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);
		g_pServerDE->WriteToMessageByte(hMessage, nClient);
		g_pServerDE->WriteToMessageVector(hMessage, &pAttack->m_Aim.m_vPos);
		DVector vPoint = hit.m_vPoint;
		g_pServerDE->WriteToMessageVector(hMessage, &vPoint);
		DVector vNormal = hit.m_Plane.m_Normal;
		g_pServerDE->WriteToMessageVector(hMessage, &vNormal);
		g_pServerDE->WriteToMessageDWord(hMessage, (DDWORD)hPoly);
		g_pServerDE->WriteToMessageByte(hMessage, nHitFlags);
		g_pServerDE->EndMessage(hMessage);
	}
}
