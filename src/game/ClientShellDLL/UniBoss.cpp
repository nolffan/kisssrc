// UniBoss.cpp -- see UniBoss.h
//
// cshell.dll 0x20047f10 to 0x2004a4d0.

#include <math.h>
#include "UniBoss.h"
#include "CameraStates.h"
#include "ClientUtil.h"
#include "Curve.h"
#include "FireSwarm.h"
#include "FormatName.h"
#include "ObjectCreate.h"
#include "Particle.h"
#include "Random.h"
#include "Sound.h"

#define PIPEFIRE_SPRITE		"sprites\\particles\\PipeFire.spr"
#define UNIFIRE_SPRITE		"sprites\\particles\\UnipsychoFire.spr"

#define WHEEL_RADIUS		38.8f

static UniBossCreator	g_UniBoss;
static SfxRegister		g_RegisterUniBoss(SFX_UNIBOSS, &g_UniBoss);

static DVector			s_vPipes[NUM_BOSS_PIPES];		// 0x20128b10
static DVector			s_vCenter;						// 0x20128b00

static FormatName		s_WheelNode("");				// 0x20128a00
static FormatName		s_HeadNode("");					// 0x20128900


void UniBossCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DBYTE nByte = g_pClientDE->ReadFromMessageByte(hMessage);
	int nMessage = nByte;

	if(nMessage == UNIBOSS_POSITIONS)
	{
		for(int i=0; i < NUM_BOSS_PIPES; i++)
			g_pClientDE->ReadFromMessageVector(hMessage, &s_vPipes[i]);
		g_pClientDE->ReadFromMessageVector(hMessage, &s_vCenter);
	}
	else if(nMessage == UNIBOSS_RIDER)
	{
		BossRider *pRider = new BossRider(object);
		if(!pRider->Create(hMessage))
			delete pRider;
		else if(!m_Riders.AddItem(pRider))
			delete pRider;
	}
	else if(nMessage == UNIBOSS_PIPE)
	{
		DBYTE nPipeByte = g_pClientDE->ReadFromMessageByte(hMessage);
		int nPipe = nPipeByte;
		if(nPipe >= 0 && nPipe < NUM_BOSS_PIPES)
		{
			if(!m_pPipes[nPipe])
				m_pPipes[nPipe] = new PipeFire(object, nPipe);
			m_pPipes[nPipe]->Create(hMessage);
		}
	}
	else if(nMessage == UNIBOSS_CENTER)
	{
		if(!m_pCenter)
			m_pCenter = new CenterFire(object);
		m_pCenter->Create(hMessage);
	}
	else if(nMessage == UNIBOSS_EXPLODE)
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


void UniBossCreator::OnObjectRemove(ObjectRef &object)
{
	int i;
	for(i=0; i < m_Riders.m_nItems; i++)
	{
		if(m_Riders.m_pItems[i]->m_Object.m_hObject == object.m_hObject)
		{
			m_Riders.DeleteItem(i);
			return;
		}
	}
	for(i=0; i < NUM_BOSS_PIPES; i++)
	{
		if(m_pPipes[i] && m_pPipes[i]->m_Object.m_hObject == object.m_hObject)
		{
			if(m_pPipes[i])
			{
				delete m_pPipes[i];
				m_pPipes[i] = 0;
			}
			return;
		}
	}
	if(m_pCenter && m_pCenter->m_Object.m_hObject == object.m_hObject)
	{
		delete m_pCenter;
		m_pCenter = 0;
	}
}


void UniBossCreator::Update(float fTime)
{
	int i;
	for(i=0; i < m_Riders.m_nItems; i++)
		m_Riders.m_pItems[i]->Update(fTime);
	for(i=0; i < NUM_BOSS_PIPES; i++)
	{
		if(m_pPipes[i])
			m_pPipes[i]->Update(fTime);
	}
	if(m_pCenter)
		m_pCenter->Update(fTime);
}


void UniBossCreator::Clear()
{
	m_Riders.DeleteAll();
	for(int i=0; i < NUM_BOSS_PIPES; i++)
	{
		if(m_pPipes[i])
		{
			delete m_pPipes[i];
			m_pPipes[i] = 0;
		}
	}
	if(m_pCenter)
	{
		delete m_pCenter;
		m_pCenter = 0;
	}
}


