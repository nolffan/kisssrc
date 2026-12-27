// SpawnSphere.cpp -- see SpawnSphere.h
//
// cshell.dll 0x200672c0 to 0x20067d50.

#include "SpawnSphere.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "Rotation.h"
#include "Sound.h"
#include "TrigTable.h"

static SpawnSphereCreator	g_SpawnSpheres;
static SfxRegister			g_RegisterSpawnSphere1(SFX_BASESPAWNER, &g_SpawnSpheres);
static SfxRegister			g_RegisterSpawnSphere2(SFX_SPAWNER, &g_SpawnSpheres);


SpawnSphereCreator::~SpawnSphereCreator()
{
	DeletePool();
}


void SpawnSphereCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos;

	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	AddSphere(&vPos, nId);
}


void SpawnSphereCreator::AddSphere(DVector *pPos, DBYTE nId)
{
	SpawnSphere *pSphere = m_pPool->Alloc();
	if(pSphere)
		pSphere->Setup(pPos, nId);
}


void SpawnSphereCreator::Update(float fTime)
{
	SpawnSphere *pNext;
	for(SpawnSphere *pSphere = m_pPool->m_pActive; pSphere; pSphere = pNext)
	{
		pNext = (SpawnSphere*)pSphere->m_pNextActive;
		pSphere->Update(fTime);
		if(pSphere->IsDone() == true)
			m_pPool->Free(pSphere);
	}
}


SpawnSphere::~SpawnSphere()
{
	m_Sphere.Clear();
	if(m_hLight)
	{
		g_pClientDE->DeleteObject(m_hLight);
		m_hLight = 0;
	}
}


void SpawnSphere::Term()
{
	m_Sphere.Clear();
	if(m_hLight)
	{
		g_pClientDE->DeleteObject(m_hLight);
		m_hLight = 0;
	}
}


void SpawnSphere::Setup(DVector *pPos, DBYTE nId)
{
	VEC_COPY(m_vPos, *pPos);
	ROT_INIT(m_Rot);
	m_vTurnSpeed.x = Random(MATH_PI / 2.0f, MATH_PI);
	m_vTurnSpeed.y = Random(MATH_PI / 2.0f, MATH_PI);
	m_vTurnSpeed.z = Random(MATH_PI / 2.0f, MATH_PI);
	if(RandomInt(0, 1) < 1)
		m_vTurnSpeed.x *= -1.0f;
	if(RandomInt(0, 1) < 1)
		m_vTurnSpeed.y *= -1.0f;
	if(RandomInt(0, 1) < 1)
		m_vTurnSpeed.z *= -1.0f;
	m_Sphere.Create("sprites/credits/lightning.spr", pPos, 32, 0.5f, 32.0f, 0.95f, 0);

	SoundInfo sound;
	sound.Play3D("sounds/environment/spawner/spawn.wav", pPos, 2, SOUNDRADIUS_LARGE, 0);
	if(nId == SFX_BASESPAWNER)
	{
		ObjectCreate create;
		create.m_pStruct->m_ObjectType = OT_LIGHT;
		VEC_COPY(*create.m_pPos, *pPos);
		*create.m_pFlags = 0x61;
		m_hLight = CreateObject(&create);
		if(m_hLight)
		{
			g_pClientDE->SetLightColor(m_hLight, 0.0f, 0.0f, 0.0f);
			g_pClientDE->SetLightRadius(m_hLight, 0.0f);
		}
	}
}


// RETAIL BUG: the color of the light is always black.
void SpawnSphere::Update(float fTime)
{
	m_fTime += fTime;
	PlasmaSphere *pSphere = &m_Sphere;
	if(pSphere->IsDone())
	{
		pSphere->Clear();
		return;
	}

	pSphere->SetAlpha(g_TrigTable.m_pSines[(int)((pSphere->GetFraction() + 1.0f) * g_TrigTable.m_nQuarter)]);
	float fScale = g_TrigTable.m_pSines[(int)(pSphere->GetFraction() * g_TrigTable.m_nHalf)] * 2.5f;
	m_Sphere.m_fScale = fScale;
	g_pClientDE->EulerRotateX(&m_Rot, fTime * m_vTurnSpeed.x);
	g_pClientDE->EulerRotateY(&m_Rot, fTime * m_vTurnSpeed.y);
	g_pClientDE->EulerRotateZ(&m_Rot, fTime * m_vTurnSpeed.z);
	pSphere->Update(&m_vPos, &m_Rot, fTime);
	if(m_hLight)
		g_pClientDE->SetLightRadius(m_hLight, fScale * 64.0f);
}


bool SpawnSphere::IsDone()
{
	return m_Sphere.IsDone();
}
