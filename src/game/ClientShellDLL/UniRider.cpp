// UniRider.cpp -- see UniRider.h
//
// cshell.dll 0x2004a4f0 to 0x2004b180.

#include <math.h>
#include "UniRider.h"
#include "ClientUtil.h"
#include "FireSwarm.h"
#include "FormatName.h"
#include "ObjectCreate.h"
#include "Particle.h"
#include "Random.h"

#define WHEEL_RADIUS		38.8f

static UniRiderCreator	g_UniRider;
static SfxRegister		g_RegisterUniRider(SFX_UNIRIDER, &g_UniRider);

static FormatName		s_WheelNode("");				// 0x20128cb0
static FormatName		s_HeadNode("");					// 0x20128bb0


UniRiderCreator::UniRiderCreator()
{
	m_pRider = 0;
}


void UniRiderCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DBYTE nByte = g_pClientDE->ReadFromMessageByte(hMessage);
	int nMessage = nByte;

	if(nMessage == 0)
	{
		if(m_pRider)
		{
			delete m_pRider;
			m_pRider = 0;
		}
		m_pRider = new UniRider(object);
		if(!m_pRider->Create(hMessage))
		{
			ConsolePrintf("Error creating unipsycho.");
			if(m_pRider)
			{
				delete m_pRider;
				m_pRider = 0;
			}
		}
	}
	else if(nMessage == 1)
	{
		ObjectMotionInfo motion;
		motion.m_Object.m_hObject = object.m_hObject;
		Motion *pMotion = CreateObjectMotion(&motion);
		SwarmVisualInfo swarm;
		Visual *pVisual = CreateFireSwarm(swarm, object, 13, 6.0f, 7, 10.0f);
		Particle *pParticle = CreateParticle(pMotion, pVisual, 0);
		if(pParticle)
			AddEffect(pParticle);
	}
}


void UniRiderCreator::Update(float fTime)
{
	if(m_pRider)
		m_pRider->Update(fTime);
}


void UniRiderCreator::OnObjectRemove(ObjectRef &object)
{
	if(m_pRider && m_pRider->m_Object.m_hObject == object.m_hObject)
	{
		delete m_pRider;
		m_pRider = 0;
	}
}


void UniRiderCreator::Clear()
{
	if(m_pRider)
	{
		delete m_pRider;
		m_pRider = 0;
	}
}


UniRider::UniRider(ObjectRef &object) : ObjectEffect(object)
{
	DVector vPos;
	Rotation rot;

	GetHeadPos(&vPos, &rot);
	m_Tracker.Init(&vPos, 8.0f, 0.05f);
	m_fWheelAngle = 0.0f;
	m_Wheel.m_hObject = 0;
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
}


UniRider::~UniRider()
{
	DeleteObjectRef(m_Wheel);
}


bool UniRider::Create(HMESSAGEREAD hMessage)
{
	((ObjectHandle*)&m_Object)->HideNode("wheel", true);
	CreateWheel();
	s_HeadNode.Set(((ObjectHandle*)&m_Object)->FindNode("head"));
	if(!s_HeadNode.m_Text[0])
		ConsolePrintf("Could not find head node in unipsycho model.");
	return true;
}


void UniRider::CreateWheel()
{
	s_WheelNode.Set(((ObjectHandle*)&m_Object)->FindNode("wheel"));
	if(!s_WheelNode.m_Text[0])
	{
		ConsolePrintf("Could not find wheel node in unipsycho model.");
		return;
	}

	DVector vPos;
	Rotation rot;
	if(!g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, s_WheelNode.m_Text, &vPos, &rot))
	{
		ConsolePrintf("Could not get wheel position in unipsycho model.");
		return;
	}

	ObjectCreate create(OT_MODEL);
	*create.m_pFlags = FLAG_VISIBLE;
	*create.m_pPos = vPos;
	*create.m_pRotation = *(DRotation*)&rot;
	create.SetFilename("models\\creatures\\uniwheel.abc");
	create.SetSkinName("skins\\creatures\\unipsycho.dtx");
	m_Wheel.m_hObject = CreateObject(&create);
}


void UniRider::Update(float fTime)
{
	DVector vPos;
	Rotation rot;

	UpdateWheel();
	GetHeadPos(&vPos, &rot);
	m_Tracker.Move(&vPos, fTime);
	DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject);

	float fLeft, fFraction;
	while(m_Tracker.GetNext(&vPos, &fLeft, &fFraction) == true)
	{
		if(dwFlags & 1)
		{
			BlendSpawn spawn;
			CopyString(spawn.m_Filename, "sprites\\particles\\UnipsychoFire.spr", sizeof(spawn.m_Filename)-1);
			DVector vScale, vEndScale;
			VEC_MULSCALAR(vScale, g_vQuarter, 0.75f);
			VEC_MULSCALAR(vEndScale, vScale, 0.1f);
			spawn.m_vScale = vScale;
			spawn.m_vEndScale = vEndScale;
			spawn.m_dwFlags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY;
			spawn.m_bUnknown12c = false;
			spawn.m_Unknown24 = 1.0f;
			spawn.m_vPos = vPos;
			spawn.m_vPos += DVector(RandomOffset(10.0f, 5.0f), 0.0f, RandomOffset(10.0f, 5.0f));
			spawn.m_Unknown28 = fLeft;
			VEC_SET(spawn.m_vVel, 0.0f, 20.0f, 0.0f);
			spawn.m_vVel += DVector(RandomOffset(20.0f, 10.0f), Random(0.0f, 15.0f), RandomOffset(20.0f, 10.0f));
			VEC_SET(spawn.m_vEndVel, 0.0f, 15.0f, 0.0f);
			AddEffect(spawn.Create());
		}
	}
}


bool UniRider::IsDone()
{
	return false;
}


// RETAIL BUG: the test is the wrong way round. The place of the node is never
// used, and the position is not set if the model does not have the node.
void UniRider::GetHeadPos(DVector *pPos, DRotation *pRot)
{
	if(!g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, s_HeadNode.m_Text, pPos, pRot))
		pPos->y += 7.0f;
	else
	{
		g_pClientDE->GetObjectPos(m_Object.m_hObject, pPos);
		pPos->y += 77.0f;
	}
}


void UniRider::UpdateWheel()
{
	if(!s_WheelNode.m_Text[0])
		return;

	DVector vPos;
	Rotation rot;
	if(!g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, s_WheelNode.m_Text, &vPos, &rot))
		return;

	DVector vForward, vUp, vRight;
	g_pClientDE->SetObjectPos(m_Wheel.m_hObject, &vPos);
	rot.GetVectors(&vForward, &vUp, &vRight);
	m_fWheelAngle += m_WheelTracker.Update(&vPos, &vForward) * (1.0f / WHEEL_RADIUS);
	m_fWheelAngle = GetWrappedAngle(m_fWheelAngle);
	rot.RotateAroundAxis(&vRight, m_fWheelAngle);
	g_pClientDE->SetObjectRotation(m_Wheel.m_hObject, &rot);
}