BossRider::BossRider(ObjectRef &object) : ObjectEffect(object)
{
	DVector vPos;
	Rotation rot;

	GetHeadPos(&vPos, &rot);
	m_HeadTracker.Init(&vPos, 8.0f, 0.05f);
	GetNodePos(&vPos, "#lhand");
	m_LeftTracker.Init(&vPos, 8.0f, 0.05f);
	GetNodePos(&vPos, "#rhand");
	m_RightTracker.Init(&vPos, 8.0f, 0.05f);
	m_Velocity.Init(&vPos);
	m_fWheelAngle = 0.0f;
	g_pClientDE->SetObjectClientFlags(object.m_hObject, CF_NOTIFYREMOVE);
	m_Fires.Create(400);
}


BossRider::~BossRider()
{
	DeleteObjectRef(m_Wheel);
	m_Fires.DeleteAll();
}


bool BossRider::Create(HMESSAGEREAD hMessage)
{
	((ObjectHandle*)&m_Object)->HideNode("wheel", true);
	CreateWheel();
	s_HeadNode.Set(((ObjectHandle*)&m_Object)->FindNode("head"));
	if(!s_HeadNode.m_Text[0])
		ConsolePrintf("Could not find head node in unipsycho model.");
	return true;
}


void BossRider::CreateWheel()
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
	create.SetFilename("models/creatures/uniwheel.abc");
	create.SetSkinName("skins/creatures/unipsycho.dtx");
	m_Wheel.m_hObject = CreateObject(&create);
}


void BossRider::UpdateWheel()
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


bool BossRider::IsHurt()
{
	return g_pClientDE->GetObjectUserFlags(m_Object.m_hObject) == 1;
}


void BossRider::Update(float fTime)
{
	DVector vPos;
	Rotation rot;

	UpdateWheel();
	GetHeadPos(&vPos, &rot);
	GetNodePos(&m_vLeftHand, "#lhand");
	GetNodePos(&m_vRightHand, "#rhand");

	for(int i=0; i < m_Fires.m_nItems; i++)
	{
		Effect *pFire = m_Fires.m_pItems[i];
		pFire->Update(fTime);
		if(pFire->IsDone())
		{
			m_Fires.DeleteItem(i);
			i--;
		}
	}

	m_Velocity.Update(&vPos, fTime);
	m_HeadTracker.Move(&vPos, fTime);
	m_LeftTracker.Move(&m_vLeftHand, fTime);
	m_RightTracker.Move(&m_vRightHand, fTime);

	float fLeft, fFraction;
	while(m_HeadTracker.GetNext(&vPos, &fLeft, &fFraction) == true)
	{
		BlendSpawn spawn;
		CopyString(spawn.m_Filename, UNIFIRE_SPRITE, sizeof(spawn.m_Filename)-1);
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

		// The fire goes with the boss, and a little to his side.
		DVector vSide(-m_Velocity.m_vVel.z, m_Velocity.m_vVel.y, m_Velocity.m_vVel.x);
		spawn.m_vVel.x = vSide.x * 0.3f + m_Velocity.m_vVel.x * 0.8f;
		spawn.m_vVel.y = vSide.y * 0.3f + m_Velocity.m_vVel.y * 0.8f + 20.0f;
		spawn.m_vVel.z = vSide.z * 0.3f + m_Velocity.m_vVel.z * 0.8f;
		spawn.m_vVel += DVector(RandomOffset(20.0f, 10.0f), Random(0.0f, 15.0f), RandomOffset(20.0f, 10.0f));
		spawn.m_vEndVel.x = vSide.x * 0.1f + spawn.m_vVel.x;
		spawn.m_vEndVel.y = 15.0f;
		spawn.m_vEndVel.z = vSide.z * 0.1f + spawn.m_vVel.z;
		AddEffect(spawn.Create());
	}
	while(m_LeftTracker.GetNext(&vPos, &fLeft, &fFraction) == true)
		AddHandFire(&vPos, &m_vLeftHand, fLeft);
	while(m_RightTracker.GetNext(&vPos, &fLeft, &fFraction) == true)
		AddHandFire(&vPos, &m_vRightHand, fLeft);
}


