// LightningEffect.cpp -- see LightningEffect.h
//
// cshell.dll 0x20060a90 to 0x20061650.

#include <string.h>
#include "LightningEffect.h"
#include "Print.h"
#include "Random.h"

#define LIGHTNING_FLARE		"sprites/flares/whiteflare.spr"

static LightningCreator	g_Lightnings;
static SfxRegister		g_RegisterLightning1(SFX_LIGHTNING_OBJECTS, &g_Lightnings);
static SfxRegister		g_RegisterLightning2(SFX_LIGHTNING_OBJECT, &g_Lightnings);
static SfxRegister		g_RegisterLightning3(SFX_LIGHTNING_PLACES, &g_Lightnings);


void LightningCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject && nId != SFX_LIGHTNING_PLACES)
		return;

	HLOCALOBJ hEnd = 0;
	DVector vStart(0.0f, 0.0f, 0.0f);
	DVector vEnd(0.0f, 0.0f, 0.0f);
	DBYTE nStartNode = 0;
	DBYTE nEndNode = 0;
	int nNumber = -1;
	D_WORD nFlags = g_pClientDE->ReadFromMessageWord(hMessage);

	if(nFlags & LIGHTNING_REMOVE)
	{
		nNumber = g_pClientDE->ReadFromMessageByte(hMessage);
		if(!RemoveNumber(nNumber))
			ConsolePrintf("Failed to remove lightning with ID %i", nNumber);
		return;
	}
	if(nFlags & LIGHTNING_NUMBER)
		nNumber = g_pClientDE->ReadFromMessageByte(hMessage);
	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	switch(nId)
	{
		case SFX_LIGHTNING_OBJECTS:
			nStartNode = g_pClientDE->ReadFromMessageByte(hMessage);
			hEnd = g_pClientDE->ReadFromMessageObject(hMessage);
			nEndNode = g_pClientDE->ReadFromMessageByte(hMessage);
			break;
		case SFX_LIGHTNING_PLACES:
			g_pClientDE->ReadFromMessageCompPosition(hMessage, &vStart);
			g_pClientDE->ReadFromMessageCompPosition(hMessage, &vEnd);
			break;
		case SFX_LIGHTNING_OBJECT:
			nStartNode = g_pClientDE->ReadFromMessageByte(hMessage);
			g_pClientDE->ReadFromMessageCompPosition(hMessage, &vEnd);
			break;
	}

	if(object.m_hObject)
		g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	if(hEnd)
		g_pClientDE->SetObjectClientFlags(hEnd, CF_NOTIFYREMOVE);

	LightningEffect *pEffect = new LightningEffect(object);
	if(!pEffect)
		return;

	pEffect->m_nType = nId;
	pEffect->m_nFlags = nFlags;
	pEffect->m_nNumber = nNumber;
	pEffect->m_hStart = object.m_hObject;
	pEffect->m_hEnd = hEnd;
	strncpy(pEffect->m_StartNode, g_pNodeIndices->m_ppNames[nStartNode], LIGHTNING_NODE_LEN-1);
	pEffect->m_StartNode[LIGHTNING_NODE_LEN-1] = 0;
	strncpy(pEffect->m_EndNode, g_pNodeIndices->m_ppNames[nEndNode], LIGHTNING_NODE_LEN-1);
	pEffect->m_EndNode[LIGHTNING_NODE_LEN-1] = 0;
	VEC_COPY(pEffect->m_vStart, vStart);
	VEC_COPY(pEffect->m_vEnd, vEnd);

	if(nFlags & LIGHTNING_THIN)
		pEffect->m_Lightning.m_fWidth = 1.5f;
	else if(nFlags & LIGHTNING_NARROW)
		pEffect->m_Lightning.m_fWidth = 4.0f;
	else if(nFlags & LIGHTNING_MEDIUM)
		pEffect->m_Lightning.m_fWidth = 8.0f;
	else
		pEffect->m_Lightning.m_fWidth = 32.0f;

	if(nFlags & LIGHTNING_SEGMENT8)
		pEffect->m_Lightning.m_fMinLength = 8.0f;
	else if(nFlags & LIGHTNING_SEGMENT16)
	{
		pEffect->m_Lightning.m_fMinOffset = 0.025f;
		pEffect->m_Lightning.m_fMaxOffset = 0.075f;
		pEffect->m_Lightning.m_fMinLength = 16.0f;
	}
	else if(nFlags & LIGHTNING_SEGMENT32)
	{
		pEffect->m_Lightning.m_fMinOffset = 0.0025f;
		pEffect->m_Lightning.m_fMaxOffset = 0.025f;
		pEffect->m_Lightning.m_fMinLength = 32.0f;
	}
	else if(nFlags & LIGHTNING_SEGMENT128)
	{
		pEffect->m_Lightning.m_fMinOffset = 0.0025f;
		pEffect->m_Lightning.m_fMaxOffset = 0.025f;
		pEffect->m_Lightning.m_fMinLength = 128.0f;
	}
	else
	{
		pEffect->m_Lightning.m_fMinOffset = 0.0025f;
		pEffect->m_Lightning.m_fMaxOffset = 0.025f;
		pEffect->m_Lightning.m_fMinLength = 64.0f;
	}

	if(nFlags & LIGHTNING_SLOW)
	{
		pEffect->m_Lightning.m_fMinOffset *= 1.1f;
		pEffect->m_Lightning.m_fMaxOffset *= 1.1f;
	}
	else if(nFlags & LIGHTNING_SLOWER)
	{
		pEffect->m_Lightning.m_fMinOffset *= 1.5f;
		pEffect->m_Lightning.m_fMaxOffset *= 1.5f;
	}

	if(nFlags & LIGHTNING_STARTFLARE)
		pEffect->m_Lightning.ShowFlareAtStart(true, LIGHTNING_FLARE, 0x10);
	if(nFlags & LIGHTNING_ENDFLARE)
		pEffect->m_Lightning.ShowFlareAtEnd(true, LIGHTNING_FLARE, 0x10);
	else
		pEffect->m_Lightning.ShowFlareAtEnd(false, LIGHTNING_FLARE, 0x10);
	pEffect->m_Lightning.SetSprite(g_pSpriteIndices->GetName(nSprite), 16, 16);

	if(nFlags & LIGHTNING_SHORT)
		pEffect->m_fDuration = Random(0.05f, 0.15f);
	else if(nFlags & LIGHTNING_MIDDLE)
		pEffect->m_fDuration = Random(0.175f, 0.525f);
	else if(nFlags & LIGHTNING_LONG)
		pEffect->m_fDuration = Random(0.75f, 1.25f);
	else
		pEffect->m_fDuration = -1.0f;

	if(!m_List.AddItem(pEffect))
		delete pEffect;
}


