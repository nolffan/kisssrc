// BloodSpurt.cpp -- see BloodSpurt.h
//
// cshell.dll 0x20064620 to 0x20065380.

#include <math.h>
#include <stdlib.h>
#include "BloodSpurt.h"
#include "Canvas.h"
#include "GoreSetting.h"
#include "MotionMath.h"
#include "ParticleSpawn.h"
#include "Random.h"
#include "Rotation.h"

static BloodSpurtCreator	g_BloodSpurts;
static SfxRegister			g_RegisterSpurt1(SFX_SPURT_NODE, &g_BloodSpurts);
static SfxRegister			g_RegisterSpurt2(SFX_SPURT_NODES, &g_BloodSpurts);
static SfxRegister			g_RegisterSpurt3(SFX_SPURT_STOP, &g_BloodSpurts);
static SfxRegister			g_RegisterSpurt4(SFX_SPURT_STOPALL, &g_BloodSpurts);


void BloodSpurtCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	int i, nKind, nNode, nFromNode;

	if(!object.m_hObject)
		return;

	if(nId == SFX_SPURT_NODE || nId == SFX_SPURT_NODES)
	{
		nKind = g_pClientDE->ReadFromMessageByte(hMessage);
		nNode = g_pClientDE->ReadFromMessageByte(hMessage);
		nFromNode = 0;
		if(nId == SFX_SPURT_NODES)
			nFromNode = g_pClientDE->ReadFromMessageByte(hMessage);
		if(!GORE_LEVEL())
			return;
		for(i=0; i < m_List.m_nItems; i++)
		{
			BloodSpurt *pSpurt = m_List.m_pItems[i];
			if(pSpurt->m_hObject == object.m_hObject && pSpurt->m_nKind == nKind && pSpurt->m_nNode == nNode)
				return;
		}
		g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
		BloodSpurt *pNew = new BloodSpurt(object, nNode, nFromNode, nId);
		if(!pNew)
			return;
		pNew->m_nKind = nKind;
		if(!m_List.AddItem(pNew))
			delete pNew;
	}
	else if(nId == SFX_SPURT_STOP)
	{
		nKind = g_pClientDE->ReadFromMessageByte(hMessage);
		nNode = g_pClientDE->ReadFromMessageByte(hMessage);
		if(!GORE_LEVEL())
			return;
		for(i=m_List.m_nItems-1; i >= 0; i--)
		{
			BloodSpurt *pSpurt = m_List.m_pItems[i];
			if(pSpurt->m_hObject == object.m_hObject && pSpurt->m_nKind == nKind && pSpurt->m_nNode == nNode)
				m_List.DeleteItem(i);
		}
	}
	else if(nId == SFX_SPURT_STOPALL)
	{
		for(i=m_List.m_nItems-1; i >= 0; i--)
		{
			if(m_List.m_pItems[i]->m_hObject == object.m_hObject)
				m_List.DeleteItem(i);
		}
	}
}


void BloodSpurtCreator::Update(float fTime)
{
	if(g_nFrame == m_nFrame)
		return;
	m_nFrame = g_nFrame;
	g_TickCounters.Start(g_nSpurtTicks);
	for(int i=0; i < m_List.m_nItems; i++)
		m_List.m_pItems[i]->Update(fTime);
	g_TickCounters.Stop(g_nSpurtTicks);
}


void BloodSpurtCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		if(object.m_hObject == m_List.m_pItems[i]->m_hObject)
			m_List.DeleteItem(i);
	}
}


BloodSpurt::BloodSpurt(ObjectRef &object, int nNode, int nFromNode, DBYTE nId)
{
	DVector vPos;

	m_hObject = object.m_hObject;
	m_bFirst = true;
	m_nNode = nNode;
	m_nFromNode = nFromNode;
	m_fSpeed = Random(25.0f, 75.0f);
	m_nId = nId;
	g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
	Rotation rot;
	m_pCanvas = CreateCanvas(&vPos, &rot, "sprites/particles/blood1.spr", 0x201, DrawCanvas, 64);
}


BloodSpurt::~BloodSpurt()
{
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}


#define SPURT_SPREAD		(MATH_PI / 64.0f)

#define SPREAD_SPURT(vPos) \
{ \
	vPos.x += Random(-1.0f, 1.0f); \
	vPos.y += Random(-1.0f, 1.0f); \
	vPos.z += Random(-1.0f, 1.0f); \
}