// fLeft is not used.
void BossRider::AddHandFire(DVector *pPos, DVector *pHand, float fLeft)
{
	float fFollow = 0.9f;
	if(IsHurt() == true)
		fFollow = 0.1f;

	BlendMotionInfo motion;
	motion.m_vPos = g_vZero;
	DVector vVel(RandomOffset(20.0f, 10.0f), 20.0f, RandomOffset(20.0f, 10.0f));
	motion.m_vVel = vVel;
	motion.m_vEndVel = vVel;
	motion.m_vEndVel.y = 15.0f;
	motion.m_fTime = 1.0f;
	Motion *pMotion = CreateOffsetMotion(CreateBlendMotion(&motion), pPos, pHand, fFollow);
	if(pMotion)
	{
		Rotation rot;
		pMotion->GetPos(pPos, &rot);
	}

	FadeVisualInfo visual;
	visual.m_vScale = g_vEighth;
	VEC_MULSCALAR(visual.m_vEndScale, g_vEighth, 0.1f);
	visual.m_dwFlags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY;
	visual.m_bLoop = false;
	visual.m_bRandomFrame = false;
	visual.SetFilename(UNIFIRE_SPRITE);
	visual.m_vPos = *pPos;
	visual.m_fAlpha = 1.0f;
	visual.m_fEndAlpha = 0.0f;
	Particle *pParticle = CreateParticle(pMotion, CreateFadeVisual(&visual), 0);
	if(pParticle)
	{
		if(!m_Fires.AddItem(pParticle))
			delete pParticle;
	}
}


bool BossRider::IsDone()
{
	return m_Object.m_hObject != 0;
}


void BossRider::GetHeadPos(DVector *pPos, DRotation *pRot)
{
	if(g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, s_HeadNode.m_Text, pPos, pRot))
		pPos->y += 7.0f;
	else
	{
		g_pClientDE->GetObjectPos(m_Object.m_hObject, pPos);
		pPos->y += 77.0f;
	}
}


void BossRider::GetNodePos(DVector *pPos, char *pNode)
{
	Rotation rot;
	if(!pNode || !g_pClientDE->GetModelNodeTransform(m_Object.m_hObject, pNode, pPos, &rot))
		GetHeadPos(pPos, &rot);
}


PipeFire::PipeFire(ObjectRef &object, int nPipe) : ObjectEffect(object)
{
	m_nPipe = nPipe;
	m_bOn = false;
}


PipeFire::~PipeFire()
{
}


bool PipeFire::Create(HMESSAGEREAD hMessage)
{
	m_bOn = (g_pClientDE->GetObjectUserFlags(m_Object.m_hObject) & 1) != 0;
	Rotation rot;
	g_pClientDE->GetObjectRotation(m_Object.m_hObject, &rot);
	rot.GetForward(&m_vDir);
	return true;
}


void PipeFire::Update(float fTime)
{
	if(!m_bOn)
	{
		m_bOn = (g_pClientDE->GetObjectUserFlags(m_Object.m_hObject) & 1) != 0;
		if(m_bOn != true)
			return;
		m_Time.Set(fTime);
	}
	else
	{
		m_bOn = (g_pClientDE->GetObjectUserFlags(m_Object.m_hObject) & 1) != 0;
		if(!m_bOn)
			return;
	}

	float fLeft;
	m_Time.Add(fTime);
	while(m_Time.Take(0.025f, &fLeft) == true)
	{
		BlendSpawn spawn;
		CopyString(spawn.m_Filename, PIPEFIRE_SPRITE, sizeof(spawn.m_Filename)-1);
		spawn.m_vScale = g_vQuarter;
		spawn.m_vEndScale = spawn.m_vScale * 0.25f;
		spawn.m_dwFlags = FLAG_VISIBLE;
		spawn.m_fEndAlpha = 1.0f;
		spawn.m_bUnknown12c = false;
		spawn.m_Unknown24 = 1.0f;
		spawn.m_vPos = s_vPipes[m_nPipe];
		spawn.m_vPos += DVector(RandomOffset(10.0f, 5.0f), 0.0f, RandomOffset(10.0f, 5.0f));
		spawn.m_Unknown28 = fLeft;
		VEC_MULSCALAR(spawn.m_vVel, m_vDir, 200.0f);
		spawn.m_vVel += DVector(RandomOffset(20.0f, 10.0f), RandomOffset(30.0f, 15.0f), RandomOffset(20.0f, 10.0f));
		spawn.m_vVel += DVector(RandomOffset(30.0f, 15.0f), Random(0.0f, 30.0f), RandomOffset(30.0f, 15.0f));
		VEC_MULSCALAR(spawn.m_vEndVel, spawn.m_vVel, 0.7f);
		spawn.m_vEndVel.y += 40.0f;
		AddEffect(spawn.Create());
	}
}


