// AcidBall.cpp -- see AcidBall.h
//
// cshell.dll 0x2003d6a0 to 0x2003df80.

#include "AcidBall.h"
#include "Motion.h"
#include "ParticleSpawn.h"
#include "Random.h"

static AcidBallCreator	g_AcidBalls;											// 0x20128748
static SfxRegister		g_RegisterAcidBalls(SFX_ACIDBALL, &g_AcidBalls);


void AcidBallCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	AcidBall *pBall = new AcidBall(object);
	if(pBall)
	{
		DVector vScale;
		VEC_SET(vScale, 1.5f, 1.5f, 1.5f);
		g_pClientDE->SetObjectScale(object.m_hObject, &vScale);
		if(!m_List.AddItem(pBall))
			delete pBall;
	}
}


void AcidBallCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
		m_List.m_pItems[i]->Update(fTime);
}


void AcidBallCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		AcidBall *pBall = m_List.m_pItems[i];
		if(object.m_hObject == pBall->m_hBall)
		{
			pBall->Clear();
			m_List.DeleteItem(i);
		}
	}
}


AcidBall::AcidBall(ObjectRef &object) : ObjectEffect(object)
{
	m_hBall = object.m_hObject;
	g_pClientDE->GetObjectPos(m_hBall, &m_vPos);
	m_bFirst = true;
	m_Particles.Create(64);
	m_Velocity.Init(&m_vPos);
}


AcidBall::~AcidBall()
{
	m_Object.m_hObject = 0;
	Clear();
}


void AcidBall::Update(float fTime)
{
	DRotation rot;
	g_pClientDE->GetObjectPos(m_hBall, &m_vPos);
	g_pClientDE->GetObjectRotation(m_hBall, &rot);
	g_pClientDE->EulerRotateX(&rot, fTime * MATH_CIRCLE);
	g_pClientDE->EulerRotateY(&rot, fTime * MATH_PI);
	g_pClientDE->SetObjectRotation(m_hBall, &rot);

	if(m_bFirst == true)
	{
		m_Tracker.Init(&m_vPos, 8.0f, 0.1f);
		m_bFirst = false;
	}

	DVector vPoint, vVel;
	float fFraction, fLeft;
	m_Tracker.Move(&m_vPos, fTime);
	while(m_Tracker.GetNext(&vPoint, &fFraction, &fLeft) == true)
	{
		vPoint.x = Random(-1.0f, 1.0f) + m_vPos.x;
		vPoint.y = Random(-1.0f, 1.0f) + m_vPos.y;
		vPoint.z = Random(-1.0f, 1.0f) + m_vPos.z;
		AddAcid(&vPoint);
	}

	m_Velocity.Update(&m_vPos, fTime);
	m_Velocity.GetVelocity(&vVel);
	VEC_MULSCALAR(vVel, vVel, 0.75f);

	for(int i=0; i < m_Particles.m_nItems; i++)
	{
		Particle *pParticle = m_Particles.m_pItems[i];
		DriftMotion *pMotion = (DriftMotion*)pParticle->m_pMotion;
		VEC_COPY(pMotion->m_vDrift, vVel);
		pParticle->Update(fTime);
		if(pParticle->IsDone() == true)
		{
			m_Particles.DeleteItem(i);
			i--;
		}
	}
}


void AcidBall::AddAcid(DVector *pPos)
{
	DriftFlameSpawn spawn;

	spawn.m_fTime = Random(0.35f, 0.55f);
	spawn.m_fEndAlpha = 0.0f;
	m_Velocity.GetVelocity(&spawn.m_vDrift);
	VEC_COPY(spawn.m_vPos, *pPos);
	VEC_INIT(spawn.m_vVel);
	VEC_INIT(spawn.m_vAccel);
	spawn.m_pSprite = "sprites/particles/AcidBall.spr";
	float fScale = Random(0.2f, 0.25f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	fScale *= 0.5f;
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	spawn.m_dwFlags = 0;

	Particle *pParticle = spawn.Create(0);
	if(pParticle)
	{
		if(!m_Particles.AddItem(pParticle))
			delete pParticle;
	}
}


void AcidBall::Clear()
{
	m_Particles.DeleteAll();
}
