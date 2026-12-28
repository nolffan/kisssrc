// PowerUp.cpp -- see PowerUp.h
//
// cshell.dll 0x2005c080 to 0x2005e190.

#include <math.h>
#include "PowerUp.h"
#include "CameraStates.h"
#include "CameraSway.h"
#include "ClientShell.h"
#include "MotionMath.h"
#include "NetClient.h"
#include "Random.h"
#include "Rotation.h"
#include "TrigTable.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/frametime.h"
#endif

// The sprites of a character.
struct PowerUpSprites
{
	char			*m_pBeam;
	char			*m_pFlare;
	char			*m_pBlast;
	char			*m_pFlash;
};

static PowerUpSprites s_Sprites[4] =								// 0x2010de58
{
	{"sprites/powerup/starbearer_beam.spr", "sprites/powerup/starbearer_flare.spr", "sprites/powerup/starbearer_blast.spr", "sprites/powerup/starbearer_flash.spr"},
	{"sprites/powerup/beastking_beam.spr", "sprites/powerup/beastking_flare.spr", "sprites/powerup/beastking_blast.spr", "sprites/powerup/beastking_flash.spr"},
	{"sprites/powerup/celestial_beam.spr", "sprites/powerup/celestial_flare.spr", "sprites/powerup/celestial_blast.spr", "sprites/powerup/celestial_flash.spr"},
	{"sprites/powerup/demon_beam.spr", "sprites/powerup/demon_flare.spr", "sprites/powerup/demon_blast.spr", "sprites/powerup/demon_flash.spr"}
};

static PowerUpCreator	g_PowerUp;									// 0x2019ead0
static SfxRegister		g_RegisterPowerUp(SFX_POWERUP, &g_PowerUp);


void StartPowerUp(HLOCALOBJ hObject, DVector *pPos)
{
	g_PowerUp.PowerUpCreator::Start(hObject, pPos);
}


void PowerUpCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	if(!m_PowerUp.m_bActive)
		m_PowerUp.Start(object.m_hObject, &g_vZero, 7.0f);
}


void PowerUpCreator::Start(HLOCALOBJ hObject, DVector *pPos)
{
	if(!m_PowerUp.m_bActive)
		m_PowerUp.Start(hObject, pPos, 7.0f);
}


void PowerUpCreator::Update(float fTime)
{
	if(m_PowerUp.m_bActive == true)
		m_PowerUp.Update(fTime);
}


void PowerUpCreator::OnObjectRemove(ObjectRef &object)
{
	if(object.m_hObject == m_PowerUp.m_hObject)
		m_PowerUp.Clear();
}


void PowerUpCreator::Clear()
{
	m_PowerUp.Stop();
}


PowerUp::PowerUp()
{
	m_pRays = new ActivePool<OrbitTrail>(16);
	m_pSparkles = new ActivePool<SparkleSprite>(64);
	m_pBeams = new ActivePool<OrbitTrail>(16);
	m_bActive = false;
	m_hObject = 0;
}


PowerUp::~PowerUp()
{
	if(m_pRays)
	{
		delete m_pRays;
		m_pRays = 0;
	}
	if(m_pSparkles)
	{
		delete m_pSparkles;
		m_pSparkles = 0;
	}
	if(m_pBeams)
	{
		delete m_pBeams;
		m_pBeams = 0;
	}
}


void PowerUp::Start(HLOCALOBJ hObject, DVector *pPos, float fTime)
{
	m_hObject = hObject;
	VEC_COPY(m_vPos, *pPos);
	m_bActive = true;
	m_fTime = fTime;
	m_fAge = 0.0f;
	m_fNextRay = Random(0.0f, 0.25f);
	m_fNextBeam = 4.0f;
	m_bSphere = false;
	m_fSphereTime = 6.5f;
	VEC_SET(m_vAccel, 0.0f, 0.0f, 0.0f);
	m_fSparkleTime = 0.0f;
	if(m_hObject)
	{
		HMODELANIM hAnim = g_pClientDE->GetAnimIndex(m_hObject, "Powerup");
		g_pClientDE->SetModelLooping(m_hObject, DFALSE);
		g_pClientDE->SetModelAnimation(m_hObject, hAnim);
	}
}