bool PipeFire::IsDone()
{
	return false;
}


// One declaration: they have one initializer (0x20049980) and one destructor (0x200499b0).
static Curve	s_BallRed, s_BallGreen, s_BallBlue;		// 0x201288f8, 0x201288f0, 0x201288e8
static Curve	s_BallAlpha;		// 0x201288e0

// Fills the curves of the ball before the game starts.
class BallCurves
{
	public:

						BallCurves();								// 0x20049a30
};

static BallCurves	s_BallCurves;

BallCurves::BallCurves()
{
	s_BallRed.SetLine(0.0f, 1.0f, 2.0f, 0.2f);
	s_BallGreen.SetLine(0.0f, 0.6f, 2.0f, 0.2f);
	s_BallBlue.SetLine(0.0f, 0.0f, 2.0f, 0.0f);
	s_BallAlpha.AddPoint(0.0f, 0.5f);
	s_BallAlpha.AddPoint(1.6f, 0.4f);
	s_BallAlpha.AddPoint(2.0f, 0.0f);
}


CenterFire::CenterFire(ObjectRef &object) : ObjectEffect(object)
{
	m_pLowPillar = 0;
	m_pHighPillar = 0;
}


CenterFire::~CenterFire()
{
	DeleteObjectRef(m_Ball);
	if(m_pLowPillar)
	{
		delete m_pLowPillar;
		m_pLowPillar = 0;
	}
	if(m_pHighPillar)
	{
		delete m_pHighPillar;
		m_pHighPillar = 0;
	}
}


bool CenterFire::Create(HMESSAGEREAD hMessage)
{
	return true;
}


static float	s_fTime;			// 0x20128bac: nothing reads it

