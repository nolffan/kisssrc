// UnipsychoBurst.cpp -- see UnipsychoBurst.h
//
// cshell.dll 0x200478d0 to 0x20047f10.

#include "UnipsychoBurst.h"
#include "MotionMath.h"
#include "ParticleSpawn.h"
#include "Random.h"

#define FIRE_SPRITE		"sprites/particles/UnipsychoFire.spr"

static UnipsychoBurstCreator	g_UnipsychoBursts;
static SfxRegister				g_RegisterUnipsychoBursts(SFX_UNIPSYCHOBURST, &g_UnipsychoBursts);


void UnipsychoBurstCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);

	if(m_List.m_nItems >= MAX_UNIPSYCHOBURSTS)
		return;
	UnipsychoBurst *pBurst = new UnipsychoBurst(&vPos, &vDir);
	if(pBurst)
		m_List.AddItem(pBurst);
}


void UnipsychoBurstCreator::Update(float fTime)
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


UnipsychoBurst::UnipsychoBurst(DVector *pPos, DVector *pDir)
{
	Rotation rot;
	m_pCanvas = CreateCanvas(pPos, &rot, FIRE_SPRITE, 0x211, DrawCanvas, 48);
	if(!m_pCanvas)
		return;

	int nFlames = RandomInt(20, 48);
	for(int i=0; i < nFlames; i++)
		AddFlame(pPos, pDir);
}


void UnipsychoBurst::Update(float fTime)
{
	if(m_pCanvas)
		m_pCanvas->Update(fTime);
}


bool UnipsychoBurst::IsDone()
{
	if(!m_pCanvas)
		return true;
	return m_pCanvas->GetCount() <= 0 ? true : false;
}


void UnipsychoBurst::AddFlame(DVector *pPos, DVector *pDir)
{
	FlameSpawn spawn;

	spawn.m_fTime = Random(0.5f, 1.5f);
	VEC_COPY(spawn.m_vPos, *pPos);
	spawn.m_fEndAlpha = 0.75f;

	DRotation rot, rotFlame;
	DVector vUp, vRight, vForward;
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);
	RandomizeRotation(&rot, &rotFlame, MATH_HALFPI);
	g_pClientDE->GetRotationVectors(&rotFlame, &vUp, &vRight, &vForward);
	spawn.m_vVel.x = Random(100.0f, 250.0f) * vForward.x;
	spawn.m_vVel.y = Random(100.0f, 250.0f) * vForward.y;
	spawn.m_vVel.z = Random(100.0f, 250.0f) * vForward.z;
	VEC_SET(spawn.m_vAccel, 0.0f, -120.0f, 0.0f);
	spawn.m_pSprite = FIRE_SPRITE;
	float fScale = Random(0.1f, 0.175f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	VEC_SET(spawn.m_vEndScale, 0.0f, 0.0f, 0.0f);
	VEC_SET(spawn.m_vColor, 1.0f, 1.0f, 1.0f);
	VEC_SET(spawn.m_vEndColor, 0.5f, 0.0f, 0.0f);
	spawn.m_dwFlags = 0x210;

	if(m_pCanvas)
	{
		Particle *pParticle = spawn.Create(m_pCanvas);
		if(pParticle)
			m_pCanvas->Add((CanvasSprite*)pParticle);
	}
}
