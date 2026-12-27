// TrainFire.cpp -- see TrainFire.h
//
// cshell.dll 0x20050a50 to 0x20052530.

#include <math.h>
#include "TrainFire.h"
#include "CameraStates.h"
#include "NodeSprite.h"
#include "ObjectCreate.h"
#include "ParticleSpawn.h"
#include "PolyStrip.h"
#include "Random.h"

static TrainFireCreator	g_TrainFires;
static SfxRegister		g_RegisterTrainFires(SFX_TRAIN, &g_TrainFires);

static char *s_pPipes[NUM_TRAINFLAMES] =				// 0x2010da04
{
	"#pipe1", "#pipe2", "#pipe3", "#pipe4",
	"#pipe1", "#pipe2", "#pipe3", "#pipe4",
	"#pipe1", "#pipe2", "#pipe3", "#pipe4",
	"#pipe1", "#pipe2", "#pipe3", "#pipe4"
};


TrainFireCreator::TrainFireCreator()
{
	m_pFirst = 0;
}


TrainFireCreator::~TrainFireCreator()
{
	DeleteAll();
}


void TrainFireCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!object.m_hObject)
		return;

	TrainFire *pTrain = new TrainFire;
	if(pTrain)
	{
		pTrain->m_pNext = m_pFirst;
		m_pFirst = pTrain;
		pTrain->Setup(object);
	}
}


void TrainFireCreator::Update(float fTime)
{
	for(TrainFire *pTrain = m_pFirst; pTrain; pTrain = pTrain->m_pNext)
		pTrain->Update(fTime);
}


void TrainFireCreator::OnObjectRemove(ObjectRef &object)
{
	TrainFire *pNext;
	for(TrainFire *pTrain = m_pFirst; pTrain; pTrain = pNext)
	{
		pNext = pTrain->m_pNext;
		if(pTrain->m_hObject == object.m_hObject)
			Remove(pTrain);
	}
}


TrainFire::TrainFire()
{
	m_pNext = 0;
	for(int i=0; i < NUM_TRAINFLAMES; i++)
		m_pFlames[i] = 0;
	m_hObject = 0;
}


TrainFire::~TrainFire()
{
	int i;
	for(i=0; i < NUM_TRAINFLAMES; i++)
	{
		if(m_pFlames[i])
		{
			delete m_pFlames[i];
			m_pFlames[i] = 0;
		}
	}
	for(i=0; i < 2; i++)
	{
		if(m_pEyes[i])
		{
			delete m_pEyes[i];
			m_pEyes[i] = 0;
		}
	}
}


void TrainFire::Setup(ObjectRef &object)
{
	int i;
	DRotation rot;
	DVector vPos, vUp, vRight, vBack;

	m_hObject = object.m_hObject;
	for(i=0; i < NUM_TRAINFLAMES; i++)
		m_pFlames[i] = new FlameTail;

	g_pClientDE->GetObjectRotation(m_hObject, &rot);
	g_pClientDE->GetRotationVectors(&rot, &vUp, &vRight, &vBack);
	VEC_MULSCALAR(vBack, vBack, -1.0f);
	for(i=0; i < NUM_TRAINFLAMES; i++)
	{
		g_pClientDE->GetModelNodeTransform(m_hObject, s_pPipes[i], &vPos, &rot);
		m_pFlames[i]->Setup(&vPos, &vBack, 128.0f, 96.0f, 16.0f,
			Random(MATH_CIRCLE, MATH_CIRCLE * 2.0f), Random(0.0f, MATH_CIRCLE), Random(MATH_PI * 3.0f, MATH_PI * 6.0f));
		if(i < NUM_TRAINPIPES)
			m_PipeTrackers[i].Init(&vPos, 16.0f, 0.25f);
	}

	g_pClientDE->GetModelNodeTransform(m_hObject, "#stack", &vPos, &rot);
	m_StackTracker.Init(&vPos, 16.0f, 0.1f);
	m_Velocity.Init(&vPos);

	m_pEyes[0] = new NodeSprite;
	if(m_pEyes[0])
	{
		m_pEyes[0]->Setup(object.m_hObject, SFX_NODESPRITETIME-1, g_pNodeIndices->FindFile("#leye"), g_pSpriteIndices->FindFile("sprites/flares/EyeFlare.spr"), 0.0f, 0.0f);
		g_pClientDE->SetObjectColor(m_pEyes[0]->m_hObject, 1.0f, 1.0f, 1.0f, 0.0f);
		m_pEyes[0]->m_fEndTime = 0.0f;
		m_pEyes[0]->SetFadeInTime(0.25f);
		m_pEyes[0]->SetAlpha(0.75f);
		g_pClientDE->SetObjectFlags(m_pEyes[0]->m_hObject, g_pClientDE->GetObjectFlags(m_pEyes[0]->m_hObject) & ~0x80);
	}
	m_pEyes[1] = new NodeSprite;
	if(m_pEyes[1])
	{
		m_pEyes[1]->Setup(object.m_hObject, SFX_NODESPRITETIME-1, g_pNodeIndices->FindFile("#reye"), g_pSpriteIndices->FindFile("sprites/flares/EyeFlare.spr"), 0.0f, 0.0f);
		g_pClientDE->SetObjectColor(m_pEyes[1]->m_hObject, 1.0f, 1.0f, 1.0f, 0.0f);
		m_pEyes[1]->m_fEndTime = 0.0f;
		m_pEyes[1]->SetFadeInTime(0.25f);
		m_pEyes[1]->SetAlpha(0.75f);
		g_pClientDE->SetObjectFlags(m_pEyes[1]->m_hObject, g_pClientDE->GetObjectFlags(m_pEyes[1]->m_hObject) & ~0x80);
	}
}


