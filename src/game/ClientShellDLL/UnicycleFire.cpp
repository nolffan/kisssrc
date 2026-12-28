// UnicycleFire.cpp -- see UnicycleFire.h
//
// cshell.dll 0x200455b0 to 0x20047170.

#include <float.h>
#include <math.h>
#include "UnicycleFire.h"
#include "ObjectCreate.h"
#include "ParticleSpawn.h"
#include "Random.h"
#include "TickCounter.h"

#define FIRE_SPRITE		"sprites/particles/RedFire.spr"

#define WHEEL_RADIUS	38.8f

static UnicycleFireCreator	g_UnicycleFires;
static SfxRegister			g_RegisterUnicycleFires(SFX_UNICYCLEFIRE, &g_UnicycleFires);


FireLight::FireLight()
{
	m_fNextTime = 0.0f;
}


bool FireLight::IsDone()
{
	if(!m_hObject)
		return true;
	return (g_pClientDE->GetObjectUserFlags(m_hObject) & USRFLG_FIREOUT) != 0;
}


// 0x200458a0: moves the light away from the front of the node.
static void MoveLightBack(SceneLight *pLight, float fTime)
{
	DVector vUp, vRight, vForward;

	g_pCommonLT->GetRotationVectors(pLight->m_rNode, vUp, vRight, vForward);
	VEC_MULSCALAR(vForward, vForward, -16.0f);
	VEC_ADD(pLight->m_vNode, pLight->m_vNode, vForward);
	g_pClientDE->SetObjectPos(pLight->m_hLight, &pLight->m_vNode);
	if(pLight->m_hSprite)
		g_pClientDE->SetObjectPos(pLight->m_hSprite, &pLight->m_vNode);
}


void FireLight::Update(float fTime)
{
	SceneLight::Update(fTime);
	MoveLightBack(this, fTime);

	if(g_pClientDE->GetTime() >= m_fNextTime)
	{
		float fScale = Random(0.25f, 1.5f);
		VEC_MULSCALAR(m_vFlicker, m_vColor, fScale);
		if(m_vFlicker.x > 1.0f)
			m_vFlicker.x = 1.0f;
		if(m_vFlicker.y > 1.0f)
			m_vFlicker.y = 1.0f;
		if(m_vFlicker.z > 1.0f)
			m_vFlicker.z = 1.0f;
		g_pClientDE->SetObjectColor(m_hLight, m_vFlicker.x, m_vFlicker.y, m_vFlicker.z, 1.0f);
		// Retail bug: this does not add the time, and thus the light changes in each frame.
#ifdef KISSSRC_MODERN
		m_fNextTime = g_pClientDE->GetTime() + Random(0.01f, 0.1f);
	}
#else
		m_fNextTime = Random(0.01f, 0.1f);
	}
#endif
}


void UnicycleFireCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);

	NodeFire *pFire = new NodeFire(object);
	if(pFire)
	{
		pFire->SetNode("#Head");
		if(!m_Fires.AddItem(pFire))
			delete pFire;
	}
	pFire = new NodeFire(object);
	if(pFire)
	{
		pFire->SetNode("#lhand");
		if(!m_Fires.AddItem(pFire))
			delete pFire;
	}
	pFire = new NodeFire(object);
	if(pFire)
	{
		pFire->SetNode("#rhand");
		if(!m_Fires.AddItem(pFire))
			delete pFire;
	}

	UnicycleModel *pModel = new UnicycleModel(object);
	if(pModel)
	{
		if(!m_Models.AddItem(pModel))
			delete pModel;
	}

	FireLight *pLight = new FireLight;
	if(pLight)
	{
		if(m_Lights.AddItem(pLight))
		{
			pLight->Create(0);
			pLight->SetNode(object.m_hObject, "#head");
			pLight->SetColor(1.0f, 0.75f, 0.0f);
			pLight->SetRadius(98.0f);
		}
		else
			delete pLight;
	}
}


