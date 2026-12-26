// Lightning.cpp -- a line of lightning between two points.
//
// cshell.dll 0x200041f0 to 0x20005f30. The names are ours.

#include "Lightning.h"
#include "ClientUtil.h"
#include "ObjectCreate.h"
#include "Random.h"

static int	g_nMaxSegments = 0;		// 0x20128138: nothing reads it


Lightning::Lightning()
{
	m_fWidth = 4.0f;
	m_fMinLength = 8.0f;
	m_fMinOffset = 0.05f;
	m_fMaxOffset = 0.1f;
	m_Unknowna0 = 0x80;
	m_hLines = 0;
	VEC_INIT(m_vStart);
	VEC_INIT(m_vEnd);
	SetSprite("sprites/credits/lightning.spr", 16, 16);
	m_fDelay = 0.1f;
	m_fTime = 0.0f;
	m_bEndFlare = true;
	m_bStartFlare = false;
	CopyPathName(m_EndSprite, "sprites/flares/whiteflare.spr");
	CopyPathName(m_StartSprite, "sprites/flares/whiteflare.spr");
	m_hEndFlare = 0;
	m_hStartFlare = 0;
}


Lightning::~Lightning()
{
	Term();
}


void Lightning::Create(DVector *pStart, DVector *pEnd)
{
	if(m_hLines)
		Remove();

	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | 0x10;
	create.SetSkinName(m_Sprite);
	*create.m_pPos = *pStart;
	m_hLines = CreateObject(&create);
	if(!m_hLines)
		return;

	VEC_COPY(m_vEnd, *pEnd);
	VEC_COPY(m_vStart, *pStart);
	Split(m_Segments.AddFirst(pStart, pEnd), 0);

	LightningPoly line;
	InitLine(&line);
	bool bFirst = true;
	for(LightningSegment *pSegment=m_Segments.m_pFirst; pSegment; pSegment=pSegment->m_pNext)
	{
		MakeLine(pSegment, &line, bFirst);
		bFirst = false;
		pSegment->m_hLine = g_pClientDE->AddLine(m_hLines, (DELine*)&line);
		g_pClientDE->SetLineSprite(pSegment->m_hLine, m_Sprite);
	}

	if(m_Segments.m_nSegments > g_nMaxSegments)
		g_nMaxSegments = m_Segments.m_nSegments;
	m_fTime = 0.0f;
	if(m_bEndFlare == true)
		CreateFlare(&m_hEndFlare, 0x10);
	if(m_bStartFlare == true)
		CreateFlare(&m_hStartFlare, 0x10);
	SetFlarePos(pStart, pEnd);
}


void Lightning::Remove()
{
	Term();
}


void Lightning::Term()
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
	if(m_hEndFlare)
	{
		g_pClientDE->DeleteObject(m_hEndFlare);
		m_hEndFlare = 0;
	}
	if(m_hStartFlare)
	{
		g_pClientDE->DeleteObject(m_hStartFlare);
		m_hStartFlare = 0;
	}
	m_Segments.RemoveAll();
	m_Offsets.RemoveAll();
}


// The sign of each offset is random. The size is between fMin and fMax.
static inline float GetRandomOffset(float fMin, float fRange)
{
	float f = Random(0.0f, fRange + fRange) - fRange;
	if(f < 0.0f)
		f -= fMin;
	else
		f += fMin;
	return f;
}


void Lightning::Split(LightningSegment *pSegment, LightningOffset *pOffset)
{
	DVector v;

	float fLength = pSegment->GetLength();
	if(fLength > m_fMinLength)
	{
		LightningSegment *pNew = m_Segments.Split(pSegment, 0.5f);
		if(pNew)
		{
			if(!pOffset)
			{
				float fMin = fLength * m_fMinOffset;
				float fRange = fLength * m_fMaxOffset - fMin;
				v.x = GetRandomOffset(fMin, fRange);
				v.y = GetRandomOffset(fMin, fRange);
				v.z = GetRandomOffset(fMin, fRange);
				m_Offsets.Add(&v);
			}
			else
			{
				VEC_COPY(v, pOffset->m_vOffset);
				pOffset = pOffset->m_pNext;
			}
			VEC_ADD(pSegment->m_vEnd, v, pSegment->m_vEnd);
			VEC_ADD(pNew->m_vStart, v, pNew->m_vStart);
			Split(pSegment, pOffset);
			Split(pNew, pOffset);
		}
	}
}


void Lightning::Move(DVector *pStart, DVector *pEnd)
{
	if(!m_hLines)
		return;

	LightningPoly line;
	LightningSegment *pFirst = m_Segments.m_pFirst;
	LightningSegment *pLast = m_Segments.m_pLast;
	InitLine(&line);
	if(pFirst)
	{
		VEC_COPY(pFirst->m_vStart, *pStart);
		MakeLine(pFirst, &line, true);
		g_pClientDE->SetLineInfo(pFirst->m_hLine, (DELine*)&line);
	}
	if(pLast->m_pPrev)
		MakeLine(pLast->m_pPrev, &line, true);
	if(pLast)
	{
		VEC_COPY(pLast->m_vEnd, *pEnd);
		MakeLine(pLast, &line, false);
		g_pClientDE->SetLineInfo(pLast->m_hLine, (DELine*)&line);
	}
	SetFlarePos(pStart, pEnd);
}


