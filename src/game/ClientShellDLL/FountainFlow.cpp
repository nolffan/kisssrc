// FountainFlow.cpp -- see FountainFlow.h
//
// cshell.dll 0x2004f930 to 0x2004fd50.

#include "Particle.h"
#include "FountainFlow.h"
#include "WaterLeak.h"

#define FOUNTAIN_OFF		-1000.0f

static FountainFlowCreator	g_FountainFlow;
static SfxRegister			g_RegisterFountainFlow(SFX_FOUNTAIN, &g_FountainFlow);


// RETAIL BUG: DeleteLeaks uses the pointers before something sets them. It is
// safe only because the object is static.
FountainFlowCreator::FountainFlowCreator()
{
	DeleteLeaks();
}


void FountainFlowCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	LeakInfo info;

	DeleteLeaks();
	info.m_fFloor = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_Object.m_hObject = object.m_hObject;
	Rotation rot;
	g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, "#node_up", &info.m_vPos, &rot);
	info.m_fSpeed = 500.0f;
	info.m_fSpread = 0.03f;
	m_pLeak1 = CreateWaterLeak(&info, &g_vUp);
	m_pLeak2 = CreateWaterLeak(&info, &g_vUp);
	m_pLeak3 = CreateWaterLeak(&info, &g_vUp);
	if(m_pLeak1)
		m_pLeak1->SetDropSprite("sprites\\particles\\waterleakpurp.spr");
	if(m_pLeak2)
		m_pLeak2->SetDropSprite("sprites\\particles\\waterleakpurp.spr");
	if(m_pLeak3)
		m_pLeak3->SetDropSprite("sprites\\particles\\waterleakpurp.spr");
	if(m_pLeak1)
		m_pLeak1->SetSplashSprite("sprites\\particles\\WaterLeakSplashpurp.spr");
	if(m_pLeak2)
		m_pLeak2->SetSplashSprite("sprites\\particles\\WaterLeakSplashpurp.spr");
	if(m_pLeak3)
		m_pLeak3->SetSplashSprite("sprites\\particles\\WaterLeakSplashpurp.spr");
}


void FountainFlowCreator::Update(float fTime)
{
	if(!m_Object.m_hObject)
		return;

	Rotation rotObject;
	g_pClientDE->GetObjectRotation(m_Object.m_hObject, &rotObject);
	float fYaw = rotObject.GetYaw();

	// The flags are the bits of a float.
	DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject);
	float fFloor = *(float*)&dwFlags;
	m_fFloor = fFloor;
	if(fFloor == FOUNTAIN_OFF)
	{
		m_pLeak1->Stop();
		m_pLeak2->Stop();
		m_pLeak3->Stop();
	}
	else
	{
		m_pLeak1->Start();
		m_pLeak2->Start();
		m_pLeak3->Start();
	}

	Rotation rot;
	DVector vPos;
	g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, "#node1", &vPos, &rot);
	m_pLeak1->SetPos(&vPos);
	rot.SetEuler(fYaw - MATH_CIRCLE/3.0f, -1.2217305f, 0.0f);
	m_pLeak1->SetRotation(&rot);
	m_pLeak1->SetFloor(m_fFloor);
	g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, "#node2", &vPos, &rot);
	m_pLeak2->SetPos(&vPos);
	rot.SetEuler(fYaw - MATH_CIRCLE*2.0f/3.0f, -1.2217305f, 0.0f);
	m_pLeak2->SetRotation(&rot);
	m_pLeak2->SetFloor(m_fFloor);
	g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, "#node3", &vPos, &rot);
	m_pLeak3->SetPos(&vPos);
	rot.SetEuler(fYaw, -1.2217305f, 0.0f);
	m_pLeak3->SetRotation(&rot);
	m_pLeak3->SetFloor(m_fFloor);

	m_pLeak1->Update(fTime);
	m_pLeak2->Update(fTime);
	m_pLeak3->Update(fTime);
}


void FountainFlowCreator::OnObjectRemove(ObjectRef &object)
{
	if(object.m_hObject == m_Object.m_hObject)
		DeleteLeaks();
}


void FountainFlowCreator::Clear()
{
	DeleteLeaks();
}


void FountainFlowCreator::DeleteLeaks()
{
	m_Object.m_hObject = 0;
	if(m_pLeak1)
	{
		delete m_pLeak1;
		m_pLeak1 = 0;
	}
	if(m_pLeak2)
	{
		delete m_pLeak2;
		m_pLeak2 = 0;
	}
	if(m_pLeak3)
	{
		delete m_pLeak3;
		m_pLeak3 = 0;
	}
}