void UnicycleFireCreator::Update(float fTime)
{
	g_TickCounters.Start(g_nUniPsychoTicks);

	int i;
	for(i=0; i < m_Fires.m_nItems; i++)
	{
		m_Fires.m_pItems[i]->Update(fTime);
		if(m_Fires.m_pItems[i]->IsDone() == true)
		{
			m_Fires.DeleteItem(i);
			i--;
		}
	}
	for(i=0; i < m_Models.m_nItems; i++)
		m_Models.m_pItems[i]->Update(fTime);
	for(i=0; i < m_Lights.m_nItems; i++)
	{
		m_Lights.m_pItems[i]->Update(fTime);
		if(m_Lights.m_pItems[i]->IsDone() == true)
		{
			m_Lights.DeleteItem(i);
			i--;
		}
	}

	g_TickCounters.Stop(g_nUniPsychoTicks);
}


void UnicycleFireCreator::OnObjectRemove(ObjectRef &object)
{
	int i;
	for(i=m_Fires.m_nItems-1; i >= 0; i--)
	{
		NodeFire *pFire = m_Fires.m_pItems[i];
		if(object.m_hObject == pFire->m_hObject)
		{
			pFire->Clear();
			m_Fires.DeleteItem(i);
		}
	}
	for(i=m_Models.m_nItems-1; i >= 0; i--)
	{
		if(object.m_hObject == m_Models.m_pItems[i]->m_hObject)
			m_Models.DeleteItem(i);
	}
	for(i=m_Lights.m_nItems-1; i >= 0; i--)
	{
		if(object.m_hObject == m_Lights.m_pItems[i]->m_hObject)
			m_Lights.DeleteItem(i);
	}
}


NodeFire::NodeFire(ObjectRef &object)
{
	m_hObject = object.m_hObject;
	g_pClientDE->GetObjectPos(m_hObject, &m_vPos);
	m_bFirst = true;
	Rotation rot;
	m_pCanvas = CreateCanvas(&m_vPos, &rot, FIRE_SPRITE, 0x211, DrawCanvas, 64);
	m_Velocity.Init(&m_vPos);
	m_fEndTime = -1.0f;
}


NodeFire::~NodeFire()
{
	Clear();
}


void NodeFire::Update(float fTime)
{
	DRotation rot;
	g_pClientDE->GetModelNodeTransform(m_hObject, m_NodeName, &m_vPos, &rot);
	if(m_bFirst == true)
	{
		m_Tracker.Init(&m_vPos, 4.0f, 0.05f);
		m_bFirst = false;
	}

	bool bSmoke = false;
	if(g_pClientDE->GetObjectUserFlags(m_hObject) & USRFLG_FIREOUT)
	{
		bSmoke = true;
		if(m_fEndTime < 0.0f)
			m_fEndTime = g_pClientDE->GetTime() + 8.5f;
	}

	DVector vVel;
	m_Velocity.Update(&m_vPos, fTime);
	m_Velocity.GetVelocity(&vVel);
	if(m_fEndTime < 0.0f || g_pClientDE->GetTime() < m_fEndTime - 1.5f)
	{
		DVector vPoint;
		float fLeft, fFraction;
		m_Tracker.Move(&m_vPos, fTime);
		while(m_Tracker.GetNext(&vPoint, &fLeft, &fFraction) == true)
		{
			vPoint.x = Random(-3.0f, 3.0f) + m_vPos.x;
			vPoint.y = Random(-2.0f, 2.0f) + m_vPos.y;
			vPoint.z = Random(-3.0f, 3.0f) + m_vPos.z;
			AddFire(&vPoint, bSmoke);
		}
	}

	VEC_MULSCALAR(vVel, vVel, -0.5f);
	g_pClientDE->SetObjectPos(m_pCanvas->m_Object.m_hObject, &m_vPos);
	CanvasSprite *pNext;
	for(CanvasSprite *pSprite = m_pCanvas->GetFirst(); pSprite; pSprite = pNext)
	{
		pNext = (CanvasSprite*)pSprite->m_pNext;
		DriftMotion *pMotion = (DriftMotion*)pSprite->m_pMotion;
		VEC_COPY(pMotion->m_vDrift, vVel);
		pSprite->Update(fTime);
		if(pSprite->IsDone() == true)
			m_pCanvas->Remove(pSprite);
	}
}


bool NodeFire::IsDone()
{
	if(m_fEndTime > 0.0f && g_pClientDE->GetTime() >= m_fEndTime)
		return true;
	return false;
}


