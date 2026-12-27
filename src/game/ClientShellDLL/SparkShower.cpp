// SparkShower.cpp -- see SparkShower.h
//
// cshell.dll 0x20064430 to 0x20064620.

#include "SparkShower.h"
#include "MotionMath.h"
#include "ParticleSpawn.h"
#include "Random.h"

static SparkShowerCreator	g_SparkShowers;
static SfxRegister			g_RegisterSparkShowers(SFX_SPARKSHOWER, &g_SparkShowers);


SparkShowerCreator::SparkShowerCreator()
{
}


void SparkShowerCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;

	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	m_pSprite = g_pSpriteIndices->GetName(nSprite);
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);
	VEC_MULSCALAR(vDir, vDir, -1.0f);
	int nSparks = RandomInt(8, 16);
	for(int i=0; i < nSparks; i++)
		AddSpark(&vPos, &vDir);
}


void SparkShowerCreator::AddSpark(DVector *pPos, DVector *pDir)
{
	DRotation rot, rotNew;
	DVector vUp, vRight, vForward;

	SparkSpawn spawn;
	spawn.m_fTime = Random(0.5f, 1.5f);
	VEC_COPY(spawn.m_vPos, *pPos);
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);
	RandomizeRotation(&rot, &rotNew, MATH_PI / 2.0f);
	g_pClientDE->GetRotationVectors(&rotNew, &vUp, &vRight, &vForward);
	VEC_COPY(spawn.m_vDir, vForward);
	spawn.m_fSpeed = Random(100.0f, 250.0f);
	spawn.m_pSprite = m_pSprite;
	spawn.m_fLength = 2.0f;
	spawn.m_fHalfWidth = 0.75f;
	Particle *pParticle = spawn.Create(false);
	if(pParticle)
		AddEffect((Effect*)pParticle);
}
