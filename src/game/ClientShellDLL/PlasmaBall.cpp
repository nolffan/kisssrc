// PlasmaBall.cpp -- see PlasmaBall.h
//
// cshell.dll 0x2004f020 to 0x2004f930.

#include <math.h>
#include "PlasmaBall.h"
#include "ClientShell.h"
#include "MotionMath.h"
#include "MoveMgr.h"
#include "ParticleSpawn.h"
#include "Random.h"

#define TURN_DIST		192.0f		// the object turns when the player is nearer

static PlasmaBallCreator	g_PlasmaBalls;
static SfxRegister			g_RegisterPlasmaBalls(SFX_PLASMABALL, &g_PlasmaBalls);


void PlasmaBallCreator::AddBall(ObjectRef &object, char *pSprite, DVector *pSpeed)
{
	if(!object.m_hObject)
		return;

	PlasmaBall *pBall = m_pPool->Alloc();
	if(pBall)
		pBall->Setup(object, pSprite, pSpeed);
}


void PlasmaBallCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	char *pSprite = g_pSpriteIndices->GetName(g_pClientDE->ReadFromMessageByte(hMessage));
	DVector vSpeed;
	g_pClientDE->ReadFromMessageVector(hMessage, &vSpeed);
	AddBall(object, pSprite, &vSpeed);
}


// Nothing calls it, but AddBallSparks does.
void PlasmaBallCreator::AddBallSpark(DVector *pPos, DVector *pDir)					// 0x2004f3f0
{
	SparkSpawn spawn;
	DRotation rot, rotNew;
	DVector vUp, vRight, vForward;

	spawn.m_fTime = Random(0.5f, 1.5f);
	VEC_COPY(spawn.m_vPos, *pPos);
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);
	RandomizeRotation(&rot, &rotNew, MATH_HALFPI);
	g_pClientDE->GetRotationVectors(&rotNew, &vUp, &vRight, &vForward);
	spawn.m_vDir = vForward;
	spawn.m_fSpeed = Random(100.0f, 250.0f);
	spawn.m_pSprite = "sprites/credits/lightning.spr";
	spawn.m_fLength = 2.0f;
	spawn.m_fHalfWidth = 4.0f;
	Particle *pParticle = spawn.Create(false);
	if(pParticle)
		AddEffect((Effect*)pParticle);
}


// Nothing calls it.
void PlasmaBallCreator::AddBallSparks(DVector *pPos)									// 0x2004f4f0
{
	for(int i=0; i < 16; i++)
	{
		DVector vPos, vDir;
		vPos.x = Random(0.0f, 32.0f) + pPos->x - 16.0f;
		vPos.y = pPos->y;
		vPos.z = Random(0.0f, 32.0f) + pPos->z - 16.0f;
		RandomDirection(&vDir);
		AddBallSpark(&vPos, &vDir);
	}
}


void PlasmaBall::Setup(ObjectRef &object, char *pSprite, DVector *pSpeed)
{
	DVector vPos, vUp, vRight;

	m_hObject = object.m_hObject;
	g_pClientDE->GetObjectPos(object.m_hObject, &vPos);
	VEC_COPY(m_vSpeed, *pSpeed);
	m_Sphere.Create(pSprite, &vPos, 32, 0.5f, 32.0f, 0.95f, 0);
	ROT_INIT(m_Rot);
	g_pClientDE->GetRotationVectors(&m_Rot, &vUp, &vRight, &m_vForward);
}


void PlasmaBall::Update(float fTime)
{
	DVector vPos;

	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	MoveMgr *pMove = g_pClientShell->GetMoveMgr();
	if(pMove->m_hObject)
	{
		DVector vPlayer, vDir;
		g_pClientDE->GetObjectPos(pMove->m_hObject, &vPlayer);
		VEC_SUB(vDir, vPlayer, vPos);
		float fDist = VEC_MAG(vDir);
		if(fDist < TURN_DIST)
		{
			DVector vNew;
			fDist = 1.0f / fDist;
			VEC_MULSCALAR(vDir, vDir, fDist);
			TurnDirection(&m_vForward, &vDir, MATH_PI, fTime, &vNew);
			VEC_COPY(m_vForward, vNew);
			DRotation rot;
			g_pClientDE->AlignRotation(&rot, &m_vForward, &g_vUp);
			g_pClientDE->SetObjectRotation(m_hObject, &rot);
		}
	}

	g_pClientDE->EulerRotateX(&m_Rot, fTime * m_vSpeed.x);
	g_pClientDE->EulerRotateY(&m_Rot, fTime * m_vSpeed.y);
	g_pClientDE->EulerRotateZ(&m_Rot, fTime * m_vSpeed.z);
	m_Sphere.Update(&vPos, &m_Rot, fTime);
}


bool PlasmaBall::IsDone()
{
	return false;
}


void PlasmaBall::Clear()
{
	m_Sphere.Clear();
}