void Lightning::Update(float fTime, DVector *pStart, DVector *pEnd)
{
	m_fTime += fTime;
	if(m_fTime > m_fDelay)
	{
		Create(pStart, pEnd);
		if(m_bEndFlare == true && m_hEndFlare)
		{
			DVector vScale;
			vScale.x = vScale.y = vScale.z = Random(0.25f, 0.5f);
			g_pClientDE->SetObjectScale(m_hEndFlare, &vScale);
		}
		if(m_bStartFlare == true && m_hStartFlare)
		{
			DVector vScale;
			vScale.x = vScale.y = vScale.z = Random(0.25f, 0.5f);
			g_pClientDE->SetObjectScale(m_hStartFlare, &vScale);
		}
	}
	else
		Rebuild(pStart, pEnd);
}


void Lightning::ShowFlareAtEnd(bool bShow, char *pSprite, DDWORD dwFlags)
{
	if(bShow == true)
	{
		if(m_hEndFlare)
		{
			g_pClientDE->DeleteObject(m_hEndFlare);
			m_hEndFlare = 0;
		}
		if(!pSprite)
		{
			m_bEndFlare = false;
			return;
		}
		CopyPathName(m_EndSprite, pSprite);
		CreateFlare(&m_hEndFlare, dwFlags);
	}
	else if(m_hEndFlare)
	{
		g_pClientDE->DeleteObject(m_hEndFlare);
		m_hEndFlare = 0;
	}
	m_bEndFlare = bShow;
}


void Lightning::ShowFlareAtStart(bool bShow, char *pSprite, DDWORD dwFlags)
{
	if(bShow == true)
	{
		if(m_hStartFlare)
		{
			g_pClientDE->DeleteObject(m_hStartFlare);
			m_hStartFlare = 0;
		}
		if(!pSprite)
		{
			m_bStartFlare = false;
			return;
		}
		CopyPathName(m_StartSprite, pSprite);
		CreateFlare(&m_hStartFlare, dwFlags);
	}
	else if(m_hStartFlare)
	{
		g_pClientDE->DeleteObject(m_hStartFlare);
		m_hStartFlare = 0;
	}
	m_bStartFlare = bShow;
}


void Lightning::Rebuild(DVector *pStart, DVector *pEnd)
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
		m_Segments.RemoveAll();
	}

	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | 0x10;
	create.SetSkinName(m_Sprite);
	*create.m_pPos = *pStart;
	m_hLines = CreateObject(&create);
	if(!m_hLines)
		return;

	VEC_COPY(m_vEnd, *pEnd);
	VEC_COPY(m_vStart, *pStart);
	Split(m_Segments.AddFirst(pStart, pEnd), m_Offsets.m_pFirst);

	LightningPoly line;
	InitLine(&line);
	bool bFirst = true;
	for(LightningSegment *pSegment=m_Segments.m_pFirst; pSegment; pSegment=pSegment->m_pNext)
	{
		MakeLine(pSegment, &line, bFirst);
		bFirst = false;
		pSegment->m_hLine = g_pClientDE->AddLine(m_hLines, (DELine*)&line);
		g_pClientDE->SetLineSprite(pSegment->m_hLine, m_Sprite);
	}
	SetFlarePos(pStart, pEnd);
}


void Lightning::Show(bool bShow)
{
	HLOCALOBJ hLines = m_hLines;
	HLOCALOBJ hStartFlare = m_hStartFlare;
	HLOCALOBJ hEndFlare = m_hEndFlare;
	DDWORD dwFlags;

	if(bShow)
	{
		dwFlags = g_pClientDE->GetObjectFlags(hLines);
		g_pClientDE->SetObjectFlags(hLines, dwFlags | FLAG_VISIBLE);
		if(m_bStartFlare)
		{
			dwFlags = g_pClientDE->GetObjectFlags(hStartFlare);
			g_pClientDE->SetObjectFlags(hStartFlare, dwFlags | FLAG_VISIBLE);
		}
		if(m_bEndFlare)
		{
			dwFlags = g_pClientDE->GetObjectFlags(hEndFlare);
			g_pClientDE->SetObjectFlags(hEndFlare, dwFlags | FLAG_VISIBLE);
		}
	}
	else
	{
		dwFlags = g_pClientDE->GetObjectFlags(hLines);
		g_pClientDE->SetObjectFlags(hLines, dwFlags & ~FLAG_VISIBLE);
		if(m_bStartFlare)
		{
			dwFlags = g_pClientDE->GetObjectFlags(hStartFlare);
			g_pClientDE->SetObjectFlags(hStartFlare, dwFlags & ~FLAG_VISIBLE);
		}
		if(m_bEndFlare)
		{
			dwFlags = g_pClientDE->GetObjectFlags(hEndFlare);
			g_pClientDE->SetObjectFlags(hEndFlare, dwFlags & ~FLAG_VISIBLE);
		}
	}
}