void TrainFire::Update(float fTime)
{
	int i;
	DRotation rot;
	DVector vPos, vVel, vUp, vRight, vBack;
	float fLeft, fFraction;

	g_pClientDE->GetObjectRotation(m_hObject, &rot);
	g_pClientDE->GetRotationVectors(&rot, &vUp, &vRight, &vBack);
	VEC_MULSCALAR(vBack, vBack, -1.0f);
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	m_Velocity.Update(&vPos, fTime);
	m_Velocity.GetVelocity(&vVel);

	g_pClientDE->GetModelNodeTransform(m_hObject, "#stack", &vPos, &rot);
	m_StackTracker.Move(&vPos, fTime);
	while(m_StackTracker.GetNext(&vPos, &fLeft, &fFraction) == true)
		AddStackFire(&vPos, &vVel);

	float fSpeed = -(VEC_MAG(vVel) * 0.5f);
	VEC_MULSCALAR(vVel, vBack, fSpeed);
	for(i=0; i < NUM_TRAINFLAMES; i++)
	{
		DVector vPipe, vOffset;
		DRotation rotPipe;
		g_pClientDE->GetModelNodeTransform(m_hObject, s_pPipes[i], &vPipe, &rotPipe);
		if(i < NUM_TRAINPIPES)
		{
			m_PipeTrackers[i].Move(&vPipe, fTime);
			while(m_PipeTrackers[i].GetNext(&vPipe, &fLeft, &fFraction) == true)
				AddPipeSmoke(&vPipe, &vVel);
		}
		VEC_MULSCALAR(vOffset, vBack, -16.0f);
		VEC_ADD(vPipe, vPipe, vOffset);
		m_pFlames[i]->Update(&vPipe, &vBack, fTime);
	}

	for(i=0; i < 2; i++)
	{
		if(m_pEyes[i])
			m_pEyes[i]->Update(fTime);
	}
}


void TrainFire::AddPipeSmoke(DVector *pPos, DVector *pVel)
{
	MistSpawn spawn;

	spawn.m_pSprite = "sprites/particles/pipefire.spr";
	spawn.m_fTime = 0.1f;
	spawn.m_vPos = *pPos;
	spawn.m_fAlpha = 0.75f;
	spawn.m_vVel = *pVel;
	VEC_MULSCALAR(spawn.m_vAccel, *pVel, -0.05f);
	spawn.m_vAccel.y += 40.0f;
	spawn.m_dwFlags |= FLAG_SPRITECHROMAKEY;
	spawn.m_fEndAlpha = 0.0f;
	VEC_SET(spawn.m_vScale, 0.25f, 0.25f, 0.25f);
	VEC_SET(spawn.m_vEndScale, 0.5f, 0.5f, 0.5f);
	Particle *pParticle = spawn.Create(0);
	if(pParticle)
		AddEffect((Effect*)pParticle);
}


void TrainFire::AddStackFire(DVector *pPos, DVector *pVel)
{
	MistSpawn spawn;

	spawn.m_vPos = *pPos;
	spawn.m_vVel = *pVel;
	spawn.m_vVel.y = Random(15.0f, 30.0f);
	VEC_MULSCALAR(spawn.m_vAccel, *pVel, -0.05f);
	spawn.m_vAccel.y += 40.0f;
	spawn.m_pSprite = "sprites/effects/Stackfire.spr";
	spawn.m_fTime = 1.0f;
	spawn.m_fAlpha = 0.9f;
	spawn.m_fEndAlpha = 0.0f;
	VEC_SET(spawn.m_vScale, 0.25f, 0.25f, 0.25f);
	VEC_SET(spawn.m_vEndScale, 0.75f, 0.75f, 0.75f);
	Particle *pParticle = spawn.Create(0);
	if(pParticle)
		AddEffect((Effect*)pParticle);
}


