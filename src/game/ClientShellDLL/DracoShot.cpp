// DracoShot.cpp -- the dragon head that throws fire, and its flame.
//
// cshell.dll 0x20083a60 to 0x20086420. The names are ours.

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "DracoShot.h"
#include "ClientShell.h"
#include "ExternalData.h"
#include "MsgIds.h"
#include "PlayerEffects.h"
#include "Random.h"
#include "Trace.h"
#include "VectorNorm.h"
#include "WeaponMgr.h"

typedef char CheckDraco[sizeof(DracoClientWeapon) == 0x378 ? 1 : -1];
typedef char CheckFlameTube[sizeof(FlameTube) == 0x2958 ? 1 : -1];
typedef char CheckDracoShot[sizeof(DracoShot) == 0x63d4 ? 1 : -1];

#define FLAME_STEP			(1.0f/48.0f)	// seconds that a ring needs from a node to the next
#define MARK_DIST			16.0f

enum
{
	ANIM_FIRE		= 5,
	ANIM_FIRE_END	= 6
};

enum
{
	SMOKENODE_MOUTH,
	SMOKENODE_NOSTRIL1,
	SMOKENODE_NOSTRIL2,
	NUM_DRACO_SMOKE_NODES
};

static DVector s_vSmokeNodes[NUM_DRACO_SMOKE_NODES];	// 0x201c0220

float g_fDracoStartRadius = 3.0f;		// 0x20110bfc
float g_fDracoEndRadius = 20.0f;		// 0x20110c00
float g_fDracoOuterMult = 1.25f;		// 0x20110c04


DracoClientWeapon::DracoClientWeapon(CClientShell *pShell)
{
	m_pType = &g_Draco;
	SetShell(pShell);
	m_pShot = 0;
	g_ExternalData.GetFloat("Draco", "StartRadius", &g_fDracoStartRadius);
	g_ExternalData.GetFloat("Draco", "EndRadius", &g_fDracoEndRadius);
	g_ExternalData.GetFloat("Draco", "OuterMult", &g_fDracoOuterMult);
}


DracoClientWeapon::~DracoClientWeapon()
{
	HideLight();
}


void DracoClientWeapon::HideLight()
{
	ClientWeapon::HideLight();
	if(m_pShot)
		m_pShot->Remove();
	m_pShot = 0;
	StopSound(m_pType->m_pSounds[5]);
}


bool DracoClientWeapon::Select(int nWeapon, bool bSend)
{
	if(!ClientWeapon::Select(nWeapon, bSend))
		return false;
	HideLight();
	return true;
}


bool DracoClientWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;

	m_bVisible = g_pClientShell->m_pWeaponMgr->m_bShow;
	m_bFiring = false;
	m_FlashTimer.Start(0.0f);
	if(!m_pShot)
	{
		m_pShot = (DracoShot*)ShotMgr::AddShot(&g_ShotMgr, 0, SHOT_DRACO, false, NO_SHOT_ID, 1);
		if(m_pShot)
		{
			m_pShot->SetSource(this);
			m_pShot->Show(m_bVisible);
		}
	}
	return true;
}


bool DracoClientWeapon::Attack()
{
	return ClientWeapon::Attack() ? true : false;
}


void DracoClientWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	m_FlashTimer.Update(fTime);
	m_rRot = *pRot;

	if(m_bFiring)
	{
		if(m_bAttack)
		{
			if(m_nAnim != ANIM_FIRE)
				PlayAnim(m_Model.m_hObject, true, m_nModel, ANIM_FIRE);
		}
		else
			StopAttack(false);

		if(!m_FlashTimer.IsActive())
		{
			m_pShell->m_pCameraSway->StartFlash(0.9f, DVector(0.9609f * 0.08f, 0.8627f * 0.08f, 0.5019f * 0.08f));
			m_FlashTimer.Start(0.1f);
		}
	}

	if(m_SniffTimer.UpdateActive(fTime))
		AddSniffSmoke(*pRot);
	if(m_MouthTimer.UpdateActive(fTime))
		AddMouthSmoke(*pRot);

	ClientWeapon::Update(fTime, pPos, pRot);

	s_vSmokeNodes[SMOKENODE_MOUTH] = m_vMuzzle;
	char *pNode = m_Model.FindNode("#nostril1");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &s_vSmokeNodes[SMOKENODE_NOSTRIL1], pRot);
	pNode = m_Model.FindNode("#nostril2");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &s_vSmokeNodes[SMOKENODE_NOSTRIL2], pRot);
}


void DracoClientWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	ClientWeapon::Fire(-1, vPos, rRot);
	if(m_pShot)
		m_pShot->StartFire();
	m_bFiring = true;
}


bool DracoClientWeapon::CanAttack()
{
	if(m_nAnim == ANIM_FIRE || m_nAnim == ANIM_FIRE_END || m_bFiring)
		return false;
	return ClientWeapon::CanAttack();
}


void DracoClientWeapon::GetAim(DVector *pPos, DRotation *pRot)
{
	DVector vForward, vUp, vRight;
	g_pClientDE->GetObjectRotation(m_Model, pRot);
	*pPos = m_vMuzzle;
	((Rotation*)pRot)->GetVectors(&vForward, &vUp, &vRight);
	*pPos -= vForward * 15.0f;
	*pPos += vRight * 8.0f;
	*pPos -= vUp * 2.0f;
}


int DracoClientWeapon::OnOtherKey(int i, char **ppArgs, int nArgs)
{
	if(stricmp(ppArgs[i-1], "sniffeffect") == 0)
	{
		m_SniffTimer.Start(0.15f);
		return i;
	}
	if(stricmp(ppArgs[i-1], "moutheffect") == 0)
		m_MouthTimer.Start(0.4f);
	return i;
}


void DracoClientWeapon::StopAttack(bool b)
{
	ClientWeapon::StopAttack(b);
	if(m_nAnim != ANIM_FIRE_END)
	{
		PlayAnim(m_Model.m_hObject, false, m_nModel, ANIM_FIRE_END);
		m_bFiring = false;
		if(m_pShot)
			m_pShot->StopFire();
		m_MouthTimer.Start(0.25f);
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_WEAPON_STOP_ATTACK);
		g_pClientDE->EndMessage(hWrite);
	}
}


// The smoke follows the node. The number of the node is 0x28 bytes after the point.
static void GetDracoSmokePos(DVector *pPos);		// 0x20084600


void DracoClientWeapon::AddMouthSmoke(Rotation rRot)
{
	DVector vPos;
	vPos.x = vPos.y = vPos.z = 0.0f;
	if(!m_bVisible)
		return;

	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);
	SmokeSpawn smoke;
	vPos.x = Random(-0.4f, 0.4f);
	vPos.y = -0.1f;
	vPos.z = Random(-0.4f, 0.4f);
	smoke.m_vPos = vPos;
	float f = Random(0.01f, 0.05f);
	VEC_SET(smoke.m_vScale, f, f, f);
	f = Random(0.1f, 0.2f);
	VEC_SET(smoke.m_vEndScale, f, f, f);
	smoke.m_vVel = vForward * 40.0f;
	smoke.m_vAccel = -vForward * 4.0f;
	smoke.m_vAccel += DVector(0.0f, 4.0f, 0.0f);
	smoke.m_fTime = Random(0.5f, 0.7f);
	smoke.m_dwFlags = 0x2c0;
	smoke.m_pfnPath = GetDracoSmokePos;
	smoke.m_pPathUser = (void*)SMOKENODE_MOUTH;
	Particle *pParticle = smoke.Add(0);
	if(pParticle)
	{
		ObjectRef object = pParticle->m_pVisual->GetObject();
		if(object.m_hObject)
			g_pClientDE->SetObjectColor(object.m_hObject, 0.1f, 0.1f, 0.1f, 1.0f);
	}
}


