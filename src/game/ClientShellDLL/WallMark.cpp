// WallMark.cpp -- see WallMark.h
//
// cshell.dll 0x20065d60 to 0x20066a00.

#include <math.h>
#include "WallMark.h"
#include "GoreSetting.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "VectorNorm.h"

static WallMarkCreator	g_WallMarks;
static SfxRegister		g_RegisterWallMarks(SFX_WALLMARK, &g_WallMarks);

struct WallMarkKind
{
	float			m_fMinScale;					// +0x00
	float			m_fMaxScale;					// +0x04
	float			m_fAlpha;						// +0x08
	bool			m_bBlood;						// +0x0c: it is not there without blood
};

static WallMarkKind s_Kinds[NUM_WALLMARKKINDS] =					// 0x2010e5c0
{
	{0.1f, 0.15f, 0.75f, false},
	{0.1f, 0.15f, 0.75f, false},
	{0.1f, 0.15f, 0.75f, false},
	{0.1f, 0.5f, 0.9f, true},
	{0.1f, 0.5f, 0.9f, true},
	{0.1f, 0.4f, 0.9f, true},
	{0.1f, 0.5f, 0.9f, true},
	{0.1f, 0.5f, 0.9f, true},
	{0.2f, 0.75f, 0.9f, false},
	{0.2f, 0.75f, 0.9f, false},
	{0.1f, 0.5f, 0.9f, false},
	{0.1f, 0.5f, 0.9f, false},
	{0.1f, 0.15f, 0.9f, false},
	{0.1f, 0.15f, 0.9f, false},
	{0.1f, 0.15f, 0.9f, false},
	{0.0f, 0.0f, 0.0f, false}
};

static inline float GetMarkScale(DWORD nKind)
{
	float fMin, fMax;
	if(nKind < NUM_WALLMARKKINDS)
	{
		fMax = s_Kinds[nKind].m_fMaxScale;
		fMin = s_Kinds[nKind].m_fMinScale;
	}
	else
	{
		fMax = 0.15f;
		fMin = 0.1f;
	}
	return Random(fMin, fMax);
}

static inline float GetMarkAlpha(DWORD nKind)
{
	if(nKind < NUM_WALLMARKKINDS)
		return s_Kinds[nKind].m_fAlpha;
	return 0.75f;
}


void WallMarkCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vNormal, vPos, vScale;
	DRotation rot;

	DBYTE nKind = g_pClientDE->ReadFromMessageByte(hMessage);
	HPOLY hPoly = g_pClientDE->ReadFromMessageDWord(hMessage);
	g_pClientDE->ReadFromMessageVector(hMessage, &vPos);
	g_pClientDE->ReadFromMessageCompVector(hMessage, &vNormal);
	float fScale = 1.0f / VEC_MAG(vNormal);
	VEC_MULSCALAR(vNormal, vNormal, fScale);
	if(!GORE_LEVEL() && s_Kinds[nKind].m_bBlood == true)
		return;

	g_pClientDE->AlignRotation(&rot, &vNormal, &g_vUp);
	VEC_MULSCALAR(vNormal, vNormal, 0.1f);
	VEC_ADD(vPos, vPos, vNormal);

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_SPRITE;
	*create.m_pFlags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | 0x04;
	*create.m_pRotation = rot;
	*create.m_pPos = vPos;
	create.SetFilename(g_pSpriteIndices->GetName(nKind));
	fScale = GetMarkScale(nKind);
	VEC_SET(vScale, fScale, fScale, fScale);
	*create.m_pScale = vScale;
	HLOCALOBJ hObject = CreateObject(&create);
	g_pClientDE->SetObjectColor(hObject, 1.0f, 1.0f, 1.0f, GetMarkAlpha(nKind));
	g_pClientDE->ClipSprite(hObject, hPoly);
}


