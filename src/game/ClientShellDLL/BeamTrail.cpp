// BeamTrail.cpp -- see BeamTrail.h
//
// cshell.dll 0x2006fd90 to 0x20071260.

#include "StrCopy.h"
#include "BeamTrail.h"
#include "ClientUtil.h"
#include "ObjectCreate.h"

// The part of the sprite that the trail uses.
#define TEX_MIN		0.03125f
#define TEX_MAX		0.96875f

#define SET_COLOR(pt, _r, _g, _b, _a)	{(pt).r = (_r); (pt).g = (_g); (pt).b = (_b); (pt).a = (_a);}
#define COPY_COLOR(pt, src)				{(pt).r = (src).r; (pt).g = (src).g; (pt).b = (src).b; (pt).a = (src).a;}


BeamTrail::BeamTrail(int nMax)
{
	m_fShrink = 4.0f;
	m_fSegmentLength = 32.0f;
	m_fAlpha = 1.0f;
	m_fMaxLength = 0.0f;
	m_fLength = 0.0f;
	m_hLines = 0;
	m_bUnlit = true;
	m_bNarrow = false;
	m_bAdditive = true;
	SetSprite("sprites/credits/lightning.spr");
	m_nMax = nMax;
	m_pSegments = new LinkedPool<TrailSegment>(nMax);
}


BeamTrail::~BeamTrail()
{
	Clear();
	if(m_pSegments)
	{
		delete m_pSegments;
		m_pSegments = 0;
	}
}


void BeamTrail::Extend(TrailSegment *pSegment, TrailEdge *pEdge, float fDist)
{
	while(fDist > m_fSegmentLength)
	{
		DELinePt points[4];

		VEC_COPY(points[0].m_Pos, pEdge->m_vLeft);
		VEC_COPY(points[1].m_Pos, pEdge->m_vRight);
		VEC_SET(points[0].m_Unknown_0x0c, TEX_MIN, TEX_MAX, 0.0f);
		VEC_SET(points[1].m_Unknown_0x0c, TEX_MAX, TEX_MAX, 0.0f);
		SET_COLOR(points[0], 1.0f, 1.0f, 1.0f, 1.0f);
		SET_COLOR(points[1], 1.0f, 1.0f, 1.0f, 1.0f);

		VEC_SUB(pSegment->m_vDir, pSegment->m_Line.m_Points[2].m_Pos, pEdge->m_vLeft);
		float fMag = 1.0f / VEC_MAG(pSegment->m_vDir);
		VEC_MULSCALAR(pSegment->m_vDir, pSegment->m_vDir, fMag);

		DVector vStep;
		float fBack = m_fSegmentLength * -1.0f;
		VEC_MULSCALAR(vStep, pSegment->m_vDir, fBack);
		VEC_ADD(pSegment->m_Line.m_Points[0].m_Pos, vStep, pSegment->m_Line.m_Points[2].m_Pos);
		VEC_ADD(pSegment->m_Line.m_Points[1].m_Pos, vStep, pSegment->m_Line.m_Points[3].m_Pos);

		VEC_COPY(points[2].m_Pos, pSegment->m_Line.m_Points[0].m_Pos);
		COPY_COLOR(points[2], pSegment->m_Line.m_Points[0]);
		VEC_COPY(points[3].m_Pos, pSegment->m_Line.m_Points[1].m_Pos);
		COPY_COLOR(points[3], pSegment->m_Line.m_Points[1]);

		m_fLength -= pSegment->m_fLength;
		pSegment->m_fLength = m_fSegmentLength;
		VEC_SET(points[2].m_Unknown_0x0c, TEX_MIN, TEX_MIN, 0.0f);
		VEC_SET(points[3].m_Unknown_0x0c, TEX_MAX, TEX_MIN, 0.0f);
		m_fLength += m_fSegmentLength;

		if(!AddSegment(points))
		{
			VEC_COPY(pSegment->m_Line.m_Points[0].m_Pos, pEdge->m_vLeft);
			VEC_COPY(pSegment->m_Line.m_Points[1].m_Pos, pEdge->m_vRight);
			m_fLength -= pSegment->m_fLength;
			pSegment->m_fLength = fDist;
			m_fLength = fDist + m_fLength;
			return;
		}

		fDist -= pSegment->m_fLength;
		pSegment = m_pSegments->m_pHead;
		m_fLength = pSegment->m_fLength + m_fLength;
	}
}


