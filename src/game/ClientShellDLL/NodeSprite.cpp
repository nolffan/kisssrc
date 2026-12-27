// NodeSprite.cpp -- see NodeSprite.h
//
// cshell.dll 0x20056680 to 0x200575f0.

#include "NodeSprite.h"
#include "ClientShell.h"
#include "IndexFile.h"
#include "LightFlare.h"
#include "MoveMgr.h"
#include "ObjectCreate.h"
#include "Trace.h"
#include "TickCounter.h"

static NodeSpriteCreator	g_NodeSprites;
static SfxRegister			g_RegisterNodeSprites(SFX_NODESPRITE, &g_NodeSprites);
static SfxRegister			g_RegisterNodeSpriteTimes(SFX_NODESPRITETIME, &g_NodeSprites);
static SfxRegister			g_RegisterNodeSpriteRemoves(SFX_NODESPRITEREMOVE, &g_NodeSprites);


void NodeSpriteCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	DBYTE nNode = g_pClientDE->ReadFromMessageByte(hMessage);
	if(nId == SFX_NODESPRITEREMOVE)
	{
		nNode = g_pClientDE->ReadFromMessageByte(hMessage);
		Remove(object.m_hObject, nNode);
		return;
	}

	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	float fTime = 0.0f;
	float fEndTime = 0.0f;
	if(nId == SFX_NODESPRITETIME)
	{
		fTime = g_pClientDE->ReadFromMessageFloat(hMessage);
		fEndTime = g_pClientDE->GetTime() + fTime;
	}

	NodeSprite *pSprite = m_pPool->Alloc();
	if(pSprite)
	{
		if(!pSprite->Setup(object.m_hObject, nId, nNode, nSprite, fEndTime, fTime))
			m_pPool->Free(pSprite);
	}
}


void NodeSpriteCreator::Update(float fTime)
{
	if(m_nFrame == g_nFrame)
		return;
	m_nFrame = g_nFrame;

	g_TickCounters.Start(g_nLightFlareTicks);
	NodeSprite *pPrev = 0;
	for(NodeSprite *pSprite = m_pPool->m_pActive; pSprite; pSprite = (NodeSprite*)pSprite->m_pNextActive)
	{
		if(pSprite->IsDone() == true)
			m_pPool->FreeNext(pSprite, pPrev);
		else
		{
			pSprite->Update(fTime);
			pPrev = pSprite;
		}
	}
	g_TickCounters.Stop(g_nLightFlareTicks);
}


void NodeSpriteCreator::OnObjectRemove(ObjectRef &object)
{
	NodeSprite *pPrev = 0;
	for(NodeSprite *pSprite = m_pPool->m_pActive; pSprite; pSprite = (NodeSprite*)pSprite->m_pNextActive)
	{
		if(pSprite->m_hObject == object.m_hObject)
			m_pPool->FreeNext(pSprite, pPrev);
		else
			pPrev = pSprite;
	}
}


void NodeSpriteCreator::Remove(HLOCALOBJ hObject, DBYTE nNode)
{
	NodeSprite *pPrev = 0;
	for(NodeSprite *pSprite = m_pPool->m_pActive; pSprite; pSprite = (NodeSprite*)pSprite->m_pNextActive)
	{
		if(pSprite->m_hObject == hObject && nNode == pSprite->m_nNode)
			m_pPool->FreeNext(pSprite, pPrev);
		else
			pPrev = pSprite;
	}
}


NodeSprite::NodeSprite()
{
	Init();
	m_fTimer = Random(0.0f, 0.25f);
	m_fInRate = m_fOutRate = 3.8f;
	m_fInterval = 0.0f;
	m_hObject = 0;
	m_bVisible = false;
	m_nState = 1;
	m_fFadeInTime = 0.25f;
	m_fFadeOutTime = 0.25f;
	m_fAlpha = 0.95f;
}


NodeSprite::~NodeSprite()
{
	Clear();
}


void NodeSprite::Init()
{
	m_fTimer = 0.0f;
	m_fInterval = 0.0f;
	m_hObject = 0;
	m_bVisible = false;
	m_nState = 1;
	m_fFadeInTime = 0.25f;
	m_fInRate = 3.8f;
	m_fFadeOutTime = 0.25f;
	m_fOutRate = 3.8f;
	m_fAlpha = 0.95f;
}


bool NodeSprite::Setup(HLOCALOBJ hModel, DBYTE nId, DBYTE nNode, DBYTE nSprite, float fEndTime, float fTime)
{
	Init();

	ObjectCreate create(OT_SPRITE);
	create.SetFilename(g_pSpriteIndices->GetName(nSprite));
	*create.m_pFlags = FLAG_VISIBLE | FLAG_GLOWSPRITE | FLAG_SPRITE_NOZ;
	create.SetPos(g_vZero);
	m_hObject = CreateObject(&create);
	if(!m_hObject)
		return false;

	g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 0.0f);
	m_fEndTime = fEndTime;
	if(fTime > 0.0f)
		SetFadeInTime(fTime);
	m_hModel = hModel;
	m_nId = nId;
	m_nNode = nNode;
	return true;
}


void NodeSprite::Update(float fTime)
{
	float r, g, b, a;

	if(!m_hObject)
		return;

	DVector vPos, vCamera;
	DRotation rot;
	g_pClientDE->GetModelNodeTransform(m_hModel, g_pNodeIndices->GetName(m_nNode), &vPos, &rot);
	g_pClientDE->SetObjectPos(m_hObject, &vPos);
	g_pClientShell->GetCameraPos(&vCamera);

	m_fTimer += fTime;
	if(m_fTimer >= m_fInterval)
	{
		TraceInfo hit;
		hit.Trace(vPos, vCamera, 7, FilterObject, m_hModel, 0x6003);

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
		m_fInterval = 0.1f;
		m_fTimer = 0.0f;
	}

	if(m_nState == FLARE_FADEIN)
	{
		g_pClientDE->GetObjectColor(m_hObject, &r, &g, &b, &a);
		a += fTime * m_fInRate;
		if(a > m_fAlpha)
			a = m_fAlpha;
		g_pClientDE->SetObjectColor(m_hObject, r, g, b, a);
		if(a >= m_fAlpha - 0.0001f)
		{
			m_nState = FLARE_ON;
			SetFadeInTime(0.25f);
		}
	}
	else if(m_nState == FLARE_FADEOUT)
	{
		g_pClientDE->GetObjectColor(m_hObject, &r, &g, &b, &a);
		a -= fTime * m_fOutRate;
		if(a < 0.0f)
			a = 0.0f;
		g_pClientDE->SetObjectColor(m_hObject, r, g, b, a);
		if(a < 0.0001f)
		{
			m_nState = FLARE_OFF;
			g_pClientDE->SetObjectFlags(m_hObject, g_pClientDE->GetObjectFlags(m_hObject) & ~FLAG_VISIBLE);
		}
	}
}


bool NodeSprite::IsDone()
{
	if(m_hObject)
	{
		if(g_pClientDE->GetTime() < m_fEndTime || m_nId != SFX_NODESPRITETIME)
			return false;
	}
	return true;
}


void NodeSprite::Clear()
{
	if(m_hObject)
	{
		g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
	}
}
