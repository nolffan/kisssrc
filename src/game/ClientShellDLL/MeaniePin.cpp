// MeaniePin.cpp -- see MeaniePin.h
//
// cshell.dll 0x2003a7b0 to 0x2003b080.

#include "MeaniePin.h"
#include "ParticleSpawn.h"
#include "Random.h"

static MeaniePinCreator	g_MeaniePins;									// 0x201286f8
static SfxRegister		g_RegisterMeaniePins(SFX_MEANIEPIN, &g_MeaniePins);	// 0x201286f0


void MeaniePinCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	DVector vTurn;
	g_pClientDE->ReadFromMessageVector(hMessage, &vTurn);
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);

	MeaniePin *pPin = m_pPool->Alloc();
	if(pPin)
		pPin->Setup(object, &vTurn);
}


void MeaniePin::Setup(ObjectRef &object, DVector *pTurn)
{
	m_hObject = object.m_hObject;
	VEC_COPY(m_vTurn, *pTurn);

	DVector vPos;
	g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
	m_Velocity.Init(&vPos);
	m_Tracker.Init(&vPos, 12.0f, 0.05f);

	Rotation rot;
	m_pCanvas = CreateCanvas(&vPos, &rot, "sprites/particles/PipeFireFast.spr", 0x201, DrawCanvas, 80);
}


void MeaniePin::Update(float fTime)
{
	DVector vPos;
	{
		DRotation rot;
		g_pClientDE->GetObjectRotation(m_hObject, &rot);
		g_pClientDE->EulerRotateX(&rot, fTime * m_vTurn.x);
		g_pClientDE->EulerRotateY(&rot, fTime * m_vTurn.y);
		g_pClientDE->EulerRotateZ(&rot, fTime * m_vTurn.z);
		g_pClientDE->SetObjectRotation(m_hObject, &rot);
	}
	{
		Rotation rot;
		g_pClientDE->GetObjectPos(m_hObject, &vPos);
		m_pCanvas->Move(&vPos, &rot, fTime);
	}

	DVector vDir;
	m_Velocity.Update(&vPos, fTime);
	m_Velocity.GetVelocity(&vDir);
	float fSpeed = VEC_MAG(vDir);
	float fMag = 1.0f / fSpeed;
	VEC_MULSCALAR(vDir, vDir, fMag);

	float fLeft, fFraction;
	m_Tracker.Move(&vPos, fTime);
	while(m_Tracker.GetNext(&vPos, &fLeft, &fFraction) == true)
	{
		vPos.x += Random(-2.0f, 2.0f);
		vPos.y += Random(-2.0f, 2.0f);
		vPos.z += Random(-2.0f, 2.0f);
		AddFire(&vPos, &vDir, fSpeed);
	}
}


void MeaniePin::Clear()
{
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}


void MeaniePin::AddFire(DVector *pPos, DVector *pDir, float fSpeed)
{
	MistSpawn spawn;

	VEC_COPY(spawn.m_vPos, *pPos);
	spawn.m_fTime = 0.5f;
	spawn.m_fEndAlpha = 0.0f;
	VEC_MULSCALAR(spawn.m_vVel, *pDir, fSpeed);
	VEC_INIT(spawn.m_vAccel);
	spawn.m_pSprite = "sprites/particles/PipeFireFast.spr";
	float fScale = Random(0.25f, 0.35f);
	VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
	fScale *= 0.25f;
	VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);

	if(m_pCanvas)
	{
		Particle *pParticle = spawn.Create(m_pCanvas);
		if(pParticle)
			m_pCanvas->Add((CanvasSprite*)pParticle);
	}
}
