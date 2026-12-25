// EyeShot.cpp -- see EyeShot.h
//
// cshell.dll 0x2004e5d0 to 0x2004f020.

#include "EyeShot.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "ParticleSpawn.h"
#include "Random.h"

#define EYESHOT_SPRITE		"sprites/flares/eyeshot.spr"


static EyeShotCreator	g_EyeShots;
static SfxRegister		g_RegisterEyeShots(SFX_EYESHOT, &g_EyeShots);


void EyeShotCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	EyeShot *pShot = m_pPool->Alloc();
	if(pShot)
		pShot->Setup(object);
}


void EyeShotCreator::Update(float fTime)
{
	EyeShot *pNext;
	for(EyeShot *pShot = m_pPool->m_pActive; pShot; pShot = pNext)
	{
		pNext = (EyeShot*)pShot->m_pNextActive;
		pShot->Update(fTime);
		if(pShot->IsDone() == true)
			m_pPool->Free(pShot);
	}
}


void EyeShotCreator::OnObjectRemove(ObjectRef &object)
{
	for(EyeShot *pShot = m_pPool->m_pActive; pShot; pShot = (EyeShot*)pShot->m_pNextActive)
	{
		if(pShot->m_hObject == object.m_hObject)
			pShot->Explode();
	}
}


EyeShot::~EyeShot()
{
	Clear();
}


void EyeShot::Setup(ObjectRef &object)
{
	DVector vPos, vScale;

	m_hObject = object.m_hObject;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	Rotation rot;
	m_pCanvas = CreateCanvas(&vPos, &rot, EYESHOT_SPRITE, 0x211, DrawCanvas, 16);

	g_ObjectCreate.Clear();
	g_ObjectCreate.m_pStruct->m_ObjectType = OT_SPRITE;
	g_ObjectCreate.SetFilename(EYESHOT_SPRITE);
	*g_ObjectCreate.m_pPos = vPos;
	*g_ObjectCreate.m_pFlags = 0x213;
	g_pClientDE->GetObjectScale(m_hObject, &vScale);
	*g_ObjectCreate.m_pScale = vScale;
	m_hFlare = CreateObject(&g_ObjectCreate);
	if(m_hFlare)
	{
		float r, g, b, a;
		g_pClientDE->GetObjectColor(m_hObject, &r, &g, &b, &a);
		g_pClientDE->SetObjectColor(m_hFlare, r, g, b, a);
	}
}


void EyeShot::Update(float fTime)
{
	DVector vPos;

	if(!m_hObject)
	{
		if(m_pCanvas)
		{
			g_pClientDE->GetObjectPos(m_pCanvas->m_Object.m_hObject, &vPos);
			Rotation rot;
			m_pCanvas->Move(&vPos, &rot, fTime);
		}
		return;
	}

	float fAngle;
	g_pClientDE->GetSpriteUnknown_0x160(m_hObject, &fAngle);
	fAngle -= fTime * MATH_PI;
	g_pClientDE->SetSpriteUnknown_0x160(m_hObject, fAngle);
	if(m_hFlare)
	{
		g_pClientDE->GetObjectPos(m_hObject, &vPos);
		g_pClientDE->SetObjectPos(m_hFlare, &vPos);
		g_pClientDE->GetSpriteUnknown_0x160(m_hFlare, &fAngle);
		fAngle += fTime * MATH_CIRCLE;
		g_pClientDE->SetSpriteUnknown_0x160(m_hFlare, fAngle);
	}
	g_pClientDE->GetObjectPos(m_hObject, &m_vPos);
	g_pClientDE->SetObjectPos(m_pCanvas->m_Object.m_hObject, &m_vPos);
}


bool EyeShot::IsDone()
{
	if(!m_hObject)
	{
		if(!m_pCanvas)
			return true;
		if(m_pCanvas->GetCount() == 0)
			return true;
	}
	return false;
}


void EyeShot::Clear()
{
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
	if(m_hFlare)
	{
		g_pClientDE->DeleteObject(m_hFlare);
		m_hFlare = 0;
	}
}


void EyeShot::Explode()
{
	if(m_hFlare)
	{
		g_pClientDE->DeleteObject(m_hFlare);
		m_hFlare = 0;
	}

	DVector vPos;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	MistSpawn spawn;
	spawn.m_dwFlags = FLAG_SPRITECHROMAKEY | 2;
	spawn.m_pSprite = "sprites/flares/redflare.spr";
	VEC_SET(spawn.m_vAccel, 0.0f, -600.0f, 0.0f);
	for(int i=0; i < 16; i++)
	{
		RandomDirection(&spawn.m_vVel);
		float fSpeed = Random(100.0f, 250.0f);
		VEC_MULSCALAR(spawn.m_vVel, spawn.m_vVel, fSpeed);
		float fScale = Random(0.45f, 0.65f);
		VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
		fScale *= 0.35f;
		VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
		spawn.m_fAngle = Random(0.0f, MATH_CIRCLE);
		spawn.m_fSpin = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		spawn.m_vPos.x = Random(0.0f, 8.0f) - 4.0f + vPos.x;
		spawn.m_vPos.y = Random(0.0f, 8.0f) - 4.0f + vPos.y;
		spawn.m_vPos.z = Random(0.0f, 8.0f) - 4.0f + vPos.z;
		spawn.m_fTime = Random(0.0f, 0.5f) + 0.5f;
		Particle *pParticle = spawn.Create(m_pCanvas);
		if(pParticle)
			m_pCanvas->Add((CanvasSprite*)pParticle);
	}
	m_hObject = 0;
}
