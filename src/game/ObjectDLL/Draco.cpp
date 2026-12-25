// Draco.cpp -- the flame weapon of the Demon.
//
// object.lto 0x10054c80 to 0x10056170. The names are ours, but for
// dracoFlameFx_t.

#include <math.h>
#include "Draco.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "RayCast.h"
#include "VectorNorm.h"

#define FLAME_UPDATE	0.05f

static WeaponModel g_DracoModels[] =
{
	{
		"models/weapons/draco/draco.abc",
		"skins/weapons/draco/draco.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {"amba"}, {"ambc"},
			{"attack2"}, {"attack3"}, {WEAPONLIST_END}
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

static char *g_DracoSprites[] =
{
	"",
	"sprites/weapons/draco/flame.spr",
	"sprites/weapons/draco/scorch.spr",
	"sprites/weapons/draco/dracohit.spr",
	WEAPONLIST_END
};

static char *g_DracoSounds[] =
{
	0,
	0,
	"sounds/weapons/draco/attack.wav",
	0,
	0,
	"sounds/weapons/draco/attackloop.wav",
	"sounds/weapons/draco/ready.wav",
	"sounds/weapons/draco/away.wav",
	"sounds/weapons/draco/attackdone.wav",
	WEAPONLIST_END
};


DracoType g_Draco;


// The constructor writes to the global object, not to this.
DracoType::DracoType()
{
	g_Draco.m_nID = ITEM_DRACO;
	g_Draco.m_nAmmo = 17;
	g_Draco.m_Unknown08 = 3;
	g_Draco.m_Unknown0c = false;
	g_Draco.m_Unknown10 = 0;
	g_Draco.m_Unknown20 = DVector(1.0f, 1.0f, 1.0f);
	g_Draco.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Draco.m_Unknown44 = 0.1f;
	g_Draco.m_Unknown4c = 0.0f;
	g_Draco.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Draco.m_Unknown5c = DVector(-0.25f, 0.0f, -0.25f);
	g_Draco.m_Unknown68 = DVector(0.25f, 0.0f, 0.25f);
	g_Draco.m_Unknown74 = 0.0f;
	g_Draco.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Draco.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknown90 = 0.25f;
	g_Draco.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Draco.m_Unknownb8 = 0.1f;
	g_Draco.m_Unknownbc = 1;
	g_Draco.m_Unknownc0 = 0;
	g_Draco.m_Unknownc4 = 0;
	g_Draco.m_nAmmoPerShot = 1;
	g_Draco.m_nShots = 10;
	g_Draco.m_fStepTime = 0.01f;
	g_Draco.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_fReach = 100.0f;
	g_Draco.m_fMinDamage = 2.0f;
	g_Draco.m_fMaxDamage = 8.0f;
	g_Draco.m_Unknownf0 = false;
	g_Draco.m_Unknownf1 = false;
	g_Draco.m_fRefireTime = 0.1f;
	g_Draco.m_pModels = g_DracoModels;
	g_Draco.m_pSprites = g_DracoSprites;
	g_Draco.m_pSounds = g_DracoSounds;
	ClearAnims();
}


BEGIN_CLASS(dracoFlameFx_t)
END_CLASS_DEFAULT_FLAGS(dracoFlameFx_t, CBaseClass, NULL, NULL, CF_HIDDEN)


DracoWeapon::DracoWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_Draco;
	SetPlayer(pPlayer);
	m_pFlame = 0;
}


void DracoWeapon::Unknown0()
{
	if(m_pFlame)
	{
		m_pFlame->Remove();
		m_pFlame = 0;
	}
}


bool DracoWeapon::Select(int nWeapon, bool bSend)
{
	if(!PlayerWeapon::Select(nWeapon, bSend))
		return false;

	Unknown0();
	return true;
}


bool DracoWeapon::SelectReady(bool bSend)
{
	if(!PlayerWeapon::SelectReady(bSend))
		return false;

	if(!m_pFlame)
	{
		m_pFlame = dracoFlameFx_t::Make(m_pPlayer);
		if(m_pFlame)
			m_pFlame->SetSource(this);
	}
	m_bFire = false;
	m_fAmmo = 0.0f;
	return true;
}


bool DracoWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	if(m_pFlame && !m_pFlame->m_bOn)
		m_pFlame->Start();
	m_bFire = true;
	return true;
}


void DracoWeapon::StopAttack()
{
	if(m_pFlame)
		m_pFlame->Stop();
	m_bFire = false;
}


