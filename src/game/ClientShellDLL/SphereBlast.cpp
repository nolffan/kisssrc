// SphereBlast.cpp -- see SphereBlast.h
//
// cshell.dll 0x20066a00 to 0x200672c0.

#include "SphereBlast.h"
#include "CameraStates.h"
#include "ClientShell.h"
#include "Random.h"
#include "Rotation.h"
#include "TrigTable.h"

static SphereBlastCreator	g_SphereBlasts;
static SfxRegister			g_RegisterSphereBlasts(SFX_SPHEREBLAST, &g_SphereBlasts);


SphereBlastCreator::~SphereBlastCreator()
{
	DeletePool();
}


void SphereBlastCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos;

	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	float fScale = g_pClientDE->ReadFromMessageFloat(hMessage);
	DBYTE bFlash = g_pClientDE->ReadFromMessageByte(hMessage);
	AddBlast(&vPos, nSprite, fScale, bFlash);
}


void SphereBlastCreator::AddBlast(DVector *pPos, int nSprite, float fScale, DBYTE bFlash)
{
	SphereBlast *pBlast = m_pPool->Alloc();
	if(pBlast)
		pBlast->Setup(pPos, nSprite, fScale, bFlash);
}


void SphereBlastCreator::Update(float fTime)
{
	SphereBlast *pNext;
	for(SphereBlast *pBlast = m_pPool->m_pActive; pBlast; pBlast = pNext)
	{
		pNext = (SphereBlast*)pBlast->m_pNextActive;
		pBlast->Update(fTime);
		if(pBlast->IsDone() == true)
			m_pPool->Free(pBlast);
	}
}


void SphereBlast::Setup(DVector *pPos, int nSprite, float fScale, DBYTE bFlash)
{
	VEC_COPY(m_vPos, *pPos);
	ROT_INIT(m_Rot);
	m_vTurnSpeed.x = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
	m_vTurnSpeed.y = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
	m_vTurnSpeed.z = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
	char *pSprite = g_pSpriteIndices->GetName(nSprite);
	if(!pSprite)
		pSprite = "sprites/beams/explosion.spr";
	m_Sphere.Create(pSprite, pPos, 32, 0.5f, fScale * 32.0f, 0.95f, 0);
	if(bFlash == 1)
	{
		DVector vColor(1.0f, 1.0f, 1.0f);
		g_pClientShell->AddFlash(pPos, 256.0f, vColor, 0.5f);
		ShakeCamera(pPos, 0.5f);
	}
}


void SphereBlast::Update(float fTime)
{
	m_fTime += fTime;
	PlasmaSphere *pSphere = &m_Sphere;
	if(pSphere->IsDone())
	{
		pSphere->Clear();
		return;
	}

	pSphere->SetAlpha(g_TrigTable.m_pSines[(int)((pSphere->GetFraction() + 1.0f) * g_TrigTable.m_nQuarter)]);
	m_Sphere.m_fScale = g_TrigTable.m_pSines[(int)(pSphere->GetFraction() * g_TrigTable.m_nQuarter)] * 2.5f;
	g_pClientDE->EulerRotateX(&m_Rot, fTime * m_vTurnSpeed.x);
	g_pClientDE->EulerRotateY(&m_Rot, fTime * m_vTurnSpeed.y);
	g_pClientDE->EulerRotateZ(&m_Rot, fTime * m_vTurnSpeed.z);
	pSphere->Update(&m_vPos, &m_Rot, fTime);
}


bool SphereBlast::IsDone()
{
	return m_Sphere.IsDone();
}
