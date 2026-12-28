// TicklerShot.cpp -- see TicklerShot.h
//
// cshell.dll 0x20044420 to 0x200455b0.

#include <math.h>
#include "TicklerShot.h"
#include "ObjectCreate.h"
#include "TickCounter.h"
#include "Trace.h"

#define SHOT_LENGTH		2048.0f
#define SHOT_HALFWIDTH	16.0f

static TicklerShotCreator	g_TicklerShots;
static SfxRegister			g_RegisterTicklerShots(SFX_TICKLERSHOT, &g_TicklerShots);


TicklerShotCreator::~TicklerShotCreator()
{
	DeletePool();
}


void TicklerShotCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir;

	g_TickCounters.Start(g_nTickerShotTicks);
	g_pClientDE->ReadFromMessageVector(hMessage, &vPos);
	g_pClientDE->ReadFromMessageVector(hMessage, &vDir);
	TicklerShot *pShot = m_pPool->Alloc();
	if(pShot)
		pShot->Setup(&vPos, &vDir);
	g_TickCounters.Stop(g_nTickerShotTicks);
}


TicklerShot::~TicklerShot()
{
	Clear();
}


#define SET_SHOTPOINT(i, vPos)\
	VEC_COPY(line.m_Points[i].m_Pos, vPos);

#define SET_SHOTTEXTURE(i, fU, fV)\
	VEC_SET(line.m_Points[i].m_TexCoord, fU, fV, 0.0f);

#define SET_SHOTCOLOR(i)\
	line.m_Points[i].r = 1.0f;\
	line.m_Points[i].g = 1.0f;\
	line.m_Points[i].b = 1.0f;\
	line.m_Points[i].a = 1.0f;


void TicklerShot::Setup(DVector *pPos, DVector *pDir)
{
	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | 2 | FLAG_SPRITECHROMAKEY;
	create.SetSkinName("sprites/beams/TicklerShot.spr");
	*create.m_pPos = *pPos;
	m_hLines = CreateObject(&create);

	TraceInfo hit;
	hit.TraceDir(*pPos, *pDir, SHOT_LENGTH, 6, FilterWorld, 0, 0x4443);

	DVector vRight, vNearRight, vNearLeft, vRightTop, vLeftTop, vRightBottom, vLeftBottom;
	VEC_SET(vRight, pDir->z, 0.0f, -pDir->x);
	float fMag = 1.0f / VEC_MAG(vRight);
	VEC_MULSCALAR(vRight, vRight, fMag);
	VEC_MULSCALAR(vNearRight, vRight, SHOT_HALFWIDTH);
	VEC_ADD(vNearRight, vNearRight, *pPos);
	VEC_MULSCALAR(vNearLeft, vRight, -SHOT_HALFWIDTH);
	VEC_ADD(vNearLeft, vNearLeft, *pPos);

	float fWidth = (float)tan(MATH_PI / 32.0f) * hit.m_fDist;
	float fHeight = (float)tan(MATH_PI / 160.0f) * hit.m_fDist;
	VEC_MULSCALAR(vRightTop, vRight, fWidth);
	VEC_ADD(vRightTop, vRightTop, hit.m_vPoint);
	fWidth *= -1.0f;
	VEC_MULSCALAR(vLeftTop, vRight, fWidth);
	VEC_ADD(vLeftTop, vLeftTop, hit.m_vPoint);
	VEC_COPY(vRightBottom, vRightTop);
	VEC_COPY(vLeftBottom, vLeftTop);
	vRightTop.y += fHeight;
	vLeftTop.y += fHeight;
	vRightBottom.y -= fHeight;
	vLeftBottom.y -= fHeight;

	// The top, the bottom and the two sides, and then the end of the beam.
	DELine line;
	line.m_Flags = 1;
	SET_SHOTPOINT(0, vLeftTop);
	SET_SHOTTEXTURE(0, 0.0f, 0.0f);
	SET_SHOTCOLOR(0);
	SET_SHOTPOINT(1, vRightTop);
	SET_SHOTTEXTURE(1, 1.0f, 0.0f);
	SET_SHOTCOLOR(1);
	SET_SHOTPOINT(2, vNearLeft);
	SET_SHOTTEXTURE(2, 0.0f, 1.0f);
	SET_SHOTCOLOR(2);
	SET_SHOTPOINT(3, vNearRight);
	SET_SHOTTEXTURE(3, 1.0f, 1.0f);
	SET_SHOTCOLOR(3);
	m_Lines.Add(g_pClientDE->AddLine(m_hLines, &line));

	SET_SHOTPOINT(0, vLeftBottom);
	SET_SHOTPOINT(1, vRightBottom);
	m_Lines.Add(g_pClientDE->AddLine(m_hLines, &line));

	SET_SHOTPOINT(0, vLeftBottom);
	SET_SHOTPOINT(1, vLeftTop);
	SET_SHOTPOINT(2, vNearLeft);
	SET_SHOTPOINT(3, vNearLeft);
	m_Lines.Add(g_pClientDE->AddLine(m_hLines, &line));

	SET_SHOTPOINT(0, vRightBottom);
	SET_SHOTPOINT(1, vRightTop);
	SET_SHOTPOINT(2, vNearRight);
	SET_SHOTPOINT(3, vNearRight);
	m_Lines.Add(g_pClientDE->AddLine(m_hLines, &line));

	SET_SHOTPOINT(0, vLeftTop);
	SET_SHOTPOINT(1, vLeftBottom);
	SET_SHOTPOINT(2, vRightTop);
	SET_SHOTPOINT(3, vRightBottom);
	SET_SHOTTEXTURE(0, 0.0f, 0.0f);
	SET_SHOTTEXTURE(1, 1.0f, 0.0f);
	SET_SHOTTEXTURE(2, 0.0f, 1.0f);
	SET_SHOTTEXTURE(3, 1.0f, 1.0f);
	m_Lines.Add(g_pClientDE->AddLine(m_hLines, &line));
}


void TicklerShot::Clear()
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
	m_Lines.Clear();
}


bool TicklerShot::IsDone()
{
	if(m_fTime <= 0.5f && m_hLines)
		return false;
	return true;
}


void TicklerShot::UpdateLine(HDELINE hLine, float fFade, float fMove)
{
	DELine line;

	line.m_Flags = 0;
	g_pClientDE->GetLineInfo(hLine, &line);
	float fAlpha = 1.0f - fFade;
	for(int i=0; i < 4; i++)
	{
		line.m_Points[i].m_TexCoord.y += fMove;
		line.m_Points[i].a = fAlpha;
	}
	g_pClientDE->SetLineInfo(hLine, &line);
}


void TicklerShot::Update(float fTime)
{
	m_fTime += fTime;
	if(!m_hLines || IsDone() == true)
		return;

	// Retail bug: nothing sets the position.
#ifndef KISSSRC_MODERN
	DVector vPos;
	g_pClientDE->SetObjectPos(m_hLines, &vPos);
#endif

	float fFade = m_fTime * 2.0f;
	for(int i=0; i < m_Lines.m_nLines; i++)
		UpdateLine(m_Lines.Get(i), fFade, fTime);
}