void NodeFire::AddFire(DVector *pPos, bool bSmoke)
{
	DriftFlameSpawn spawn;

	spawn.m_fTime = Random(0.75f, 1.0f);
	spawn.m_fEndAlpha = 0.0f;
	m_Velocity.GetVelocity(&spawn.m_vDrift);
	VEC_COPY(spawn.m_vPos, *pPos);

	DVector vTarget, vDir;
	vTarget.x = Random(-2.0f, 2.0f) + m_vPos.x;
	vTarget.y = Random(-2.0f, 2.0f) + m_vPos.y + 12.0f;
	vTarget.z = Random(-2.0f, 2.0f) + m_vPos.z;
	VEC_SUB(vDir, vTarget, *pPos);
	float fMag = 1.0f / VEC_MAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fMag);

	if(!bSmoke)
	{
		spawn.m_pSprite = FIRE_SPRITE;
		spawn.m_dwFlags = FLAG_SPRITECHROMAKEY;
		VEC_INIT(spawn.m_vAccel);
		spawn.m_vVel.x = Random(15.0f, 30.0f) * vDir.x;
		spawn.m_vVel.y = Random(15.0f, 30.0f) * vDir.y;
		spawn.m_vVel.z = Random(15.0f, 30.0f) * vDir.z;
		float fScale = Random(0.15f, 0.2f);
		VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
		fScale *= 0.25f;
		VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
	}
	else
	{
		spawn.m_pSprite = "sprites/particles/smoke.spr";
		VEC_SET(spawn.m_vEndColor, 0.1f, 0.1f, 0.1f);
		VEC_SET(spawn.m_vColor, 0.1f, 0.1f, 0.1f);
		VEC_SET(spawn.m_vAccel, 0.0f, 30.0f, 0.0f);
		spawn.m_vVel.x = Random(5.0f, 15.0f) * vDir.x;
		spawn.m_vVel.y = Random(5.0f, 15.0f) * vDir.y;
		spawn.m_vVel.z = Random(5.0f, 15.0f) * vDir.z;
		float fScale = Random(0.075f, 0.15f);
		VEC_SET(spawn.m_vScale, fScale, fScale, fScale);
		fScale *= Random(2.0f, 2.5f);
		VEC_SET(spawn.m_vEndScale, fScale, fScale, fScale);
		spawn.m_fTime += Random(0.1f, 0.5f);
	}

	if(m_pCanvas)
	{
		Particle *pParticle = spawn.Create(m_pCanvas);
		if(pParticle)
			m_pCanvas->Add((CanvasSprite*)pParticle);
	}
}


void NodeFire::Clear()
{
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}


UnicycleModel::UnicycleModel(ObjectRef &object)
{
	DVector vPos;
	DRotation rot;

	m_hObject = object.m_hObject;
	g_pClientDE->GetModelNodeTransform(m_hObject, "legs", &vPos, &rot);
	m_hLegs = 0;
	ObjectCreate create(OT_MODEL);
	*create.m_pFlags = FLAG_VISIBLE | 8;
	*create.m_pPos = vPos;
	*(Rotation*)create.m_pRotation = *(Rotation*)&rot;
	create.SetFilename("models/creatures/UniLegs.abc");
	create.SetSkinName("skins/creatures/Unipsycho.dtx");
	m_hLegs = CreateObject(&create);
	if(m_hLegs)
		g_pClientDE->SetModelNodeHideStatus(m_hObject, "Legs", DTRUE);

	m_hWheel = 0;
	g_pClientDE->GetModelNodeTransform(m_hObject, "wheel", &vPos, &rot);
	create.m_pStruct->m_ObjectType = OT_MODEL;
	*create.m_pFlags = FLAG_VISIBLE | 8;
	*create.m_pPos = vPos;
	*(Rotation*)create.m_pRotation = *(Rotation*)&rot;
	create.SetFilename("models/creatures/uniwheel.abc");
	create.SetSkinName("skins/creatures/Unipsycho.dtx");
	m_hWheel = CreateObject(&create);
	if(m_hWheel)
		g_pClientDE->SetModelNodeHideStatus(m_hObject, "Wheel", DTRUE);

	VEC_COPY(m_vWheelPos, vPos);
	m_fWheelAngle = 0.0f;
	m_bUnknown178 = false;
	m_Unknown30 = 0;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	m_Velocity.Init(&vPos);
}


