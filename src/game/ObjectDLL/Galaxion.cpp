// Galaxion.cpp -- the vortex weapon of the Celestial.
//
// object.lto 0x10056970 to 0x10058cc0. The names are ours, but for
// galaxionProjectile_t.

#include <math.h>
#include "Galaxion.h"
#include "BaseAI.h"
#include "ClassName.h"
#include "ExternalData.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "RayCast.h"
#include "SaveMsg.h"
#include "SphereList.h"
#include "VectorNorm.h"

#define GALAXION_UPDATE		0.05f
#define SURF_NOVORTEX		0x80		// a flag of the texture: no vortex can start here

// From the external data.
static float	s_fVacuumTime = 2.0f;			// 0x10131b48
static float	s_fVacuumRadius = 400.0f;		// 0x10131b4c
static float	s_fMaxVacuumDist = 1000.0f;		// 0x10131b50
static float	s_fStartDelayTime = 1.0f;		// 0x10131b54

// The classes that the vortex pulls.
struct GalaxionClass
{
	char		*m_pClass;
	float		m_fDamage;			// a factor for the damage
	float		m_fPush;			// a factor for the velocity
};

#define NUM_GALAXION_CLASSES	14

static GalaxionClass	s_Classes[NUM_GALAXION_CLASSES] =		// 0x10131b58
{
	{"CLeveleffectBatwing",	1.0f,	0.0f},
	{"CPlayerObj",			1.0f,	1.0f},
	{"CBaseMonster",		1.0f,	1.0f},
	{"CCrate",				1.0f,	1.0f},
	{"CBarrel",				1.0f,	1.0f},
	{"CWindow",				1.0f,	0.0f},
	{"jackInTheBox_t",		0.0f,	1.0f},
	{"CSpawner",			1.0f,	0.0f},
	{"CStargrave",			1.0f,	0.0f},
	{"CBossCharacter",		1.0f,	0.0f},
	{"CRechargeStation",	1.0f,	0.0f},
	{"CEyeTurret",			1.0f,	0.0f},
	{"CNightmareFetus",		0.25f,	0.0f},
	{"CNightmareSpider",	0.5f,	0.0f}
};

static WeaponModel g_GalaxionModels[] =
{
	{
		"models/weapons/galaxion/galaxion.abc",
		"skins/weapons/galaxion/galaxion.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {"amba"}, {0},
			{WEAPONLIST_END}
		}
	},
	{
		0,
		0,
		{
			{WEAPONLIST_END}
		}
	},
	{WEAPONLIST_END}
};

static char *g_GalaxionSprites[] =
{
	"",
	"sprites/weapons/galaxion/galaxspiral.spr",
	"sprites/weapons/galaxion/vortexparticle.spr",
	"sprites/weapons/galaxion/vortexend1.spr",
	"sprites/weapons/galaxion/vortexend2.spr",
	"sprites/weapons/galaxion/vortexend3.spr",
	WEAPONLIST_END
};

static char *g_GalaxionSounds[] =
{
	0,
	0,
	"sounds/weapons/galaxion/attack.wav",
	0,
	0,
	"sounds/weapons/galaxion/vortex.wav",
	WEAPONLIST_END
};


GalaxionType g_Galaxion;


// The constructor writes to the global object, not to this.
GalaxionType::GalaxionType()
{
	g_Galaxion.m_nID = ITEM_GALAXION;
	g_Galaxion.m_nAmmo = 19;
	g_Galaxion.m_Unknown08 = 2;
	g_Galaxion.m_Unknown0c = false;
	g_Galaxion.m_Unknown10 = 32;
	g_Galaxion.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_Galaxion.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Galaxion.m_Unknown44 = 0.1f;
	g_Galaxion.m_Unknown4c = 0.25f;
	g_Galaxion.m_Unknown50 = DVector(0.1941f, 0.2284f, 0.2392f);
	g_Galaxion.m_Unknown5c = DVector(-3.0f, 0.0f, -2.0f);
	g_Galaxion.m_Unknown68 = DVector(-6.0f, 0.0f, 2.0f);
	g_Galaxion.m_Unknown74 = 0.0f;
	g_Galaxion.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Galaxion.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknown90 = 0.25f;
	g_Galaxion.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Galaxion.m_Unknownb8 = 0.1f;
	g_Galaxion.m_Unknownbc = 1;
	g_Galaxion.m_Unknownc0 = 0;
	g_Galaxion.m_Unknownc4 = 0;
	g_Galaxion.m_nAmmoPerShot = 33;
	g_Galaxion.m_nShots = 10;
	g_Galaxion.m_fStepTime = 0.01f;
	g_Galaxion.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_fReach = 100.0f;
	g_Galaxion.m_fMinDamage = 2.0f;
	g_Galaxion.m_fMaxDamage = 8.0f;
	g_Galaxion.m_Unknownf0 = false;
	g_Galaxion.m_Unknownf1 = true;
	g_Galaxion.m_fRefireTime = 1.023f;
	g_Galaxion.m_pModels = g_GalaxionModels;
	g_Galaxion.m_pSprites = g_GalaxionSprites;
	g_Galaxion.m_pSounds = g_GalaxionSounds;
	ClearAnims();
}


