// Ribbon.cpp -- a strip of polygons that follows a part of a model, for example a claw or a blade.
//
// cshell.dll 0x2009b7c0 to 0x2009c980. The names are ours.

#include <string.h>
#include "Ribbon.h"

typedef char CheckRibbon[sizeof(Ribbon) == 0xb18 ? 1 : -1];
typedef char CheckFadeRibbon[sizeof(FadeRibbon) == 0xb30 ? 1 : -1];
typedef char CheckTimedRibbon[sizeof(TimedRibbon) == 0xcec ? 1 : -1];


Ribbon::Ribbon() : m_Strip(MAX_RIBBON_POLYS)
{
	m_hParent.m_hObject = 0;
	m_pSprite = 0;
	m_bActive = false;
	m_fSpeed = 1.0f;
}


bool Ribbon::Create()
{
	m_Strip.m_dwFlags = 1;
	if(m_hParent.m_hObject)
		m_Strip.m_dwFlags = 9;

	if(!m_Object.m_hObject)
	{
		ObjectCreateStruct create;
		create.Clear();
		create.m_ObjectType = OT_LINESYSTEM;
		create.m_Flags = FLAG_VISIBLE | FLAG_SHADOW;
		create.m_Flags2 = 0x10;
		if(m_pSprite)
			strcpy(create.m_Filename, m_pSprite);
		m_Object.m_hObject = MakeObject(&create);
		if(!m_Object.m_hObject)
			return false;
	}
	return true;
}


void Ribbon::Remove()
{
	m_Strip.Clear();
	DELETE_OBJECT(m_Object);
	m_bActive = false;
}


void Ribbon::Start()
{
	m_bEmit = true;
	m_fLength = 0.0f;
	m_nEdges = 0;
	m_Strip.Reset();
	m_bActive = true;
	m_nPoints = 0;
}


void Ribbon::Stop()
{
	m_bEmit = false;
}


StripPoly* Ribbon::AddQuad(DVector v1, DVector v2, DVector v3, DVector v4)
{
	m_Strip.m_Corners[0].m_vPos = v1;
	m_Strip.m_Corners[1].m_vPos = v2;
	m_Strip.m_Corners[2].m_vPos = v3;
	m_Strip.m_Corners[3].m_vPos = v4;
	m_Strip.AddPoly(m_Object.m_hObject);
	return m_Strip.GetLast();
}


void Ribbon::ReadEdge()
{
	if(!m_pSource)
		return;

	m_vLast1 = m_vPos1;
	m_vLast2 = m_vPos2;
	m_pSource->GetEdge(this, &m_vPos1, &m_vPos2);

	if(m_hParent.m_hObject)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_hParent.m_hObject, &vPos);
		Rotation rRot;
		g_pClientDE->GetObjectRotation(m_hParent.m_hObject, &rRot);
		DVector vForward, vRight, vUp;
		rRot.GetVectors(&vForward, &vUp, &vRight);

		DVector vDiff = m_vPos1 - vPos;
		m_fForward[m_nPoints][0] = VEC_DOT(vForward, vDiff);
		m_fRight[m_nPoints][0] = VEC_DOT(vRight, vDiff);
		m_fUp[m_nPoints][0] = VEC_DOT(vUp, vDiff);
		vDiff = m_vPos2 - vPos;
		m_fForward[m_nPoints][1] = VEC_DOT(vForward, vDiff);
		m_fRight[m_nPoints][1] = VEC_DOT(vRight, vDiff);
		m_fUp[m_nPoints][1] = VEC_DOT(vUp, vDiff);
		m_nPoints++;
	}
	m_nEdges++;
}


void Ribbon::UpdatePolys()
{
	if(!m_Strip.m_nItems)
		return;

	DVector vPos;
	g_pClientDE->GetObjectPos(m_hParent.m_hObject, &vPos);
	Rotation rRot;
	g_pClientDE->GetObjectRotation(m_hParent.m_hObject, &rRot);
	DVector vForward, vRight, vUp;
	rRot.GetVectors(&vForward, &vUp, &vRight);

	StripPoly *pPoly = m_Strip.GetFirst();
	if(!pPoly)
		return;
	StripQuad *pLine = pPoly->m_pLine;
	if(!pLine)
		return;

	DVector v1 = vForward * m_fForward[0][0] + vRight * m_fRight[0][0] + vUp * m_fUp[0][0];
	DVector v2 = vForward * m_fForward[0][1] + vRight * m_fRight[0][1] + vUp * m_fUp[0][1];
	pLine->m_Corners[0].m_vPos = v1;
	pLine->m_Corners[1].m_vPos = v2;

	for(int i=1; i <= m_Strip.m_nItems; i++)
	{
		v1 = vForward * m_fForward[i][0] + vRight * m_fRight[i][0] + vUp * m_fUp[i][0];
		v2 = vForward * m_fForward[i][1] + vRight * m_fRight[i][1] + vUp * m_fUp[i][1];
		pLine->m_Corners[2].m_vPos = v1;
		pLine->m_Corners[3].m_vPos = v2;
		if(i < m_Strip.m_nItems)
		{
			pLine = m_Strip.GetPoly(i)->m_pLine;
			pLine->m_Corners[0].m_vPos = v1;
			pLine->m_Corners[1].m_vPos = v2;
		}
	}
}


void Ribbon::RemoveFirstPoint()
{
	if(m_nPoints)
	{
		m_nPoints--;
		int nSize = m_nPoints * sizeof(m_fForward[0]);
		memcpy(m_fForward[0], m_fForward[1], nSize);
		memcpy(m_fRight[0], m_fRight[1], nSize);
		memcpy(m_fUp[0], m_fUp[1], nSize);
	}
}


