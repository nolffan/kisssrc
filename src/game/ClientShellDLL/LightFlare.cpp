// LightFlare.cpp -- see LightFlare.h
//
// cshell.dll 0x20055ae0 to 0x20056680.

#include "LightFlare.h"
#include "Canvas.h"
#include "ClientShell.h"
#include "MoveMgr.h"
#include "Random.h"
#include "Trace.h"
#include "TickCounter.h"

static LightFlareCreator	g_LightFlares;
static SfxRegister			g_RegisterLightFlares(SFX_LIGHTFLARE, &g_LightFlares);
static SfxRegister			g_RegisterBlinkFlares(SFX_BLINKFLARE, &g_LightFlares);


void LightFlareCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	float fOnTime = 0.0f;
	float fOffTime = 0.0f;
	if(nId == SFX_BLINKFLARE)
	{
		fOnTime = g_pClientDE->ReadFromMessageFloat(hMessage);
		fOffTime = g_pClientDE->ReadFromMessageFloat(hMessage);
	}

	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	LightFlare *pFlare = m_pPool->Alloc();
	if(pFlare)
		pFlare->Setup(object.m_hObject, nId, fOnTime, fOffTime);
}


void LightFlareCreator::Update(float fTime)
{
	if(m_nFrame == g_nFrame)
		return;
	m_nFrame = g_nFrame;

	g_TickCounters.Start(g_nLightFlareTicks);
	for(LightFlare *pFlare = m_pPool->m_pActive; pFlare; pFlare = (LightFlare*)pFlare->m_pNextActive)
		pFlare->Update(fTime);
	g_TickCounters.Stop(g_nLightFlareTicks);
}


void LightFlareCreator::OnObjectRemove(ObjectRef &object)
{
	LightFlare *pPrev = 0;
	for(LightFlare *pFlare = m_pPool->m_pActive; pFlare; pFlare = (LightFlare*)pFlare->m_pNextActive)
	{
		if(pFlare->m_hObject == object.m_hObject)
			m_pPool->FreeNext(pFlare, pPrev);
		else
			pPrev = pFlare;
	}
}


void LightFlare::Init()
{
	m_hObject = 0;
	m_fInterval = 0.0f;
	m_bVisible = false;
	m_nState = FLARE_OFF;
	m_bBlinkOff = 0;
	m_fOnTime = 2.0f;
	m_fOffTime = 2.0f;
	m_fBlinkTime = 0.0f;
	m_nId = SFX_LIGHTFLARE;
	m_fTimer = 0.0f;
}


LightFlare::~LightFlare()
{
	Clear();
}


void LightFlare::Clear()
{
}


void LightFlare::Setup(HLOCALOBJ hObject, DBYTE nId, float fOnTime, float fOffTime)
{
	m_hObject = hObject;
	m_fTimer = Random(0.0f, 0.25f);
	m_fInterval = 0.0f;
	m_bVisible = false;
	m_nState = FLARE_OFF;
	g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 0.0f);

	m_nId = nId;
	if(nId == SFX_BLINKFLARE)
	{
		m_fOnTime = fOnTime;
		m_fOffTime = fOffTime;
		m_fBlinkTime = g_pClientDE->GetTime() + m_fOnTime;
		m_bBlinkOff = 0;
	}

	if(g_pClientDE->GetObjectType(hObject) == OT_CANVAS)
		g_pClientDE->SetCanvasFn(hObject, DrawSpriteCanvas, 0);
}


void LightFlare::Update(float fTime)
{
	float r, g, b, a;

	if(m_nId == SFX_BLINKFLARE)
	{
		if(g_pClientDE->GetTime() >= m_fBlinkTime)
		{
			if(!m_bBlinkOff)
			{
				m_bBlinkOff = 1;
				m_fBlinkTime = g_pClientDE->GetTime() + m_fOffTime;
			}
			else
			{
				m_bBlinkOff = 0;
				m_fBlinkTime = g_pClientDE->GetTime() + m_fOnTime;
			}
		}
	}

	DVector vPos, vCamera;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	g_pClientShell->GetCameraPos(&vCamera);

	m_fTimer += fTime;
	if(m_fTimer >= m_fInterval)
	{
		TraceInfo hit;
		hit.Trace(vPos, vCamera, 7, FilterObject, m_hObject, 0x6003);

		bool bVisible = false;
		MoveMgr *pMove = g_pClientShell->GetMoveMgr();
		if((hit.m_vPoint.x == vCamera.x && hit.m_vPoint.y == vCamera.y && hit.m_vPoint.z == vCamera.z) ||
			hit.m_hObject == g_pClientDE->GetClientObject() || hit.m_hObject == pMove->m_hObject)
		{
			bVisible = true;
			if(m_nState != FLARE_ON && m_nState != FLARE_FADEIN)
			{
				m_nState = FLARE_FADEIN;
				g_pClientDE->SetObjectFlags(m_hObject, g_pClientDE->GetObjectFlags(m_hObject) | FLAG_VISIBLE);
			}
		}
		else
		{
			if(m_nState != FLARE_OFF && m_nState != FLARE_FADEOUT)
				m_nState = FLARE_FADEOUT;
		}

		m_bVisible = bVisible;
		m_fInterval = 0.25f;
		m_fTimer = 0.0f;
	}

	if(m_nState == FLARE_FADEIN)
	{
		g_pClientDE->GetObjectColor(m_hObject, &r, &g, &b, &a);
		a += fTime * 4.0f;
		if(a > 1.0f)
			a = 1.0f;
		g_pClientDE->SetObjectColor(m_hObject, r, g, b, a);
		if(a >= 0.9999f)
			m_nState = FLARE_ON;
	}
	else if(m_nState == FLARE_FADEOUT)
	{
		g_pClientDE->GetObjectColor(m_hObject, &r, &g, &b, &a);
		a -= fTime * 4.0f;
		if(a < 0.0f)
			a = 0.0f;
		g_pClientDE->SetObjectColor(m_hObject, r, g, b, a);
		if(a < 0.0001f)
		{
			m_nState = FLARE_OFF;
			g_pClientDE->SetObjectFlags(m_hObject, g_pClientDE->GetObjectFlags(m_hObject) & ~FLAG_VISIBLE);
		}
	}

	DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_hObject);
	switch(m_bBlinkOff)
	{
		case 0:
			if(m_nState != FLARE_OFF)
				dwFlags |= FLAG_VISIBLE;
			else
				dwFlags &= ~FLAG_VISIBLE;
			break;
		case 1:
			dwFlags &= ~FLAG_VISIBLE;
			break;
	}
	g_pClientDE->SetObjectFlags(m_hObject, dwFlags);
}