FlameTail::~FlameTail()
{
	if(m_hObject)
	{
		g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
	}
}


#define FLAME_ALPHA		0.55f

// The texture has the flame on a diagonal line.
#define STEP_FLAME_UV() \
{ \
	if(i == 0) \
	{ \
		u2 -= 1.0f/32.0f; \
		v2 -= 0.125f; \
	} \
	else \
	{ \
		u2 -= 1.0f/16.0f; \
		v2 -= 0.25f; \
	} \
	u1 += 1.0f/16.0f; \
	v1 -= 0.25f; \
}

void FlameTail::AddLines(float fTime)
{
	int i;
	StripQuad quad;
	float u1 = 0.0f, v1 = 1.0f;
	float u2 = 1.0f, v2 = 1.0f;

	quad.m_dwFlags = 3;
	for(i=0; i < 4; i++)
		quad.m_Corners[i].SetColor(1.0f, 1.0f, 1.0f, FLAME_ALPHA);
	m_Lines.Clear();
	for(i=0; i < NUM_FLAMEPOINTS-1; i++)
	{
		quad.m_Corners[0].m_vPos = m_vLeft[i];
		quad.m_Corners[1].m_vPos = m_vRight[i];
		VEC_SET(quad.m_Corners[0].m_vUV, u1, v1, 0.0f);
		VEC_SET(quad.m_Corners[1].m_vUV, u2, v2, 0.0f);
		STEP_FLAME_UV();
		quad.m_Corners[2].m_vPos = m_vLeft[i+1];
		quad.m_Corners[3].m_vPos = m_vRight[i+1];
		VEC_SET(quad.m_Corners[2].m_vUV, u1, v1, 0.0f);
		VEC_SET(quad.m_Corners[3].m_vUV, u2, v2, 0.0f);
		m_Lines.Add(g_pClientDE->AddLine(m_hObject, (DELine*)&quad));
	}
}


void FlameTail::SetLines(float fWave)
{
	int i;
	StripQuad quad;
	float u1 = 0.0f, v1 = 1.0f;
	float u2 = 1.0f, v2 = 1.0f;
	DVector vOffset;

	quad.m_dwFlags = 1;
	for(i=0; i < 4; i++)
		quad.m_Corners[i].SetColor(1.0f, 1.0f, 1.0f, FLAME_ALPHA);
	float fSize = m_fHalfWidth * 0.5f;
	float fDist = (float)sin(fWave) * fSize;
	for(i=0; i < NUM_FLAMEPOINTS-1; i++)
	{
		VEC_MULSCALAR(vOffset, m_vSide, fDist);
		VEC_ADD(quad.m_Corners[0].m_vPos, vOffset, m_vLeft[i]);
		VEC_ADD(quad.m_Corners[1].m_vPos, vOffset, m_vRight[i]);
		VEC_SET(quad.m_Corners[0].m_vUV, u1, v1, 0.0f);
		VEC_SET(quad.m_Corners[1].m_vUV, u2, v2, 0.0f);
		STEP_FLAME_UV();
		fDist = (float)sin((float)(i+1) * (MATH_PI/3.0f) + fWave) * fSize;
		VEC_MULSCALAR(vOffset, m_vSide, fDist);
		VEC_ADD(quad.m_Corners[2].m_vPos, vOffset, m_vLeft[i+1]);
		VEC_ADD(quad.m_Corners[3].m_vPos, vOffset, m_vRight[i+1]);
		VEC_SET(quad.m_Corners[2].m_vUV, u1, v1, 0.0f);
		VEC_SET(quad.m_Corners[3].m_vUV, u2, v2, 0.0f);
		HDELINE hLine = m_Lines.Get(i);
		if(hLine)
			g_pClientDE->SetLineInfo(hLine, (DELine*)&quad);
	}
}