GalaxionWeapon::GalaxionWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_Galaxion;
	SetPlayer(pPlayer);
	m_Unknown84 = 0.0f;
	m_Unknown150 = 0;

	g_ExternalData.GetFloat("Galaxion", "VacuumTime", &s_fVacuumTime);
	g_ExternalData.GetFloat("Galaxion", "StartDelayTime", &s_fStartDelayTime);
	g_ExternalData.GetFloat("Galaxion", "VacuumRadius", &s_fVacuumRadius);
	g_ExternalData.GetFloat("Galaxion", "MaxVacuumDist", &s_fMaxVacuumDist);
}


// Galaxion, Stargaze and ZeroCannon have the same function.
bool GalaxionWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	Launch(m_pPlayer, pAttack, 1);
	return true;
}


BEGIN_CLASS(galaxionProjectile_t)
END_CLASS_DEFAULT_FLAGS(galaxionProjectile_t, CBaseClass, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(galaxionProjectile_t)


galaxionProjectile_t::galaxionProjectile_t() : CBaseClass(OT_MODEL)
{
}


CBaseClass* LaunchGalaxion(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags)
{
	HOBJECT hPlayer = pPlayer->m_hObject;
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_NORMAL;
	galaxionProjectile_t *pVortex = galaxionProjectile_t::Create(&create);
	if(!pVortex)
		return pVortex;

	// Find the surface that the player aims at.
	float fTotal = 0.0f;
	DVector vPos = pPlayer->m_pWeapon->m_Unknown58;
	DVector vDir = pPlayer->m_pWeapon->m_Unknown64;
	RayHit hit;
	while(hit.m_fFraction != 1.0f)
	{
		hit.Cast(vPos, vDir, 4000.0f, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY, FilterObject, hPlayer, 0x4043);
		vPos = hit.m_vPoint;
		fTotal += hit.m_fDist;
		if(hit.m_hObject == g_pServerDE->GetWorldObject())
			break;
	}

	DDWORD dwFlags;
	g_pServerDE->GetPolyTextureFlags(hit.m_hPoly, &dwFlags);
	if(hit.m_fFraction == 1.0f || (dwFlags & SURF_NOVORTEX))
	{
		pPlayer->m_pWeapon->m_Counter.AddShots(1);
		g_pServerDE->RemoveObject(pVortex->m_hObject);
		return 0;
	}

	pVortex->m_vPos = hit.m_vPoint;
	pVortex->m_vDir = hit.m_Plane.m_Normal;

	// The vortex goes from the surface to the opposite surface.
	fTotal = 0.0f;
	do
	{
		hit.Cast(vPos, pVortex->m_vDir, s_fMaxVacuumDist, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY, FilterWorld, hPlayer, 0x4043);
		fTotal += hit.m_fDist;
		if(hit.m_hObject == g_pServerDE->GetWorldObject())
			break;
		vPos = hit.m_vPoint;
	}
	while(hit.m_fFraction != 1.0f);

	if(fTotal > s_fMaxVacuumDist)
		fTotal = s_fMaxVacuumDist;

	g_pServerDE->SetNextUpdate(pVortex->m_hObject, GALAXION_UPDATE);
	pVortex->m_fLength = fTotal;
	pVortex->m_pWeapon = pPlayer->m_pWeapon;
	pVortex->m_hOwner.Set(pPlayer);
	pVortex->m_pWeapon->m_Counter.Start();
	pVortex->m_nTargets = 0;
	pVortex->m_DelayTimer.Start(s_fStartDelayTime);
	pVortex->m_VacuumTimer.Start(s_fVacuumTime);
	pVortex->m_FindTimer.Start(s_fStartDelayTime);

	if(pVortex->m_vDir.y == 1.0f || pVortex->m_vDir.y == -1.0f)
		VEC_SET(pVortex->m_vAlong, 1.0f, 0.0f, 0.0f)
	else
		VEC_SET(pVortex->m_vAlong, pVortex->m_vDir.z, 0.0f, -pVortex->m_vDir.x)
	pVortex->m_vAlong = -pVortex->m_vAlong;
	CrossVec(&pVortex->m_vAcross, &pVortex->m_vDir, &pVortex->m_vAlong);
	pVortex->m_vStart = pAttack->m_Aim.m_vPos;
	pVortex->m_fLastTime = g_pServerDE->GetTime();

	HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&pAttack->m_Aim.m_vPos);
	g_pServerDE->WriteToMessageByte(hMessage, 0x40);
	g_pServerDE->WriteToMessageByte(hMessage, 5);
	g_pServerDE->WriteToMessageVector(hMessage, &pAttack->m_Aim.m_vPos);
	g_pServerDE->WriteToMessageVector(hMessage, &pVortex->m_vPos);
	g_pServerDE->WriteToMessageVector(hMessage, &pVortex->m_vDir);
	g_pServerDE->WriteToMessageFloat(hMessage, pVortex->m_fLength);
	g_pServerDE->WriteToMessageFloat(hMessage, 0.0f);
	g_pServerDE->EndMessage(hMessage);

	return pVortex;
}