// Retail bug: when the pool has no segment for the first edge, the function
// writes to the head of the list, and that is NULL.
void BeamTrail::Update(DVector *pPos, TrailEdge *pEdge, float fTime)
{
	if(!m_pSegments)
		return;

	TrailSegment *pSegment = m_pSegments->m_pHead;
	if(pSegment)
	{
		DVector vDelta;
		VEC_SUB(vDelta, pEdge->m_vLeft, pSegment->m_Line.m_Points[2].m_Pos);
		float fDist = VEC_MAG(vDelta);
		if(fDist < m_fSegmentLength)
		{
			m_fLength -= pSegment->m_fLength;
			VEC_COPY(pSegment->m_Line.m_Points[0].m_Pos, pEdge->m_vLeft);
			VEC_COPY(pSegment->m_Line.m_Points[1].m_Pos, pEdge->m_vRight);
			pSegment->m_fLength = fDist;
			VEC_SUB(pSegment->m_vDir, pSegment->m_Line.m_Points[2].m_Pos, pSegment->m_Line.m_Points[0].m_Pos);
			float fMag = 1.0f / VEC_MAG(pSegment->m_vDir);
			VEC_MULSCALAR(pSegment->m_vDir, pSegment->m_vDir, fMag);
			m_fLength = fDist + m_fLength;
		}
		else
			Extend(pSegment, pEdge, fDist);
	}
	else
	{
		DELinePt points[4];

		VEC_SET(points[0].m_Unknown_0x0c, TEX_MIN, TEX_MAX, 0.0f);
		VEC_COPY(points[0].m_Pos, pEdge->m_vLeft);
		VEC_COPY(points[1].m_Pos, pEdge->m_vRight);
		VEC_SET(points[1].m_Unknown_0x0c, TEX_MAX, TEX_MAX, 0.0f);
		SET_COLOR(points[0], 1.0f, 1.0f, 1.0f, 1.0f);
		SET_COLOR(points[1], 1.0f, 1.0f, 1.0f, 1.0f);
		SET_COLOR(points[2], 1.0f, 1.0f, 1.0f, 1.0f);
		SET_COLOR(points[3], 1.0f, 1.0f, 1.0f, 1.0f);
		VEC_SET(points[2].m_Unknown_0x0c, TEX_MIN, TEX_MIN, 0.0f);
		VEC_SET(points[3].m_Unknown_0x0c, TEX_MAX, TEX_MIN, 0.0f);
		VEC_COPY(points[2].m_Pos, points[0].m_Pos);
		VEC_COPY(points[3].m_Pos, points[1].m_Pos);

		if(!AddSegment(points))
		{
			VEC_COPY(pSegment->m_Line.m_Points[0].m_Pos, pEdge->m_vLeft);
			VEC_COPY(pSegment->m_Line.m_Points[1].m_Pos, pEdge->m_vRight);
			m_fLength -= pSegment->m_fLength;
			pSegment->m_fLength = 0.0f;
		}
	}

	pSegment = m_pSegments->m_pHead;
	if(!pSegment)
		return;

	if(m_pSegments->m_pTail != pSegment)
	{
		float fRemove = 0.0f;
		if(m_fMaxLength > 0.0f)
		{
			if(m_fLength > m_fMaxLength)
				fRemove = m_fLength - m_fMaxLength;
		}
		else
			fRemove = fTime * m_fShrink;

		while(fRemove > 0.0f && m_pSegments->m_pHead)
		{
			TrailSegment *pLast = m_pSegments->m_pTail;
			if(!pLast)
				break;
			if(fRemove < pLast->m_fLength)
			{
				pLast->m_fLength -= fRemove;
				m_fLength -= fRemove;
				break;
			}
			fRemove -= pLast->m_fLength;
			m_fLength -= pLast->m_fLength;
			m_pSegments->RemoveTail();
		}
	}

	Draw(pPos);
}


bool BeamTrail::AddSegment(DELinePt *pPoints)
{
	TrailSegment *pSegment = m_pSegments->Alloc();
	if(!pSegment)
		return false;

	pSegment->m_Line.m_Unknown_0x00 = 0x11;
	if(m_bUnlit == true)
		pSegment->m_Line.m_Unknown_0x00 = 0x13;

	for(int i=0; i < 4; i++)
	{
		VEC_COPY(pSegment->m_Line.m_Points[i].m_Pos, pPoints[i].m_Pos);
		VEC_COPY(pSegment->m_Line.m_Points[i].m_Unknown_0x0c, pPoints[i].m_Unknown_0x0c);
		COPY_COLOR(pSegment->m_Line.m_Points[i], pPoints[i]);
	}

	DVector vDelta;
	VEC_SUB(vDelta, pSegment->m_Line.m_Points[2].m_Pos, pSegment->m_Line.m_Points[0].m_Pos);
	pSegment->m_fLength = VEC_MAG(vDelta);
	float fMag = 1.0f / pSegment->m_fLength;
	VEC_MULSCALAR(pSegment->m_vDir, vDelta, fMag);

	return m_pSegments->Add(pSegment);
}


#define LIMIT_ALPHA(_x)		if((_x) < 0.0f) (_x) = 0.0f