UnicycleModel::~UnicycleModel()
{
	if(m_hLegs)
	{
		g_pClientDE->DeleteObject(m_hLegs);
		g_pClientDE->SetModelNodeHideStatus(m_hObject, "Legs", DFALSE);
	}
	if(m_hWheel)
	{
		g_pClientDE->DeleteObject(m_hWheel);
		g_pClientDE->SetModelNodeHideStatus(m_hObject, "Wheel", DFALSE);
	}
}


#define IS_MOVING(fSpeed)	((fSpeed) < -0.001 || (fSpeed) > 0.001)

void UnicycleModel::Update(float fTime)
{
	DVector vPos, vVel, vUp, vRight, vForward, vLegs, vWheel, vForward2;
	DRotation rot, rotLegs, rotWheel;

	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	g_pClientDE->GetObjectRotation(m_hObject, &rot);
	g_pClientDE->GetRotationVectors(&rot, &vUp, &vRight, &vForward);
	vForward.y = 0.0f;
	float fMag = 1.0f / (float)sqrt(vForward.x*vForward.x + vForward.z*vForward.z);
	vForward.x *= fMag;
	vForward.z *= fMag;

	m_Velocity.Update(&vPos, fTime);
	m_Velocity.GetVelocity(&vVel);
	float fTurn = 0.0f;
	float fSide = 1.0f;
	if(IS_MOVING(vVel.x) || IS_MOVING(vVel.z))
	{
		vVel.y = 0.0f;
		fMag = 1.0f / (float)sqrt(vVel.x*vVel.x + vVel.z*vVel.z);
		vVel.x *= fMag;
		vVel.z *= fMag;
		fTurn = VEC_DOT(vVel, vForward);
		if(fTurn < 0.0f)
		{
			fSide = -1.0f;
			vVel = vVel * -1.0f;
			fTurn = VEC_DOT(vVel, vForward);
		}
		_isnan(fTurn);
		if(fTurn > 1.0f)
			fTurn = 1.0f;
		VEC_SET(vRight, vForward.z, 0.0f, -vForward.x);
		if(vVel.x*vRight.x + vRight.z*vVel.z < 0.0)
			fTurn = -((float)acos(fTurn) * fSide);
		else
			fTurn = (float)acos(fTurn) * fSide;
		_isnan(fTurn);
	}

	// The legs turn to the way of the wheel.
	g_pClientDE->GetModelNodeTransform(m_hObject, "legs", &vLegs, &rotLegs);
	g_pClientDE->SetObjectPos(m_hLegs, &vLegs);
	g_pClientDE->SetObjectRotation(m_hLegs, &rotLegs);
	if(IS_MOVING(fTurn))
	{
		g_pClientDE->GetRotationVectors(&rotLegs, &vUp, &vRight, &vForward2);
		g_pClientDE->RotateAroundAxis(&rotLegs, &vRight, -0.21816616f);
		g_pClientDE->RotateAroundAxis(&rotLegs, &vUp, fTurn);
		g_pClientDE->RotateAroundAxis(&rotLegs, &vRight, 0.21816616f);
		g_pClientDE->SetObjectRotation(m_hLegs, &rotLegs);
	}

	g_pClientDE->GetModelNodeTransform(m_hLegs, "#Axel", &vWheel, &rotWheel);
	g_pClientDE->SetObjectPos(m_hWheel, &vWheel);
	DVector vMove;
	VEC_SUB(vMove, vWheel, m_vWheelPos);
	VEC_COPY(m_vWheelPos, vWheel);
	float fAngle = m_fWheelAngle - VEC_MAG(vMove) * fSide * (1.0f / WHEEL_RADIUS);
	m_fWheelAngle = GetWrappedAngle(fAngle);
	DVector vWheelForward;
	g_pClientDE->GetRotationVectors(&rotWheel, &vUp, &vRight, &vWheelForward);
	g_pClientDE->RotateAroundAxis(&rotWheel, &vRight, m_fWheelAngle);
	g_pClientDE->SetObjectRotation(m_hWheel, &rotWheel);
}