void CenterFire::Update(float fTime)
{
	m_RingTime.Add(fTime);
	m_FireTime.Add(fTime);
	s_fTime += fTime * 0.1f;

	float fLeft;
	while(m_RingTime.Take(0.025f, &fLeft) == true)
	{
		BlendSpawn spawn;
		CopyString(spawn.m_Filename, PIPEFIRE_SPRITE, sizeof(spawn.m_Filename)-1);
		spawn.m_vScale = g_vQuarter;
		spawn.m_vEndScale = spawn.m_vScale * 0.25f;
		spawn.m_dwFlags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY;
		spawn.m_fAlpha = 1.0f;
		spawn.m_bUnknown12c = false;
		spawn.m_Unknown24 = 1.0f;
		spawn.m_Unknown28 = fLeft;
		float fAngle = Random(0.0f, MATH_CIRCLE);
		float fCos = (float)cos(fAngle);
		float fSin = (float)sin(fAngle);
		spawn.m_vPos = s_vCenter;
		spawn.m_vPos.x += fCos * 16.0f;
		spawn.m_vPos.z += fSin * 16.0f;
		VEC_SET(spawn.m_vVel, fCos * 32.0f, 150.0f, fSin * 32.0f);
		spawn.m_vEndVel = spawn.m_vVel;
		spawn.m_vEndVel.y = 200.0f;
		AddEffect(spawn.Create());
	}
	while(m_FireTime.Take(0.2f, &fLeft) == true)
	{
		BlendSpawn spawn;
		CopyString(spawn.m_Filename, PIPEFIRE_SPRITE, sizeof(spawn.m_Filename)-1);
		VEC_MULSCALAR(spawn.m_vEndScale, spawn.m_vScale, 0.25f);
		spawn.m_fAlpha = 1.0f;
		spawn.m_bUnknown12c = false;
		spawn.m_Unknown24 = 1.0f;
		spawn.m_Unknown28 = fLeft;
		spawn.m_vPos = s_vCenter;
		spawn.m_vVel = DVector(RandomOffset(20.0f, 10.0f), Random(0.0f, 50.0f) + 100.0f, RandomOffset(20.0f, 10.0f));
		VEC_SET(spawn.m_vEndVel, 0.0f, 200.0f, 0.0f);
		AddEffect(spawn.Create());
	}

	// The server gives the size of the ball: the flags are the bits of a float.
	DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject);
	float fSize = *(float*)&dwFlags;
	m_fBallTime += fTime;
	if(fSize == 0.0f)
	{
		DeleteObjectRef(m_Ball);
		if(m_pLowPillar)
		{
			delete m_pLowPillar;
			m_pLowPillar = 0;
		}
		if(m_pHighPillar)
		{
			delete m_pHighPillar;
			m_pHighPillar = 0;
		}
		return;
	}

	if(!m_Ball.m_hObject)
	{
		ShakeCamera(&s_vCenter, 3.0f);
		ObjectCreate create(OT_MODEL);
		*create.m_pFlags = FLAG_VISIBLE;
		*create.m_pPos = s_vCenter;
		create.SetFilename("models/effects/uniball.abc");
		create.SetSkinName("");
		m_Ball.m_hObject = CreateObject(&create);
		m_fBallTime = 0.0f;
	}
	if(!m_pLowPillar)
	{
		m_pLowPillar = new FirePillar;
		m_pLowPillar->Create();
		Rotation rot;
		m_pLowPillar->SetSprite("sprites/effects/flamewall.spr");
		m_pLowPillar->SetTextureWidth(10.0f);
		m_pLowPillar->SetAlpha(1.0f, 1.0f);
		m_pLowPillar->SetPosRotation(&s_vCenter, &rot);
		SoundInfo sound;
		sound.Play3D("sounds/explosions/uexplosion.wav", &s_vCenter, 4, SOUNDRADIUS_LARGE, 0);
	}
	if(!m_pHighPillar)
	{
		m_pHighPillar = new FirePillar;
		m_pHighPillar->Create();
		Rotation rot;
		m_pHighPillar->SetSprite("sprites/effects/flamewall.spr");
		m_pHighPillar->SetTextureWidth(10.0f);
		m_pHighPillar->SetAlpha(0.7f, 1.0f);
		DVector vPos = s_vCenter;
		vPos.y += 100.0f;
		m_pHighPillar->SetPosRotation(&vPos, &rot);
	}

	if(m_Ball.m_hObject)
	{
		((ObjectHandle*)&m_Ball)->SetScale(fSize);
		float fAlpha = s_BallAlpha.Get(m_fBallTime);
		float fBlue = s_BallBlue.Get(m_fBallTime);
		float fGreen = s_BallGreen.Get(m_fBallTime);
		float fRed = s_BallRed.Get(m_fBallTime);
		g_pClientDE->SetObjectColor(m_Ball.m_hObject, fRed, fGreen, fBlue, fAlpha);
	}

	DVector vView;
	GetCameraStatePos(&vView);
	if(m_pLowPillar)
	{
		m_pLowPillar->SetRadii(fSize, fSize);
		m_pLowPillar->SetHeight(fSize * (1.0f / 3.0f) + 100.0f);
		m_pLowPillar->Draw(&vView);
	}
	if(m_pHighPillar)
	{
		m_pHighPillar->SetRadii(fSize * 0.75f, fSize * 0.95f);
		m_pHighPillar->SetHeight(fSize * 0.25f + 80.0f);
		m_pHighPillar->Draw(&vView);
	}
}


bool CenterFire::IsDone()
{
	return false;
}
