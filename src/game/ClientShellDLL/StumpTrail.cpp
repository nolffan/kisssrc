// StumpTrail.cpp -- see StumpTrail.h
//
// cshell.dll 0x200428e0 to 0x20043240.

#include "StumpTrail.h"
#include "ConsoleValue.h"
#include "ParticleSpawn.h"
#include "Random.h"

#define FIRE_SPRITE		"sprites/particles/RedFire.spr"

static StumpTrailCreator	g_StumpTrails;
static SfxRegister			g_RegisterStumpTrails(SFX_STUMPTRAIL, &g_StumpTrails);


void StumpTrailCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	D_WORD nSpeed = g_pClientDE->ReadFromMessageWord(hMessage);
	DVector vDir;
	g_pClientDE->ReadFromMessageVector(hMessage, &vDir);
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);

	StumpTrail *pTrail = new StumpTrail(object);
	if(pTrail)
	{
		VEC_COPY(pTrail->m_vDir, vDir);
		pTrail->m_fSpeed = nSpeed;
		if(!m_List.AddItem(pTrail))
			delete pTrail;
	}
}


void StumpTrailCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
		m_List.m_pItems[i]->Update(fTime);
}


void StumpTrailCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		StumpTrail *pTrail = m_List.m_pItems[i];
		if(object.m_hObject == pTrail->m_hBall)
		{
			pTrail->Clear();
			m_List.DeleteItem(i);
		}
	}
}


StumpTrail::StumpTrail(ObjectRef &object) : ObjectEffect(object)
{
	m_hBall = object.m_hObject;
	g_pClientDE->GetObjectPos(m_hBall, &m_vPos);
	m_bFirst = true;
	m_fEmitDist = 16.0f;
	VEC_SET(m_vDir, 0.0f, 1.0f, 0.0f);
	m_fSpeed = 1.0f;

	if(IsConsoleVarOn("CanvasParticles"))
	{
		Rotation rot;
		m_pCanvas = CreateCanvas(&m_vPos, &rot, FIRE_SPRITE, 0x211, DrawCanvas, 64);
	}
	else
		m_Particles.Create(64);
}


StumpTrail::~StumpTrail()
{
	m_Object.m_hObject = 0;
	Clear();
}


void StumpTrail::Update(float fTime)
{
	g_pClientDE->GetObjectPos(m_hBall, &m_vPos);
	if(m_bFirst == true)
	{
		m_Tracker.Init(&m_vPos, m_fEmitDist, 0.1f);
		m_bFirst = false;
	}

	DVector vPoint;
	float fLeft, fFraction;
	m_Tracker.Move(&m_vPos, fTime);
	while(m_Tracker.GetNext(&vPoint, &fLeft, &fFraction) == true)
	{
		vPoint.x = Random(-5.0f, 5.0f) + m_vPos.x;
		vPoint.y = Random(-5.0f, 5.0f) + m_vPos.y;
		vPoint.z = Random(-5.0f, 5.0f) + m_vPos.z;
		AddFire(&vPoint, &m_vDir, m_fSpeed);
	}

	if(IsConsoleVarOn("CanvasParticles"))
	{
		Rotation rot;
		m_pCanvas->Move(&m_vPos, &rot, fTime);
	}
	else
	{
		for(int i=0; i < m_Particles.m_nItems; i++)
		{
			Particle *pParticle = m_Particles.m_pItems[i];
			pParticle->Update(fTime);
			if(pParticle->IsDone() == true)
			{
				m_Particles.DeleteItem(i);
				i--;
			}
		}
	}
}


void StumpTrail::AddFire(DVector *pPos, DVector *pDir, float fSpeed)
{
	MistSpawn spawn;

	spawn.m_fTime = Random(0.5f, 1.0f);
	VEC_COPY(spawn.m_vPos, *pPos);
	spawn.m_fEndAlpha = 0.0f;
	VEC_MULSCALAR(spawn.m_vVel, *pDir, fSpeed);
	spawn.m_pSprite = FIRE_SPRITE;
	float fAccel = spawn.m_fTime * -0.5f * fSpeed;
	VEC_MULSCALAR(spawn.m_vAccel, *pDir, fAccel);
	float fScale = Random(0.3f, 0.45f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	fScale *= 0.5f;
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	spawn.m_dwFlags = FLAG_SPRITECHROMAKEY;

	if(IsConsoleVarOn("CanvasParticles"))
	{
		if(m_pCanvas)
		{
			Particle *pParticle = spawn.Create(m_pCanvas);
			if(pParticle)
				m_pCanvas->Add((CanvasSprite*)pParticle);
		}
	}
	else
	{
		Particle *pParticle = spawn.Create(0);
		if(pParticle)
		{
			if(!m_Particles.AddItem(pParticle))
				delete pParticle;
		}
	}
}


void StumpTrail::Clear()
{
	if(IsConsoleVarOn("CanvasParticles"))
	{
		if(m_pCanvas)
		{
			delete m_pCanvas;
			m_pCanvas = 0;
		}
	}
	else
		m_Particles.DeleteAll();
}