void galaxionProjectile_t::FindTargets()
{
	SphereList list(&m_vPos, m_fLength);
	SafeRef hObject;

	while(list.GetNextObject(&hObject.m_hObject))
	{
		for(int i = 0; i < m_nTargets; i++)
		{
			if(m_Targets[i].m_hObject.m_hObject == hObject.m_hObject)
				break;
		}
		if(i < m_nTargets)
			continue;

		for(int nType = 0; nType < NUM_GALAXION_CLASSES; nType++)
		{
			if(IsClassName(s_Classes[nType].m_pClass, hObject.m_hObject))
				break;
		}
		if(nType == NUM_GALAXION_CLASSES)
			continue;

		DVector vMin, vMax;
		g_pServerDE->GetObjectDims(hObject.m_hObject, &vMin, &vMax);
		float fRadius = ((vMax.z - vMin.z) + (vMax.x - vMin.x)) * 0.5f;
		CBaseClass::FromHandle(hObject.m_hObject);

		// Is the object between the two ends, and near the axis?
		DVector vObject;
		g_pServerDE->GetObjectPos(hObject.m_hObject, &vObject);
		DVector vFrom = vObject - m_vPos;
		float fAlong = VEC_DOT(vFrom, m_vDir) / m_fLength;
		if(fAlong < 0.0f || fAlong > 1.0f)
			continue;

		DVector vAxis = m_vDir * fAlong * m_fLength;
		VEC_ADD(vAxis, vAxis, m_vPos);
		DVector vTo;
		VEC_SUB(vTo, vObject, vAxis);
		if(VEC_MAG(vTo) > s_fVacuumRadius + fRadius)
			continue;
		if(g_Galaxion.IsBlocked(m_vPos, vObject, hObject.m_hObject))
			continue;

		if(m_nTargets < MAX_GALAXION_TARGETS)
		{
			GalaxionTarget *pTarget = &m_Targets[m_nTargets];
			pTarget->m_nType = nType;
			pTarget->m_hObject.Set(hObject.m_hObject);
			pTarget->m_vSwirl = g_vZero;
			pTarget->m_fRadius = fRadius;
			m_nTargets++;

			CBaseAI *pAI = CBaseAI::FromHandle(hObject.m_hObject);
			if(pAI)
				pAI->m_dwFlags |= 4;
		}
	}

	m_FindTimer.Start(0.75f);
}


