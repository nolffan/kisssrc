// PolyStrip.cpp -- a strip of polygons, each a line of a line system.
//
// cshell.dll 0x200b36e0 to 0x200b6760. The names are ours.

#include <math.h>
#include <string.h>
#include "PolyStrip.h"
#include "ClientShell.h"
#include "TrigTable.h"
#include "VectorNorm.h"


PolyStrip::PolyStrip()
{
	m_hStrip = 0;
	Reset();
	m_hStrip = 0;
	m_bOwner = false;
	m_nMaxPolys = 0;
	m_nColorMode = 1;
	m_pSprite = 0;
	m_dwObjectFlags = 0;
}


PolyStrip::PolyStrip(int nMax)
{
	m_hStrip = 0;
	SetMax(nMax);
	Reset();
	m_hStrip = 0;
	m_bOwner = false;
	m_nColorMode = 1;
	m_pSprite = 0;
	m_dwObjectFlags = 0;
}


PolyStrip::~PolyStrip()
{
	DeleteContainer();
}


void PolyStrip::SetMax(int nMax)
{
	SetSize(nMax);
	m_nMaxPolys = nMax;
}


void PolyStrip::Reset()
{
	m_fLongTotal = 0.0f;
	m_fShortTotal = 0.0f;
	m_fMidTotal = 0.0f;
	m_fTotal[1] = 0.0f;
	m_fTotal[0] = 0.0f;
	m_fU = 0.0f;
	m_fV = 0.0f;
	m_fScaleU = 1.0f;
	m_fScaleV = 1.0f;
}


StripPoly* PolyStrip::AddPoly()
{
	CreateContainer(m_pSprite);
	if(m_hStrip)
		return AddPoly(m_hStrip);
	return 0;
}


StripPoly* PolyStrip::AddPoly(HLOCALOBJ hContainer)
{
	if(m_nItems >= m_nMaxPolys)
		return 0;

	StripPoly *pPoly = new StripPoly;
	pPoly->m_dwFlags = m_dwFlags;
	pPoly->m_Corners[0] = m_Corners[0];
	pPoly->m_Corners[1] = m_Corners[1];
	pPoly->m_Corners[2] = m_Corners[2];
	pPoly->m_Corners[3] = m_Corners[3];
	pPoly->Create(hContainer);

	m_fTotal[0] += pPoly->m_fLength[0];
	m_fTotal[1] += pPoly->m_fLength[1];
	m_fMidTotal = (m_fTotal[1] + m_fTotal[0]) * 0.5f;
	m_nShortTotalSide = m_fTotal[0] < m_fTotal[1] ? 0 : 1;
	m_fShortTotal += pPoly->m_fLength[m_nShortTotalSide];
	m_fLongTotal += pPoly->m_fLength[m_nShortTotalSide == 0];

	Add(pPoly);
	UpdateColors();
	return pPoly;
}


StripPoly* PolyStrip::AddPoly(char *pSprite)
{
	CreateContainer(pSprite);
	if(m_hStrip)
		return AddPoly(m_hStrip, pSprite);
	return 0;
}


StripPoly* PolyStrip::AddPoly(HLOCALOBJ hContainer, char *pSprite)
{
	StripPoly *pPoly = AddPoly(hContainer);
	if(pPoly)
		pPoly->SetSprite(pSprite);
	return pPoly;
}


void PolyStrip::SetSprite(char *pSprite)
{
	m_pSprite = pSprite;
	DeleteContainer();
}


void PolyStrip::UpdateColors()
{
	switch(m_nColorMode)
	{
		case 1:
			UpdateGradient();
			break;
	}
}