void DracoClientWeapon::AddSniffSmoke(Rotation rRot)
{
	if(!m_bVisible)
		return;

	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);
	SmokeSpawn smoke;
	DVector vPos;
	vPos.x = Random(-0.1f, 0.1f);
	vPos.y = -0.1f;
	vPos.z = Random(-0.1f, 0.1f);
	smoke.m_vPos = vPos;
	float f = Random(0.005f, 0.01f);
	VEC_SET(smoke.m_vScale, f, f, f);
	f = Random(0.05f, 0.1f);
	VEC_SET(smoke.m_vEndScale, f, f, f);
	smoke.m_vVel = vForward * 28.0f;
	smoke.m_vAccel = -vForward * 4.0f;
	smoke.m_vAccel += DVector(0.0f, 4.0f, 0.0f);
	smoke.m_fTime = Random(1.0f, 1.25f);
	smoke.m_dwFlags = 0x2c0;

	smoke.m_pfnPath = GetDracoSmokePos;
	smoke.m_pPathUser = (void*)SMOKENODE_NOSTRIL1;
	Particle *pParticle = smoke.Add(0);
	if(pParticle)
	{
		ObjectRef object = pParticle->m_pVisual->GetObject();
		if(object.m_hObject)
			g_pClientDE->SetObjectColor(object.m_hObject, 0.1f, 0.1f, 0.1f, 1.0f);
	}

	smoke.m_pfnPath = GetDracoSmokePos;
	smoke.m_pPathUser = (void*)SMOKENODE_NOSTRIL2;
	pParticle = smoke.Add(0);
	if(pParticle)
	{
		ObjectRef object = pParticle->m_pVisual->GetObject();
		if(object.m_hObject)
			g_pClientDE->SetObjectColor(object.m_hObject, 0.1f, 0.1f, 0.1f, 1.0f);
	}
}


static void GetDracoSmokePos(DVector *pPos)
{
	*pPos = s_vSmokeNodes[((int*)pPos)[10]];
}


void DracoClientWeapon::OnShotGone()
{
	m_pShot = 0;
}


void DracoClientWeapon::Show(bool bShow)
{
	ClientWeapon::Show(bShow);
	m_bVisible = bShow;
	if(m_pShot)
		m_pShot->Show(bShow);
}


DracoShot::DracoShot()
	: Shot(m_Object)
{
}


DracoShot::~DracoShot()
{
	DELETE_OBJECT(m_hContainer);
}


void DracoShot::Init(va_list args)
{
	m_bOwn = va_arg(args, bool);
}


bool DracoShot::Start(bool bServer)
{
	m_bRemove = false;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_LINESYSTEMSPRITE | FLAG_SOLIDLIGHT;
	if(m_bOwn)
		create.m_Flags |= FLAG_REALLYCLOSE;
	create.m_Flags2 = 0x10;
	strcpy(create.m_SkinName, g_Draco.m_pSprites[1]);
	m_hContainer = MakeObject(&create);
	Show(true);
	m_Inner.Create(m_hContainer.m_hObject);
	m_Outer.Create(m_hContainer.m_hObject);
	return true;
}


void DracoShot::SetSource(FlameSource *pSource)
{
	m_pSource = pSource;
}


void DracoShot::StartFire()
{
	m_bOn = true;
	m_fAngle = 0.0f;
	DVector vPos;
	Rotation rRot;
	m_pSource->GetAim(&vPos, &rRot);
	BuildPath(vPos, rRot, true);

	m_Inner.Start();
	m_Inner.m_Turn.Set(Random(0.0f, 359.0f), -45.0f, 0.0f, 360.0f);
	m_Inner.m_U.Set(Random(0.0f, 1.0f), -9.0f, 0.0f, 1.0f);
	m_Inner.m_Repeat.Set(1.0f, 0.0f, 0.0f, 1.0f);
	m_Inner.m_fStartRadius = g_fDracoStartRadius;
	m_Inner.m_fEndRadius = g_fDracoEndRadius;
	m_Inner.m_fRandomUp = 1.0f;
	m_Inner.m_fRandomRight = 1.0f;
	m_Inner.m_fRandomSize = 1.0f;

	m_Outer.Start();
	m_Outer.m_Turn.Set(Random(0.0f, 359.0f), 128.0f, 0.0f, 360.0f);
	m_Outer.m_U.Set(Random(0.0f, 1.0f), -1.5f, 0.0f, 1.0f);
	m_Outer.m_Repeat.Set(1.0f, 0.0f, 0.0f, 1.0f);
	m_Outer.m_fStartRadius = g_fDracoOuterMult * m_Inner.m_fStartRadius;
	m_Outer.m_fEndRadius = g_fDracoOuterMult * m_Inner.m_fEndRadius;
	m_Outer.m_fRandomUp = 1.0f;
	m_Outer.m_fRandomRight = 1.0f;
	m_Outer.m_fRandomSize = 1.0f;
}


