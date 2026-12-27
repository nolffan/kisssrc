// TicklerHead.cpp -- see TicklerHead.h
//
// cshell.dll 0x20043840 to 0x20044420.

#include <math.h>
#include "TicklerHead.h"
#include "ObjectCreate.h"
#include "TickCounter.h"

static TicklerPoint s_Left[] =			// 0x2010d248
{
	{"#l1", 0.75f, 0.9375f, 0.1f, 0},
	{"#l2", 0.9375f, 0.75f, 0.1f, 1},
	{"#l3", 0.75f, 0.56f, 1.0f, 2},
	{"#l4", 0.9375f, 0.5f, 0.1f, 3},
	{"#l5", 0.9375f, 0.125f, 0.1f, 4},
	{"#l6", 0.75f, 0.31f, 1.0f, 5},
	{"#l7", 0.68f, 0.125f, 0.1f, 6},
};

static TicklerPoint s_Center[] =		// 0x2010d2d8
{
	{"#c1", 0.5f, 0.9375f, 0.1f, 7},
	{"#c2", 0.5f, 0.61f, 1.0f, 8},
	{"#c3", 0.5f, 0.25f, 1.0f, 9},
	{"#c4", 0.5f, 0.0625f, 0.1f, 10},
};

static TicklerPoint s_Right[] =			// 0x2010d328
{
	{"#r1", 0.25f, 0.9375f, 0.1f, 11},
	{"#r2", 0.0625f, 0.75f, 0.1f, 12},
	{"#r3", 0.25f, 0.56f, 1.0f, 13},
	{"#r4", 0.0625f, 0.5f, 0.1f, 14},
	{"#r5", 0.0625f, 0.125f, 0.1f, 15},
	{"#r6", 0.25f, 0.31f, 1.0f, 16},
	{"#r7", 0.325f, 0.125f, 0.1f, 17},
};

#define NUM_TICKLERPARTS	12

static TicklerPart s_Parts[NUM_TICKLERPARTS] =		// 0x2010d3b8
{
	{{&s_Left[0], &s_Left[1], 0, &s_Left[2]}, 5},
	{{&s_Left[1], &s_Left[2], &s_Left[3], &s_Left[5]}, 1},
	{{&s_Left[3], &s_Left[5], &s_Left[4], &s_Left[6]}, 1},
	{{&s_Left[0], &s_Center[0], &s_Left[2], &s_Center[1]}, 1},
	{{&s_Left[2], &s_Center[1], &s_Left[5], &s_Center[2]}, 1},
	{{&s_Left[5], &s_Center[2], &s_Left[6], &s_Center[3]}, 1},
	{{&s_Right[0], &s_Right[1], 0, &s_Right[2]}, 5},
	{{&s_Right[1], &s_Right[2], &s_Right[3], &s_Right[5]}, 1},
	{{&s_Right[3], &s_Right[5], &s_Right[4], &s_Right[6]}, 1},
	{{&s_Right[0], &s_Center[0], &s_Right[2], &s_Center[1]}, 1},
	{{&s_Right[2], &s_Center[1], &s_Right[5], &s_Center[2]}, 1},
	{{&s_Right[5], &s_Center[2], &s_Right[6], &s_Center[3]}, 1},
};

static TicklerHeadCreator	g_TicklerHeads;
static SfxRegister			g_RegisterTicklerHeads(SFX_TICKLERHEAD, &g_TicklerHeads);


TicklerHeadCreator::~TicklerHeadCreator()
{
	DeletePool();
}


void TicklerHeadCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	g_TickCounters.Start(g_nTickerHeadTicks);
	TicklerHead *pHead = m_pPool->Alloc();
	if(pHead)
		pHead->Setup(object);
	g_TickCounters.Stop(g_nTickerHeadTicks);
}


TicklerHead::~TicklerHead()
{
	Clear();
}


void TicklerHead::AddPart(HLOCALOBJ hObject, HLOCALOBJ hLines, TicklerPart *pPart)
{
	DVector vPos;
	DRotation rot;
	DELine line;

	line.m_Flags = pPart->m_nType;
	for(int i=0; i < 4; i++)
	{
		if(pPart->m_pPoints[i])
		{
			g_pClientDE->GetModelNodeTransform(hObject, pPart->m_pPoints[i]->m_pNode, &vPos, &rot);
			VEC_COPY(line.m_Points[i].m_Pos, vPos);
			VEC_SET(line.m_Points[i].m_TexCoord, pPart->m_pPoints[i]->m_fU, pPart->m_pPoints[i]->m_fV, 0.0f);
			line.m_Points[i].r = 1.0f;
			line.m_Points[i].g = 1.0f;
			line.m_Points[i].b = 1.0f;
			line.m_Points[i].a = 1.0f;
		}
	}
	m_Lines.Add(g_pClientDE->AddLine(m_hLines, &line));
}


void TicklerHead::Setup(ObjectRef object)
{
	DVector vPos;

	m_hObject = object.m_hObject;
	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | 2 | FLAG_SPRITECHROMAKEY;
	create.SetSkinName("sprites/beams/ticklerhead.spr");
	g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
	create.SetPos(vPos);
	m_hLines = CreateObject(&create);
	if(!m_hLines)
		return;

	for(int i=0; i < NUM_TICKLERPARTS; i++)
		AddPart(object.m_hObject, m_hLines, &s_Parts[i]);
}


void TicklerHead::Clear()
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
	m_Lines.Clear();
}


bool TicklerHead::IsDone()
{
	if(m_fTime <= 1.267f && m_hLines)
		return false;
	return true;
}


void TicklerHead::UpdatePart(HDELINE hLine, TicklerPart *pPart, float fAlpha, float fTurn, float fTime)
{
	DVector vPos;
	DRotation rot;
	DELine line;

	line.m_Flags = 0;
	g_pClientDE->GetLineInfo(hLine, &line);
	for(int i=0; i < 4; i++)
	{
		TicklerPoint *pPoint = pPart->m_pPoints[i];
		if(pPoint)
		{
			g_pClientDE->GetModelNodeTransform(m_hObject, pPoint->m_pNode, &vPos, &rot);
			vPos.y += 8.0f;
			VEC_COPY(line.m_Points[i].m_Pos, vPos);
			float fAngle = pPoint->m_nIndex * (MATH_CIRCLE / 18.0f) + fTurn * MATH_CIRCLE;
			VEC_SET(line.m_Points[i].m_TexCoord, (float)sin(fAngle) * 0.125f + pPoint->m_fU,
				(float)cos(fAngle) * 0.125f + pPoint->m_fV, 0.0f);
			line.m_Points[i].a = fAlpha * pPoint->m_fAlpha;
		}
	}
	g_pClientDE->SetLineInfo(hLine, &line);
}


void TicklerHead::Update(float fTime)
{
	m_fTime += fTime;
	if(!m_hLines || IsDone() == true)
		return;

	DVector vPos;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	g_pClientDE->SetObjectPos(m_hLines, &vPos);

	float fTurn = m_fTime * (1.0f / 0.567f);
	float fAlpha;
	if(m_fTime < 0.567f)
		fAlpha = fTurn;
	else
		fAlpha = 1.0f - (m_fTime - 0.567f) * (1.0f / 0.7f);

	for(int i=0; i < m_Lines.m_nLines; i++)
		UpdatePart(m_Lines.Get(i), &s_Parts[i], fAlpha, fTurn, fTime);
}
