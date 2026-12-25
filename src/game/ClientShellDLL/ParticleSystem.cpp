// ParticleSystem.cpp -- see ParticleSystem.h
//
// cshell.dll 0x20058540 to 0x20059110.

#include <math.h>
#include "ParticleSystem.h"
#include "ObjectCreate.h"
#include "Random.h"

static ParticleSystemCreator	g_ParticleSystems;
static SfxRegister				g_RegisterParticleSystems(SFX_PARTICLESYSTEM, &g_ParticleSystems);


void ParticleSystemCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vColor1, vColor2, vPos;
	DRotation rot;

	if(!object.m_hObject)
		return;

	g_pClientDE->ReadFromMessageVector(hMessage, &vColor1);
	g_pClientDE->ReadFromMessageVector(hMessage, &vColor2);
	DDWORD nFlags = g_pClientDE->ReadFromMessageDWord(hMessage);
	float fBurstWait = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fPerSecond = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fEmissionRadius = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fMinVel = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fMaxVel = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fVelOffset = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fLifetime = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fRadius = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fGravity = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fRotationVel = g_pClientDE->ReadFromMessageFloat(hMessage);
	char *pTexture = g_pClientDE->ReadFromMessageString(hMessage);

	ParticleSystem *pSystem = m_pPool->Alloc();
	if(pSystem)
	{
		pSystem->m_nFlags = nFlags;
		pSystem->m_fBurstWait = fBurstWait;
		pSystem->m_fPerSecond = fPerSecond;
		pSystem->m_fEmissionRadius = fEmissionRadius;
		pSystem->m_fMinVelY = fMinVel;
		pSystem->m_fMaxVelY = fMaxVel;
		pSystem->m_fVelOffset = fVelOffset;
		pSystem->m_fLifetime = fLifetime;
		pSystem->m_fUnknownD4 = fRadius;
		pSystem->m_fGravity = fGravity;
		pSystem->m_fRotationVel = fRotationVel;
		VEC_COPY(pSystem->m_vColor1, vColor1);
		VEC_COPY(pSystem->m_vColor2, vColor2);
		pSystem->m_pTexture = pTexture;
		g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
		g_pClientDE->GetObjectRotation(object.m_hObject, &rot);
		if(!pSystem->Setup(object, &vPos, &rot))
			m_pPool->Free(pSystem);
	}
}


void ParticleSystemCreator::Update(float fTime)
{
	ParticleSystem *pPrev = 0;
	for(ParticleSystem *pSystem = m_pPool->m_pActive; pSystem; pSystem = (ParticleSystem*)pSystem->m_pNextActive)
	{
		pSystem->Update(fTime);
		if(pSystem->IsDone() == true)
			m_pPool->FreeNext(pSystem, pPrev);
		else
			pPrev = pSystem;
	}
}


void ParticleSystem::Init()
{
	m_hObject = 0;
	m_bFirst = true;
	m_fLastTime = 0.0f;
	m_fInterval = 0.01f;
	VEC_INIT(m_vMaxOffset);
	VEC_INIT(m_vMinVel);
	VEC_INIT(m_vMaxVel);
	m_nUserFlags = PARTICLESYSTEM_ON;
	m_pTexture = 0;
	m_fGravity = -500.0f;
	m_fRadius = 500.0f;
	m_nFlags = 0;
	m_Unknown64 = 1.0f;
	VEC_INIT(m_Unknown84);
	VEC_INIT(m_Unknown90);
	VEC_INIT(m_Unknown68);
	VEC_SET(m_vColor1, 255.0f, 255.0f, 255.0f);
	VEC_SET(m_vColor2, 255.0f, 255.0f, 255.0f);
	ROT_INIT(m_Unknown74);
}


ParticleSystem::~ParticleSystem()
{
	Term();
}


void ParticleSystem::Term()
{
	Clear();
}


bool ParticleSystem::Setup(ObjectRef &object, DVector *pPos, DRotation *pRot)
{
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_PARTICLESYSTEM;
	*create.m_pFlags = 0x09;
	VEC_COPY(*create.m_pPos, *pPos);
	ROT_COPY(*create.m_pRotation, *pRot);
	m_hSystem = CreateObject(&create);
	if(!m_hSystem)
		return false;

	float fSize = m_fRadius * (1.0f/640.0f);
	m_hObject = object.m_hObject;
	g_pClientDE->SetupParticleSystem(m_hSystem, m_pTexture, m_fGravity, m_nFlags, fSize);
	m_nUserFlags = g_pClientDE->GetObjectUserFlags(m_hObject);
	if(!(m_nUserFlags & PARTICLESYSTEM_ON))
		g_pClientDE->SetObjectUserFlags(m_hSystem, 0);
	return true;
}


void ParticleSystem::Update(float fTime)
{
	DRotation rot;

	if(!m_hSystem)
		return;

	float fNow = g_pClientDE->GetTime();
	if(m_hObject)
	{
		DDWORD nFlags = g_pClientDE->GetObjectUserFlags(m_hObject);
		if(nFlags != m_nUserFlags)
		{
			if(!(nFlags & PARTICLESYSTEM_ON))
			{
				g_pClientDE->SetObjectFlags(m_hSystem, 0);
				m_nUserFlags = nFlags;
				m_fLastTime = fNow;
				return;
			}
			g_pClientDE->SetObjectFlags(m_hSystem, FLAG_VISIBLE);
		}
		m_nUserFlags = nFlags;
	}

	if(m_bFirst == true)
	{
		VEC_SET(m_vMinOffset, -m_fEmissionRadius, -m_fEmissionRadius, -m_fEmissionRadius);
		VEC_SET(m_vMaxOffset, m_fEmissionRadius, m_fEmissionRadius, m_fEmissionRadius);
		VEC_SET(m_vMinVel, -m_fVelOffset, m_fMinVelY, -m_fVelOffset);
		VEC_SET(m_vMaxVel, m_fVelOffset, m_fMaxVelY, m_fVelOffset);
		m_bFirst = false;
		m_fLastTime = fNow;
	}

	if(!(g_pClientDE->GetObjectFlags(m_hSystem) & FLAG_WASDRAWN))
		return;

	if(m_fLastTime + m_fInterval <= fNow)
	{
		float fPassed = fNow - m_fLastTime;
		if(fPassed >= 0.2f)
			fPassed = 0.2f;
		int nParticles = (int)floor(fPassed * m_fPerSecond);
		g_pClientDE->AddParticles(m_hSystem, nParticles, &m_vMinOffset, &m_vMaxOffset, &m_vMinVel, &m_vMaxVel,
			&m_vColor1, &m_vColor2, m_fLifetime, m_fLifetime);
		if(m_fBurstWait > 0.001f)
			m_fInterval = Random(0.01f, 1.0f) * m_fBurstWait;
		else
			m_fInterval = 0.01f;
		if(m_fRotationVel != 0.0f)
		{
			g_pClientDE->GetObjectRotation(m_hSystem, &rot);
			g_pClientDE->EulerRotateY(&rot, fTime * m_fRotationVel);
			g_pClientDE->SetObjectRotation(m_hSystem, &rot);
		}
		m_fLastTime = fNow;
	}
}


bool ParticleSystem::IsDone()
{
	return false;
}


void ParticleSystem::Clear()
{
	if(m_hSystem)
	{
		g_pClientDE->DeleteObject(m_hSystem);
		m_hSystem = 0;
	}
}
