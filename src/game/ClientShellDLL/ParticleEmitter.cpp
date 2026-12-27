// ParticleEmitter.cpp -- see ParticleEmitter.h
//
// cshell.dll 0x200575f0 to 0x20058540.

#include "ParticleEmitter.h"
#include "Canvas.h"
#include "ConsoleValue.h"
#include "MotionMath.h"
#include "ParticleSpawn.h"
#include "Random.h"
#include "Visual.h"

static ParticleEmitterCreator	g_ParticleEmitters;
static SfxRegister				g_RegisterParticleEmitters(SFX_PARTICLEEMITTER, &g_ParticleEmitters);


ParticleEmitterCreator::~ParticleEmitterCreator()
{
	DeletePool();
}


void ParticleEmitterCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vDir, vGravity;

	if(!object.m_hObject)
		return;

	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	float fStartScale = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fEndScale = g_pClientDE->ReadFromMessageFloat(hMessage);
	DBYTE bBlend = g_pClientDE->ReadFromMessageByte(hMessage);
	float fLifetime = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fMinTime = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fMaxTime = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fSpread = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fMinVel = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fMaxVel = g_pClientDE->ReadFromMessageFloat(hMessage);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);
	g_pClientDE->ReadFromMessageVector(hMessage, &vGravity);
	DBYTE bOriented = g_pClientDE->ReadFromMessageByte(hMessage);
	float fRadius = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fStartAlpha = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fEndAlpha = g_pClientDE->ReadFromMessageFloat(hMessage);

	ParticleEmitter *pEmitter = m_pPool->Alloc();
	if(pEmitter)
	{
		pEmitter->Setup(object.m_hObject, g_pSpriteIndices->GetName(nSprite), fStartScale, fEndScale, bBlend, fLifetime,
			fMinTime, fMaxTime, fSpread, fMinVel, fMaxVel, &vDir, &vGravity, bOriented, fRadius, fStartAlpha, fEndAlpha);
	}
}


void ParticleEmitter::AddCanvas()
{
	DVector vPos;

	g_TickCounters.Start(g_nParticleEmitterTicks);
	Rotation rot;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	m_pCanvas = CreateCanvas(&vPos, &rot, "sprites/beams/test.spr", 0x211, DrawCanvas, 128);
	g_TickCounters.Stop(g_nParticleEmitterTicks);
}


void ParticleEmitter::Setup(HLOCALOBJ hObject, char *pSprite, float fStartScale, float fEndScale, DBYTE bBlend, float fLifetime,
	float fMinTime, float fMaxTime, float fSpread, float fMinVel, float fMaxVel, DVector *pDir, DVector *pGravity,
	DBYTE bOriented, float fRadius, float fStartAlpha, float fEndAlpha)
{
	m_hObject = hObject;
	if(!pSprite)
		pSprite = "sprites/weapons/zerocannon/smokefrost.spr";
	strncpy(m_Sprite, pSprite, 0x7e);
	m_Sprite[0x7e] = 0;
	m_fStartScale = fStartScale;
	m_fEndScale = fEndScale;
	m_bBlend = bBlend;
	m_fLifetime = fLifetime;
	m_fMinTime = fMinTime;
	m_fMaxTime = fMaxTime;
	m_fSpread = fSpread;
	m_fMinVel = fMinVel;
	m_fMaxVel = fMaxVel;
	m_fStartAlpha = fStartAlpha;
	m_fEndAlpha = fEndAlpha;
	m_fRadius = fRadius;
	g_pClientDE->AlignRotation(&m_Rot, pDir, &g_vUp);
	VEC_COPY(m_vGravity, *pGravity);
	m_bOriented = bOriented;
	m_fInterval = fMinTime;
	m_fTime = 0.0f;
	if(IsConsoleVarOn("CanvasParticles"))
		AddCanvas();
}


inline void ParticleEmitter::DeleteCanvas()
{
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}


