// WaterLeak.cpp -- see WaterLeak.h
//
// cshell.dll 0x200803d0 to 0x200812d0.

#include "Particle.h"
#include "WaterLeak.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "Random.h"

#define MAX_LEAKDROPS		400

static WaterLeakCreator	g_WaterLeaks;
static SfxRegister		g_RegisterWaterLeaks(SFX_WATERLEAK, &g_WaterLeaks);


WaterLeak::WaterLeak(ObjectRef &object) : ObjectEffect(object)
{
	m_Drops.Create(MAX_LEAKDROPS);
	m_Splashes.Create(MAX_LEAKDROPS);
	m_DropSprite.Set("sprites\\particles\\WaterLeak.spr");
	m_SplashSprite.Set("sprites\\particles\\WaterLeakSplash.spr");
}


WaterLeak::~WaterLeak()
{
	m_Drops.DeleteAll();
	m_Splashes.DeleteAll();
}


bool WaterLeak::Read(HMESSAGEREAD hMessage)
{
	DVector vDir;

	g_pClientDE->ReadFromMessageVector(hMessage, &m_vPos);
	g_pClientDE->ReadFromMessageVector(hMessage, &vDir);
	m_fSpeed = g_pClientDE->ReadFromMessageFloat(hMessage);
	if(m_fSpeed < 0.01f)
		m_fSpeed = 0.01f;
	m_fSpread = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fFloor = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fInterval = 6.0f / m_fSpeed / ((m_fSpread < 1.0f) ? 1.0f : m_fSpread);
	m_Rot.Align(&vDir, &g_vUp);
	return true;
}


WaterLeak* CreateWaterLeak(LeakInfo *pInfo, DVector *pDir)
{
	WaterLeak *pLeak = 0;
	ObjectCreate create((DBYTE)OT_NORMAL);
	*create.m_pFlags = FLAG_VISIBLE;
	ObjectRef object;
	object.m_hObject = CreateObject(&create);
	if(!object.m_hObject)
		return 0;

	pLeak = new WaterLeak(object);
	pLeak->SetInfo(pInfo);
	pLeak->SetDir(pDir);
	g_pClientDE->SetObjectUserFlags(object.m_hObject, 1);
	return pLeak;
}


void WaterLeak::SetInfo(LeakInfo *pInfo)
{
	m_vPos = pInfo->m_vPos;
	m_fSpeed = pInfo->m_fSpeed;
	m_fSpread = pInfo->m_fSpread;
	m_fFloor = pInfo->m_fFloor;
	m_fInterval = 6.0f / m_fSpeed / ((m_fSpread < 1.0f) ? 1.0f : m_fSpread);
}


void WaterLeak::Start()
{
	g_pClientDE->SetObjectUserFlags(m_Object.m_hObject, 1);
}


void WaterLeak::Stop()
{
	g_pClientDE->SetObjectUserFlags(m_Object.m_hObject, 0);
}


void WaterLeak::SetRotation(DRotation *pRot)
{
	ROT_COPY(m_Rot, *pRot);
}


void WaterLeak::SetDir(DVector *pDir)
{
	m_Rot.Align(pDir, &g_vUp);
}


void WaterLeak::SetPos(DVector *pPos)
{
	m_vPos = *pPos;
}


void WaterLeak::SetFloor(float fFloor)
{
	m_fFloor = fFloor;
}


void WaterLeak::Update(float fTime)
{
	int i;
	float fLeft;

	m_Time.Add(fTime);
	bool bOn = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject) != 0;
	while(m_Time.Take(m_fInterval, &fLeft) == true)
	{
		if(bOn)
		{
			Rotation rot;
			DVector vDir;
			RandomizeRotation(&m_Rot, &rot, m_fSpread);
			rot.GetForward(&vDir);
			AddDrop(&vDir, fLeft);
		}
	}

	for(i=0; i < m_Drops.m_nItems; i++)
	{
		Particle *pDrop = m_Drops.m_pItems[i];
		pDrop->Update(fTime);
		if(pDrop->IsDone())
		{
			DVector vPos;
			Rotation rot;
			pDrop->GetPos(&vPos, &rot);
			AddSplash(&vPos);
			m_Drops.DeleteItem(i);
			i--;
		}
	}
	for(i=0; i < m_Splashes.m_nItems; i++)
	{
		if(m_Splashes.m_pItems[i]->IsDone())
		{
			m_Splashes.DeleteItem(i);
			i--;
		}
	}
}


bool WaterLeak::IsDone()
{
	return false;
}


void WaterLeak::AddDrop(DVector *pDir, float fTime)
{
	DVector vVel;
	float fSpeed = Random(0.95f, 1.0f) * m_fSpeed;
	VEC_MULSCALAR(vVel, *pDir, fSpeed);
	Motion *pMotion = new DropMotion(&m_vPos, &vVel, m_fFloor);

	SpriteVisualInfo visual;
	visual.m_vPos = m_vPos;
	visual.SetFilename(m_DropSprite);
	visual.m_vScale = g_vQuarter;
	visual.m_bLoop = false;
	Particle *pParticle = CreateParticle(pMotion, CreateSpriteVisual(&visual), 0);
	if(pParticle)
	{
		pParticle->Update(fTime);
		if(!m_Drops.AddItem(pParticle))
			delete pParticle;
	}
}


void WaterLeak::AddSplash(DVector *pPos)
{
	Rotation rot;
	Motion *pMotion = CreateStaticMotion(pPos, &rot);

	SpriteVisualInfo visual;
	visual.m_vPos = *pPos;
	visual.SetFilename(m_SplashSprite);
	visual.m_vScale = g_vQuarter;
	visual.m_bLoop = false;
	Particle *pParticle = CreateParticle(pMotion, CreatePlayOnceVisual(&visual), 0);
	if(pParticle)
	{
		if(!m_Splashes.AddItem(pParticle))
			delete pParticle;
	}
}


void WaterLeak::SetDropSprite(char *pName)
{
	m_DropSprite.Set(pName);
}


void WaterLeak::SetSplashSprite(char *pName)
{
	m_SplashSprite.Set(pName);
}


void WaterLeakCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	WaterLeak *pLeak = new WaterLeak(object);
	if(!pLeak->Read(hMessage))
	{
		delete pLeak;
		return;
	}
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	if(!m_Leaks.AddItem(pLeak))
		delete pLeak;
}


void WaterLeakCreator::Update(float fTime)
{
	for(int i=0; i < m_Leaks.m_nItems; i++)
		m_Leaks.m_pItems[i]->Update(fTime);
}


void WaterLeakCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=0; i < m_Leaks.m_nItems; i++)
	{
		if(!m_Leaks.m_pItems[i])
			return;
		if(m_Leaks.m_pItems[i]->m_Object.m_hObject == object.m_hObject)
		{
			m_Leaks.DeleteItem(i);
			return;
		}
	}
}