void BeamTrail::Draw(DVector *pPos)
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
	CreateLines(pPos);

	TrailSegment *pSegment = m_pSegments->m_pHead;
	if(!pSegment)
		return;

	float fAlpha = m_fAlpha;
	float fAlphaStep = m_fAlpha / m_pSegments->m_nItems;
	float fTex;
	DELinePt *pPoints = pSegment->m_Line.m_Points;

	if(m_bNarrow == true)
	{
		DVector vLeft, vRight, vDelta;
		VEC_COPY(vLeft, pPoints[0].m_Pos);
		VEC_COPY(vRight, pPoints[1].m_Pos);
		VEC_SUB(vDelta, vRight, vLeft);
		VEC_ADDSCALED(pPoints[1].m_Pos, vLeft, vDelta, 0.75f);
		VEC_ADDSCALED(pPoints[0].m_Pos, vLeft, vDelta, 0.25f);

		LIMIT_ALPHA(fAlpha);
		pPoints[0].a = fAlpha;
		pPoints[1].a = fAlpha;
		pPoints[0].m_Unknown_0x0c.y = TEX_MIN;
		pPoints[1].m_Unknown_0x0c.y = TEX_MIN;
		fAlpha -= fAlphaStep;
		LIMIT_ALPHA(fAlpha);
		pPoints[2].a = fAlpha;
		pPoints[3].a = fAlpha;
		fTex = (pSegment->m_fLength / m_fLength) * (TEX_MAX - TEX_MIN) + TEX_MIN;
		pPoints[2].m_Unknown_0x0c.y = fTex;
		pPoints[3].m_Unknown_0x0c.y = fTex;
		HDELINE hLine = g_pClientDE->AddLine(m_hLines, &pSegment->m_Line);
		g_pClientDE->SetLineSprite(hLine, m_Sprite);

		VEC_COPY(pPoints[0].m_Pos, vLeft);
		VEC_COPY(pPoints[1].m_Pos, vRight);
	}
	else
	{
		LIMIT_ALPHA(fAlpha);
		pPoints[0].a = fAlpha;
		pPoints[1].a = fAlpha;
		pPoints[0].m_Unknown_0x0c.y = TEX_MIN;
		pPoints[1].m_Unknown_0x0c.y = TEX_MIN;
		fAlpha -= fAlphaStep;
		LIMIT_ALPHA(fAlpha);
		pPoints[2].a = fAlpha;
		pPoints[3].a = fAlpha;
		fTex = (pSegment->m_fLength / m_fLength) * (TEX_MAX - TEX_MIN) + TEX_MIN;
		pPoints[2].m_Unknown_0x0c.y = fTex;
		pPoints[3].m_Unknown_0x0c.y = fTex;
		HDELINE hLine = g_pClientDE->AddLine(m_hLines, &pSegment->m_Line);
		g_pClientDE->SetLineSprite(hLine, m_Sprite);
	}

	TrailSegment *pLast = m_pSegments->m_pTail;
	for(pSegment = (TrailSegment*)pSegment->m_pNext; pSegment; pSegment = (TrailSegment*)pSegment->m_pNext)
	{
		pPoints = pSegment->m_Line.m_Points;
		if(pSegment == pLast)
		{
			LIMIT_ALPHA(fAlpha);
			pPoints[0].a = fAlpha;
			pPoints[0].m_Unknown_0x0c.y = fTex;
			pPoints[1].a = fAlpha;
			pPoints[1].m_Unknown_0x0c.y = fTex;
			pPoints[3].a = fAlpha;
			pPoints[2].a = fAlpha;
			fTex = (pSegment->m_fLength / m_fLength) * (TEX_MAX - TEX_MIN) + fTex;

			DVector vStep;
			VEC_MULSCALAR(vStep, pSegment->m_vDir, pSegment->m_fLength);
			VEC_ADD(pPoints[2].m_Pos, vStep, pPoints[0].m_Pos);
			VEC_ADD(pPoints[3].m_Pos, vStep, pPoints[1].m_Pos);
			pPoints[2].m_Unknown_0x0c.y = fTex;
			pPoints[3].m_Unknown_0x0c.y = fTex;
			HDELINE hLine = g_pClientDE->AddLine(m_hLines, &pSegment->m_Line);
			g_pClientDE->SetLineSprite(hLine, m_Sprite);
		}
		else
		{
			LIMIT_ALPHA(fAlpha);
			pPoints[0].a = fAlpha;
			pPoints[0].m_Unknown_0x0c.y = fTex;
			pPoints[1].m_Unknown_0x0c.y = fTex;
			pPoints[1].a = fAlpha;
			fAlpha -= fAlphaStep;
			LIMIT_ALPHA(fAlpha);
			pPoints[2].a = fAlpha;
			pPoints[3].a = fAlpha;
			fTex = (pSegment->m_fLength / m_fLength) * (TEX_MAX - TEX_MIN) + fTex;
			pPoints[2].m_Unknown_0x0c.y = fTex;
			pPoints[3].m_Unknown_0x0c.y = fTex;
			HDELINE hLine = g_pClientDE->AddLine(m_hLines, &pSegment->m_Line);
			g_pClientDE->SetLineSprite(hLine, m_Sprite);
		}
	}
}


void BeamTrail::Clear()
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
	if(m_pSegments)
		m_pSegments->FreeAll();
	m_fLength = 0.0f;
}


void BeamTrail::CreateLines(DVector *pPos)
{
	ObjectCreate create(OT_LINESYSTEM);

	*create.m_pFlags = FLAG_VISIBLE;
	if(m_bAdditive == true)
		*create.m_pFlags |= FLAG_SPRITECHROMAKEY;
	create.SetSkinName(m_Sprite);
	create.SetPos(*pPos);
	m_hLines = CreateObject(&create);
}