void BloodSpurt::Update(float fTime)
{
	float fNow = g_pClientDE->GetTime();
	if(m_bFirst)
	{
		m_bFirst = false;
		m_fLastTime = fNow - 0.05f;
	}
	if(fNow - m_fLastTime <= 0.001f)
		return;

	if(m_nId == SFX_SPURT_NODE)
	{
		DVector vPos, vUp, vRight, vForward;
		DRotation rot, rotNew;

		g_pClientDE->GetModelNodeTransform(m_hObject, g_pNodeIndices->m_ppNames[m_nNode], &vPos, &rot);
		for(int i=0; i < 2; i++)
		{
			SPREAD_SPURT(vPos);
			RandomizeRotation(&rot, &rotNew, SPURT_SPREAD);
			g_pCommonLT->GetRotationVectors(rot, vUp, vRight, vForward);
			AddDrop(&vPos, &vForward);
		}
		if(m_pCanvas)
			m_pCanvas->Move(&vPos, &rot, fTime);
	}
	else if(m_nId == SFX_SPURT_NODES)
	{
		DVector vPos, vFrom, vDir, vUp, vRight, vForward;
		DRotation rot, rotNew;

		g_pClientDE->GetModelNodeTransform(m_hObject, g_pNodeIndices->m_ppNames[m_nFromNode], &vFrom, &rot);
		g_pClientDE->GetModelNodeTransform(m_hObject, g_pNodeIndices->m_ppNames[m_nNode], &vPos, &rot);
		VEC_SUB(vFrom, vPos, vFrom);
		float fScale = 1.0f / VEC_MAG(vFrom);
		VEC_MULSCALAR(vDir, vFrom, fScale);
		g_pClientDE->AlignRotation(&rot, &vDir, &g_vUp);
		for(int i=0; i < 2; i++)
		{
			SPREAD_SPURT(vPos);
			RandomizeRotation(&rot, &rotNew, SPURT_SPREAD);
			g_pCommonLT->GetRotationVectors(rot, vUp, vRight, vForward);
			AddDrop(&vPos, &vForward);
		}
		if(m_pCanvas)
			m_pCanvas->Move(&vPos, &rot, fTime);
	}
	m_fLastTime = fNow;
}


bool BloodSpurt::IsDone()
{
	return false;
}


void BloodSpurt::AddDrop(DVector *pPos, DVector *pDir)
{
	CanvasSprite *pSprite = 0;
	float fScale, fSpeed;

	switch(m_nKind)
	{
		case SPURT_BLOOD:
		{
			MistSpawn spawn;
			VEC_COPY(spawn.m_vPos, *pPos);
			VEC_COPY(spawn.m_vVel, *pDir);
			fSpeed = Random(m_fSpeed, m_fSpeed + 150.0f);
			VEC_MULSCALAR(spawn.m_vVel, spawn.m_vVel, fSpeed);
			spawn.m_pSprite = (rand() & 1) ? "sprites/particles/blood1.spr" : "sprites/particles/blood2.spr";
			fScale = Random(0.155f, 0.2075f);
			VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
			fScale *= 0.25f;
			VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
			spawn.m_fTime = 0.75f;
			spawn.m_fAlpha = 1.0f;
			spawn.m_fEndAlpha = 0.0f;
			if(!m_pCanvas)
				return;
			pSprite = (CanvasSprite*)spawn.Create(m_pCanvas);
			break;
		}
		case SPURT_SMOKE:
		{
			SmokeSpawn spawn;
			VEC_COPY(spawn.m_vPos, *pPos);
			if(!m_pCanvas)
				return;
			pSprite = (CanvasSprite*)spawn.Create(m_pCanvas);
			break;
		}
		case SPURT_GREEN:
		{
			MistSpawn spawn;
			VEC_COPY(spawn.m_vPos, *pPos);
			VEC_COPY(spawn.m_vVel, *pDir);
			spawn.m_vVel.x *= Random(m_fSpeed, m_fSpeed + 150.0f);
			spawn.m_vVel.y *= Random(m_fSpeed, m_fSpeed + 150.0f);
			spawn.m_vVel.z *= Random(m_fSpeed, m_fSpeed + 150.0f);
			spawn.m_pSprite = "sprites/particles/GreenBlood.spr";
			fScale = Random(0.5f, 0.75f);
			VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
			fScale *= 0.25f;
			VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
			spawn.m_fTime = 0.75f;
			spawn.m_fAlpha = 1.0f;
			spawn.m_fEndAlpha = 0.0f;
			if(!m_pCanvas)
				return;
			pSprite = (CanvasSprite*)spawn.Create(m_pCanvas);
			break;
		}
		default:
			return;
	}
	if(pSprite)
		m_pCanvas->Add(pSprite);
}
