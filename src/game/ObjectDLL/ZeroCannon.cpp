// ZeroCannon.cpp -- the ice gun.
//
// object.lto 0x100622a0 to 0x100634e0. The names are ours.

#include <math.h>
#include "ZeroCannon.h"
#include "BallBuster.h"
#include "PlayerObj.h"
#include "RayCast.h"
#include "ServerShell.h"
#include "VectorNorm.h"

#define ZEROCANNON_RANGE	2000.0f
#define ZEROCANNON_RAYS		4			// the first ray, and three after a hit on the world
#define SURF_UNKNOWN02		0x02		// a flag of the texture; the meaning is not known
#define SURF_NOIMPACT		0x80		// a flag of the texture

static WeaponModel g_ZeroCannonModels[] =
{
	{
		"models/weapons/zerocannon/zerocannon.abc",
		"skins/weapons/zerocannon/zerocannon.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {0}, {0},
			{"static"}, {"amba"}, {WEAPONLIST_END}
		}
	},
	{
		0,
		0,
		{
			{WEAPONLIST_END}
		}
	},
	{
		"models/weapons/zerocannon/zerocannon_glow.abc",
		"skins/weapons/zerocannon/zerocannon.dtx"
	},
	{WEAPONLIST_END}
};

static char *g_ZeroCannonSprites[] =
{
	"sprites/weapons/zerocannon/zeroflash.spr",
	"sprites/weapons/zerocannon/zerotrail.spr",
	"sprites/weapons/zerocannon/zerotrail2.spr",
	"sprites/particles/frost2.spr",
	"sprites/weapons/zerocannon/smokefrost.spr",
	"sprites/weapons/zerocannon/zerofreeze.spr",
	"sprites/weapons/zerocannon/tpzeromuzzlebase.spr",
	"sprites/weapons/zerocannon/tpzeromuzzle.spr",
	WEAPONLIST_END
};

static char *g_ZeroCannonSounds[] =
{
	"sounds/weapons/zerocannon/ready.wav",
	0,
	"sounds/weapons/zerocannon/attack.wav",
	"sounds/weapons/zerocannon/ambient.wav",
	"sounds/weapons/zerocannon/ambientloop.wav",
	"sounds/weapons/zerocannon/rotate.wav",
	"sounds/weapons/zerocannon/icecrack1.wav",
	"sounds/weapons/zerocannon/icecrack1.wav",
	"sounds/weapons/zerocannon/ricochet1.wav",
	"sounds/weapons/zerocannon/ricochet2.wav",
	"sounds/weapons/zerocannon/ricochet3.wav",
	"sounds/weapons/zerocannon/ricochet4.wav",
	"sounds/weapons/zerocannon/ricochet5.wav",
	"sounds/weapons/zerocannon/ricochet6.wav",
	"sounds/weapons/zerocannon/ricochet7.wav",
	"sounds/weapons/zerocannon/attackdone.wav",
	"sounds/weapons/zerocannon/metalhit1.wav",
	"sounds/weapons/zerocannon/metalhit2.wav",
	"sounds/weapons/zerocannon/metalhit3.wav",
	"sounds/weapons/zerocannon/metalhit4.wav",
	WEAPONLIST_END
};


ZeroCannonType g_ZeroCannon;


// The constructor writes to the global object, not to this.
ZeroCannonType::ZeroCannonType()
{
	g_ZeroCannon.m_nID = ITEM_ZEROCANNON;
	g_ZeroCannon.m_nAmmo = 18;
	g_ZeroCannon.m_Unknown08 = -1;
	g_ZeroCannon.m_Unknown0c = true;
	g_ZeroCannon.m_Unknown10 = 32;
	g_ZeroCannon.m_Unknown20.Init(1.0f, 1.0f, 1.0f);
	g_ZeroCannon.m_Unknown14.Init(0.0f, 0.0f, 0.0f);
	g_ZeroCannon.m_Unknown2c.Init(1.0f, 0.0f, 7.0f);
	g_ZeroCannon.m_Unknown38.Init(0.05f, 0.05f, 0.05f);
	g_ZeroCannon.m_Unknown44 = 0.15f;
	g_ZeroCannon.m_Unknown48 = 3;
	g_ZeroCannon.m_Unknown4c = 0.0f;
	g_ZeroCannon.m_Unknown50.Init(0.1941f, 0.2284f, 0.2392f);
	g_ZeroCannon.m_Unknown5c.Init(-0.4f, -0.4f, -0.4f);
	g_ZeroCannon.m_Unknown68.Init(0.4f, 0.4f, 0.4f);
	g_ZeroCannon.m_Unknown74 = 200.0f;
	g_ZeroCannon.m_Unknown78.Init(0.55f, 0.93f, 0.96f);
	g_ZeroCannon.m_Unknown84.Init(0.0f, 0.0f, 0.0f);
	g_ZeroCannon.m_Unknown90 = 0.25f;
	g_ZeroCannon.m_Unknown94.Init(0.0f, 0.0f, 0.0f);
	g_ZeroCannon.m_Unknowna0.Init(0.0f, 0.0f, 0.0f);
	g_ZeroCannon.m_Unknownac.Init(0.15f, 0.15f, 0.15f);
	g_ZeroCannon.m_Unknownb8 = 0.1f;
	g_ZeroCannon.m_Unknownbc = 3;
	g_ZeroCannon.m_Unknownc0 = 3;
	g_ZeroCannon.m_Unknownc4 = 40;
	g_ZeroCannon.m_nAmmoPerShot = 1;
	g_ZeroCannon.m_nShots = 1;
	g_ZeroCannon.m_vSpread.Init(1.0f, 1.0f, 0.0f);
	g_ZeroCannon.m_fRange = 2000.0f;
	g_ZeroCannon.m_fMinDamage = 6.0f;
	g_ZeroCannon.m_fMaxDamage = 54.0f;
	g_ZeroCannon.m_Unknownf0 = true;
	g_ZeroCannon.m_Unknownf1 = false;
	g_ZeroCannon.m_fRefireTime = 0.09f;
	g_ZeroCannon.m_pModels = g_ZeroCannonModels;
	g_ZeroCannon.m_pSprites = g_ZeroCannonSprites;
	g_ZeroCannon.m_pSounds = g_ZeroCannonSounds;
	ClearAnims();
}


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
	RayHit hit;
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

		if(nRays != ZEROCANNON_RAYS)
			nHitFlags |= 0x10;

		hit.Cast(vPos, vDir, ZEROCANNON_RANGE, INTERSECT_OBJECTS | 0x0c, FilterObject, hOwner, 0x40c3);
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
					hit.Cast(vPoint, vDir, ZEROCANNON_RANGE, INTERSECT_OBJECTS | 0x0e, FilterObject, hOwner, 0x6003);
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
						hit.Cast(vPoint, vDir, ZEROCANNON_RANGE, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY, FilterObject, hOwner, 0x6003);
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
			vDir = vDir - vNormal * DVector(fDot, fDot, fDot) * 2.0f;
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