#define POWERUP_STEP		0.016f

inline void PowerUp_UpdateRays(PowerUp *pPowerUp, float fTime)
{
	OrbitTrail *pNext;
	for(OrbitTrail *pRay = pPowerUp->m_pRays->m_pActive; pRay; pRay = pNext)
	{
		pNext = (OrbitTrail*)pRay->m_pNextActive;
		pRay->Update(fTime);
#ifdef KISSSRC_MODERN
		if(Random(0.0f, 1.0f) < ModernChance(0.1f, fTime) && pPowerUp->m_fAge - pPowerUp->m_fSparkleTime > 0.05f && pPowerUp->m_vAccel.y == 0.0f)
#else
		if(RandomInt(0, 99) < 10 && pPowerUp->m_fAge - pPowerUp->m_fSparkleTime > 0.05f && pPowerUp->m_vAccel.y == 0.0f)
#endif
		{
			DVector vPos;
			pRay->GetPos(&vPos);
			pPowerUp->AddSparkle(&vPos);
			pPowerUp->m_fSparkleTime = pPowerUp->m_fAge;
		}
		if(pRay->IsDone() == true)
		{
			pRay->Clear();
			pPowerUp->m_pRays->Free(pRay);
		}
	}
}

inline void PowerUp_UpdateBeams(PowerUp *pPowerUp, float fTime)
{
	OrbitTrail *pNext;
	for(OrbitTrail *pBeam = pPowerUp->m_pBeams->m_pActive; pBeam; pBeam = pNext)
	{
		pNext = (OrbitTrail*)pBeam->m_pNextActive;
		pBeam->Update(fTime);
		if(pBeam->IsDone() == true)
		{
			pBeam->Clear();
			pPowerUp->m_pBeams->Free(pBeam);
		}
	}
}

void PowerUp::Update(float fTime)
{
	if(!m_bActive)
		return;

	m_fAge += fTime;
	if(m_hObject)
		g_pClientDE->GetObjectPos(m_hObject, &m_vPos);
	if(m_fAge <= m_fTime)
	{
		if(m_fAge >= m_fNextRay && m_fAge < 4.0f)
		{
			AddRay();
			m_fNextRay = Random(0.25f, 0.5f) + m_fAge;
		}
		if(m_fAge >= m_fNextBeam && m_fAge < 8.0f)
		{
			AddBeam();
			m_fNextBeam = Random(0.3f, 0.6f) + m_fAge;
		}
	}
	else if(m_pRays->m_nActive == 0 && m_Sphere.IsDone() && m_pSparkles->m_nActive == 0 && m_pBeams->m_nActive == 0)
	{
		Clear();
		return;
	}

	if(fTime > POWERUP_STEP)
	{
		int nSteps = (int)floor(fTime * (1.0f / POWERUP_STEP));
		float fLeft = fTime - nSteps * POWERUP_STEP;
		for(int i=0; i < nSteps; i++)
		{
			PowerUp_UpdateRays(this, POWERUP_STEP);
			PowerUp_UpdateBeams(this, POWERUP_STEP);
		}
		UpdateRays(fLeft);
		UpdateBeams(fLeft);
	}
	else
	{
		PowerUp_UpdateRays(this, fTime);
		PowerUp_UpdateBeams(this, fTime);
	}
	UpdateSparkles(fTime);
	UpdateSphere(fTime);
}


