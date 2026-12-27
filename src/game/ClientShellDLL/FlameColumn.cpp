// FlameColumn.cpp -- see FlameColumn.h
//
// cshell.dll 0x20062180 to 0x20062580.

#include "FlameColumn.h"
#include "ParticleSpawn.h"
#include "Random.h"
#include "Rotation.h"

#define NUM_COLUMNRINGS		16
#define NUM_COLUMNDIRS		8

FlameColumnCreator			g_FlameColumns;
static SfxRegister			g_RegisterFlameColumns(SFX_FLAMECOLUMN, &g_FlameColumns);

// The flames at a height of the column.
struct ColumnRing
{
	float			m_fMinRadius;					// +0x00
	float			m_fMaxRadius;					// +0x04
	float			m_fMinScale;					// +0x08
	float			m_fMaxScale;					// +0x0c
	float			m_fHeight;						// +0x10: to the next ring
};

static ColumnRing s_Rings[NUM_COLUMNRINGS] =						// 0x2010e240
{
	{0.5f, 1.0f, 0.01f, 0.02f, 1.0f},
	{1.0f, 2.0f, 0.02f, 0.03f, 1.0f},
	{1.5f, 2.25f, 0.0225f, 0.04f, 1.0f},
	{2.0f, 3.5f, 0.0225f, 0.1f, 1.0f},
	{2.5f, 3.75f, 0.025f, 0.1f, 1.0f},
	{2.5f, 4.0f, 0.025f, 0.1f, 1.0f},
	{2.5f, 3.75f, 0.0225f, 0.1f, 1.0f},
	{2.0f, 3.5f, 0.0225f, 0.075f, 1.0f},
	{1.5f, 3.0f, 0.0215f, 0.065f, 1.1f},
	{0.75f, 2.5f, 0.02f, 0.055f, 1.2f},
	{0.75f, 2.0f, 0.019f, 0.04f, 1.3f},
	{0.65f, 2.0f, 0.0185f, 0.035f, 1.3f},
	{0.5f, 1.8f, 0.0175f, 0.03f, 1.2f},
	{0.4f, 1.4f, 0.016f, 0.025f, 1.1f},
	{0.3f, 1.0f, 0.015f, 0.02f, 0.8f},
	{0.15f, 0.6f, 0.0075f, 0.0145f, 0.65f}
};

static DVector	s_vDirs[NUM_COLUMNDIRS];							// 0x201a0f58


FlameColumnCreator::FlameColumnCreator()
{
}


FlameColumnCreator::~FlameColumnCreator()
{
}


void FlameColumnCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;

	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vDir);
	float fTime = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fScale = g_pClientDE->ReadFromMessageFloat(hMessage);
	char *pSprite = g_pSpriteIndices->GetName(nSprite);
	if(!pSprite)
		pSprite = "sprites/particles/flame1.spr";
	Add(&vPos, &vDir, pSprite, fTime, fScale);
}


void FlameColumnCreator::Add(DVector *pPos, DVector *pDir, char *pSprite, float fTime, float fScale)
{
	DVector vAxis, vForward, vRight, vPos, vOffset;
	int i;

	fScale *= 0.75f;
	Rotation rot;
	rot.Align(pDir, &g_vUp);
	rot.GetVectors(&vAxis, &vRight, &vForward);
	rot.Align(&vForward, &vRight);
	rot.GetVectors(&s_vDirs[0], &vRight, &vForward);
	for(i=1; i < NUM_COLUMNDIRS; i++)
	{
		rot.RotateAroundAxis(&vAxis, MATH_PI / 4.0f);
		rot.GetVectors(&s_vDirs[i], &vRight, &vForward);
	}

	VEC_COPY(vPos, *pPos);
	MistSpawn spawn;
	spawn.m_fTime = fTime;
	VEC_INIT(spawn.m_vAccel);
	spawn.m_dwFlags |= 0x10;
	VEC_INIT(spawn.m_vVel);
	bool bOdd = false;
	for(i=0; i < NUM_COLUMNRINGS; i++)
	{
		float fChange = (s_Rings[i].m_fMaxScale - s_Rings[i].m_fMinScale) * 4.0f;
		int j = bOdd ? 1 : 0;
		bOdd = !bOdd;
		for(; j < NUM_COLUMNDIRS; j += 2)
		{
			float fRadius = Random(s_Rings[i].m_fMinRadius, s_Rings[i].m_fMaxRadius);
			spawn.m_pSprite = pSprite;
			VEC_MULSCALAR(vOffset, s_vDirs[j], fRadius * fScale);
			VEC_ADD(spawn.m_vPos, vOffset, vPos);
			float fSize = ((1.0f - fRadius / s_Rings[i].m_fMaxRadius) * fChange + s_Rings[i].m_fMinScale) * fScale;
			VEC_SET(spawn.m_vScale, fSize, fSize, fSize);
			VEC_SET(spawn.m_vEndScale, fSize, fSize, fSize);
			Particle *pParticle = spawn.Create(0);
			if(pParticle)
				AddEffect((Effect*)pParticle);
		}
		VEC_ADDSCALED(vPos, vPos, *pDir, fScale * s_Rings[i].m_fHeight);
	}
}
