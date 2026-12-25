// UnipsychoBall.cpp -- see UnipsychoBall.h
//
// cshell.dll 0x20047170 to 0x200478d0.

#include "UnipsychoBall.h"
#include "ParticleSpawn.h"
#include "Random.h"

static UnipsychoBallCreator	g_UnipsychoBalls;
static SfxRegister			g_RegisterUnipsychoBalls(SFX_UNIPSYCHOBALL, &g_UnipsychoBalls);


void UnipsychoBallCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	UnipsychoBall *pBall = new UnipsychoBall(object.m_hObject);
	if(pBall)
	{
		if(!m_List.AddItem(pBall))
			delete pBall;
	}
}


void UnipsychoBallCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
		m_List.m_pItems[i]->Update(fTime);
}


void UnipsychoBallCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=m_List.m_nItems-1; i >= 0; i--)
	{
		UnipsychoBall *pBall = m_List.m_pItems[i];
		if(object.m_hObject == pBall->m_hObject)
		{
			pBall->Clear();
			m_List.DeleteItem(i);
		}
	}
}


UnipsychoBall::UnipsychoBall(HLOCALOBJ hObject)
{
	m_hObject = hObject;
	g_pClientDE->GetObjectPos(hObject, &m_vPos);
	m_bFirst = true;
	m_fEmitDist = 8.0f;
	Rotation rot;
	m_pCanvas = CreateCanvas(&m_vPos, &rot, "sprites/particles/RedFire.spr", 0x211, DrawCanvas, 64);
	m_Velocity.Init(&m_vPos);
}


UnipsychoBall::~UnipsychoBall()
{
	Clear();
}


void UnipsychoBall::Update(float fTime)
{
	g_pClientDE->GetObjectPos(m_hObject, &m_vPos);
	if(m_bFirst == true)
	{
		m_Tracker.Init(&m_vPos, m_fEmitDist, 0.1f);
		m_bFirst = false;
	}

	DVector vPoint, vVel;
	float fLeft, fFraction;
	m_Tracker.Move(&m_vPos, fTime);
	while(m_Tracker.GetNext(&vPoint, &fLeft, &fFraction) == true)
	{
		vPoint.x = Random(-1.0f, 1.0f) + m_vPos.x;
		vPoint.y = Random(-1.0f, 1.0f) + m_vPos.y;
		vPoint.z = Random(-1.0f, 1.0f) + m_vPos.z;
		AddFire(&vPoint);
	}

	m_Velocity.Update(&m_vPos, fTime);
	m_Velocity.GetVelocity(&vVel);
	Rotation rot;
	g_pClientDE->SetObjectRotation(m_pCanvas->m_Object.m_hObject, &rot);
	g_pClientDE->SetObjectPos(m_pCanvas->m_Object.m_hObject, &m_vPos);
	CanvasSprite *pNext;
	for(CanvasSprite *pSprite = m_pCanvas->GetFirst(); pSprite; pSprite = pNext)
	{
		pNext = (CanvasSprite*)pSprite->m_pNext;
		CenterMotion *pMotion = (CenterMotion*)pSprite->m_pMotion;
		VEC_COPY(pMotion->m_vDrift, vVel);
		pSprite->Update(fTime);
		if(pSprite->IsDone() == true)
			m_pCanvas->Remove(pSprite);
	}
}


void UnipsychoBall::AddFire(DVector *pPos)
{
	CenterFlameSpawn spawn;

	spawn.m_fTime = Random(0.35f, 0.55f);
	spawn.m_fEndAlpha = 0.0f;
	m_Velocity.GetVelocity(&spawn.m_vDrift);
	VEC_COPY(spawn.m_vPos, *pPos);
	VEC_INIT(spawn.m_vVel);
	VEC_INIT(spawn.m_vAccel);
	spawn.m_pSprite = "sprites/particles/UnipsychoFire.spr";
	float fScale = Random(0.2f, 0.25f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	fScale *= 0.5f;
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	spawn.m_dwFlags = FLAG_SPRITECHROMAKEY;

	if(m_pCanvas)
	{
		Particle *pParticle = spawn.Create(m_pCanvas);
		if(pParticle)
			m_pCanvas->Add((CanvasSprite*)pParticle);
	}
}


void UnipsychoBall::Clear()
{
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}