void ParticleEmitter::Init()
{
	m_pCanvas = 0;
}


void ParticleEmitter::Term()
{
	DeleteCanvas();
}


void ParticleEmitter::Update(float fTime)
{
	DVector vPos;

	m_fTime += fTime;
	if(IsConsoleVarOn("CanvasParticles"))
	{
		if(!m_pCanvas)
			AddCanvas();
		if(m_pCanvas)
		{
			g_pClientDE->GetObjectPos(m_hObject, &vPos);
			Rotation rot;
			m_pCanvas->Move(&vPos, &rot, fTime);
		}
	}
	if(m_fTime < m_fInterval)
		return;

	MistSpawn spawn;
	DVector vUp, vRight, vForward;
	g_pClientDE->GetObjectPos(m_hObject, &spawn.m_vPos);
	if(m_fRadius > 0.0f)
	{
		spawn.m_vPos.x += Random(0.0f, m_fRadius + m_fRadius) - m_fRadius;
		spawn.m_vPos.y += Random(0.0f, m_fRadius + m_fRadius) - m_fRadius;
		spawn.m_vPos.z += Random(0.0f, m_fRadius + m_fRadius) - m_fRadius;
	}
	Random(0.0f, m_fSpread);
	Rotation rotNew;
	RandomizeRotation(&m_Rot, &rotNew, m_fSpread);
	g_pClientDE->GetRotationVectors(&rotNew, &vUp, &vRight, &vForward);
	VEC_COPY(spawn.m_vVel, vForward);
	if(m_bOriented == true)
		spawn.m_dwFlags |= FLAG_ROTATEABLESPRITE;
	float fSpeed = Random(m_fMinVel, m_fMaxVel);
	VEC_MULSCALAR(spawn.m_vVel, spawn.m_vVel, fSpeed);
	VEC_COPY(spawn.m_vAccel, m_vGravity);
	spawn.m_pSprite = m_Sprite;
	spawn.m_fTime = m_fLifetime;
	spawn.m_fAlpha = m_fStartAlpha;
	spawn.m_fEndAlpha = m_fEndAlpha;
	VEC_SET(spawn.m_vScale, m_fStartScale, m_fStartScale, m_fStartScale);
	VEC_SET(spawn.m_vEndScale, m_fEndScale, m_fEndScale, m_fEndScale);
	if(m_bBlend == true)
		spawn.m_dwFlags |= FLAG_SPRITECHROMAKEY;

	if(IsConsoleVarOn("CanvasParticles"))
	{
		g_TickCounters.Start(g_nParticleEmitterTicks);
		CanvasSprite *pSprite = (CanvasSprite*)spawn.Create(m_pCanvas);
		if(pSprite)
		{
			m_pCanvas->Add(pSprite);
			if(m_bOriented == true)
			{
				DRotation rot;
				g_pClientDE->AlignRotation(&rot, &vRight, &vForward);
				*(DRotation*)&pSprite->m_Rot = rot;
			}
		}
		g_TickCounters.Stop(g_nParticleEmitterTicks);
	}
	else
	{
		DeleteCanvas();
		g_TickCounters.Start(g_nOldEmitterTicks);
		Particle *pParticle = spawn.Create(0);
		if(pParticle)
		{
			AddEffect((Effect*)pParticle);
			if(m_bOriented == true)
			{
				Visual *pVisual = pParticle->m_pVisual;
				if(pVisual && pVisual->GetObject().m_hObject)
				{
					DRotation rot;
					g_pClientDE->AlignRotation(&rot, &vRight, &vForward);
					g_pClientDE->SetObjectRotation(pVisual->GetObject().m_hObject, &rot);
				}
			}
		}
		g_TickCounters.Stop(g_nOldEmitterTicks);
	}
	m_fTime = 0.0f;
	m_fInterval = Random(m_fMinTime, m_fMaxTime);
}
