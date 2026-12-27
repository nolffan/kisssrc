// PlasmaExplosion.cpp -- see PlasmaExplosion.h
//
// cshell.dll 0x20076310 to 0x20077150.

#include "PlasmaExplosion.h"
#include "CameraStates.h"
#include "ClientShell.h"
#include "GoreSetting.h"
#include "MotionMath.h"
#include "Random.h"
#include "Rotation.h"
#include "Sound.h"
#include "TrigTable.h"

static PlasmaExplosionCreator	g_PlasmaExplosions;
static SfxRegister		g_RegisterPlasmaExplosions(SFX_PLASMAEXPLOSION, &g_PlasmaExplosions);


PlasmaExplosionCreator::~PlasmaExplosionCreator()
{
	DeletePool();
}


void PlasmaExplosionCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos;

	g_pClientDE->ReadFromMessageVector(hMessage, &vPos);
	AddExplosion(&vPos);
}


void PlasmaExplosionCreator::AddExplosion(DVector *pPos)
{
	g_TickCounters.Start(g_nExplosionTicks);
	PlasmaExplosion *pExplosion = m_pPool->Alloc();
	if(pExplosion)
		pExplosion->Setup(pPos);
	g_TickCounters.Stop(g_nExplosionTicks);
}


void PlasmaExplosionCreator::Update(float fTime)
{
	PlasmaExplosion *pNext;

	g_TickCounters.Start(g_nExplosionTicks);
	for(PlasmaExplosion *pExplosion = m_pPool->m_pActive; pExplosion; pExplosion = pNext)
	{
		pNext = (PlasmaExplosion*)pExplosion->m_pNextActive;
		pExplosion->Update(fTime);
		if(pExplosion->IsDone() == true)
			m_pPool->Free(pExplosion);
	}
	g_TickCounters.Stop(g_nExplosionTicks);
}


void PlasmaExplosion::Init()
{
	m_fTime = 0.0f;
	m_Sphere.Reset();
}


void PlasmaExplosion::Term()
{
	Clear();
}


PlasmaExplosion::~PlasmaExplosion()
{
	Clear();
	if(m_pSprites)
	{
		delete m_pSprites;
		m_pSprites = 0;
	}
	if(m_pTrails)
	{
		delete m_pTrails;
		m_pTrails = 0;
	}
}


void PlasmaExplosion::Setup(DVector *pPos)
{
	m_vPos = *pPos;
	ROT_INIT(m_Rot);
	m_vTurnSpeed.x = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
	m_vTurnSpeed.y = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
	m_vTurnSpeed.z = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
	PlasmaSphere *pSphere = &m_Sphere;
	pSphere->Create("sprites/beams/Explosion.spr", pPos, 32, 0.5f, 32.0f, 0.95f, 0);

	float fDetail = EFFECT_DETAIL();
	int nSprites = RandomInt(1 - (int)(fDetail * -3.0f), 2 - (int)(fDetail * -6.0f));
	nSprites += nSprites >> 1;
	for(int i=0; i < nSprites; i++)
	{
		FlyingSprite *pSprite = m_pSprites->Alloc();
		if(pSprite)
		{
			DVector vVel;
			pSprite->Setup("sprites/particles/flame1.spr", pPos, 3.0f, 0.9f, 0.0f, 0.1f, 2.5f, 0.5f, Random(0.05f, 0.1f), 0.75f, true);
			RandomDirection(&vVel);
			if(vVel.y < 0.0f)
			{
				VEC_MULSCALAR(vVel, vVel, -1.0f);
			}
			float fSpeed = Random(150.0f, 600.0f);
			VEC_MULSCALAR(vVel, vVel, fSpeed);
			vVel.y += 100.0f;
			g_pPhysicsLT->SetVelocity(pSprite->m_Object.m_hObject, &vVel);
		}
	}

	DVector vColor(0.5f, 0.5f, 0.5f);
	g_pClientShell->AddFlash(pPos, 512.0f, vColor, 2.0f);
	ShakeCamera(pPos, 1.0f);
	SoundInfo sound;
	sound.Play3D("sounds/explosions/explosion1.wav", pPos, 2, SOUNDRADIUS_LARGE, 0);
}


void PlasmaExplosion::Update(float fTime)
{
	m_fTime += fTime;
	if(m_pTrails && m_pSprites)
	{
		FlyingSprite *pNext;
		for(FlyingSprite *pSprite = m_pSprites->m_pActive; pSprite; pSprite = pNext)
		{
			pNext = (FlyingSprite*)pSprite->m_pNextActive;
			pSprite->UpdateEffect(fTime);
			if(pSprite->IsDone() == true)
				m_pSprites->Free(pSprite);
		}
	}

	PlasmaSphere *pSphere = &m_Sphere;
	if(pSphere->IsDone())
	{
		pSphere->Clear();
		return;
	}
	pSphere->SetAlpha(g_TrigTable.m_pSines[(int)((pSphere->GetFraction() + 1.0f) * g_TrigTable.m_nQuarter)]);
	m_Sphere.m_fScale = g_TrigTable.m_pSines[(int)(pSphere->GetFraction() * g_TrigTable.m_nQuarter)] * 2.5f;
	pSphere->Update(&m_vPos, fTime);
}


bool PlasmaExplosion::IsDone()
{
	if(m_Sphere.IsDone() && m_pTrails->m_nActive == 0 && m_pSprites->m_nActive == 0)
		return true;
	return false;
}