void DracoWeapon::Update(float fTime)
{
	PlayerWeapon::Update(fTime);

	if(!m_bFire)
		return;

	if(!g_bFreeAmmo)
	{
		int nPerSecond = m_pType->m_nAmmoPerShot;
		if(GetAmmo() < nPerSecond)
			return;

		m_fAmmo += nPerSecond * fTime;
		if(m_fAmmo >= 1.0f)
		{
			int nUse = (int)m_fAmmo;
			UseAmmo(nUse);
			m_fAmmo -= nUse;
		}
	}

	double fWhole;
	m_pPlayer->m_fCharge = (float)modf(m_pPlayer->m_ChaosHeartTimer.GetElapsed(), &fWhole);
}


void DracoWeapon::GetAim(DVector *pPos, DRotation *pRot)
{
	*pPos = m_pPlayer->m_vAimPos;
	*pRot = m_pPlayer->m_rAimRot;
}


IMPLEMENT_GAMECLASS(dracoFlameFx_t)


dracoFlameFx_t* dracoFlameFx_t::Make(CPlayerObj *pPlayer)
{
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_NORMAL;
	dracoFlameFx_t *pFlame = dracoFlameFx_t::Create(&create);

	if(pFlame)
	{
		g_pServerDE->SetNextUpdate(pFlame->m_hObject, FLAME_UPDATE);
		pFlame->m_pPlayer = pPlayer;
		pFlame->m_pWeapon = pPlayer->m_pWeapon;
		pFlame->m_fLastTime = g_pServerDE->GetTime();
	}

	return pFlame;
}


dracoFlameFx_t::dracoFlameFx_t() : CBaseClass(OT_NORMAL)
{
	m_bRemove = false;
	m_bOn = false;
}


dracoFlameFx_t::~dracoFlameFx_t()
{
}


void dracoFlameFx_t::SetSource(AimSource *pSource)
{
	m_pSource = pSource;
}


void dracoFlameFx_t::Start()
{
	m_bOn = true;
	m_fAngle = 0.0f;
	m_pWeapon->m_Counter.Start();
	m_ShotTimer.Start(0.5f);

	DVector vPos;
	Rotation rRot;
	m_pSource->GetAim(&vPos, &rRot);
	BuildPath(vPos, rRot, true);
}


void dracoFlameFx_t::Stop()
{
	m_bOn = false;
	m_pWeapon->m_Counter.Stop();
}


