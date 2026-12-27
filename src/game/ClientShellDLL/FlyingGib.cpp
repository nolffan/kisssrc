// FlyingGib.cpp -- see FlyingGib.h
//
// cshell.dll 0x2005ec00 to 0x20060340.

#include <math.h>
#include <stdlib.h>
#include "FlyingGib.h"
#include "Canvas.h"
#include "ConsoleValue.h"
#include "GoreSetting.h"
#include "ObjectCreate.h"
#include "ParticleSpawn.h"
#include "Random.h"
#include "Rotation.h"
#include "WallMark.h"

#define GIB_FLAGS			0x32009
#define GIB_FADESPEED		0.5f
#define SPLAT_DISTANCE		8.0f

FlyingGibCreator	g_FlyingGibs;
static SfxRegister	g_RegisterFlyingGibs(SFX_FLYINGGIB, &g_FlyingGibs);

int					g_nGibs;

static char *s_pSplats[5] =						// 0x2010e124
{
	"sprites/surface/Splat1.spr",
	"sprites/surface/Splat2.spr",
	"sprites/surface/Splat3.spr",
	"sprites/surface/Splat4.spr",
	"sprites/surface/Splat5.spr"
};


FlyingGibCreator::~FlyingGibCreator()
{
	DeletePool();
}


void FlyingGibCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;
	Rotation rot;

	DBYTE nGib = g_pClientDE->ReadFromMessageByte(hMessage);
	DBYTE nType = g_pClientDE->ReadFromMessageByte(hMessage);
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);
	g_pClientDE->ReadFromMessageRotation(hMessage, &rot);
	float fSpeed = (float)(D_WORD)g_pClientDE->ReadFromMessageWord(hMessage);
	float fScale = (float)g_pClientDE->ReadFromMessageByte(hMessage) * (1.0f/16.0f);
	AddNumber(&vPos, &vDir, &rot, nGib, nType, fSpeed, fScale);
}


void FlyingGibCreator::AddNumber(DVector *pPos, DVector *pDir, Rotation *pRot, DBYTE nGib, int nType, float fSpeed, float fScale)
{
	if(GIB_AMOUNT() <= 0.0f)
		return;
	FlyingGib *pGib = m_pPool->Alloc();
	if(pGib)
		pGib->Setup(nGib, pPos, pDir, pRot, fSpeed, nType, fScale);
}


void FlyingGibCreator::AddModel(char *pModel, char *pSkin, DVector *pPos, DVector *pDir, Rotation *pRot, int nType, float fSpeed, float fScale,
	float fBounce, float fFadeTime, bool bFade)
{
	if(GIB_AMOUNT() <= 0.0f)
		return;
	FlyingGib *pGib = m_pPool->Alloc();
	if(pGib)
		pGib->Setup(pModel, pSkin, pPos, pDir, pRot, fSpeed, nType, fScale, fBounce, fFadeTime, bFade);
}


void FlyingGibCreator::AddGib(HLOCALOBJ hObject, DVector *pDir, int nType, float fSpeed, float fScale, float fBounce, float fFadeTime, bool bFade)
{
	if(GIB_AMOUNT() <= 0.0f)
		return;
	FlyingGib *pGib = m_pPool->Alloc();
	if(pGib)
		pGib->Setup(hObject, pDir, fSpeed, nType, fScale, fBounce, fFadeTime, bFade);
}


void FlyingGibCreator::Update(float fTime)
{
	FlyingGib *pNext;
	for(FlyingGib *pGib = m_pPool->m_pActive; pGib; pGib = pNext)
	{
		pNext = (FlyingGib*)pGib->m_pNextActive;
		pGib->UpdateGib(fTime);
		if(pGib->IsDone() == true)
			m_pPool->Free(pGib);
	}
}


FlyingGib::~FlyingGib()
{
	Clear();
}


