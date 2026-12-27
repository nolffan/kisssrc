// RailBeam.cpp -- see RailBeam.h
//
// cshell.dll 0x2003f6d0 to 0x20040340.

#include "RailBeam.h"
#include "IndexFile.h"
#include "ObjectCreate.h"
#include "ParticleSpawn.h"
#include "Random.h"

// One ring of the spiral.
struct RailRing
{
	float	m_fMinRadius;
	float	m_fMaxRadius;
	float	m_fMinScale;
	float	m_fMaxScale;
	float	m_fStep;			// from this ring to the next ring
};

#define NUM_RAILRINGS		16
#define NUM_RAILDIRS		8
#define RAIL_SCALE			2.25f

static RailRing s_Rings[NUM_RAILRINGS] =		// 0x2010cfe0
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
	{0.5f, 2.0f, 0.0185f, 0.03f, 1.4f},
	{0.5f, 1.75f, 0.0175f, 0.03f, 1.5f},
	{0.5f, 1.5f, 0.015f, 0.03f, 1.4f},
	{0.25f, 1.25f, 0.0125f, 0.0175f, 1.3f},
	{0.25f, 1.0f, 0.0075f, 0.0125f, 1.25f},
};

static DVector			s_vRing[NUM_RAILDIRS];							// 0x20128790

static RailBeamCreator	g_RailBeams;
static SfxRegister		g_RegisterRailBeams(SFX_RAILBEAM, &g_RailBeams);


RailBeamCreator::~RailBeamCreator()
{
	DeletePool();
}


void RailBeamCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vFrom, vTo, vDir, vForward, vUp, vRight, vPos;

	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	g_pClientDE->ReadFromMessageVector(hMessage, &vFrom);
	g_pClientDE->ReadFromMessageVector(hMessage, &vTo);

	RailBeam *pBeam = m_pPool->Alloc();
	if(pBeam)
		pBeam->Setup(&vFrom, &vTo, nSprite);

	VEC_SUB(vDir, vTo, vFrom);
	Rotation rot;
	float fMag = 1.0f / VEC_MAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fMag);

	rot.Align(&vDir, &g_vUp);
	rot.GetVectors(&vForward, &vUp, &vRight);
	rot.Align(&vRight, &vUp);
	rot.GetVectors(&s_vRing[0], &vUp, &vRight);
	int i;
	for(i=1; i < NUM_RAILDIRS; i++)
	{
		rot.RotateAroundAxis(&vForward, MATH_PI / 4.0f);
		rot.GetVectors(&s_vRing[i], &vUp, &vRight);
	}

	VEC_COPY(vPos, vFrom);
	bool bOdd = false;
	MistSpawn spawn;
	spawn.m_fTime = 0.15f;
	VEC_INIT(spawn.m_vVel);
	VEC_INIT(spawn.m_vAccel);

	for(i=0; i < NUM_RAILRINGS; i++)
	{
		float fRange = (s_Rings[i].m_fMaxScale - s_Rings[i].m_fMinScale) * 4.0f;
		int j = bOdd ? 1 : 0;
		bOdd = !bOdd;
		for(; j < NUM_RAILDIRS; j += 2)
		{
			float fRadius = Random(s_Rings[i].m_fMinRadius, s_Rings[i].m_fMaxRadius);
			float fDist = fRadius * RAIL_SCALE;
			DVector vOffset;
			spawn.m_dwFlags |= FLAG_SPRITECHROMAKEY;
			spawn.m_pSprite = "sprites/weapons/muzzleflash0.spr";
			VEC_MULSCALAR(vOffset, s_vRing[j], fDist);
			VEC_ADD(spawn.m_vPos, vOffset, vPos);
			float fScale = ((1.0f - fRadius / s_Rings[i].m_fMaxRadius) * fRange + s_Rings[i].m_fMinScale) * RAIL_SCALE;
			VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
			VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
			Particle *pParticle = spawn.Create(0);
			if(pParticle)
				AddEffect((Effect*)pParticle);
		}

		float fStep = s_Rings[i].m_fStep * RAIL_SCALE;
		vPos.x += fStep * vDir.x;
		vPos.y += fStep * vDir.y;
		vPos.z += fStep * vDir.z;
	}
}


RailBeam::~RailBeam()
{
	Clear();
}


void RailBeam::Setup(DVector *pFrom, DVector *pTo, DBYTE nSprite)
{
	Init();

	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | 2 | FLAG_SPRITECHROMAKEY;
	create.SetSkinName(g_pSpriteIndices->GetName(nSprite));
	*create.m_pPos = *pFrom;
	m_hLines = CreateObject(&create);

	DVector vLine;
	VEC_SUB(vLine, *pTo, *pFrom);
	float fLength = VEC_MAG(vLine) * (1.0f / 128.0f);

	DELine line;
	for(int i=0; i < 4; i++)
	{
		line.m_Points[i].r = 1.0f;
		line.m_Points[i].g = 1.0f;
		line.m_Points[i].b = 1.0f;
		line.m_Points[i].a = 1.0f;
	}
	line.m_Flags = 0x13;
	VEC_COPY(line.m_Points[0].m_Pos, *pFrom);
	line.m_Points[0].m_Pos.y -= 1.0f;
	VEC_SET(line.m_Points[0].m_TexCoord, 1.0f, fLength, 0.0f);
	VEC_COPY(line.m_Points[1].m_Pos, *pFrom);
	line.m_Points[1].m_Pos.y += 1.0f;
	VEC_SET(line.m_Points[1].m_TexCoord, 0.0f, fLength, 0.0f);
	VEC_COPY(line.m_Points[2].m_Pos, *pTo);
	line.m_Points[2].m_Pos.y -= 1.0f;
	VEC_SET(line.m_Points[2].m_TexCoord, 1.0f, 0.0f, 0.0f);
	VEC_COPY(line.m_Points[3].m_Pos, *pTo);
	line.m_Points[3].m_Pos.y += 1.0f;
	VEC_SET(line.m_Points[3].m_TexCoord, 0.0f, 0.0f, 0.0f);
	m_hLine = g_pClientDE->AddLine(m_hLines, &line);
}


void RailBeam::Update(float fTime)
{
	m_fTime += fTime;
	float fAlpha = 1.0f - m_fTime * 2.0f;
	if(fAlpha < 0.0f)
		fAlpha = 0.0f;

	DELine line;
	line.m_Flags = 0;
	g_pClientDE->GetLineInfo(m_hLine, &line);
	float fMove = fTime * 128.0f;
	for(int i=0; i < 4; i++)
	{
		line.m_Points[i].m_TexCoord.y += fMove;
		line.m_Points[i].a = fAlpha;
	}
	g_pClientDE->SetLineInfo(m_hLine, &line);
}


bool RailBeam::IsDone()
{
	return !m_hLines || !m_hLine || m_fTime >= 0.5f;
}


void RailBeam::Clear()
{
	if(m_hLines)
	{
		if(m_hLine)
		{
			g_pClientDE->RemoveLine(m_hLines, m_hLine);
			m_hLine = 0;
		}
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
}