void FlameTail::SetPoints(DVector *pPos, DVector *pDir, float fLength)
{
	int i;
	DVector vView, vLeft, vRight, vEnd, vLeftDir, vRightDir;
	float fMag;

	GetCameraStatePos(&vView);
	VEC_SUB(vView, vView, *pPos);
	m_vSide.x = vView.z * pDir->y - vView.y * pDir->z;
	m_vSide.y = vView.x * pDir->z - vView.z * pDir->x;
	m_vSide.z = vView.y * pDir->x - vView.x * pDir->y;
	fMag = 1.0f / VEC_MAG(m_vSide);
	VEC_MULSCALAR(m_vSide, m_vSide, fMag);

	float fHalf = -1.0f * m_fHalfWidth;
	VEC_MULSCALAR(vLeft, m_vSide, fHalf);
	VEC_ADD(vLeft, vLeft, *pPos);
	VEC_MULSCALAR(vRight, m_vSide, m_fHalfWidth);
	VEC_ADD(vRight, vRight, *pPos);
	VEC_MULSCALAR(vEnd, *pDir, fLength);
	VEC_ADD(vEnd, vEnd, *pPos);
	VEC_SUB(vLeftDir, vEnd, vLeft);
	fMag = 1.0f / VEC_MAG(vLeftDir);
	VEC_MULSCALAR(vLeftDir, vLeftDir, fMag);
	VEC_SUB(vRightDir, vEnd, vRight);
	fMag = 1.0f / VEC_MAG(vRightDir);
	VEC_MULSCALAR(vRightDir, vRightDir, fMag);

	LineStepper stepper;
	stepper.Setup(&vLeft, &vLeftDir, NUM_FLAMEPOINTS-1, fLength, 0.0f, false);
	for(i=0; i < NUM_FLAMEPOINTS; i++)
		stepper.GetNext(&m_vLeft[i]);
	stepper.Setup(&vRight, &vRightDir, NUM_FLAMEPOINTS-1, fLength, 0.0f, true);
	for(i=0; i < NUM_FLAMEPOINTS; i++)
		stepper.GetNext(&m_vRight[i]);
}


void FlameTail::Create(DVector *pPos, DVector *pDir, float fLength)
{
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_LINESYSTEM;
	create.SetSkinName("sprites/beams/trainflame.spr");
	*create.m_pFlags = 0x13;
	m_hObject = CreateObject(&create);
	SetPoints(pPos, pDir, fLength);
	AddLines(0.0f);
}


void FlameTail::Setup(DVector *pPos, DVector *pDir, float fMaxLength, float fMinLength, float fHalfWidth, float fWaveSpeed, float fPhase, float fLengthSpeed)
{
	m_fMaxLength = fMaxLength;
	m_fMinLength = fMinLength;
	m_fHalfWidth = fHalfWidth;
	m_fWaveSpeed = fWaveSpeed;
	m_fWave = fPhase;
	m_fPhase = fPhase;
	m_fLengthSpeed = fLengthSpeed;
	Create(pPos, pDir, fMaxLength);
}


// RETAIL BUG: nothing uses the results of floor, thus the angles grow without a limit.
void FlameTail::Update(DVector *pPos, DVector *pDir, float fTime)
{
	m_fWave += fTime * m_fWaveSpeed;
	floor(m_fWave * (1.0f / MATH_CIRCLE));
	g_pClientDE->SetObjectPos(m_hObject, pPos);
	m_fPhase += fTime * m_fLengthSpeed;
	floor(m_fPhase * (1.0f / MATH_CIRCLE));
	SetPoints(pPos, pDir, (float)sin(m_fPhase) * (m_fMaxLength - m_fMinLength) + m_fMinLength);
	SetLines(m_fWave);
}


LineStepper::LineStepper()
{
}


void LineStepper::Clear()
{
	m_nSteps = 0;
	m_nStep = 0;
	m_bHalf = false;
}


void LineStepper::Setup(DVector *pStart, DVector *pDir, int nSteps, float fLength, float fUnused, bool bHalf)
{
	m_nSteps = nSteps;
	float fStep = fLength / (float)nSteps;
	m_nStep = 0;
	m_bHalf = bHalf;
	VEC_COPY(m_vStart, *pStart);
	float fHalfStep = fStep * 0.5f;
	VEC_MULSCALAR(m_vStep, *pDir, fStep);
	VEC_MULSCALAR(m_vHalfStep, *pDir, fHalfStep);
}


void LineStepper::GetNext(DVector *pPos)
{
	DVector vStep;

	if(m_nStep > m_nSteps)
	{
		VEC_INIT(*pPos);
		return;
	}
	if(m_nStep == 0)
	{
		VEC_COPY(*pPos, m_vStart);
		m_nStep++;
		return;
	}
	if(!m_bHalf)
	{
		VEC_MULSCALAR(vStep, m_vStep, (float)m_nStep);
		VEC_ADD(*pPos, vStep, m_vStart);
		if(m_nStep == m_nSteps)
		{
			VEC_ADD(*pPos, m_vHalfStep, *pPos);
		}
	}
	else
	{
		VEC_COPY(*pPos, m_vStart);
		if(m_nStep >= 1)
		{
			VEC_ADD(*pPos, m_vHalfStep, *pPos);
		}
		if(m_nStep == 1)
		{
			m_nStep++;
			return;
		}
		VEC_MULSCALAR(vStep, m_vStep, (float)(m_nStep-1));
		VEC_ADD(*pPos, vStep, *pPos);
	}
	m_nStep++;
}