void dracoFlameFx_t::Update()
{
	float fNow = g_pServerDE->GetTime();
	float fTime = fNow - m_fLastTime;
	m_fLastTime = fNow;

	if(m_bOn && m_ShotTimer.IsDone(fTime))
	{
		m_ShotTimer.Start(0.5f - m_ShotTimer.m_fOver);
		m_pWeapon->m_Counter.Stop();
		m_pWeapon->m_Counter.Start();
	}

	g_pServerDE->SetNextUpdate(m_hObject, FLAME_UPDATE);

	if(!m_bOn)
	{
		if(m_bRemove)
			g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	m_fAngle += fTime * 1080.0f;
	if(m_fAngle >= 360.0f)
		m_fAngle -= 360.0f;

	DVector vPos;
	Rotation rRot;
	m_pSource->GetAim(&vPos, &rRot);
	BuildPath(vPos, rRot, false);
	DamageObjects(fTime);
	Unknown_1009c0e0();
}


// Makes the line of the flame. The flame falls. The new line follows the old
// line: the end of the flame is slower than its start.
void dracoFlameFx_t::BuildPath(DVector vPos, DRotation rRot, bool bNew)
{
	DVector vForward, vUp;
	float fDrop = 0.0f;
	float fStep = ((float)sin(DEG_TO_RAD(m_fAngle)) * 100.0f + 1000.0f) * (1.0f/48.0f);
	((Rotation*)&rRot)->GetVectors(&vForward, &vUp, &m_vRight);

	FlameNode *pOld = 0;
	if(bNew)
		m_pPath = m_Paths[0];
	else if(m_pPath == m_Paths[0])
	{
		pOld = m_Paths[0];
		m_pPath = m_Paths[1];
	}
	else
	{
		m_pPath = m_Paths[0];
		pOld = m_Paths[1];
	}

	FlameNode *pNode = m_pPath;
	m_fLength = 0.0f;

	for(int i = 0; i < FLAME_NODES; i++)
	{
		float fFollow = i * (1.0f/FLAME_NODES);
		pNode->m_vPos = vPos;

		DVector vStart = pNode->m_vPos;
		DVector vStep;
		VEC_MULSCALAR(vStep, vForward, fStep);
		VEC_ADD(vPos, vPos, vStep);
		vPos.y -= fDrop;
		pNode->m_vDir = vPos - vStart;
		pNode->m_fLength = VEC_MAG(pNode->m_vDir);
		Normalize(&pNode->m_vDir);

		pNode->m_vRight = m_vRight;
		CrossVec(&pNode->m_vUp, &pNode->m_vDir, &m_vRight);
		pNode->m_vUp = -pNode->m_vUp;
		pNode->m_bHit = false;
		m_fLength += pNode->m_fLength;
		fDrop += 20.0f * (1.0f/48.0f);

		if(!bNew)
		{
			DVector vNode = pNode->m_vPos;
			DVector vDelta = pOld->m_vPos - vNode;
			pOld++;
			pNode->m_vPos += vDelta * 0.85f * fFollow;
		}
		pNode++;
	}

	m_bHit = false;
}


void dracoFlameFx_t::DamageObjects(float fTime)
{
	HOBJECT hPlayer = m_pPlayer->m_hObject;
	HOBJECT hWorld = g_pServerDE->GetWorldObject();

	int i = 0;
	do
	{
		// Put nodes that are nearly in line together. They become one ray.
		FlameNode *pNode = &m_pPath[i];
		DVector vDir(0.0f, 0.0f, 0.0f);
		float fLeft = 0.0f;
		i += 8;

		if(i < FLAME_NODES - 1)
		{
			DVector vStart = pNode->m_vPos;
			DVector vDelta;
			VEC_SUB(vDelta, m_pPath[i].m_vPos, vStart);
			vDir = pNode->m_vDir;
			fLeft = VEC_MAG(vDelta);

			while(i < FLAME_NODES - 1)
			{
				DVector vNode = pNode->m_vPos;
				DVector vTo;
				vTo = m_pPath[i].m_vPos - vNode;
				float fLength = VEC_MAG(vTo);
				Normalize(&vTo);
				if(VEC_DOT(vTo, pNode->m_vDir) > 0.9848f)
					break;

				vDir = vTo;
				fLeft = fLength;
				i += 4;
			}
		}

		DVector vPos = pNode->m_vPos;
		while(!m_bHit && fLeft > 0.0f)
		{
			RayHit hit;
			hit.Cast(vPos, vDir, fLeft, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY, FilterObject, hPlayer, 0x4443);

			CBaseClass *pHit = GetObjectOf(hit.m_hObject);
			if(pHit)
			{
				DamageInfo damage(g_Draco.GetDamage() * fTime, pNode->m_vDir, hit.m_vPoint, 0, hPlayer, 4, 0);
				m_pWeapon->DoDamage(pHit, &damage);
			}

			if(hit.m_hObject == hWorld)
			{
				// Find the node where the flame hits the world. The nodes after it are off.
				float fDist = hit.m_fDist;
				while(pNode < &m_pPath[FLAME_NODES - 2])
				{
					if(fDist < pNode->m_fLength)
						break;
					fDist -= pNode->m_fLength;
					pNode++;
				}

				if(pNode < &m_pPath[FLAME_NODES - 2])
				{
					m_bHit = true;
					m_vHitPos = hit.m_vPoint;
					m_vHitNormal = hit.m_Plane.m_Normal;
					m_hHitPoly = hit.m_hPoly;
					m_nHitNode = pNode - m_pPath;

					pNode->m_bHit = true;
					pNode->m_fHitDist = fDist;
					pNode->m_vHitPos = hit.m_vPoint;
					pNode->m_vHitNormal = hit.m_Plane.m_Normal;
					pNode++;
					for(; pNode < &m_pPath[FLAME_NODES - 2]; pNode++)
					{
						pNode->m_bHit = true;
						pNode->m_fHitDist = 0.0f;
					}
				}
			}

			fLeft -= hit.m_fDist;
			vPos = hit.m_vPoint;
		}

		if(m_bHit)
			break;
		i -= 4;
	}
	while(i < FLAME_NODES - 1);
}


void dracoFlameFx_t::Remove()
{
	m_bRemove = true;
	Stop();
}


void dracoFlameFx_t::Unknown_1009c0e0()
{
}
