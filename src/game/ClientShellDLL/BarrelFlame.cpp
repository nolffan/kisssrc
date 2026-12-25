// BarrelFlame.cpp -- see BarrelFlame.h
//
// cshell.dll 0x20072ac0 to 0x20073960.

#include <math.h>
#include "BarrelFlame.h"
#include "Particle.h"
#include "RayCast.h"
#include "Rotation.h"
#include "VectorNorm.h"

static BarrelFlameCreator	g_BarrelFlames;
static SfxRegister			g_RegisterBarrelFlames(SFX_BARRELFLAME, &g_BarrelFlames);
static EffectList			g_FlameParticles(3000);					// 0x201bf300


void BarrelFlameCreator::Update(float fTime)
{
	int i;

	g_TickCounters.Start(g_nBarrelExplosionTicks);
	SfxEffectCreator<BarrelFlame, 40>::Update(fTime);
	for(i=0; i < m_List.m_nItems; i++)
	{
		if(m_List.m_pItems[i]->IsDone() == true)
		{
			m_List.DeleteItem(i);
			i--;
		}
	}
	g_FlameParticles.Update(fTime);
	g_TickCounters.Stop(g_nBarrelExplosionTicks);
}


bool BarrelFlame::Read(HMESSAGEREAD hMessage)
{
	return false;
}


// RETAIL BUG: if the list is full, it gives a flame that is deleted.
BarrelFlame* AddBarrelFlame(BarrelFlameInfo *pInfo)
{
	if(g_BarrelFlames.m_List.m_nItems >= 40)
		return 0;

	BarrelFlame *pFlame = new BarrelFlame;
	pFlame->m_vPos = pInfo->m_vPos;
	pFlame->m_vVel = pInfo->m_vVel;
	pFlame->m_fTimeLeft = pInfo->m_fTime;
	memcpy(pFlame->m_Sprite, pInfo->m_Sprite, sizeof(pFlame->m_Sprite));
	pFlame->m_fScale = pInfo->m_fScale;
	if(pFlame->m_fTimeLeft < 0.1f)
		pFlame->m_fTimeLeft = 0.1f;
	pFlame->m_Tracker.Init(&pInfo->m_vPos, 6.0f, 1.0f);
	if(!g_BarrelFlames.m_List.AddItem(pFlame))
		delete pFlame;
	return pFlame;
}


// RETAIL BUG: the time of the last part is subtracted two times when the piece
// touches something.
void BarrelFlame::Update(float fTime)
{
	for(int i=0; fTime >= 0.0f && i < 2; i++)
	{
		DVector vTo, vVel;
		RayHit hit;

		vVel = m_vVel;
		vTo.x = fTime * m_vVel.x + m_vPos.x;
		memset(&hit, 0, sizeof(hit));
		vTo.z = fTime * m_vVel.z + m_vPos.z;
		vVel.y = m_vVel.y - fTime * 570.0f;
		vTo.y = vVel.y * fTime + m_vPos.y;
		hit.CastTo(m_vPos, vTo, 6, FilterWorld, 0, 0x41);
		float fPart = hit.m_fFraction;
		if(hit.m_fFraction < 0.0f)
			fPart = 0.0f;
		else if(hit.m_fFraction > 1.0f || hit.m_fFraction >= 1.0f)
		{
			m_fTimeLeft -= fTime;
			m_vPos = vTo;
			m_fAge += fTime;
			m_vVel = vVel;
			AddFlames(&m_vPos, fTime);
			fTime = 0.0f;
			break;
		}

		DVector vMove;
		VEC_SUB(vMove, vTo, m_vPos);
		VEC_ADDSCALED(m_vPos, m_vPos, vMove, fPart);
		float fUsed = fPart * fTime;
		fTime -= fUsed;
		m_fTimeLeft -= fUsed;
		m_fAge += fUsed;
		AddFlames(&m_vPos, fUsed);
		vVel.y = m_vVel.y - fUsed * 570.0f;
		DVector vDot;
		vDot.Init();
		float fDot = ((Vector3*)&vVel)->DotPtr(&hit.m_Plane.m_Normal);
		VEC_SET(vDot, fDot, fDot, fDot);
		vVel = vVel - hit.m_Plane.m_Normal * vDot * 2.0f;
		m_vVel = vVel;
		m_vVel *= 0.6f;
	}
	m_fTimeLeft -= fTime;
	m_fAge += fTime;
}


bool BarrelFlame::IsDone()
{
	return m_fTimeLeft <= 0.0f;
}


void BarrelFlame::AddFlames(DVector *pPos, float fTime)
{
	DVector vPos;
	float fFraction, fLeft;

	m_Tracker.Move(pPos, fTime);
	while(m_Tracker.GetNext(&vPos, &fFraction, &fLeft) == true)
	{
		if(m_fAge - fFraction < 0.05f)
			continue;
		if(g_FlameParticles.IsFull() == true)
			continue;

		FadeVisualInfo visual;
		float fScale = m_fScale;
		VEC_SET(visual.m_vScale, fScale, fScale, fScale);
		float fEndScale = fScale * 0.1f;
		VEC_COPY(visual.m_vPos, vPos);
		visual.m_bLoop = false;
		visual.m_bRandomFrame = false;
		memcpy(visual.m_Filename, m_Sprite, sizeof(visual.m_Filename));
		VEC_SET(visual.m_vEndScale, fEndScale, fEndScale, fEndScale);
		visual.m_fTime = m_fTimeLeft * 0.25f;
		visual.m_fAlpha = 1.0f;
		visual.m_fEndAlpha = 0.0f;
		Visual *pVisual = CreateFadeVisual(&visual);
		Rotation rot;
		Particle *pParticle = CreateParticle(CreateTimedMotion(&vPos, &rot, m_fTimeLeft * 0.25f), pVisual, 0);
		if(pParticle)
			g_FlameParticles.Add(pParticle);
	}
}