void FlyingGib::Setup(DBYTE nGib, DVector *pPos, DVector *pDir, Rotation *pRot, float fSpeed, int nType, float fScale)
{
	g_nGibs++;
	char *pModel = g_pGibIndices->GetName(nGib);
	if(pModel[0] == '@')
		pModel += 2;

	g_ObjectCreate.Clear();
	g_ObjectCreate.m_pStruct->m_ObjectType = OT_MODEL;
	g_ObjectCreate.SetFilename(pModel);
	g_ObjectCreate.SetSkinName(g_pGibIndices->GetField(nGib, 0));
	*g_ObjectCreate.m_pFlags = GIB_FLAGS;
	*g_ObjectCreate.m_pRotation = *(DRotation*)pRot;
	*g_ObjectCreate.m_pPos = *pPos;
	DVector vScale(fScale, fScale, fScale);
	*g_ObjectCreate.m_pScale = vScale;
	Setup(CreateObject(&g_ObjectCreate), pDir, fSpeed, nType, fScale, 0.75f, 3.0f, true);
}


void FlyingGib::Setup(char *pModel, char *pSkin, DVector *pPos, DVector *pDir, Rotation *pRot, float fSpeed, int nType, float fScale,
	float fBounce, float fFadeTime, bool bFade)
{
	g_nGibs++;
	g_ObjectCreate.Clear();
	g_ObjectCreate.m_pStruct->m_ObjectType = OT_MODEL;
	g_ObjectCreate.SetFilename(pModel);
	g_ObjectCreate.SetSkinName(pSkin);
	*g_ObjectCreate.m_pFlags = GIB_FLAGS;
	*g_ObjectCreate.m_pRotation = *(DRotation*)pRot;
	*g_ObjectCreate.m_pPos = *pPos;
	DVector vScale(fScale, fScale, fScale);
	*g_ObjectCreate.m_pScale = vScale;
	Setup(CreateObject(&g_ObjectCreate), pDir, fSpeed, nType, fScale, fBounce, fFadeTime, bFade);
}


void FlyingGib::Setup(HLOCALOBJ hObject, DVector *pDir, float fSpeed, int nType, float fScale, float fBounce, float fFadeTime, bool bFade)
{
	DVector vPos, vMin, vMax;

	m_Object.m_hObject = hObject;
	if(!hObject)
	{
		m_bDone = true;
		return;
	}

	g_pClientDE->GetObjectPos(hObject, &vPos);
	g_pPhysicsLT->SetForceIgnoreLimit(m_Object.m_hObject, 0.0f);
	g_pPhysicsLT->SetClipFlags(m_Object.m_hObject, 0);
	g_pPhysicsLT->SetClipToFlags(m_Object.m_hObject, 0x4001);
	VEC_MULSCALAR(*pDir, *pDir, fSpeed);
	g_pPhysicsLT->SetVelocity(m_Object.m_hObject, pDir);
	if(m_bAnimDims == true)
	{
		g_pCommonLT->GetModelAnimUserDims(m_Object.m_hObject, &vMax, &vMin, 0);
		g_pPhysicsLT->SetObjectDims(m_Object.m_hObject, &vMax, &vMin, 0);
	}
	m_fBounce = fBounce;
	m_fFadeTime = fFadeTime;
	m_bFade = bFade;
	if(GORE_LEVEL() == 1)
	{
		m_Tracker.Init(&vPos, (1.0f - EFFECT_DETAIL()) * 8.0f + 4.0f, 99999.0f);
		if(IsConsoleVarOne("CanvasParticles"))
		{
			g_TickCounters.Start(g_nNewBloodTicks);
			Rotation rot;
			m_pCanvas = CreateCanvas(&vPos, &rot, "sprites/surface/splat1.spr", 0x211, DrawCanvas, 128);
			g_TickCounters.Stop(g_nNewBloodTicks);
		}
		m_bBlood = true;
	}
	else
	{
		m_pCanvas = 0;
		m_bBlood = false;
	}
}


void FlyingGib::UpdateGib(float fTime)
{
	DVector vPos;
	float fLeft, fFraction;

	if(m_bDone == true || !m_Object.m_hObject)
		return;

	m_fTime += fTime;
	Update(fTime);
	if(m_fTime > m_fFadeTime && m_bFade == true)
		g_pClientDE->SetObjectColor(m_Object.m_hObject, 1.0f, 1.0f, 1.0f, 1.0f - (m_fTime - m_fFadeTime) * GIB_FADESPEED);
	if(m_bBlood == true)
	{
		g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
		Rotation rot;
		if(m_pCanvas)
			m_pCanvas->Move(&vPos, &rot, fTime);
		m_Tracker.Move(&vPos, fTime);
		while(m_Tracker.GetNext(&vPos, &fLeft, &fFraction) == true)
		{
			vPos.x += Random(-8.0f, 8.0f);
			vPos.y += Random(-8.0f, 8.0f);
			vPos.z += Random(-8.0f, 8.0f);
			AddDrop(vPos);
		}
	}
}