// Retail bug: this function does not move m_vSwirl and m_fRadius.
void galaxionProjectile_t::RemoveTarget(CBaseClass *pObject, int nTarget)
{
	CBaseAI *pAI = CBaseAI::FromObject(pObject);
	if(pAI)
		pAI->m_dwFlags &= ~4;

	m_nTargets--;
	for(int i = nTarget; i < m_nTargets; i++)
	{
		m_Targets[i].m_hObject.Set(m_Targets[i + 1].m_hObject.m_hObject);
		m_Targets[i].m_nType = m_Targets[i + 1].m_nType;
	}
}


void galaxionProjectile_t::Update()
{
	g_pServerDE->SetNextUpdate(m_hObject, GALAXION_UPDATE);

	float fNow = g_pServerDE->GetTime();
	float fTime = fNow - m_fLastTime;
	m_fLastTime = fNow;

	if(!m_pWeapon)
	{
		// This is the first update after a load.
		CPlayerObj *pOwner = CPlayerObj::FromHandle(m_hOwner.m_hObject);
		if(!pOwner)
			return;
		m_pWeapon = pOwner->m_pWeapon;
		if(!m_pWeapon)
			return;
		if(fTime > 0.01f)
			fTime = 0.01f;
	}

	if(m_FindTimer.IsDone(fTime))
		FindTargets();
	if(m_DelayTimer.UpdateActive(fTime))
		return;

	float fDone = m_VacuumTimer.GetFraction(fTime);

	for(int i = 0; i < m_nTargets; i++)
	{
		GalaxionTarget *pTarget = &m_Targets[i];
		SafeRef hObject(pTarget->m_hObject);
		CBaseClass *pObject = CBaseClass::FromHandle(hObject.m_hObject);
		if(!pObject)
		{
			RemoveTarget(pObject, i);
			continue;
		}

		DVector vObject;
		g_pServerDE->GetObjectPos(hObject.m_hObject, &vObject);
		if(g_Galaxion.IsBlocked(m_vPos, vObject, hObject.m_hObject))
		{
			RemoveTarget(pObject, i);
			continue;
		}

		DVector vFrom = vObject - m_vPos;
		float fAlong = VEC_DOT(vFrom, m_vDir) / m_fLength;
		if(fAlong < 0.0f || fAlong > 1.0f)
		{
			RemoveTarget(pObject, i);
			continue;
		}

		DVector vAxis = m_vDir * fAlong * m_fLength;
		VEC_ADD(vAxis, vAxis, m_vPos);
		DVector vToAxis = vAxis - vObject;
		float fDist = VEC_MAG(vToAxis);
		Normalize(&vToAxis);

		float fStrength = 1.0f - m_fLength / s_fMaxVacuumDist;
		if(fStrength < 0.0f)
			fStrength = 0.0f;

		// The vortex is a cone.
		float fRadius = (float)cos(DEG_TO_RAD(fAlong * 67.5f)) * pTarget->m_fRadius + s_fVacuumRadius;
		if(fDist > fRadius)
		{
			RemoveTarget(pObject, i);
			continue;
		}

		CBaseAI *pAI = CBaseAI::FromHandle(hObject.m_hObject);
		if(pAI)
		{
			pAI->m_dwFlags |= 4;
			pAI->Unknown24();
		}
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);

		// To the surface.
		float fOut = fDist / (fRadius + 0.1f);
		float fIn = 1.0f - fOut;
		fStrength = fStrength * 0.6f + 0.4f;
		DVector vPull = m_vDir * 50.0f * fIn * fIn * fIn * fStrength;
		DVector vDown = vPull;
		if(m_vDir.y * -1.0f >= 0.7071f)
			vDown = vPull * (pPlayer ? 6.0f : 4.0f);
		vDown = -vDown;

		// To the axis.
		DVector vCenter = vToAxis * 50.0f * fOut * fStrength;
		DVector vIn = vCenter;
		DVector vVel;
		g_pServerDE->Physics()->GetVelocity(pObject->m_hObject, &vVel);
		if(vVel != g_vZero)
		{
			DVector vVelDir = vVel;
			Normalize(&vVelDir);
			if(VEC_DOT(vVelDir, vToAxis) < 0.0f)
				vIn = vCenter * 3.0f;
		}
		DVector vPush = vDown + vIn;

		// Around the axis.
		float fSpin = 8.0f;
		if(!pPlayer)
			fSpin = 4.0f;
		float fAcross = VEC_DOT(vFrom, m_vAcross);
		float fSide = VEC_DOT(vFrom, m_vAlong);
		DVector vSwirl = m_vAcross * fSide * fSpin + -(m_vAlong * fAcross * fSpin);
		vPush = vSwirl + (vPush - pTarget->m_vSwirl);
		vVel += vPush;

		float fPush = s_Classes[pTarget->m_nType].m_fPush;
		if(fPush != 0.0f)
		{
			if(pPlayer)
			{
				vPush *= fPush;
				pPlayer->AddVelocity(&vPush);
			}
			else if(!pAI || pAI->Unknown28())
			{
				vVel *= fPush;
				g_pServerDE->Physics()->SetVelocity(pObject->m_hObject, &vVel);
			}
		}
		pTarget->m_vSwirl = vSwirl;

		float fScale = s_Classes[pTarget->m_nType].m_fDamage;
		if(fScale != 0.0f)
		{
			float fDamage = g_Galaxion.GetDamage() * fScale;
			if(m_hOwner.m_hObject == pObject->m_hObject)
				fDamage *= 0.5f;
			m_pWeapon->m_Counter.OnHit(pObject);
			Normalize(&vPush);
			DamageInfo damage(fDamage, vPush, vObject, m_hOwner.m_hObject, m_hOwner.m_hObject, 0x20, 2);
			m_pWeapon->DoDamage(pObject, &damage);
		}

		if(fDone == 1.0f)
		{
			CBaseAI *pMonster = CBaseAI::FromObject(pObject);
			if(pMonster)
				pMonster->m_dwFlags &= ~4;
		}
	}

	if(fDone == 1.0f)
	{
		m_pWeapon->m_Counter.Stop();
		g_pServerDE->RemoveObject(m_hObject);
	}
}


