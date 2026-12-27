// GubSplat.cpp -- see GubSplat.h
//
// cshell.dll 0x200417a0 to 0x20041f80.

#include <stdlib.h>
#include "GubSplat.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "ParticleSpawn.h"
#include "Random.h"
#include "Trace.h"

static GubSplatCreator	g_GubSplats;
static SfxRegister		g_RegisterGubSplats(SFX_GUBSPLAT, &g_GubSplats);


GubSplatCreator::GubSplatCreator()
{
}


void GubSplatCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);

	MistSpawn spawn;
	VEC_COPY(spawn.m_vPos, vPos);
	VEC_INIT(spawn.m_vVel);
	VEC_INIT(spawn.m_vAccel);
	spawn.m_fAlpha = 0.4f;
	spawn.m_fEndAlpha = 0.0f;
	VEC_SET(spawn.m_vScale, 0.25f, 0.25f, 0.25f);
	VEC_SET(spawn.m_vEndScale, 1.0f, 1.0f, 1.0f);
	spawn.m_fTime = 1.0f;
	spawn.m_pSprite = "sprites/effects/GubCloud.spr";
	Particle *pParticle = spawn.Create(0);
	if(pParticle)
		AddEffect((Effect*)pParticle);

	spawn.m_fAlpha = 0.75f;
	spawn.m_fEndAlpha = 0.0f;
	DRotation rot, rotDrop;
	g_pClientDE->AlignRotation(&rot, &vDir, &g_vUp);
	VEC_SET(spawn.m_vAccel, 0.0f, -600.0f, 0.0f);
	for(int i=0; i < 16; i++)
	{
		DVector vForward, vUp, vRight, vDrop;
		RandomizeRotation(&rot, &rotDrop, MATH_PI / 4.0f);
		g_pCommonLT->GetRotationVectors(rotDrop, vUp, vRight, vForward);
		float fSpeed = Random(120.0f, 240.0f);
		VEC_MULSCALAR(spawn.m_vVel, vForward, fSpeed);
		vDrop.x = Random(-8.0f, 8.0f) + vPos.x;
		vDrop.y = Random(-8.0f, 8.0f) + vPos.y;
		vDrop.z = Random(-8.0f, 8.0f) + vPos.z;
		VEC_COPY(spawn.m_vPos, vDrop);
		float fScale = Random(0.1f, 0.3f);
		VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
		fScale *= 0.25f;
		VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
		spawn.m_pSprite = (rand() & 1) ? "sprites/effects/GubDroplet1.spr" : "sprites/effects/GubDroplet2.spr";
		pParticle = spawn.Create(0);
		if(pParticle)
			AddEffect((Effect*)pParticle);
	}

	DVector vBack;
	VEC_MULSCALAR(vBack, vDir, -1.0f);
	TraceInfo hit;
	hit.TraceDir(vPos, vBack, 8.0f, 6, 0, 0, 1);
	if(hit.m_fFraction < 1.0f)
	{
		char *pSprite = (rand() & 1) ? "sprites/effects/gubsplat1.spr" : "sprites/effects/gubsplat2.spr";
		VEC_MULSCALAR(vPos, vDir, 0.1f);
		VEC_ADD(vPos, vPos, hit.m_vPoint);
		AddSplat(pSprite, &vPos, &vDir, 0.35f, 0.85f, 0.25f, hit.m_hPoly);
	}
}


void GubSplatCreator::AddSplat(char *pSprite, DVector *pPos, DVector *pDir, float fMinScale, float fMaxScale, float fAlpha, HPOLY hPoly)
{
	Rotation rot;
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_SPRITE;
	*create.m_pFlags = FLAG_VISIBLE | FLAG_SPRITE_REMOVE | FLAG_ROTATEABLESPRITE;
	*(Rotation*)create.m_pRotation = rot;
	*create.m_pPos = *pPos;
	create.SetFilename(pSprite);
	float fScale = Random(fMinScale, fMaxScale);
	VEC_SET(*create.m_pScale, fScale, fScale, fScale);
	HLOCALOBJ hSprite = CreateObject(&create);
	g_pClientDE->SetObjectColor(hSprite, 1.0f, 1.0f, 1.0f, fAlpha);
	g_pClientDE->ClipSprite(hSprite, hPoly);
}