// The colour and the texture go from the start to the end of the full strip.
void PolyStrip::UpdateGradient()
{
	float fDist0 = 0.0f;
	float fDist1 = 0.0f;
	StripColor delta0;
	StripColor delta1;

	delta0.m_Color[0] = m_Corners[2].m_Color.m_Color[0] - m_Corners[0].m_Color.m_Color[0];
	delta0.m_Color[1] = m_Corners[2].m_Color.m_Color[1] - m_Corners[0].m_Color.m_Color[1];
	delta0.m_Color[2] = m_Corners[2].m_Color.m_Color[2] - m_Corners[0].m_Color.m_Color[2];
	delta0.m_Color[3] = m_Corners[2].m_Color.m_Color[3] - m_Corners[0].m_Color.m_Color[3];
	delta1.m_Color[0] = m_Corners[3].m_Color.m_Color[0] - m_Corners[1].m_Color.m_Color[0];
	delta1.m_Color[1] = m_Corners[3].m_Color.m_Color[1] - m_Corners[1].m_Color.m_Color[1];
	delta1.m_Color[2] = m_Corners[3].m_Color.m_Color[2] - m_Corners[1].m_Color.m_Color[2];
	delta1.m_Color[3] = m_Corners[3].m_Color.m_Color[3] - m_Corners[1].m_Color.m_Color[3];

	for(int i=0; i < m_nItems; i++)
	{
		StripPoly *pPoly = Get(i);
		StripQuad *pLine = pPoly->m_pLine;
		if(pLine)
		{
			float fPart;
			StripColor color;

			fPart = fDist0 / m_fTotal[0];
			if(fPart < 0.0f)
				fPart = 0.0f;
			else if(fPart > 1.0f)
				fPart = 1.0f;
			color.m_Color[0] = fPart * delta0.m_Color[0] + m_Corners[0].m_Color.m_Color[0];
			color.m_Color[1] = fPart * delta0.m_Color[1] + m_Corners[0].m_Color.m_Color[1];
			color.m_Color[2] = fPart * delta0.m_Color[2] + m_Corners[0].m_Color.m_Color[2];
			color.m_Color[3] = fPart * delta0.m_Color[3] + m_Corners[0].m_Color.m_Color[3];
			pLine->m_Corners[0].m_Color = color;
			pLine->m_Corners[0].m_vUV.x = m_fU;
			pLine->m_Corners[0].m_vUV.y = (1.0f - fPart) * m_fScaleV + m_fV;

			fPart = fDist1 / m_fTotal[1];
			if(fPart < 0.0f)
				fPart = 0.0f;
			else if(fPart > 1.0f)
				fPart = 1.0f;
			color.m_Color[0] = fPart * delta1.m_Color[0] + m_Corners[1].m_Color.m_Color[0];
			color.m_Color[1] = fPart * delta1.m_Color[1] + m_Corners[1].m_Color.m_Color[1];
			color.m_Color[2] = fPart * delta1.m_Color[2] + m_Corners[1].m_Color.m_Color[2];
			color.m_Color[3] = fPart * delta1.m_Color[3] + m_Corners[1].m_Color.m_Color[3];
			pLine->m_Corners[1].m_Color = color;
			pLine->m_Corners[1].m_vUV.x = m_fU + m_fScaleU;
			pLine->m_Corners[1].m_vUV.y = (1.0f - fPart) * m_fScaleV + m_fV;

			fPart = (fDist0 + pPoly->m_fLength[0]) / m_fTotal[0];
			if(i == m_nItems-1)
				fPart = 1.0f;
			else if(fPart < 0.0f)
				fPart = 0.0f;
			else if(fPart > 1.0f)
				fPart = 1.0f;
			color.m_Color[0] = fPart * delta0.m_Color[0] + m_Corners[0].m_Color.m_Color[0];
			color.m_Color[1] = fPart * delta0.m_Color[1] + m_Corners[0].m_Color.m_Color[1];
			color.m_Color[2] = fPart * delta0.m_Color[2] + m_Corners[0].m_Color.m_Color[2];
			color.m_Color[3] = fPart * delta0.m_Color[3] + m_Corners[0].m_Color.m_Color[3];
			pLine->m_Corners[2].m_Color = color;
			pLine->m_Corners[2].m_vUV.x = m_fU;
			pLine->m_Corners[2].m_vUV.y = (1.0f - fPart) * m_fScaleV + m_fV;

			fPart = (fDist1 + pPoly->m_fLength[1]) / m_fTotal[1];
			if(i == m_nItems-1)
				fPart = 1.0f;
			else if(fPart < 0.0f)
				fPart = 0.0f;
			else if(fPart > 1.0f)
				fPart = 1.0f;
			color.m_Color[0] = fPart * delta1.m_Color[0] + m_Corners[1].m_Color.m_Color[0];
			color.m_Color[1] = fPart * delta1.m_Color[1] + m_Corners[1].m_Color.m_Color[1];
			color.m_Color[2] = fPart * delta1.m_Color[2] + m_Corners[1].m_Color.m_Color[2];
			color.m_Color[3] = fPart * delta1.m_Color[3] + m_Corners[1].m_Color.m_Color[3];
			pLine->m_Corners[3].m_Color = color;
			pLine->m_Corners[3].m_vUV.x = m_fU + m_fScaleU;
			pLine->m_Corners[3].m_vUV.y = (1.0f - fPart) * m_fScaleV + m_fV;

			fDist0 += pPoly->m_fLength[0];
			fDist1 += pPoly->m_fLength[1];
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PolyStrip::Shorten   [0x200b40f0]
//
//	NOTE:		RETAIL BUG: for the end, it reads the polygon after the last.
//				Get gives NULL for it, and the function then crashes.
// ----------------------------------------------------------------------- //

void PolyStrip::Shorten(int nCorners, float fDist)
{
	if(m_nItems)
	{
		if((nCorners & CORNERS_ALL) == CORNERS_ALL)
		{
			for(int i=0; i < m_nItems; i++)
				Get(i)->Shorten(nCorners, fDist);
		}
		else
		{
			float fLength0, fLength1, fShort, fLong;
			StripPoly *pPoly = 0;

			if(nCorners & CORNERS_START)
			{
				pPoly = Get(0);
				fLength0 = pPoly->m_fLength[0];
				fLength1 = pPoly->m_fLength[1];
				fShort = pPoly->m_fShortLength;
				fLong = pPoly->m_fLongLength;
				pPoly->Shorten(nCorners, fDist);
			}

			if(nCorners & CORNERS_END)
			{
				pPoly = Get(m_nItems);
				fLength0 = pPoly->m_fLength[0];
				fLength1 = pPoly->m_fLength[1];
				fShort = pPoly->m_fShortLength;
				fLong = pPoly->m_fLongLength;
				pPoly->Shorten(nCorners, fDist);
			}

			if(pPoly)
			{
				m_fTotal[0] += pPoly->m_fLength[0] - fLength0;
				m_fTotal[1] += pPoly->m_fLength[1] - fLength1;
				m_fMidTotal = (m_fTotal[1] + m_fTotal[0]) * 0.5f;
				m_fShortTotal += pPoly->m_fShortLength - fShort;
				m_fLongTotal += pPoly->m_fLongLength - fLong;
				m_nShortTotalSide = m_fTotal[0] < m_fTotal[1] ? 0 : 1;
			}
		}
		UpdateColors();
	}
}


void PolyStrip::ShortenStart(int nCorners, float fDist)
{
	if((nCorners & CORNERS_START) == CORNERS_START)
	{
		int nSides[2];
		nSides[0] = CORNER_START0;
		nSides[1] = CORNER_START1;

		float fLongDist = fDist / m_fTotal[m_nShortTotalSide] * m_fTotal[m_nShortTotalSide == 0];
		Shorten(nSides[m_nShortTotalSide], fDist);
		Shorten(nSides[m_nShortTotalSide == 0], fLongDist);
	}
}


void PolyStrip::ShortenStart(float fDist)
{
	StripPoly *pPoly = GetFirst();

	while(pPoly)
	{
		float *pLength = &pPoly->m_fLength[pPoly->m_nShortSide];
		if(fDist <= *pLength)
			break;
		fDist -= *pLength;
		DeletePoly(pPoly);
		pPoly = GetFirst();
	}

	if(fDist > 0.0f && pPoly)
		ShortenStart(CORNERS_START, fDist);
}


void PolyStrip::Widen(int nCorners, float fDist)
{
	for(int i=0; i < m_nItems; i++)
		Get(i)->Widen(nCorners, fDist);
}


void PolyStrip::Move(int nCorners, DVector *pMove)
{
	for(int i=0; i < m_nItems; i++)
		Get(i)->Move(nCorners, pMove);
}


void PolyStrip::MoveContainers()
{
	for(int i=0; i < m_nItems; i++)
		Get(i)->MoveContainer();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PolyStrip::AddCylinder   [0x200b4490]
// ----------------------------------------------------------------------- //

void PolyStrip::AddCylinder(StripRing *pStart, StripRing *pEnd)
{
	float fSin0, fCos0, fSin1, fCos1;
	float fAngle0 = pStart->m_fAngle + 180.0f;
	float fAngle1 = pEnd->m_fAngle + 180.0f;
	float fMax = (float)m_nMax;

	fAngle0 -= (float)floor(fAngle0 * (1.0f/360.0f)) * 360.0f;
	fAngle1 -= (float)floor(fAngle1 * (1.0f/360.0f)) * 360.0f;

	if(fAngle0 == fAngle1)
	{
		g_TickCounters.Start(g_nCylinderTicks);
		fSin0 = fSin1 = SinDegrees(fAngle0);
		fCos0 = fCos1 = CosDegrees(fAngle0);
		g_TickCounters.Stop(g_nCylinderTicks);
	}
	else
	{
		fSin0 = SinDegrees(fAngle0);
		fCos0 = CosDegrees(fAngle0);
		fSin1 = SinDegrees(fAngle1);
		fCos1 = CosDegrees(fAngle1);
	}

	DVector vFirst0 = pStart->GetPoint(fSin0, fCos0);
	DVector vFirst1 = pEnd->GetPoint(fSin1, fCos1);
	m_Corners[0].m_vPos = vFirst0;
	m_Corners[1].m_vPos = vFirst1;

	for(int i=1; i < m_nMax; i++)
	{
		float fStep = 360.0f / fMax;

		if(fAngle0 == fAngle1)
		{
			fAngle0 -= fStep;
			while(fAngle0 < 0.0f)
				fAngle0 += 360.0f;
			fAngle1 = fAngle0;

			g_TickCounters.Start(g_nCylinderTicks);
			fSin0 = fSin1 = SinDegrees(fAngle0);
			fCos0 = fCos1 = CosDegrees(fAngle0);
			g_TickCounters.Stop(g_nCylinderTicks);
		}
		else
		{
			fAngle0 -= fStep;
			while(fAngle0 < 0.0f)
				fAngle0 += 360.0f;
			fSin0 = SinDegrees(fAngle0);
			fCos0 = CosDegrees(fAngle0);

			fAngle1 -= fStep;
			while(fAngle1 < 0.0f)
				fAngle1 += 360.0f;
			fSin1 = SinDegrees(fAngle1);
			fCos1 = CosDegrees(fAngle1);
		}

		DVector vPoint0 = pStart->GetPoint(fSin0, fCos0);
		DVector vPoint1 = pEnd->GetPoint(fSin1, fCos1);
		m_Corners[2].m_vPos = vPoint0;
		m_Corners[3].m_vPos = vPoint1;
		AddPoly();
		m_Corners[0].m_vPos = vPoint0;
		m_Corners[1].m_vPos = vPoint1;
	}

	m_Corners[2].m_vPos = vFirst0;
	m_Corners[3].m_vPos = vFirst1;
	AddPoly();
}


#define STAR_POINTS		10

void PolyStrip::AddStar(StripRing *pStart, StripRing *pEnd)
{
	DVector vStar[STAR_POINTS] =
	{
		DVector(0.0f, 1.0f, 0.0f),
		DVector(0.2666f, 0.2f, 0.0f),
		DVector(0.9333f, 0.2f, 0.0f),
		DVector(0.4f, -0.2f, 0.0f),
		DVector(0.6666f, -1.0f, 0.0f),
		DVector(0.0f, -0.4933f, 0.0f),
		DVector(-0.6666f, -1.0f, 0.0f),
		DVector(-0.4f, -0.2f, 0.0f),
		DVector(-0.9333f, 0.2f, 0.0f),
		DVector(-0.2666f, 0.2f, 0.0f)
	};

	if(m_nMax - m_nItems < STAR_POINTS)
		return;

	float fSin0, fCos0, fSin1, fCos1;
	float fAngle0 = pStart->m_fAngle;
	float fAngle1 = pEnd->m_fAngle;

	if(fAngle0 == fAngle1)
	{
		fSin0 = fSin1 = SinDegrees(fAngle0);
		fCos0 = fCos1 = CosDegrees(fAngle0);
	}
	else
	{
		fSin0 = SinDegrees(fAngle0);
		fCos0 = CosDegrees(fAngle0);
		fSin1 = SinDegrees(fAngle1);
		fCos1 = CosDegrees(fAngle1);
	}

	DVector vFirst0 = pStart->m_vUp * (fCos0 * pStart->m_fHeight) + (pStart->m_vRight * (fSin0 * pStart->m_fWidth) + pStart->m_vCenter);
	DVector vFirst1 = pEnd->m_vUp * (fCos1 * pEnd->m_fHeight) + (pEnd->m_vRight * (fSin1 * pEnd->m_fWidth) + pEnd->m_vCenter);
	m_Corners[0].m_vPos = vFirst0;
	m_Corners[1].m_vPos = vFirst1;

	for(int i=1; i < STAR_POINTS; i++)
	{
		float fRight = (fCos0 * vStar[i].x + fSin0 * vStar[i].y) * pStart->m_fWidth;
		float fUp = (-vStar[i].x * fSin0 + fCos0 * vStar[i].y) * pStart->m_fHeight;
		DVector vPoint0 = pStart->m_vUp * fUp + (pStart->m_vRight * fRight + pStart->m_vCenter);

		fRight = (fCos1 * vStar[i].x + fSin1 * vStar[i].y) * pEnd->m_fWidth;
		fUp = (-vStar[i].x * fSin1 + fCos1 * vStar[i].y) * pEnd->m_fHeight;
		DVector vPoint1 = pEnd->m_vUp * fUp + (pEnd->m_vRight * fRight + pEnd->m_vCenter);

		m_Corners[2].m_vPos = vPoint0;
		m_Corners[3].m_vPos = vPoint1;
		AddPoly();
		m_Corners[0].m_vPos = vPoint0;
		m_Corners[1].m_vPos = vPoint1;
	}

	m_Corners[2].m_vPos = vFirst0;
	m_Corners[3].m_vPos = vFirst1;
	AddPoly();
}


StripPoly* PolyStrip::GetLast()
{
	return Get(m_nItems - 1);
}


StripPoly* PolyStrip::GetFirst()
{
	return Get(0);
}


StripPoly* PolyStrip::GetPoly(int i)
{
	return Get(i);
}


StripQuad* PolyStrip::GetLine(int i)
{
	StripPoly *pPoly = GetPoly(i);
	if(!pPoly)
		return 0;
	return pPoly->m_pLine;
}


void PolyStrip::DeletePoly(StripPoly *pPoly)
{
	m_fTotal[0] -= pPoly->m_fLength[0];
	m_fTotal[1] -= pPoly->m_fLength[1];
	m_fMidTotal = (m_fTotal[1] + m_fTotal[0]) * 0.5f;
	m_fShortTotal -= pPoly->m_fShortLength;
	m_fLongTotal -= pPoly->m_fLongLength;
	m_nShortTotalSide = m_fTotal[0] < m_fTotal[1] ? 0 : 1;
	pPoly->Remove();
	Delete(Find(pPoly));
}


void PolyStrip::DeletePoly(int i)
{
	StripPoly *pPoly = Get(i);

	m_fTotal[0] -= pPoly->m_fLength[0];
	m_fTotal[1] -= pPoly->m_fLength[1];
	m_fMidTotal = (m_fTotal[1] + m_fTotal[0]) * 0.5f;
	m_fShortTotal -= pPoly->m_fShortLength;
	m_fLongTotal -= pPoly->m_fLongLength;
	m_nShortTotalSide = m_fTotal[0] < m_fTotal[1] ? 0 : 1;
	pPoly->Remove();
	Delete(i);
}


void PolyStrip::DeleteAll()
{
	while(m_nItems)
	{
		Get(0)->Remove();
		DeleteFast(0);
	}

	m_fLongTotal = 0.0f;
	m_fShortTotal = 0.0f;
	m_fMidTotal = 0.0f;
	m_fTotal[1] = 0.0f;
	m_fTotal[0] = 0.0f;
}


void PolyStrip::Clear()
{
	DeleteAll();
	DeleteContainer();
}


void PolyStrip::SetContainer(ObjectRef container)
{
	if(container.m_hObject)
	{
		DeleteContainer();
		m_hStrip = container.m_hObject;
	}
}


void PolyStrip::CreateContainer(char *pSprite)
{
	if(m_hStrip)
		return;

	m_hStrip = MakeLineSystem(m_dwObjectFlags, pSprite);
	m_bOwner = true;
}


void PolyStrip::DeleteContainer()
{
	if(m_hStrip && m_bOwner)
	{
		DeleteHooked(m_hStrip);
		m_bOwner = false;
	}
}


void PolyStrip::Show(bool bShow)
{
	if(m_hStrip)
	{
		g_pClientDE->SetObjectFlags(m_hStrip, bShow ?
			g_pClientDE->GetObjectFlags(m_hStrip) | FLAG_VISIBLE :
			g_pClientDE->GetObjectFlags(m_hStrip) & ~FLAG_VISIBLE);
	}
}


void PolyStrip::SetColorMode(int nMode)
{
	m_nColorMode = nMode;
}


// ----------------------------------------------------------------------- //
//	StripRing   [0x200b57b0 to 0x200b59b0]
// ----------------------------------------------------------------------- //

void StripRing::Set(DVector vPos, DVector vDir, float fHeight, float fWidth, float fAngle)
{
	m_vCenter = vPos;
	m_fHeight = fHeight;
	m_fWidth = fWidth;

	if(vDir.y > 0.95f || vDir.y < -0.95f)
	{
		m_vRight.x = 1.0f;
		m_vRight.y = 0.0f;
		m_vRight.z = 0.0f;
	}
	else
	{
		m_vRight.x = vDir.z;
		m_vRight.z = -vDir.x;
		m_vRight.y = 0.0f;
		NormalizeVector(m_vRight);
	}

	CrossVec(&m_vUp, &vDir, &m_vRight);
	m_vUp = -m_vUp;
	m_fAngle = fAngle;
}


void StripRing::Set(AimFrame frame, float fRadius, float fAngle)
{
	m_vCenter = frame.m_vPos;
	m_fWidth = m_fHeight = fRadius;
	m_vRight = frame.m_vRight;
	m_vUp = frame.m_vUp;
	m_fAngle = fAngle;
}


void StripRing::Set(AimFrame frame, float fHeight, float fWidth, float fAngle)
{
	m_vCenter = frame.m_vPos;
	m_fHeight = fHeight;
	m_fWidth = fWidth;
	m_vRight = frame.m_vRight;
	m_vUp = frame.m_vUp;
	m_fAngle = fAngle;
}


// ----------------------------------------------------------------------- //
//	StripPoly   [0x200b5a10 to 0x200b6760]
// ----------------------------------------------------------------------- //

StripPoly::StripPoly()
{
	m_Corners[0].m_vUV = DVector(0.01f, 0.98f, 0.0f);
	m_Corners[1].m_vUV = DVector(0.98f, 0.98f, 0.0f);
	m_Corners[2].m_vUV = DVector(0.01f, 0.01f, 0.0f);
	m_Corners[3].m_vUV = DVector(0.98f, 0.01f, 0.0f);
	m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Container.m_hObject = 0;
	m_pLine = 0;
	m_dwFlags = 1;
}


StripQuad* StripPoly::Create(HLOCALOBJ hContainer)
{
	StripQuad line;

	if(m_pLine)
		Remove();

	line = *this;
	CalcSides();
	m_pLine = (StripQuad*)g_pClientDE->AddLine(hContainer, (DELine*)&line);
	if(m_pLine)
	{
		m_Container.m_hObject = hContainer;
		SetSprite(0);
	}
	return m_pLine;
}


StripQuad* StripPoly::Create(HLOCALOBJ hContainer, char *pSprite)
{
	StripQuad *pLine = Create(hContainer);
	if(pLine)
		SetSprite(pSprite);
	return pLine;
}


void StripPoly::Remove()
{
	if(m_pLine && m_Container.m_hObject)
	{
		g_pClientDE->RemoveLine2((HDELINE)m_pLine, m_Container.m_hObject);
		m_pLine = 0;
	}
}


void StripPoly::MoveContainer()
{
	if(m_Container.m_hObject)
	{
		DVector vPos;
		Rotation rRot;
		DVector vForward;

		g_pClientShell->GetCameraPos(&vPos);
		g_pClientShell->GetCameraRotation(&rRot);
		rRot.GetForward(&vForward);
		vPos += vForward * 2.0f;
		g_pClientDE->SetObjectPos(m_Container.m_hObject, &vPos);
		g_pClientDE->SetObjectRotation(m_Container.m_hObject, &rRot);
	}
}


static inline float Length(DVector &v)
{
	return (float)sqrt(VEC_MAGSQR(v));
}


// The same work as Normalize, but retail reads the vector in another way.
static inline void NormalizeSide(DVector &v)
{
	float f = VEC_MAGSQR(v);

	if(f < 0.0001f)
		v.Init(0.0f, 0.0f, 1.0f);
	else
		v *= 1.0f / (float)sqrt(f);
}


void StripPoly::CalcSides()
{
	m_vSide[0] = m_Corners[2].m_vPos - m_Corners[0].m_vPos;
	m_fLength[0] = Length(m_vSide[0]);
	NormalizeSide(m_vSide[0]);

	m_vSide[1] = m_Corners[3].m_vPos - m_Corners[1].m_vPos;
	m_fLength[1] = Length(m_vSide[1]);
	NormalizeSide(m_vSide[1]);

	m_vAcross[0] = m_Corners[1].m_vPos - m_Corners[0].m_vPos;
	Normalize(&m_vAcross[0]);

	m_vAcross[1] = m_Corners[3].m_vPos - m_Corners[2].m_vPos;
	NormalizeVector(m_vAcross[1]);

	m_fMidLength = (m_fLength[1] + m_fLength[0]) * 0.5f;
	m_nShortSide = m_fLength[0] < m_fLength[1] ? 0 : 1;
	m_fShortLength = m_fLength[m_nShortSide];
	m_fLongLength = m_fLength[m_nShortSide == 0];
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	StripPoly::Shorten   [0x200b6160]
//
//	NOTE:		RETAIL BUG: for the end, m_fShortLength and m_fLongLength
//				become smaller, but the side becomes longer.
// ----------------------------------------------------------------------- //

void StripPoly::Shorten(int nCorners, float fDist)
{
	if(!m_pLine)
		return;

	float fShort = 0.0f;
	DVector vMove0 = m_vSide[0] * fDist;
	DVector vMove1 = m_vSide[1] * fDist;
	float fLong = 0.0f;

	if(nCorners & CORNER_START0)
		m_pLine->m_Corners[0].m_vPos += vMove0;
	if(nCorners & CORNER_START1)
		m_pLine->m_Corners[1].m_vPos += vMove1;
	if(nCorners & CORNER_END0)
		m_pLine->m_Corners[2].m_vPos += vMove0;
	if(nCorners & CORNER_END1)
		m_pLine->m_Corners[3].m_vPos += vMove1;

	if((nCorners & CORNERS_SIDE0) == CORNER_START0)
	{
		m_fLength[0] -= fDist;
		if(m_nShortSide == 0)
			fShort -= fDist;
		else
			fLong -= fDist;
	}
	if((nCorners & CORNERS_SIDE1) == CORNER_START1)
	{
		m_fLength[1] -= fDist;
		if(m_nShortSide == 1)
			fShort -= fDist;
		else
			fLong -= fDist;
	}
	if((nCorners & CORNERS_SIDE0) == CORNER_END0)
	{
		m_fLength[0] += fDist;
		if(m_nShortSide == 0)
			fShort -= fDist;
		else
			fLong -= fDist;
	}
	if((nCorners & CORNERS_SIDE1) == CORNER_END1)
	{
		m_fLength[1] += fDist;
		if(m_nShortSide == 1)
			fShort -= fDist;
		else
			fLong -= fDist;
	}

	m_fMidLength = (m_fLength[1] + m_fLength[0]) * 0.5f;
	m_nShortSide = m_fLength[0] < m_fLength[1] ? 0 : 1;
	m_fShortLength += fShort;
	m_fLongLength += fLong;
}


void StripPoly::ShortenStart(int nCorners, float fDist)
{
	if((nCorners & CORNERS_START) == CORNERS_START)
	{
		int nSides[2];
		nSides[0] = CORNER_START0;
		nSides[1] = CORNER_START1;

		float fLongDist = fDist / m_fLength[m_nShortSide] * m_fLength[m_nShortSide == 0];
		Shorten(nSides[m_nShortSide], fDist);
		Shorten(nSides[m_nShortSide == 0], fLongDist);
	}
}


void StripPoly::Widen(int nCorners, float fDist)
{
	if(m_pLine)
	{
		DVector vMove0 = m_vAcross[0] * fDist;
		DVector vMove1 = m_vAcross[1] * fDist;

		if(nCorners & CORNER_START0)
			m_pLine->m_Corners[0].m_vPos += vMove0;
		if(nCorners & CORNER_START1)
			m_pLine->m_Corners[1].m_vPos += vMove1;
		if(nCorners & CORNER_END0)
			m_pLine->m_Corners[2].m_vPos += vMove0;
		if(nCorners & CORNER_END1)
			m_pLine->m_Corners[3].m_vPos += vMove1;
	}
}


void StripPoly::Move(int nCorners, DVector *pMove)
{
	if(m_pLine)
	{
		if(nCorners & CORNER_START0)
			m_pLine->m_Corners[0].m_vPos += *pMove;
		if(nCorners & CORNER_START1)
			m_pLine->m_Corners[1].m_vPos += *pMove;
		if(nCorners & CORNER_END0)
			m_pLine->m_Corners[2].m_vPos += *pMove;
		if(nCorners & CORNER_END1)
			m_pLine->m_Corners[3].m_vPos += *pMove;
	}
}


void StripPoly::SetSpriteFlags(DDWORD dwFlags)
{
	g_pClientDE->SetLineSpriteFlags((HDELINE)m_pLine, dwFlags);
}


DDWORD StripPoly::GetSpriteFlags()
{
	return g_pClientDE->GetLineSpriteFlags((HDELINE)m_pLine);
}


void StripPoly::SetSpriteFrame(DDWORD nFrame)
{
	g_pClientDE->SetLineSpriteFrame((HDELINE)m_pLine, nFrame);
}


DDWORD StripPoly::GetSpriteFrame()
{
	return g_pClientDE->GetLineSpriteFrame((HDELINE)m_pLine);
}


void StripPoly::SetSprite(char *pSprite)
{
	g_pClientDE->SetLineSprite((HDELINE)m_pLine, pSprite);
}