void DracoShot::StopFire()
{
	m_Inner.Stop();
	m_Outer.Stop();
}


void DracoShot::Remove()
{
	m_bRemove = true;
	m_pSource = 0;
	StopFire();
}


void DracoShot::UpdateShot(float fTime)
{
	if(!m_Inner.m_bActive)
	{
		if(m_bRemove)
			m_bDone = true;
		return;
	}

	m_fAngle += fTime * 1080.0f;
	if(m_fAngle >= 360.0f)
		m_fAngle -= 360.0f;

	DVector vPos;
	Rotation rRot;
	if(m_pSource)
	{
		m_pSource->GetAim(&vPos, &rRot);
		BuildPath(vPos, rRot, false);
		FindHit();
	}

	if(m_Inner.m_bActive)
		m_Inner.Update(fTime, m_pPath, m_fLength);
	if(m_Outer.m_bActive)
		m_Outer.Update(fTime, m_pPath, m_fLength);
	UpdateHit(fTime);
	g_pClientDE->SetObjectPos(m_hContainer, &m_pPath->m_vPos);
}


// The same as dracoFlameFx_t::BuildPath of the server.
void DracoShot::BuildPath(DVector vPos, DRotation rRot, bool bNew)
{
	DVector vForward, vUp;
	float fDrop = 0.0f;
	float fStep = ((float)sin(DEG_TO_RAD(m_fAngle)) * 100.0f + 1000.0f) * FLAME_STEP;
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
		fDrop += 20.0f * FLAME_STEP;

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


// Finds where the flame hits the world. The server does the damage.
void DracoShot::FindHit()
{
	int i = 0;
	do
	{
		// Put nodes that are nearly in line together. They become one ray.
		FlameNode *pNode = &m_pPath[i];
		int n = i + 8;
		i += 4;

		DVector vStart = pNode->m_vPos;
		DVector vDelta = m_pPath[i].m_vPos - vStart;
		DVector vDir = pNode->m_vDir;
		float fLeft = VEC_MAG(vDelta);

		while(n < FLAME_NODES - 1)
		{
			DVector vNode = pNode->m_vPos;
			DVector vTo = m_pPath[n].m_vPos - vNode;
			float fLength = VEC_MAG(vTo);
			Normalize(&vTo);
			if(vTo.Dot(pNode->m_vDir) > 0.9848f)
				break;

			vDir = vTo;
			fLeft = fLength;
			n += 4;
		}

		TraceInfo hit;
		hit.TraceDir(pNode->m_vPos, vDir, fLeft, IGNORE_NONSOLID | INTERSECT_HPOLY | 0x08, FilterObject, 0, 0x4043);
		if(hit.m_fFraction != 1.0f)
		{
			// Find the node where the flame hits. The nodes after it are off.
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
			return;
		}
		i = n - 4;
	}
	while(i < FLAME_NODES - 1);
}


// Makes marks and smoke where the flame hits the world.
void DracoShot::UpdateHit(float fTime)
{
	m_MarkTimer.Update(fTime);
	m_SmokeTimer.Update(fTime);
	if(m_bHit)
	{
		if(!m_Inner.m_pRings[m_nHitNode] && !m_Outer.m_pRings[m_nHitNode])
			m_bHit = false;
	}
	if(!m_bHit)
		return;

	DVector vSide;
	Rotation rRot;
	if(m_vHitNormal.y != 1.0f && m_vHitNormal.y != -1.0f)
	{
		vSide.Init(m_vHitNormal.z, 0.0f, -m_vHitNormal.x);
	}
	else
	{
		vSide.Init(1.0f, 0.0f, 0.0f);
	}
	DVector vUp;
	CrossVec(&vUp, &m_vHitNormal, &vSide);
	rRot.Align(&m_vHitNormal, &vUp);

	DVector vLast = m_vLastMark;
	DVector vDelta = m_vHitPos - vLast;
	if(!m_MarkTimer.IsActive() || VEC_MAG(vDelta) > MARK_DIST)
	{
		float fScale = Random(0.4f, 0.6f);
		GrowingMark *pMark = AddGrowingMark(m_vHitPos, m_vHitNormal, g_Draco.m_pSprites[2], m_hHitPoly, 14,
			Random(8.0f, 12.0f), fScale, fScale);
		if(pMark)
		{
			DDWORD dwFlags = g_pClientDE->GetObjectFlags(pMark->m_Object.m_hObject);
			g_pClientDE->SetObjectFlags(pMark->m_Object.m_hObject, dwFlags & ~0x10);
		}
		m_MarkTimer.Start(0.1f);
		m_vLastMark = m_vHitPos;
	}

	vLast = m_vLastSmoke;
	vDelta = m_vHitPos - vLast;
	if(!m_SmokeTimer.IsActive() || VEC_MAG(vDelta) > MARK_DIST)
	{
		SmokeSpawn smoke;
		DVector vSideMove = vSide * Random(-4.0f, 4.0f);
		DVector vUpMove = vUp * Random(-4.0f, 4.0f);
		smoke.m_vPos = m_vHitPos + m_vHitNormal * Random(2.0f, 6.0f) + vSideMove + vUpMove;
		smoke.m_Filename.Set(g_Draco.m_pSprites[3]);
		float fScale = Random(0.25f, 0.4f);
		VEC_SET(smoke.m_vScale, fScale, fScale, fScale);
		fScale = Random(0.75f, 1.0f);
		VEC_SET(smoke.m_vEndScale, fScale, fScale, fScale);
		VEC_SET(smoke.m_vAccel, 0.0f, 0.0f, 0.0f);
		if(m_vHitNormal.y == 1.0f)
		{
			smoke.m_vAccel.x = Random(-10.0f, -20.0f);
			smoke.m_vAccel.z = Random(-10.0f, -20.0f);
		}
		else
			smoke.m_vAccel.y = Random(-10.0f, -20.0f);
		smoke.m_fTime = 1.0f;
		smoke.m_dwFlags = 0x18;

		Particle *pParticle = smoke.Add(0);
		if(pParticle)
		{
			ObjectRef object = pParticle->m_pVisual->GetObject();
			g_pClientDE->SetObjectRotation(object.m_hObject, &rRot);
		}
		m_SmokeTimer.Start(0.1f);
		m_vLastSmoke = m_vHitPos;
	}
}


void DracoShot::OnClear()
{
	if(m_pSource)
		m_pSource->OnShotGone();
}


void DracoShot::Show(bool bShow)
{
	m_bShow = bShow;
	m_Inner.Show(bShow);
	m_Outer.Show(bShow);
}


void FlameTube::Create(ObjectRef container)
{
	for(int i=0; i < FLAME_RINGS; i++)
	{
		m_pRings[i] = 0;
		m_Rings[i].Create(container);
	}
	m_bActive = false;
	m_bEmit = false;
}


void FlameTube::Start()
{
	m_bActive = true;
	m_bEmit = true;
	m_Turn.Set(0.0f, 0.0f, 0.0f, 360.0f);
	m_U.Set(0.0f, 0.0f, 0.0f, 1.0f);
	m_Repeat.Set(1.0f, 0.0f, 0.0f, 1.0f);
	m_fStartRadius = 10.0f;
	m_fEndRadius = 100.0f;
	m_StartColor = StripColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_EndColor = StripColor(0.0f, 0.0f, 0.0f, 0.0f);
	m_fRandomUp = 0.0f;
	m_fRandomRight = 0.0f;
	m_fRandomSize = 0.0f;
}


void FlameTube::Stop()
{
	m_bEmit = false;
}


void FlameTube::Update(float fTime, FlameNode *pPath, float fLength)
{
	float fLeft = fTime;
	while(fLeft > 0.0f)
	{
		float fStep;
		if(fLeft > FLAME_STEP)
			fStep = FLAME_STEP;
		else
			fStep = fLeft;

		// Each step moves the rings to the next node, also if the step is short.
		MoveRings();
		if(m_bEmit)
			AddRing(pPath);
		m_Turn.Update(fStep);
		m_U.Update(fStep);
		m_Repeat.Update(fStep);
		fLeft -= fStep;
	}
	UpdateRings(fTime, pPath, fLength);
}


// fTime is not used.
void FlameTube::UpdateRings(float fTime, FlameNode *pPath, float fLength)
{
	m_bActive = false;
	float fDist = fLength;
	float fNext = fLength / fLength;
	for(int i=FLAME_RINGS-1; i >= 0; i--)
	{
		float fEnd = fNext;
		FlameRing *pRing = m_pRings[i];
		FlameNode *pNode = &pPath[i];
		fDist -= pNode->m_fLength;
		fNext = fDist / fLength;
		float fStart = fNext;
		if(!i)
			fStart = 0.0f;
		if(!pRing)
			continue;

		pRing->m_Start.m_vCenter = pNode->m_vPos;
		pRing->m_Start.m_vRight = pNode->m_vRight;
		pRing->m_Start.m_vUp = pNode->m_vUp;
		if(i && m_pRings[i-1])
		{
			pRing->m_Start.m_fWidth = pRing->m_Start.m_fHeight =
				(m_fEndRadius - m_fStartRadius) * fStart * fStart + pRing->m_fSize + m_fStartRadius;
			pRing->m_Start.m_vCenter += pRing->m_Start.m_vUp * pRing->m_fUp + pRing->m_Start.m_vRight * pRing->m_fRight;
		}
		else
			pRing->m_Start.m_fWidth = pRing->m_Start.m_fHeight = 0.01f;
		pRing->m_Start.m_fAngle = m_Turn.GetValue();

		if(i != FLAME_RINGS-1 && m_pRings[i+1])
			pRing->m_End = m_pRings[i+1]->m_Start;
		else
		{
			pRing->m_End.m_vCenter = pPath[i+1].m_vPos;
			pRing->m_End.m_vRight = pNode[1].m_vRight;
			pRing->m_End.m_vUp = pNode[1].m_vUp;
			// This is never true: the test before has the same condition.
			if(i != FLAME_RINGS-1 && m_pRings[i+1])
			{
				pRing->m_End.m_fWidth = pRing->m_End.m_fHeight =
					(m_fEndRadius - m_fStartRadius) * fEnd * fEnd + pRing->m_fSize + m_fStartRadius;
				pRing->m_End.m_vCenter += pRing->m_End.m_vUp * pRing->m_fUp + pRing->m_End.m_vRight * pRing->m_fRight;
			}
			// This reads the first node of the line, not the node of the ring.
			else if(pPath->m_bHit)
			{
				pRing->m_End.m_fWidth = pRing->m_End.m_fHeight =
					(m_fEndRadius - m_fStartRadius) * fEnd * fEnd + pRing->m_fSize + m_fStartRadius;
				pRing->m_End.m_vCenter = pRing->m_Start.m_vCenter + pPath->m_vDir * pPath->m_fHitDist;
			}
			else
			{
				pRing->m_End.m_fWidth = pRing->m_End.m_fHeight = 0.01f;
				pRing->m_End.m_vCenter = pRing->m_Start.m_vCenter;
			}
			pRing->m_End.m_fAngle = m_Turn.GetValue();
		}
		if(!i || !m_pRings[i-1])
			pRing->m_Start.m_vCenter = pRing->m_End.m_vCenter;

		PolyStrip *pStrip = &pRing->m_Strip;
		pStrip->DeleteAll();
		if(pNode->m_bHit && pNode->m_fHitDist == 0.0f)
			continue;
		if(!m_bShow)
			continue;

		StripColor start, end;
		start.m_Color[0] = (m_EndColor.m_Color[0] - m_StartColor.m_Color[0]) * fStart + m_StartColor.m_Color[0];
		start.m_Color[1] = (m_EndColor.m_Color[1] - m_StartColor.m_Color[1]) * fStart + m_StartColor.m_Color[1];
		start.m_Color[2] = (m_EndColor.m_Color[2] - m_StartColor.m_Color[2]) * fStart + m_StartColor.m_Color[2];
		start.m_Color[3] = (m_EndColor.m_Color[3] - m_StartColor.m_Color[3]) * fStart + m_StartColor.m_Color[3];
		end.m_Color[0] = (m_EndColor.m_Color[0] - m_StartColor.m_Color[0]) * fEnd + m_StartColor.m_Color[0];
		end.m_Color[1] = (m_EndColor.m_Color[1] - m_StartColor.m_Color[1]) * fEnd + m_StartColor.m_Color[1];
		end.m_Color[2] = (m_EndColor.m_Color[2] - m_StartColor.m_Color[2]) * fEnd + m_StartColor.m_Color[2];
		end.m_Color[3] = (m_EndColor.m_Color[3] - m_StartColor.m_Color[3]) * fEnd + m_StartColor.m_Color[3];
		pStrip->m_Corners[0].SetColor(start);
		pStrip->m_Corners[1].SetColor(end);
		pStrip->m_Corners[2].SetColor(start);
		pStrip->m_Corners[3].SetColor(end);
		pStrip->m_fU = m_Repeat.GetValue() * fStart + m_U.GetValue();
		pStrip->m_fScaleU = m_Repeat.GetValue() * fEnd + m_U.GetValue() - pStrip->m_fU;
		pStrip->AddCylinder(&pRing->m_Start, &pRing->m_End);
		m_bActive = true;
	}
}


void FlameTube::MoveRings()
{
	if(m_pRings[FLAME_RINGS-1])
		m_pRings[FLAME_RINGS-1]->Stop();
	memmove(&m_pRings[1], &m_pRings[0], (FLAME_RINGS-1) * sizeof(FlameRing*));
	m_pRings[0] = 0;
}


void FlameTube::AddRing(FlameNode *pPath)
{
	for(int i=0; i < FLAME_RINGS; i++)
	{
		if(!m_Rings[i].m_bActive)
			break;
	}
	if(i < FLAME_RINGS)
	{
		FlameRing *pRing = &m_Rings[i];
		m_pRings[0] = pRing;
		pRing->Start();
		pRing->m_Start.m_vRight = pPath->m_vRight;
		pRing->m_Start.m_fWidth = pRing->m_Start.m_fHeight = m_fStartRadius;
		if(!m_pRings[1])
		{
			pRing->m_End.m_vRight = pPath->m_vRight;
			pRing->m_End.m_fWidth = pRing->m_End.m_fHeight = m_fStartRadius;
		}
		pRing->m_fUp = Random(-m_fRandomUp, m_fRandomUp);
		pRing->m_fRight = Random(-m_fRandomRight, m_fRandomRight);
		pRing->m_fSize = Random(-m_fRandomSize, m_fRandomSize);
	}
}


void FlameTube::Show(bool bShow)
{
	m_bShow = bShow;
}


void FlameRing::Create(ObjectRef container)
{
	m_Strip.SetMax(6);
	m_Strip.SetContainer(container);
	m_bActive = false;
}


void FlameRing::Start()
{
	m_bActive = true;
	m_fUp = 0.0f;
	m_fRight = 0.0f;
	m_fSize = 0.0f;
}


void FlameRing::Stop()
{
	m_Strip.DeleteAll();
	m_bActive = false;
}


void LoopValue::Set(float fValue, float fSpeed, float fMin, float fMax)
{
	m_fValue = fValue;
	m_fSpeed = fSpeed;
	m_fMin = fMin;
	m_fMax = fMax;
	m_fRange = fMax - fMin;
}


void LoopValue::Update(float fTime)
{
	if(m_fSpeed == 0.0f)
		return;

	float fMove = fTime * m_fSpeed;
	if(fMove > m_fRange)
		fMove = m_fRange;
	else if(fMove < -m_fRange)
		fMove = -m_fRange;
	m_fValue += fMove;
	if(m_fValue >= m_fMax)
		m_fValue -= m_fRange;
	if(m_fValue < m_fMin)
		m_fValue += m_fRange;
}