void PowerUp::UpdateSphere(float fTime)
{
	DVector vPos;

	if(m_bSphere == true)
	{
		PlasmaSphere *pSphere = &m_Sphere;
		if(pSphere->IsDone())
		{
			pSphere->Clear();
			return;
		}
		pSphere->SetAlpha(g_TrigTable.m_pSines[(int)((pSphere->GetFraction() + 1.0f) * g_TrigTable.m_nQuarter)]);
		m_Sphere.m_fScale = g_TrigTable.m_pSines[(int)(pSphere->GetFraction() * g_TrigTable.m_nQuarter)] * 5.0f;
		DRotation *pRot = &m_Rot;
		g_pClientDE->EulerRotateX(pRot, fTime * m_vTurnSpeed.x);
		g_pClientDE->EulerRotateY(pRot, fTime * m_vTurnSpeed.y);
		g_pClientDE->EulerRotateZ(pRot, fTime * m_vTurnSpeed.z);
		vPos.x = m_vPos.x;
		vPos.y = m_vPos.y + 16.0f;
		vPos.z = m_vPos.z;
		pSphere->Update(&vPos, pRot, fTime);
	}
	else if(!m_bSphere && m_fAge >= m_fSphereTime)
	{
		m_bSphere = true;
		ROT_INIT(m_Rot);
		m_vTurnSpeed.x = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		m_vTurnSpeed.y = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		m_vTurnSpeed.z = Random(0.0f, MATH_CIRCLE * 2.0f) - MATH_CIRCLE;
		vPos.x = m_vPos.x;
		vPos.y = m_vPos.y + 16.0f;
		vPos.z = m_vPos.z;
		PlasmaSphere *pSphere = &m_Sphere;
		pSphere->Create(s_Sprites[g_NetClient.m_nCharacter].m_pFlash, &vPos, 20, 1.0f, 32.0f, 0.95f, 0);
		DVector vColor(1.0f, 1.0f, 1.0f);
		g_pClientShell->m_pCameraSway->AddFlash(vColor, 0.5f);

		// The sparkles go away from the center.
		VEC_SET(m_vAccel, 0.0f, -1200.0f, 0.0f);
		DVector vCenter;
		VEC_COPY(vCenter, m_vPos);
		SparkleSprite *pNext;
		for(SparkleSprite *pSprite = m_pSparkles->m_pActive; pSprite; pSprite = pNext)
		{
			DVector vVel;
			pNext = (SparkleSprite*)pSprite->m_pNextActive;
			g_pClientDE->GetObjectPos(pSprite->m_Object.m_hObject, &vPos);
			VEC_SUB(vVel, vPos, vCenter);
			float fScale = 1.0f / VEC_MAG(vVel);
			VEC_MULSCALAR(vVel, vVel, fScale);
			vVel.x *= Random(100.0f, 250.0f);
			vVel.y *= Random(100.0f, 250.0f);
			vVel.z *= Random(100.0f, 250.0f);
			vVel.y += 100.0f;
			g_pPhysicsLT->SetVelocity(pSprite->m_Object.m_hObject, &vVel);
			VEC_COPY(*(DVector*)&pSprite->m_Unknown24, m_vAccel);
		}
	}
}


void PowerUp::UpdateRays(float fTime)
{
	PowerUp_UpdateRays(this, fTime);
}


void PowerUp::UpdateSparkles(float fTime)
{
	SparkleSprite *pNext;
	for(SparkleSprite *pSprite = m_pSparkles->m_pActive; pSprite; pSprite = pNext)
	{
		pNext = (SparkleSprite*)pSprite->m_pNextActive;
		pSprite->UpdateEffect(fTime);
		if(pSprite->IsDone() == true)
			m_pSparkles->Free(pSprite);
	}
}


void PowerUp::UpdateBeams(float fTime)
{
	PowerUp_UpdateBeams(this, fTime);
}


void PowerUp::Clear()
{
	if(m_hObject)
	{
		HMODELANIM hAnim = g_pClientDE->GetAnimIndex(m_hObject, "stand");
		g_pClientDE->SetModelAnimation(m_hObject, hAnim);
		g_pClientDE->SetModelLooping(m_hObject, DTRUE);
	}
	m_bActive = false;
	m_hObject = 0;
	if(m_pRays)
		m_pRays->FreeAll();
	if(m_pBeams)
		m_pBeams->FreeAll();
	if(m_pSparkles)
		m_pSparkles->FreeAll();
	m_Sphere.Clear();
}


