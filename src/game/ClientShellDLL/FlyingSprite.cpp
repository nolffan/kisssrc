// FlyingSprite.cpp -- see FlyingSprite.h
//
// cshell.dll 0x20071260 to 0x20071b40.

#include "StrCopy.h"
#include "FlyingSprite.h"
#include "BeamTrail.h"
#include "ClientUtil.h"
#include "ObjectCreate.h"


FlyingSprite::FlyingSprite()
{
	Init();
}


FlyingSprite::~FlyingSprite()
{
	Term();
}


void FlyingSprite::Setup(char *pSprite, DVector *pPos, float fTime, float fAlpha, float fInStart, float fInTime, float fOutStart, float fOutTime, float fScale, float fBounce, bool bAdditive)
{
	m_fTime = fTime;
	m_fAge = 0.0f;
	m_fAlpha = fAlpha;
	m_fInStart = fInStart;
	m_fInTime = fInTime;
	m_fOutStart = fOutStart;
	m_fOutTime = fOutTime;

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_SPRITE;
	create.SetFilename(pSprite);
	*create.m_pFlags = FLAG_VISIBLE | FLAG_SOLID | FLAG_TOUCH_NOTIFY | FLAG_GRAVITY | FLAG_POINTCOLLIDE;
	if(bAdditive == true)
		*create.m_pFlags |= FLAG_SPRITECHROMAKEY;
	create.SetPos(*pPos);

	m_Object.m_hObject = CreateObject(&create);
	if(!m_Object.m_hObject)
	{
		m_fAge = m_fTime + 1.0f;
		return;
	}

	m_fBounce = fBounce;

	DVector vScale;
	VEC_SET(vScale, fScale, fScale, fScale);
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);

	DVector vMin, vMax;
	VEC_SET(vMin, -1.0f, -1.0f, -1.0f);
	VEC_SET(vMax, 1.0f, 1.0f, 1.0f);
	g_pPhysicsLT->SetObjectDims(m_Object.m_hObject, &vMin, &vMax, 0);
	g_pPhysicsLT->SetForceIgnoreLimit(m_Object.m_hObject, 0.0f);
	g_pPhysicsLT->SetClipFlags(m_Object.m_hObject, 0);
	g_pPhysicsLT->SetClipToFlags(m_Object.m_hObject, 0x4001);
}


void FlyingSprite::Clear()
{
	DeleteObjectRef(m_Object);
}


void FlyingSprite::UpdateAlpha()
{
	float fAlpha = m_fAlpha;

	if(m_fAge > m_fTime)
		fAlpha = 0.0f;
	else
	{
		if(m_fInTime > 0.0f && m_fAge >= m_fInStart)
		{
			float fPart = m_fAge - m_fInStart;
			if(fPart < m_fInTime)
				fAlpha *= fPart / m_fInTime;
		}
		if(m_fOutTime >= 0.0f && m_fAge >= m_fOutStart)
		{
			float fPart = m_fAge - m_fOutStart;
			if(fPart < m_fOutTime)
				fAlpha *= 1.0f - fPart / m_fOutTime;
		}
		if(fAlpha < 0.0f)
			fAlpha = 0.0f;
	}

	g_pClientDE->SetObjectColor(m_Object.m_hObject, 1.0f, 1.0f, 1.0f, fAlpha);
}


void FlyingSprite::UpdateEffect(float fTime)
{
	m_fAge += fTime;
	if(m_bTouched == true && !m_bFading)
	{
		m_bFading = true;
		m_fOutStart = m_fAge;
		m_fTime = m_fAge + m_fOutTime;
	}
	UpdateAlpha();
	BouncingObject::Update(fTime);
}


bool FlyingSprite::IsDone()
{
	if(m_fAge >= m_fTime)
		return true;

	DVector vPos;
	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	bool bOutside = g_pCommonLT->GetPointStatus(&vPos) == DE_OUTSIDE;
	return bOutside;
}


TrailSprite::TrailSprite()
{
	m_pTrail = new BeamTrail(16);
	m_fHalfWidth = 4.0f;
}


TrailSprite::~TrailSprite()
{
	if(m_pTrail)
	{
		delete m_pTrail;
		m_pTrail = 0;
	}
}


void TrailSprite::Setup(char *pSprite, DVector *pPos, float fTime, float fAlpha, float fInStart, float fInTime, float fOutStart, float fOutTime, float fScale, float fBounce, bool bAdditive)
{
	FlyingSprite::Setup(pSprite, pPos, fTime, fAlpha, fInStart, fInTime, fOutStart, fOutTime, fScale, fBounce, bAdditive);

	m_fHalfWidth = 4.0f;
	m_pTrail->SetSprite("sprites/beams/ghostbeam.spr");
	m_pTrail->m_fAlpha = 0.75f;
	m_pTrail->m_fSegmentLength = 8.0f;
	m_pTrail->m_bUnlit = true;
	m_pTrail->m_fMaxLength = 64.0f;
}


void TrailSprite::SetTrail(char *pSprite, float fHalfWidth, float fAlpha, float fSegmentLength, float fMaxLength, float fShrink, bool bUnlit, bool bAdditive)
{
	m_fHalfWidth = fHalfWidth;
	m_pTrail->SetSprite(pSprite);
	m_pTrail->m_fAlpha = fAlpha;
	m_pTrail->m_fSegmentLength = fSegmentLength;
	m_pTrail->m_bUnlit = bUnlit;
	m_pTrail->m_fMaxLength = fMaxLength;
	m_pTrail->m_fShrink = fShrink;
	m_pTrail->m_bAdditive = bAdditive;
}


void TrailSprite::Clear()
{
	FlyingSprite::Clear();
	m_pTrail->Clear();
}


void TrailSprite::UpdateEffect(float fTime)
{
	m_fAge += fTime;
	if(m_bStopped == true && !m_bFading)
	{
		m_bFading = true;
		m_fOutStart = m_fAge;
		m_fTime = m_fAge + m_fOutTime;
	}
	UpdateAlpha();
	BouncingObject::Update(fTime);

	DVector vPos, vSide;
	TrailEdge edge;
	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	VEC_MULSCALAR(vSide, g_vUp, m_fHalfWidth);
	VEC_ADD(edge.m_vLeft, vPos, vSide);
	VEC_SUB(edge.m_vRight, vPos, vSide);
	m_pTrail->Update(&vPos, &edge, fTime);
}


bool TrailSprite::IsDone()
{
	if(m_fAge >= m_fTime && m_pTrail->m_pSegments->m_nItems <= 1)
		return true;

	DVector vPos;
	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	bool bOutside = g_pCommonLT->GetPointStatus(&vPos) == DE_OUTSIDE;
	return bOutside;
}
