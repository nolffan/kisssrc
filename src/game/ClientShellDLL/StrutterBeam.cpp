// StrutterBeam.cpp -- see StrutterBeam.h
//
// cshell.dll 0x20041f80 to 0x200428e0.

#include "StrutterBeam.h"
#include "IndexFile.h"
#include "ObjectCreate.h"

static StrutterBeamCreator	g_StrutterBeams;
static SfxRegister			g_RegisterStrutterBeams(SFX_STRUTTERBEAM, &g_StrutterBeams);


StrutterBeamCreator::~StrutterBeamCreator()
{
	DeletePool();
}


void StrutterBeamCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	int nBeams = g_pClientDE->ReadFromMessageByte(hMessage);

	for(int i=0; i < nBeams; i++)
	{
		DVector vFrom, vTo;
		g_pClientDE->ReadFromMessageVector(hMessage, &vFrom);
		g_pClientDE->ReadFromMessageVector(hMessage, &vTo);
		StrutterBeam *pBeam = m_pPool->Alloc();
		if(pBeam)
			pBeam->Setup(&vFrom, &vTo, nSprite);
	}
}


StrutterBeam::~StrutterBeam()
{
	Clear();
}


void StrutterBeam::Setup(DVector *pFrom, DVector *pTo, DBYTE nSprite)
{
	Init();

	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | 2 | FLAG_SPRITECHROMAKEY;
	create.SetSkinName(g_pSpriteIndices->GetName(nSprite));
	*create.m_pPos = *pFrom;
	m_hLines = CreateObject(&create);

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
	VEC_SET(line.m_Points[0].m_TexCoord, 1.0f, 0.0f, 0.0f);
	VEC_COPY(line.m_Points[1].m_Pos, *pFrom);
	line.m_Points[1].m_Pos.y += 1.0f;
	VEC_SET(line.m_Points[1].m_TexCoord, 0.0f, 0.0f, 0.0f);
	VEC_COPY(line.m_Points[2].m_Pos, *pTo);
	line.m_Points[2].m_Pos.y -= 1.0f;
	VEC_SET(line.m_Points[2].m_TexCoord, 1.0f, 1.0f, 0.0f);
	VEC_COPY(line.m_Points[3].m_Pos, *pTo);
	line.m_Points[3].m_Pos.y += 1.0f;
	VEC_SET(line.m_Points[3].m_TexCoord, 0.0f, 1.0f, 0.0f);
	line.m_Points[0].a = 0.0f;
	line.m_Points[1].a = 0.0f;
	m_hLine = g_pClientDE->AddLine(m_hLines, &line);
}


void StrutterBeam::Update(float fTime)
{
	m_fTime += fTime;
	float fAlpha = 1.0f - m_fTime * 2.0f;
	if(fAlpha < 0.0f)
		fAlpha = 0.0f;

	DELine line;
	line.m_Flags = 0;
	g_pClientDE->GetLineInfo(m_hLine, &line);
	for(int i=2; i < 4; i++)
		line.m_Points[i].a = fAlpha;
	g_pClientDE->SetLineInfo(m_hLine, &line);
}


bool StrutterBeam::IsDone()
{
	return !m_hLines || !m_hLine || m_fTime >= 0.5f;
}


void StrutterBeam::Clear()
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