bool FlyingGib::IsDone()
{
	if(m_fTime >= m_fFadeTime + 2.0f)
		return true;
	return false;
}


void FlyingGib::Clear()
{
	DeleteObjectRef(m_Object);
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}


// Gives the point where a line goes through a plane.
static inline bool GetPlanePoint(DPlane *pPlane, DVector *pStart, DVector *pEnd, DVector *pPoint)
{
	static DVector vDir;

	VEC_SUB(vDir, *pEnd, *pStart);
	DVector vOnPlane;
	VEC_MULSCALAR(vOnPlane, pPlane->m_Normal, pPlane->m_Dist);
	float fDot = VEC_DOT(vDir, pPlane->m_Normal);
	float fDist = VEC_DOT(*pStart, pPlane->m_Normal) - VEC_DOT(vOnPlane, pPlane->m_Normal);
	if(fDot == 0.0f)
	{
		if(fDist == 0.0f)
			return true;
		return false;
	}
	fDot = -(fDist / fDot);
	if(fDot < 0.0f || fDot > 1.0f)
		return false;
	VEC_MULSCALAR(*pPoint, vDir, fDot);
	VEC_ADD(*pPoint, *pPoint, *pStart);
	return true;
}


void FlyingGib::OnTouch(CollisionInfo *pInfo, float fForce)
{
	HOBJECT hWorld;
	DVector vPos, vVel, vEnd;

	if(!m_bStopped && pInfo->m_hPoly != INVALID_HPOLY && GORE_LEVEL() == 1)
	{
		g_pPhysicsLT->GetWorldObject(&hWorld);
		if(pInfo->m_hObject == hWorld)
		{
			g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
			g_pPhysicsLT->GetVelocity(m_Object.m_hObject, &vVel);
			VEC_MULSCALAR(vVel, vVel, 128.0f);
			DVector vPoint(0.0f, 0.0f, 0.0f);
			VEC_ADD(vEnd, vPos, vVel);
			if(GetPlanePoint(&pInfo->m_Plane, &vPos, &vEnd, &vPoint))
			{
				if(VEC_DIST(vPoint, m_vLastSplat) > SPLAT_DISTANCE)
				{
					int nSplat = RandomInt(0, 4);
					AddWallMark(vPoint, pInfo->m_Plane.m_Normal, s_pSplats[nSplat], pInfo->m_hPoly, nSplat + 3);
					VEC_COPY(m_vLastSplat, vPoint);
				}
			}
		}
	}

	BouncingObject::OnTouch(pInfo, fForce);
	g_pPhysicsLT->GetWorldObject(&hWorld);
	if(hWorld == pInfo->m_hObject)
	{
		DVector vTurn;
		vTurn.x = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		vTurn.y = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		vTurn.z = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		VEC_COPY(m_vTurnSpeed, vTurn);
	}
}


void FlyingGib::AddDrop(DVector vPos)
{
	MistSpawn spawn;

	spawn.m_vPos = vPos;
	spawn.m_pSprite = (rand() & 1) ? "sprites/surface/splat1.spr" : "sprites/surface/splat2.spr";
	float fScale = Random(0.25f, 0.55f);
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	fScale *= 0.35f;
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	spawn.m_fAngle = Random(0.0f, MATH_CIRCLE);
	spawn.m_fSpin = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
	spawn.m_dwFlags = 2;
	spawn.m_fTime = 0.5f;

	if(IsConsoleVarOff("CanvasParticles"))
	{
		g_TickCounters.Start(g_nOldBloodTicks);
		Particle *pParticle = spawn.Create(0);
		if(pParticle)
			AddEffect((Effect*)pParticle);
		g_TickCounters.Stop(g_nOldBloodTicks);
	}
	else
	{
		g_TickCounters.Start(g_nNewBloodTicks);
		CanvasSprite *pSprite = (CanvasSprite*)spawn.Create(m_pCanvas);
		if(pSprite)
			m_pCanvas->Add(pSprite);
		g_TickCounters.Stop(g_nNewBloodTicks);
	}
}