void Ribbon::Show(bool bShow)
{
	if(bShow)
		m_Object.AddFlags(FLAG_VISIBLE);
	else
		m_Object.RemoveFlags(FLAG_VISIBLE);
}


bool Ribbon::IsActive()
{
	return m_bActive;
}


void FadeRibbon::Start()
{
	Ribbon::Start();
	m_Timer.Start(m_fDuration);
}


float FadeRibbon::Update(float fTime)
{
	if(!IsActive())
		return 1.0f;

	float fPart = m_Timer.GetFraction(fTime * m_fSpeed);
	float fPartLeft = 1.0f - fPart;
	if(!m_Timer.IsActive())
	{
		m_bActive = false;
		m_Strip.DeleteAll();
		return 1.0f;
	}

	if(m_bEmit && m_Strip.m_nItems < m_Strip.m_nMax)
	{
		ReadEdge();
		if(m_nEdges <= 1)
			return 0.0f;
		StripPoly *pNew = AddQuad(m_vLast1, m_vLast2, m_vPos1, m_vPos2);
		m_fLength += pNew->m_fLength[pNew->m_nShortSide];
	}

	float fCut = m_Strip.m_fShortTotal - m_fLength * fPartLeft;
	StripPoly *pPoly = m_Strip.GetFirst();
	while(pPoly && fCut >= pPoly->m_fLength[pPoly->m_nShortSide])
	{
		fCut -= pPoly->m_fLength[pPoly->m_nShortSide];
		m_Strip.DeletePoly(pPoly);
		pPoly = m_Strip.GetFirst();
		if(m_hParent.m_hObject)
			RemoveFirstPoint();
	}
	if(fCut > 0.0f && pPoly)
		m_Strip.ShortenStart(3, fCut);

	if(m_hParent.m_hObject)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_hParent.m_hObject, &vPos);
		g_pClientDE->SetObjectPos(m_Object, &vPos);
		UpdatePolys();
	}
	return fPart;
}


bool FadeRibbon::IsActive()
{
	return m_Timer.IsActive() ? 1 : 0;
}


void FadeRibbon::Remove()
{
	Ribbon::Remove();
	m_Timer.SetActive(false);
}


TimedRibbon::TimedRibbon()
{
	m_fLife = 0.25f;
	m_fMinStep = 0.0f;
	m_fEmitTime = 0.0f;
}


void TimedRibbon::Start()
{
	Ribbon::Start();
	m_LifeTimer.Start(m_fLife);
	m_EmitTimer.Start(m_fEmitTime);
	m_bShorten = false;
	m_fLastTime = g_pClientDE->GetTime();
	m_fLeft = 0.0f;
	m_fTotal = 0.0f;
}


float TimedRibbon::Update(float fTime)
{
	if(!IsActive())
		return 1.0f;

	if(m_LifeTimer.IsDone(fTime))
		m_bShorten = true;
	if(m_EmitTimer.IsActive() && m_EmitTimer.IsDone(fTime))
		Stop();

	if(m_bEmit && m_Strip.m_nItems < m_Strip.m_nMax)
	{
		float fNow = g_pClientDE->GetTime();
		if(m_nEdges == 0 || fNow - m_fLastTime >= m_fMinStep)
		{
			ReadEdge();
			if(m_Strip.m_nItems < MAX_RIBBON_POLYS)
			{
				float fStep = fNow - m_fLastTime;
				m_fTimes[m_Strip.m_nItems] = fStep;
				m_fLastTime = fNow;
				m_fTotal += fStep;
				m_fLeft += fStep;
			}
			if(m_nEdges <= 1)
				return 0.0f;
			StripPoly *pNew = AddQuad(m_vLast1, m_vLast2, m_vPos1, m_vPos2);
			m_fLength += pNew->m_fLength[pNew->m_nShortSide];
		}
	}

	if(m_bShorten)
	{
		float fCut = fTime * m_fSpeed;
		StripPoly *pPoly = m_Strip.GetFirst();
		while(pPoly)
		{
			if(fCut >= m_fTimes[0])
			{
				if(m_bEmit && m_Strip.m_nItems == 1)
					break;
				m_Strip.DeletePoly(pPoly);
				pPoly = m_Strip.GetFirst();
				fCut -= m_fTimes[0];
				m_fLeft -= m_fTimes[0];
				memcpy(&m_fTimes[0], &m_fTimes[1], m_Strip.m_nItems * sizeof(m_fTimes[0]));
				if(m_hParent.m_hObject)
					RemoveFirstPoint();
			}
			else
			{
				if(pPoly && fCut != 0.0f)
				{
					m_Strip.ShortenStart(3, fCut / m_fTimes[0] * pPoly->m_fLength[pPoly->m_nShortSide]);
					m_fTimes[0] -= fCut;
					m_fLeft -= fCut;
				}
				break;
			}
		}
		if(!m_Strip.m_nItems)
		{
			m_bActive = false;
			m_Strip.DeleteAll();
			return 1.0f;
		}
	}

	if(m_hParent.m_hObject)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_hParent.m_hObject, &vPos);
		g_pClientDE->SetObjectPos(m_Object, &vPos);
		UpdatePolys();
	}

	if(m_fTotal == 0.0f)
		return 0.0f;
	return 1.0f - m_fLeft / m_fTotal;
}


void TimedRibbon::EndLife()
{
	m_LifeTimer.m_fLeft = 0.0001f;
}