ObjectRef WallMarkCreator::CreateMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind)
{
	DRotation rot;
	DVector vScale;

	Normalize(&vNormal);
	g_pClientDE->AlignRotation(&rot, &vNormal, &g_vUp);
	VEC_MULSCALAR(vNormal, vNormal, 0.2f);
	VEC_ADD(vPos, vPos, vNormal);

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_SPRITE;
	*create.m_pFlags = FLAG_VISIBLE | FLAG_ROTATEABLESPRITE | 0x04;
	*create.m_pRotation = rot;
	*create.m_pPos = vPos;
	create.SetSkinName(pSprite);
	float fScale = GetMarkScale(nKind);
	VEC_SET(vScale, fScale, fScale, fScale);
	*create.m_pScale = vScale;
	HLOCALOBJ hObject = CreateObject(&create);
	if(!hObject)
		return ObjectRef();
	g_pClientDE->SetObjectColor(hObject, 1.0f, 1.0f, 1.0f, GetMarkAlpha(nKind));
	g_pClientDE->ClipSprite(hObject, hPoly);
	return ObjectRef(hObject);
}


void WallMarkCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
	{
		WallMark *pMark = (i >= 0 && i < m_List.m_nItems) ? m_List.m_pItems[i] : 0;
		if(!pMark)
			continue;
		pMark->Update(fTime);
		if(pMark->IsDone())
		{
			if(pMark->m_Object.m_hObject)
			{
				if(g_pObjectHook)
					g_pObjectHook->OnDelete(pMark->m_Object);
				g_pClientDE->DeleteObject(pMark->m_Object.m_hObject);
			}
			m_List.DeleteItem(i);
			i--;
		}
	}
}


ObjectRef AddWallMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind)
{
	return g_WallMarks.CreateMark(vPos, vNormal, pSprite, hPoly, nKind);
}


WallMark* AddTimedWallMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind, float fTime)
{
	TimedWallMark *pMark = new TimedWallMark;
	if(!pMark)
		return 0;

	pMark->m_Object = g_WallMarks.CreateMark(vPos, vNormal, pSprite, hPoly, nKind);
	if(!pMark->m_Object.m_hObject)
	{
		delete pMark;
		return 0;
	}
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(pMark->m_Object.m_hObject);
	g_pClientDE->SetObjectFlags(pMark->m_Object.m_hObject, (dwFlags & ~0x04) | 0x10);
	g_WallMarks.m_List.AddItem(pMark);
	pMark->m_Timer.Start(fTime);
	return pMark;
}


void TimedWallMark::Update(float fTime)
{
	float fFraction = m_Timer.GetFraction(fTime);
	g_pClientDE->SetObjectColor(m_Object.m_hObject, 1.0f, 1.0f, 1.0f, 1.0f - fFraction);
}


bool TimedWallMark::IsDone()
{
	return !m_Timer.IsActive();
}


GrowingMark* AddGrowingMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind, float fTime, float fScale, float fEndScale)
{
	GrowingMark *pMark = new GrowingMark;
	if(!pMark)
		return 0;

	pMark->m_Object = g_WallMarks.CreateMark(vPos, vNormal, pSprite, hPoly, nKind);
	if(!pMark->m_Object.m_hObject)
	{
		delete pMark;
		return 0;
	}
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(pMark->m_Object.m_hObject);
	g_pClientDE->SetObjectFlags(pMark->m_Object.m_hObject, (dwFlags & ~0x04) | 0x10);
	g_WallMarks.m_List.AddItem(pMark);
	pMark->m_Timer.Start(fTime);
	pMark->m_fScale = fScale;
	pMark->m_fScaleChange = fEndScale - fScale;
	return pMark;
}


void GrowingMark::Update(float fTime)
{
	DVector vScale;

	float fFraction = m_Timer.GetFraction(fTime);
	g_pClientDE->SetObjectColor(m_Object.m_hObject, 1.0f, 1.0f, 1.0f, 1.0f - fFraction);
	float fScale = fFraction * m_fScaleChange + m_fScale;
	VEC_SET(vScale, fScale, fScale, fScale);
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);
}


bool GrowingMark::IsDone()
{
	return !m_Timer.IsActive();
}
