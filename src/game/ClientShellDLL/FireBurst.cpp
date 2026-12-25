// FireBurst.cpp -- see FireBurst.h
//
// cshell.dll 0x20043240 to 0x20043840.

#include "FireBurst.h"
#include "MotionMath.h"
#include "ParticleSpawn.h"
#include "Random.h"

#define FIRE_SPRITE		"sprites/particles/RedFire.spr"

static FireBurstCreator	g_FireBursts;
static SfxRegister		g_RegisterFireBursts(SFX_FIREBURST, &g_FireBursts);


void FireBurstCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);

	if(m_List.m_nItems >= MAX_FIREBURSTS)
		return;
	FireBurst *pBurst = new FireBurst(&vPos, &vDir);
	if(pBurst)
		m_List.AddItem(pBurst);
}


void FireBurstCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
	{
		m_List.m_pItems[i]->Update(fTime);
		if(m_List.m_pItems[i]->IsDone() == true)
		{
			m_List.DeleteItem(i);
			i--;
		}
	}
}


FireBurst::FireBurst(DVector *pPos, DVector *pDir)
{
	Rotation rot;
	m_pCanvas = CreateCanvas(pPos, &rot, FIRE_SPRITE, 0x211, DrawCanvas, 48);
	if(!m_pCanvas)
		return;

	int nDrops = RandomInt(20, 48);
	for(int i=0; i < nDrops; i++)
		AddDrop(pPos, pDir);
}


void FireBurst::Update(float fTime)
{
	if(m_pCanvas)
		m_pCanvas->Update(fTime);
}


bool FireBurst::IsDone()
{
	if(!m_pCanvas)
		return true;
	return m_pCanvas->GetCount() <= 0 ? true : false;
}


void FireBurst::AddDrop(DVector *pPos, DVector *pDir)
{
	MistSpawn spawn;

	spawn.m_fTime = Random(0.25f, 0.75f);
	VEC_COPY(spawn.m_vPos, *pPos);
	spawn.m_fEndAlpha = 0.0f;

	DRotation rot, rotDrop;
	DVector vUp, vRight, vForward;
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);
	RandomizeRotation(&rot, &rotDrop, MATH_HALFPI);
	g_pClientDE->GetRotationVectors(&rotDrop, &vUp, &vRight, &vForward);
	spawn.m_vVel.x = Random(100.0f, 250.0f) * vForward.x;
	spawn.m_vVel.y = Random(100.0f, 250.0f) * vForward.y;
	spawn.m_vVel.z = Random(100.0f, 250.0f) * vForward.z;
	VEC_SET(spawn.m_vAccel, 0.0f, -600.0f, 0.0f);
	spawn.m_pSprite = FIRE_SPRITE;
	float fScale = Random(0.2f, 0.35f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	fScale *= 0.5f;
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	spawn.m_dwFlags = FLAG_SPRITECHROMAKEY;

	if(m_pCanvas)
	{
		Particle *pParticle = spawn.Create(m_pCanvas);
		if(pParticle)
			m_pCanvas->Add((CanvasSprite*)pParticle);
	}
}
