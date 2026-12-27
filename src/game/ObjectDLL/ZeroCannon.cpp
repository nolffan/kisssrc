// ZeroCannon.cpp -- the ice gun.
//
// object.lto 0x100622a0 to 0x100634e0. The names are ours.

#include <math.h>
#include "ZeroCannon.h"
#include "BallBuster.h"
#include "PlayerObj.h"
#include "Trace.h"
#include "ServerShell.h"
#include "VectorNorm.h"

#define ZEROCANNON_RANGE	2000.0f
#define ZEROCANNON_RAYS		4			// the first ray, and three after a hit on the world
#define SURF_UNKNOWN02		0x02		// a flag of the texture; the meaning is not known
#define SURF_NOIMPACT		0x8000		// a flag of the texture


ZeroCannonWeapon::ZeroCannonWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_ZeroCannon;
	SetPlayer(pPlayer);
}


// Galaxion, Stargaze and ZeroCannon have the same function.
bool ZeroCannonWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	Launch(m_pPlayer, pAttack, 1);
	return true;
}


// The shot has no object. It goes back from the world if its angle with the
// surface is small. The result is always NULL.
CBaseClass* LaunchZeroCannon(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags, HOBJECT hOwner)
{
	TraceInfo hit;
	HOBJECT hPlayer = pPlayer->m_hObject;
	PlayerWeapon *pWeapon = pPlayer->m_pWeapon;
	if(!(nFlags & LAUNCH_NOSTATS))
		pWeapon->m_Counter.Start();

	DBYTE nMuzzle;
	if(nFlags & LAUNCH_NOFLASH)
		nMuzzle = 0xff;
	else
		nMuzzle = pAttack->m_nWeapon;

	float fMinDot = -0.1736f;
	float fTotal = 0.0f;
	DBYTE nRays = ZEROCANNON_RAYS;
	DVector vPos = pAttack->m_Aim.m_vPos;
	DVector vDir = pAttack->m_Aim.m_vForward;

	do
	{
		DBYTE nHitFlags = 0;
		CBaseClass *pHit = 0;
		DamageInfo damage;
		float fDamage = 0.0f;

		if(nRays == ZEROCANNON_RAYS)
			nHitFlags |= 0x10;

		hit.TraceDir(vPos, vDir, ZEROCANNON_RANGE, INTERSECT_OBJECTS | 0x0c, FilterObject, hOwner, 0x40c3);
		DVector vRay = vPos - hit.m_vPoint;
		DVector vPoint = hit.m_vPoint;
		fTotal += VEC_MAG(vRay);

		if(hit.m_hObject != hOwner)
		{
			pHit = GetObjectOf(hit.m_hObject);
			if(pHit)
			{
				fDamage = pWeapon->m_pType->GetDamage();
				damage.m_fDamage = fDamage;
				damage.m_vDir = vDir;
				damage.m_vPos = vPoint;
				damage.m_hInflictor = 0;
				damage.m_hAttacker = hPlayer;
				damage.m_nType = 4;

				// The second ray gives the place for the splat behind the character.
				CBaseAI *pAI = CBaseAI::FromHandle(HOBJECT(hit.m_hObject));
				if(pAI)
				{
					nHitFlags |= 2;
					hit.TraceDir(vPoint, vDir, ZEROCANNON_RANGE, INTERSECT_OBJECTS | 0x0e, FilterObject, hOwner, 0x6003);
					pAI->AddSplat((SplatInfo*)&hit);

					CBallBuster *pBall = CBallBuster::FromObject(pAI);
					if(pBall)
					{
						WeaponAttack attack;
						attack.m_Aim = pAttack->m_Aim;
						attack.m_Aim.m_vPos = vPoint;
						if(pBall->ReflectShot(&attack.m_Aim))
						{
							LaunchZeroCannon(pPlayer, &attack, 0x0f, pBall->m_hObject);
							fDamage = 0.0f;
						}
					}
				}
				else
				{
					CPlayerObj *pTarget = CPlayerObj::FromHandle(HOBJECT(hit.m_hObject));
					if(pTarget)
					{
						nHitFlags |= 2;
						hit.TraceDir(vPoint, vDir, ZEROCANNON_RANGE, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY, FilterObject, hOwner, 0x6003);
						pTarget->AddSplat((SplatInfo*)&hit);
					}
				}
			}
		}

		DVector vNormal = hit.m_Plane.m_Normal;
		if(nHitFlags & 2)
			nRays = 0;
		else
		{
			if(VEC_DOT(hit.m_Plane.m_Normal, vDir) > fMinDot && hit.m_hObject == g_pServerDE->GetWorldObject())
			{
				nRays--;
				fMinDot = (float)(fMinDot * 0.5);
			}
			else
				nRays = 0;

			DDWORD dwFlags;
			g_pServerDE->GetPolyTextureFlags(hit.m_hPoly, &dwFlags);
			if(dwFlags & SURF_UNKNOWN02)
				nHitFlags |= 0x20;
			else if(nRays)
				nHitFlags |= 0x40;
		}
		if(nRays)
			nHitFlags |= 8;
		else if(!(nHitFlags & 2))
			nHitFlags |= 1;

		// The client makes a mark only on the world.
		HPOLY hPoly = hit.m_hPoly;
		if(hit.m_hObject != g_pServerDE->GetWorldObject())
			hPoly = (HPOLY)INVALID_HPOLY;

		DDWORD dwSurface;
		g_pServerDE->GetPolyTextureFlags(hit.m_hPoly, &dwSurface);
		if(dwSurface & SURF_NOIMPACT)
		{
			nRays = 0;
			nFlags &= ~1;
		}

		if(nFlags & 1)
		{
			// Single-player: one message. Multiplayer: only the second message,
			// which has the flag and no muzzle effect.
			bool bMulti = false;
			for(int i = 0; i < 2; i++)
			{
				if(!g_pServerShell->m_GameInfo.m_nType || bMulti)
				{
					HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&vPos, pPlayer->m_hClient, bMulti);
					g_pServerDE->WriteToMessageByte(hMessage, 0x40);
					g_pServerDE->WriteToMessageByte(hMessage, 1);
					DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);
					g_pServerDE->WriteToMessageByte(hMessage, nClient);
					g_pServerDE->WriteToMessageByte(hMessage, bMulti ? 0xff : nMuzzle);
					g_pServerDE->WriteToMessageVector(hMessage, &vPos);
					g_pServerDE->WriteToMessageVector(hMessage, &vPoint);
					g_pServerDE->WriteToMessageVector(hMessage, &vNormal);
					g_pServerDE->WriteToMessageDWord(hMessage, (DDWORD)hPoly);
					g_pServerDE->WriteToMessageByte(hMessage, nHitFlags);
					g_pServerDE->EndMessage(hMessage);

					if(!g_pServerShell->m_GameInfo.m_nType)
						break;
				}
				bMulti = true;
			}
		}

		if(nRays)
		{
			vPos = vPoint;
			float fDot = VEC_DOT(vDir, vNormal);
			vDir = vDir - vNormal * DVector(fDot) * 2.0f;
			nMuzzle = 0xff;
			hOwner = hit.m_hObject;
		}

		if(fDamage != 0.0f)
		{
			if(!(nFlags & LAUNCH_NOSTATS))
				pWeapon->m_Counter.OnHit(pHit);
			pWeapon->DoDamage(pHit, &damage);
		}
	}
	while(nRays);

	if(!(nFlags & LAUNCH_NOSTATS))
		pWeapon->m_Counter.Stop();
	return 0;
}
