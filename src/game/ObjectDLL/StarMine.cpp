// StarMine.cpp -- CStarMine, a skull that Stargrave drops and that goes to the nearest player.
//
// object.lto 0x10006af0 to 0x10007900. The names are ours, but for the name of the class.

#include "StarMine.h"
#include "BossCommon.h"
#include "CharMgr.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "Random.h"
#include "Stargrave.h"

#define MINE_GRAVITY	-2400.0f
#define MINE_HEIGHT		72.0f
#define MINE_SPEED		120.0f
#define MINE_RADIUS		192.0f


BEGIN_CLASS(CStarMine)
END_CLASS_DEFAULT_FLAGS(CStarMine, CStarburst, NULL, NULL, CF_HIDDEN)


CStarMine* CStarMine::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CStarMine");
	return (CStarMine*)g_pServerDE->CreateObject(hClass, pStruct);
}


CStarMine::CStarMine()
{
	m_fHealth = 75.0f;
	m_fHoverAngle = 0.0f;
	m_bHover = false;
}


CStarMine::~CStarMine()
{
}


// The position after fTime. (0x10006f60)
inline void MovePoint(DVector *pPos, DVector *pVel, float fTime, DVector *pOut)
{
	DVector vMove;
	VEC_MULSCALAR(vMove, *pVel, fTime);
	VEC_ADD(*pOut, *pPos, vMove);
}


// How a thrown object flies to pTo: it does not go more than 1024 units. (0x10006fb0)
inline void CalcThrow(float *pDist, float *pMove, float *pSpeed, float *pTime, DVector *pFrom, DVector *pTo, DVector *pDiff)
{
	VEC_SUB(*pDiff, *pTo, *pFrom);
	*pDist = VEC_MAG(*pDiff);
	if(*pDist > 1024.0f)
		*pMove = 1024.0f;
	else
		*pMove = *pDist;
	*pSpeed = *pMove * 1.25f;
	*pTime = *pMove / *pSpeed;
}


CStarMine* CStarMine::Spawn(HOBJECT hOwner, HOBJECT hTarget, DVector *pPos)
{
	ObjectCreate create;

	*create.m_pPos = *pPos;

	CStarMine *pMine = Create(&create);
	if(!pMine)
		return 0;

	DVector vSpin;
	vSpin.x = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	vSpin.y = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	vSpin.z = Random(0.0f, MATH_PI*4.0f) - MATH_CIRCLE;
	AddSpinSprite(pMine, &vSpin, SPR_LIGHTNING);

	pMine->m_hTarget.Set(hTarget);
	pMine->m_fSpeed = 0.0f;
	pMine->m_fDamage = 2.5f;
	pMine->m_hOwner.Set(hOwner);

	DVector vTarget, vTargetVel, vNewTarget, vDiff, vVel;
	float fDist, fMove, fSpeed, fTime;

	g_pServerDE->GetObjectPos(hTarget, &vTarget);
	g_pServerDE->GetVelocity(hTarget, &vTargetVel);
	CalcThrow(&fDist, &fMove, &fSpeed, &fTime, pPos, &vTarget, &vDiff);
	MovePoint(&vTarget, &vTargetVel, fTime, &vNewTarget);
	CalcThrow(&fDist, &fMove, &fSpeed, &fTime, pPos, &vNewTarget, &vDiff);

	float fScale = 1.0f / fDist * fSpeed;
	vVel.x = vDiff.x * fScale;
	vVel.z = vDiff.z * fScale;
	vVel.y = ((vTarget.y - pPos->y) - 0.5f*MINE_GRAVITY*fTime*fTime) / fTime;
	g_pServerDE->Physics()->SetVelocity(pMine->m_hObject, &vVel);
	return pMine;
}


void CStarMine::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 3)
		return;

	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	pCreate->SetFilename("Models/Decos/Skull1.abc");
	pCreate->SetSkinName("Skins/Decos/starskull.dtx");
	*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE | FLAG_SOLID | FLAG_BOXPHYSICS | FLAG_TOUCH_NOTIFY;
}


void CStarMine::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
	m_fEndTime = g_pServerDE->GetTime() + 15.0f;
	m_fNextBeam = g_pServerDE->GetTime() + 0.1f;

	DVector vMin(-16.0f, -16.0f, -16.0f);
	DVector vMax(16.0f, 16.0f, 16.0f);
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	SetClipFlags(0x40);
	SetClipToFlags(0x4003);
	g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 1.0f);

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	m_Sound.PlayLoop("sounds/monsters/stargrave/orbitloop.wav", m_hObject, 0, 1);
}


