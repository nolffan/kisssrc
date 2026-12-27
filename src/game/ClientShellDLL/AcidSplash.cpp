// AcidSplash.cpp -- see AcidSplash.h
//
// cshell.dll 0x2003df80 to 0x2003e150.

#include "AcidSplash.h"
#include "MotionMath.h"
#include "ParticleSpawn.h"
#include "Random.h"

static AcidSplashCreator	g_AcidSplashes;
static SfxRegister			g_RegisterAcidSplashes(SFX_ACIDSPLASH, &g_AcidSplashes);


AcidSplashCreator::AcidSplashCreator()
{
}


void AcidSplashCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);

	int nDrops = RandomInt(10, 20);
	for(int i=0; i < nDrops; i++)
		AddDrop(&vPos, &vDir);
}


void AcidSplashCreator::AddDrop(DVector *pPos, DVector *pDir)
{
	MistSpawn spawn;

	spawn.m_fTime = Random(0.5f, 1.25f);
	spawn.m_fEndAlpha = 0.0f;
	VEC_COPY(spawn.m_vPos, *pPos);
	DVector vDir;
	RandomDirection(&vDir);
	spawn.m_vVel.x = Random(5.0f, 25.0f) * vDir.x;
	spawn.m_vVel.y = Random(5.0f, 25.0f) * vDir.y;
	spawn.m_vVel.z = Random(5.0f, 25.0f) * vDir.z;
	VEC_SET(spawn.m_vAccel, 0.0f, 120.0f, 0.0f);
	spawn.m_pSprite = "sprites/particles/AcidBall.spr";
	float fScale = Random(0.1f, 0.2f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	fScale *= 0.5f;
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	spawn.m_dwFlags = FLAG_SPRITECHROMAKEY;

	Particle *pParticle = spawn.Create(0);
	if(pParticle)
		AddEffect((Effect*)pParticle);
}