void PowerUp::Stop()
{
	Clear();
}


void PowerUp::AddRay()
{
	OrbitTrail *pRay = m_pRays->Alloc();
	if(!pRay)
		return;

	DVector vDir(0.0f, 1.0f, 0.0f);
	DVector vDims, vMax, vOffset;
	g_pPhysicsLT->GetObjectDims(m_hObject, &vDims, &vMax);
	VEC_SET(vOffset, 0.0f, Random(vDims.y, 0.0f), 0.0f);
	pRay->Setup(m_hObject, s_Sprites[g_NetClient.m_nCharacter].m_pBeam, &g_vZero, &vOffset, &vDir,
		24.0f, 4.0f, 0.0f, 16.0f, 0.0f,
		Random(0.0f, MATH_CIRCLE), MATH_CIRCLE, MATH_PI, 4.0f,
		0.0f, 1.0f, 3.0f, 1.0f, 0.75f, 5.0f, 128.0f, 4.0f);
}


void PowerUp::AddBeam()
{
	OrbitTrail *pBeam = m_pBeams->Alloc();
	if(!pBeam)
		return;

	DVector vDir(0.0f, 1.0f, 0.0f);
	DVector vDims, vMax, vOffset;
	g_pPhysicsLT->GetObjectDims(m_hObject, &vDims, &vMax);
	VEC_SET(vOffset, 0.0f, vDims.y, 0.0f);
	pBeam->Setup(m_hObject, "sprites/beams/ghostbeam.spr", &g_vZero, &vOffset, &vDir,
		24.0f, 0.0f, 0.0f, 256.0f, -64.0f,
		Random(0.0f, MATH_CIRCLE), MATH_CIRCLE * 2.0f, 0.0f, 1.0f,
		0.0f, 0.25f, 0.75f, 0.25f, 0.95f, 5.0f, 128.0f, 16.0f);
}


inline void SparkleSprite::SetSparkle(float fScale, float fSpeedX, float fSpeedY, float fRange)
{
	m_fScale = fScale;
	m_nSpeedX = (int)(g_TrigTable.m_nHalf * (1.0f / MATH_PI) * fSpeedX);
	m_nSpeedY = (int)(g_TrigTable.m_nHalf * (1.0f / MATH_PI) * fSpeedY);
	m_fRangeX = fRange;
	m_fRangeY = fRange;
}


void PowerUp::AddSparkle(DVector *pPos)
{
	char *pName;

	SparkleSprite *pSprite = m_pSparkles->Alloc();
	if(!pSprite)
		return;

	if(RandomInt(0, 99) < 50)
		pName = s_Sprites[g_NetClient.m_nCharacter].m_pFlare;
	else
		pName = s_Sprites[g_NetClient.m_nCharacter].m_pBlast;
	pSprite->Setup(pName, pPos, 3.0f, 0.9f, 0.0f, 0.1f, 2.75f, 0.25f, Random(0.05f, 0.1f), 0.5f, true);
	VEC_COPY(*(DVector*)&pSprite->m_Unknown24, m_vAccel);
	float fScale = Random(0.05f, 0.15f);
	float fSpeedY = Random(MATH_PI, MATH_PI * 4.0f);
	float fSpeedX = Random(MATH_PI, MATH_PI * 4.0f);
	pSprite->SetSparkle(fScale, fSpeedX, fSpeedY, fScale * 0.25f);
}


GrowingPillar::GrowingPillar()
{
	m_fTopRadius = 0.0f;
	m_fTopRadiusChange = 128.0f;
	m_fBottomRadius = 0.0f;
	m_fBottomRadiusChange = 128.0f;
	m_fTopAlpha = 1.0f;
	m_fTopAlphaChange = 1.0f;
	m_fBottomAlpha = 1.0f;
	m_fBottomAlphaChange = 1.0f;
	m_fStartHeight = 0.1f;
	m_fHeightChange = 1.0f;
	m_fTime = 1.0f;
	m_fAge = 0.0f;
}


