// GibTrail.cpp -- see GibTrail.h
//
// cshell.dll 0x200656f0 to 0x20065d00.

#include <math.h>
#include <stdlib.h>
#include "GibTrail.h"
#include "ParticleSpawn.h"
#include "Random.h"
#include "Settings.h"
#include "SfxMgr.h"

// The detail of the gibs in the settings: 0 is low.
#define GIB_DETAIL()		(*(float*)((char*)g_pSettings + 0xbf8))


GibTrail::GibTrail(HLOCALOBJ hObject)
{
	m_hObject = hObject;
	g_pClientDE->GetObjectPos(hObject, &m_vPos);
	m_bFirst = true;
}


GibTrail::~GibTrail()
{
}


#define SPREAD_DROP(vPos, fDist) \
{ \
	vPos.x += Random(-fDist, fDist); \
	vPos.y += Random(-fDist, fDist); \
	vPos.z += Random(-fDist, fDist); \
}

// RETAIL BUG: the case of GIBTRAIL_THICKBLOOD has no break. Thus it also
// does the default.
void GibTrail::Update(float fTime)
{
	g_pClientDE->GetObjectPos(m_hObject, &m_vPos);
	if(m_bFirst)
	{
		float fDetail = 1.0f - GIB_DETAIL();
		if(m_nType == GIBTRAIL_SMOKE)
		{
			fDetail += 1.0f;
			m_Tracker.Init(&m_vPos, fDetail * 8.0f, fDetail * 0.05f);
		}
		else if(m_nType == GIBTRAIL_THICKBLOOD)
			m_Tracker.Init(&m_vPos, 8.0f, 999.0f);
		else
			m_Tracker.Init(&m_vPos, fDetail * 8.0f + 4.0f, 99999.0f);
		m_bFirst = false;
	}

	DVector vPos;
	float fLeft, fFraction;
	switch(m_nType)
	{
		case GIBTRAIL_THICKBLOOD:
			m_Tracker.Move(&m_vPos, fTime);
			while(m_Tracker.GetNext(&vPos, &fLeft, &fFraction) == true)
			{
				SPREAD_DROP(vPos, 1.0f);
				AddDrop(vPos);
			}
		default:
			m_Tracker.Move(&m_vPos, fTime);
			while(m_Tracker.GetNext(&vPos, &fLeft, &fFraction) == true)
			{
				SPREAD_DROP(vPos, 2.0f);
				AddDrop(vPos);
			}
			break;
		case GIBTRAIL_BLOOD:
		case GIBTRAIL_GREEN:
			m_Tracker.Move(&m_vPos, fTime);
			while(m_Tracker.GetNext(&vPos, &fLeft, &fFraction) == true)
			{
				SPREAD_DROP(vPos, 8.0f);
				AddDrop(vPos);
			}
			break;
	}
}


bool GibTrail::IsStopped()
{
	DVector vPos;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	VEC_SUB(vPos, vPos, m_vLastPos);
	if(VEC_MAG(vPos) < 0.01f)
		return true;
	return false;
}


void GibTrail::AddDrop(DVector vPos)
{
	Particle *pParticle;
	float fScale;

	if(m_nType == GIBTRAIL_BLOOD)
	{
		MistSpawn spawn;
		spawn.m_vPos = vPos;
		spawn.m_pSprite = (rand() & 1) ? "sprites/surface/splat1.spr" : "sprites/surface/splat2.spr";
		fScale = Random(0.25f, 0.55f);
		VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
		fScale *= 0.35f;
		VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
		spawn.m_fAngle = Random(0.0f, MATH_CIRCLE);
		spawn.m_fSpin = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		spawn.m_dwFlags = 2;
		pParticle = spawn.Create(0);
	}
	else if(m_nType == GIBTRAIL_GREEN)
	{
		MistSpawn spawn;
		spawn.m_vPos = vPos;
		spawn.m_pSprite = "sprites/particles/greenmist.spr";
		fScale = Random(0.35f, 0.6f);
		VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
		fScale *= 0.5;
		VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
		pParticle = spawn.Create(0);
	}
	else if(m_nType == GIBTRAIL_SMOKE)
	{
		SmokeSpawn spawn;
		spawn.m_vPos = vPos;
		fScale = Random(0.35f, 0.6f);
		VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
		fScale *= 0.5;
		VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
		pParticle = spawn.Create(0);
	}
	else if(m_nType == GIBTRAIL_THICKBLOOD)
	{
		MistSpawn spawn;
		spawn.m_vPos = vPos;
		spawn.m_pSprite = (rand() & 1) ? "sprites/surface/splat1.spr" : "sprites/surface/splat2.spr";
		fScale = Random(0.25f, 0.5f);
		VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
		fScale *= 0.35f;
		spawn.m_fTime = 0.25f;
		spawn.m_fEndAlpha = 0.0f;
		VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
		pParticle = spawn.Create(0);
	}
	else
		return;

	if(pParticle)
		AddEffect((Effect*)pParticle);
}
