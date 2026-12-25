// Particle.cpp -- a particle, and the smoke that it can leave.
//
// cshell.dll 0x2006bd70 to 0x2006c3a0. The names are ours.

#include "Particle.h"
#include "Canvas.h"
#include "SfxMgr.h"

extern char	g_bParticles;		// ConsoleCommands.cpp


SmokeTrail::SmokeTrail(DVector *pPos, float fTime, float fDist)
{
	m_Tracker.Init(pPos, fDist, fTime);
}


SmokeSpawn* SmokeTrail::GetSmoke()
{
	return &m_Smoke;
}


void SmokeTrail::Update(float fTime, DVector *pPos, DRotation *pRot)
{
	float fTimeLeft, fFraction;

	m_Tracker.Move(pPos, fTime);
	while(m_Tracker.GetNext(&m_Smoke.m_vPos, &fTimeLeft, &fFraction) == true)
		m_Smoke.Add(0);
}


Trail::~Trail()
{
}


Particle::Particle()
{
	m_pMotion = 0;
	m_pVisual = 0;
	m_pTrail = 0;
}


Particle::~Particle()
{
	ReleasePart(m_pMotion);
	ReleasePart(m_pVisual);
	ReleasePart(m_pTrail);
}


void Particle::Update(float fTime)
{
	if(!m_pMotion || !m_pVisual)
		return;

	m_pMotion->Update(fTime);
	if(m_pMotion->IsDone() == true)
		return;

	DVector vPos;
	Rotation rRot;
	m_pMotion->GetPos(&vPos, &rRot);
	m_pVisual->Update(fTime, &vPos, &rRot);
	if(m_pVisual->IsDone() == true)
		return;

	if(m_pTrail)
		m_pTrail->Update(fTime, &vPos, &rRot);
}


bool Particle::IsDone()
{
	if(!m_pMotion)
		return true;

	bool bDone = m_pMotion->IsDone() || m_pVisual->IsDone();
	if(GetRemoveBiased())
	{
		ObjectRef object = m_pVisual->GetObject();
		if(g_pClientDE->GetObjectFlags(object.m_hObject) & FLAG_SPRITEBIAS)
			bDone = true;
	}
	return bDone;
}


Particle* CreateParticle(Motion *pMotion, Visual *pVisual, Trail *pTrail)
{
	if(!g_bParticles)
		return 0;

	if(!pMotion || !pVisual)
	{
		ReleasePart(pMotion);
		ReleasePart(pVisual);
		ReleasePart(pTrail);
		return 0;
	}

	g_TickCounters.Start(g_nParticleDynamicTicks);
	Particle *pParticle = new Particle;
	g_TickCounters.Stop(g_nParticleDynamicTicks);
	if(!pParticle)
		return 0;

	pParticle->m_pMotion = pMotion;
	pParticle->m_pVisual = pVisual;
	pParticle->m_pTrail = pTrail;
	return pParticle;
}


void Particle::GetPos(DVector *pPos, DRotation *pRot)
{
	if(m_pMotion)
		m_pMotion->GetPos(pPos, pRot);
}


Particle* CreateCanvasParticle(Motion *pMotion, Visual *pVisual, Trail *pTrail, Canvas *pCanvas, CanvasSprite *pSprite)
{
	Particle *pParticle = 0;

	if(pCanvas)
	{
		if(pSprite)
		{
			pSprite->m_pMotion = pMotion;
			pSprite->m_pVisual = pVisual;
			pSprite->m_pTrail = pTrail;
			pParticle = pSprite;
		}
	}
	else if(!pSprite)
		pParticle = CreateParticle(pMotion, pVisual, pTrail);

	if(!pParticle)
	{
		ReleasePart(pMotion);
		ReleasePart(pVisual);
		return 0;
	}
	return pParticle;
}