GrowingPillar::~GrowingPillar()
{
	Clear();
}


void GrowingPillar::Setup(char *pSprite, DVector *pPos, DVector *pEndPos, DVector *pDir, float fTextureWidth,
	float fTopAlpha, float fEndTopAlpha, float fBottomAlpha, float fEndBottomAlpha,
	float fHeight, float fEndHeight, float fTopRadius, float fEndTopRadius,
	float fBottomRadius, float fEndBottomRadius, float fTime)
{
	DRotation rot;

	m_fTopRadius = fTopRadius;
	m_fTopRadiusChange = fEndTopRadius - fTopRadius;
	m_fBottomRadius = fBottomRadius;
	m_fBottomRadiusChange = fEndBottomRadius - fBottomRadius;
	m_fTopAlpha = fTopAlpha;
	m_fTopAlphaChange = fEndTopAlpha - fTopAlpha;
	m_fBottomAlpha = fBottomAlpha;
	m_fBottomAlphaChange = fEndBottomAlpha - fBottomAlpha;
	m_fStartHeight = fHeight;
	m_fHeightChange = fEndHeight - fHeight;
	VEC_COPY(m_vStartPos, *pPos);
	VEC_SUB(m_vMove, *pEndPos, *pPos);
	m_fTime = fTime;
	m_fAge = 0.0f;
	m_Pillar.SetSprite(pSprite);
	m_Pillar.SetTextureWidth(fTextureWidth);
	m_Pillar.SetAlpha(fTopAlpha, fBottomAlpha);
	m_Pillar.SetHeight(fHeight);
	m_Pillar.SetRadii(fTopRadius, fBottomRadius);
	g_pClientDE->AlignRotation(&rot, pDir, &g_vUp);
	m_Pillar.SetPosRotation(pPos, &rot);
	m_Pillar.Create();
}


void GrowingPillar::Clear()
{
	m_Pillar.Remove();
}


void GrowingPillar::Update(float fTime)
{
	DVector vPos, vCamera;

	m_fAge += fTime;
	float fPart = m_fAge / m_fTime;
	m_Pillar.SetAlpha(m_fTopAlphaChange * fPart + m_fTopAlpha, m_fBottomAlphaChange * fPart + m_fBottomAlpha);
	m_Pillar.SetHeight(m_fHeightChange * fPart + m_fStartHeight);
	m_Pillar.SetRadii(m_fTopRadiusChange * fPart + m_fTopRadius, m_fBottomRadiusChange * fPart + m_fBottomRadius);
	VEC_MULSCALAR(vPos, m_vMove, fPart);
	VEC_ADD(vPos, vPos, m_vStartPos);
	m_Pillar.SetPos(&vPos);
	GetCameraStatePos(&vCamera);
	m_Pillar.Draw(&vCamera);
}


bool GrowingPillar::IsDone()
{
	if(m_fAge >= m_fTime)
		return true;
	return false;
}


void SparkleSprite::UpdateEffect(float fTime)
{
	DVector vScale;

	FlyingSprite::UpdateEffect(fTime);
	vScale.z = 1.0f;
	m_fAngleX += m_nSpeedX * fTime;
	if(m_fAngleX >= g_TrigTable.m_nSize)
		m_fAngleX -= g_TrigTable.m_nSize;
	vScale.x = g_TrigTable.m_pSines[(int)m_fAngleX] * m_fRangeX + m_fScale;
	m_fAngleY += m_nSpeedY * fTime;
	if(m_fAngleY >= g_TrigTable.m_nSize)
		m_fAngleY -= g_TrigTable.m_nSize;
	vScale.y = g_TrigTable.m_pSines[(int)m_fAngleY] * m_fRangeY + m_fScale;
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);
}