// Retail bug: this function writes m_Unknown14 and not m_fRadius.
void galaxionProjectile_t::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	SaveFloat(hWrite, m_fLength);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vAlong);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vAcross);
	m_DelayTimer.Save(hWrite);
	m_FindTimer.Save(hWrite);
	m_VacuumTimer.Save(hWrite);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner.m_hObject);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStart);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nTargets);

	for(int i = 0; i < m_nTargets; i++)
	{
		g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_Targets[i].m_hObject.m_hObject);
		g_pServerDE->WriteToMessageDWord(hWrite, m_Targets[i].m_nType);
		g_pServerDE->WriteToMessageVector(hWrite, &m_Targets[i].m_vSwirl);
		g_pServerDE->WriteToMessageDWord(hWrite, m_Targets[i].m_Unknown14);
	}
}


void galaxionProjectile_t::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	HOBJECT hObject;

	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	m_fLength = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vAlong);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vAcross);
	m_DelayTimer.Load(hRead);
	m_FindTimer.Load(hRead);
	m_VacuumTimer.Load(hRead);
	hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hOwner.m_hObject = hObject;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStart);
	m_nTargets = g_pServerDE->ReadFromMessageDWord(hRead);

	for(int i = 0; i < m_nTargets; i++)
	{
		hObject = 0;
		g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
		m_Targets[i].m_hObject.Set(hObject);
		m_Targets[i].m_nType = g_pServerDE->ReadFromMessageDWord(hRead);
		g_pServerDE->ReadFromMessageVector(hRead, &m_Targets[i].m_vSwirl);
		m_Targets[i].m_Unknown14 = g_pServerDE->ReadFromMessageDWord(hRead);
	}

	m_pWeapon = 0;

	HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&m_vStart);
	g_pServerDE->WriteToMessageByte(hMessage, 0x40);
	g_pServerDE->WriteToMessageByte(hMessage, 5);
	g_pServerDE->WriteToMessageVector(hMessage, &m_vStart);
	g_pServerDE->WriteToMessageVector(hMessage, &m_vPos);
	g_pServerDE->WriteToMessageVector(hMessage, &m_vDir);
	g_pServerDE->WriteToMessageFloat(hMessage, m_fLength);
	g_pServerDE->WriteToMessageFloat(hMessage, m_VacuumTimer.GetElapsed() + m_DelayTimer.GetElapsed());
	g_pServerDE->EndMessage(hMessage);
}