void CStarMine::Update()
{
	float fTime = g_pServerDE->GetTime();
	float fDelta = fTime - m_fLastTime;
	m_fLastTime = fTime;

	if(fTime > m_fEndTime || !m_hTarget.m_hObject)
	{
		Destroy(true);
		return;
	}

	DVector vPos, vVel;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
	CStargrave *pStargrave = CStargrave::FromHandle(m_hOwner.m_hObject);
	float fVelY = vVel.y - fDelta * -MINE_GRAVITY;

	if(pStargrave && (pStargrave->m_nStage == 1 || pStargrave->m_nStage == 3 || pStargrave->m_nStage == 5))
	{
		Destroy(false);
		return;
	}

	if(!m_bHover && vPos.y > MINE_HEIGHT && fVelY * fDelta + vPos.y > MINE_HEIGHT)
	{
		vVel.y = fVelY;
		g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
	}
	else
	{
		if(!m_bHover)
		{
			vPos.y = MINE_HEIGHT;
			g_pServerDE->SetObjectPos(m_hObject, &vPos);
			m_fHoverAngle = MATH_PI;
			m_bHover = true;
		}

		m_fHoverAngle += fDelta * MATH_PI;
		if(m_fHoverAngle > MATH_CIRCLE)
			m_fHoverAngle -= MATH_CIRCLE;
		vPos.y = (float)sin(m_fHoverAngle) * 32.0f + MINE_HEIGHT;
		g_pServerDE->SetObjectPos(m_hObject, &vPos);
		vVel.y = 0.0f;
		g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
		VEC_NORM(vVel);

		ObjectRef hPlayer = GetNearestPlayer();
		DVector vPlayer, vTo;
		g_pServerDE->GetObjectPos(hPlayer.m_hObject, &vPlayer);
		vTo.x = vPlayer.x - vPos.x;
		vTo.y = 0.0f;
		vTo.z = vPlayer.z - vPos.z;
		VEC_NORM(vTo);
		TurnDirection(&vVel, &vTo, MATH_HALFPI, fDelta, &vVel);
		VEC_MULSCALAR(vVel, vVel, MINE_SPEED);
		g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
	}

	if(fTime >= m_fNextBeam && pStargrave && pStargrave->m_nStage != 1 && pStargrave->m_nStage != 3 && pStargrave->m_nStage != 5)
	{
		HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
		while(hPlayer)
		{
			DVector vPlayer;
			g_pServerDE->GetObjectPos(hPlayer, &vPlayer);
			if(VEC_DISTSQR(vPlayer, vPos) < MINE_RADIUS*MINE_RADIUS)
			{
				StartNodeBeam(m_hObject, "root", m_hTarget, "root", SPR_LIGHTNING, 0x150);
				DamageInfo damage(Random(m_fDamage * 0.5f, m_fDamage), g_vUp, vPos, m_hObject, m_hOwner, 0, 8);
				CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
				if(pPlayer)
					pPlayer->Unknown20(&damage);

				SoundInfo sound;
				sound.Play3D("sounds/monsters/stargrave/elecloop.wav", &vPos, 2, 2, 0);
			}
			hPlayer = g_pCharMgr->GetNext(0);
		}
		m_fNextBeam = fTime + 0.1f;
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CStarMine::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;

	g_pServerDE->GetLastCollision(&info);

	if(info.m_hObject && (info.m_Plane.m_Normal.x != 0.0f || info.m_Plane.m_Normal.y != 0.0f || info.m_Plane.m_Normal.z != 0.0f))
	{
		// The two paths are the same in retail.
		if(info.m_hObject == m_hOwner)
			g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
		else
			g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	}
}


void CStarMine::Destroy(bool bEffect)
{
	if(m_hOwner.m_hObject)
	{
		CStargrave *pStargrave = CStargrave::FromHandle(m_hOwner.m_hObject);
		if(pStargrave)
			pStargrave->m_nMines--;
	}

	if(bEffect == true)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		AddBurst(&vPos, SPR_LIGHTNING, 2.0f, 1);
		SoundInfo sound;
		sound.Play3D("sounds/monsters/stargrave/elecpopbig.wav", &vPos, 1, 1, 0);
	}

	g_pServerDE->RemoveObject(m_hObject);
	m_Sound.Stop();
}


void CStarMine::Unknown20(DamageInfo *pDamage)
{
	m_fHealth -= pDamage->m_fDamage;
	if(m_fHealth <= 0.0f)
		Destroy(true);
}


ObjectRef CStarMine::GetNearestPlayer()
{
	float fNearest = 9999999.0f;
	HOBJECT hNearest = 0;
	DVector vPos;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
	while(hPlayer)
	{
		DVector vPlayer;
		g_pServerDE->GetObjectPos(hPlayer, &vPlayer);
		float fZ = vPlayer.z - vPos.z;
		float fX = vPlayer.x - vPos.x;
		float fDist = fX*fX + fZ*fZ;
		if(fDist < fNearest)
		{
			fNearest = fDist;
			hNearest = hPlayer;
		}
		hPlayer = g_pCharMgr->GetNext(0);
	}
	return hNearest;
}