void LightningCreator::Update(float fTime)
{
	if(m_nFrame == g_nFrame)
		return;
	m_nFrame = g_nFrame;
	g_TickCounters.Start(g_nLightningTicks);
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		m_List.m_pItems[i]->Update(fTime);
		if(m_List.m_pItems[i]->IsDone() == true)
		{
			m_List.m_pItems[i]->Remove();
			m_List.DeleteItem(i);
		}
	}
	g_TickCounters.Stop(g_nLightningTicks);
}


void LightningCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		LightningEffect *pEffect = m_List.m_pItems[i];
		if(object.m_hObject == pEffect->m_hStart || object.m_hObject == pEffect->m_hEnd)
		{
			pEffect->Remove();
			m_List.DeleteItem(i);
		}
	}
}


bool LightningCreator::RemoveNumber(int nNumber)
{
	bool bRemoved = false;
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		LightningEffect *pEffect = m_List.m_pItems[i];
		if(nNumber == pEffect->m_nNumber)
		{
			pEffect->Remove();
			m_List.DeleteItem(i);
			bRemoved = true;
		}
	}
	return bRemoved;
}


LightningEffect::LightningEffect(ObjectRef &object) : ObjectEffect(object)
{
	m_fDuration = RandomSpread(0.5f, 0.35f, 2.0f);
	m_fTime = 0.0f;
	m_nNumber = -1;
}


LightningEffect::~LightningEffect()
{
	m_Object.m_hObject = 0;
	Remove();
}


void LightningEffect::Update(float fTime)
{
	DRotation rot;

	switch(m_nType)
	{
		case SFX_LIGHTNING_OBJECTS:
			if(!g_pClientDE->GetModelNodeTransform(m_hStart, m_StartNode, &m_vStart, &rot))
				g_pClientDE->GetObjectPos(m_hStart, &m_vStart);
			if(!g_pClientDE->GetModelNodeTransform(m_hEnd, m_EndNode, &m_vEnd, &rot))
				g_pClientDE->GetObjectPos(m_hEnd, &m_vEnd);
			break;
		case SFX_LIGHTNING_OBJECT:
			if(!g_pClientDE->GetModelNodeTransform(m_hStart, m_StartNode, &m_vStart, &rot))
				g_pClientDE->GetObjectPos(m_hStart, &m_vStart);
			break;
	}
	if(m_fTime == 0.0f)
		m_Lightning.Create(&m_vStart, &m_vEnd);
	else
		m_Lightning.Update(fTime, &m_vStart, &m_vEnd);
	m_fTime += fTime;
}


bool LightningEffect::IsDone()
{
	if(m_fDuration >= 0.0f && m_fTime >= m_fDuration)
		return true;
	return false;
}


void LightningEffect::Remove()
{
	m_Lightning.Remove();
}
