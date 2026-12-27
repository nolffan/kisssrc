// ParticleSpawn.cpp -- the usual particles.
//
// cshell.dll 0x2006c3a0 to 0x2006d680. The names are ours.

#include <stdlib.h>
#include "ParticleSpawn.h"
#include "Canvas.h"
#include "ClientUtil.h"
#include "Particle.h"
#include "Random.h"
#include "SfxMgr.h"
#include "SpriteControl.h"
#include "StrCopy.h"


BlendSpawn::BlendSpawn()
{
	m_Filename[0] = 0;
	m_bUnknown12c = true;
	VEC_SET(m_vScale, 1.0f, 1.0f, 1.0f);
	VEC_SET(m_vEndScale, 1.0f, 1.0f, 1.0f);
	m_dwFlags = FLAG_VISIBLE;
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
}


Particle* BlendSpawn::Create()
{
	BlendMotionInfo motion;
	motion.m_fTime = m_Unknown24;
	motion.m_vPos = m_vPos;
	motion.m_vEndVel = m_vEndVel;
	motion.m_vVel = m_vVel;
	Motion *pMotion = CreateBlendMotion(&motion);

	FadeVisualInfo visual;
	visual.m_dwFlags = m_dwFlags;
	visual.m_vScale = m_vScale;
	visual.m_bLoop = false;
	visual.m_vEndScale = m_vEndScale;
	visual.m_bRandomFrame = false;
	memcpy(visual.m_Filename, m_Filename, sizeof(m_Filename));
	visual.m_vPos = m_vPos;
	visual.m_fAlpha = m_fAlpha;
	visual.m_fEndAlpha = m_fEndAlpha;
	Visual *pVisual = CreateFadeVisual(&visual);
	return CreateParticle(pMotion, pVisual, 0);
}


MistSpawn::MistSpawn()
{
	VEC_INIT(m_vPos);
	VEC_INIT(m_vVel);
	VEC_SET(m_vAccel, 0.0f, -60.0f, 0.0f);
	VEC_SET(m_vScale, 0.3f, 0.3f, 0.3f);
	VEC_SET(m_vEndScale, 0.4f, 0.4f, 0.4f);
	m_fTime = 1.0f;
	m_fAlpha = 1.0f;
	m_fEndAlpha = 0.0f;
	m_fAngle = 0.0f;
	m_fSpin = 0.0f;
	m_dwFlags = 0;
	m_pSprite = "sprites/particles/bloodmist.spr";
}


Particle* MistSpawn::Create(Canvas *pCanvas)
{
	CanvasSprite *pSprite = 0;
	if(pCanvas)
	{
		pSprite = pCanvas->Alloc();
		if(!pSprite)
			return 0;
	}

	PoolFallMotionInfo motion;
	VEC_COPY(motion.m_vPos, m_vPos);
	VEC_COPY(motion.m_vVel, m_vVel);
	VEC_COPY(motion.m_vAccel, m_vAccel);
	motion.m_fTime = m_fTime;
	Motion *pMotion = CreatePoolFallMotion(&motion);

	FadeVisualInfo visual;
	visual.m_bLoop = false;
	visual.m_dwFlags = m_dwFlags | FLAG_VISIBLE;
	visual.SetFilename(m_pSprite);
	visual.m_fAlpha = m_fAlpha;
	visual.m_fEndAlpha = m_fEndAlpha;
	visual.m_fTime = m_fTime;
	visual.m_fAngle = m_fAngle;
	visual.m_fSpin = m_fSpin;
	VEC_COPY(visual.m_vScale, m_vScale);
	VEC_COPY(visual.m_vEndScale, m_vEndScale);
	visual.m_pCanvas = pCanvas;
	visual.m_pSprite = pSprite;
	VEC_COPY(visual.m_vPos, m_vPos);
	Visual *pVisual = CreateFadeVisual(&visual);
	return CreateCanvasParticle(pMotion, pVisual, 0, pCanvas, pSprite);
}


SmokeSpawn::SmokeSpawn()
{
	VEC_INIT(m_vPos);
	VEC_INIT(m_vVel);
	VEC_SET(m_vAccel, 0.0f, 180.0f, 0.0f);
	VEC_SET(m_vScale, 0.4f, 0.4f, 0.4f);
	VEC_SET(m_vEndScale, 0.4f, 0.4f, 0.4f);
	m_fTime = 1.0f;
	m_dwFlags = 0;
	m_Filename.Set("sprites/particles/smoke.spr");
	m_pfnPath = 0;
}


Particle* SmokeSpawn::Create(Canvas *pCanvas)
{
	CanvasSprite *pSprite = 0;
	if(pCanvas)
	{
		pSprite = pCanvas->Alloc();
		if(!pSprite)
			return 0;
	}

	Motion *pMotion;
	if(m_pfnPath)
	{
		FallMotionInfo motion;
		VEC_COPY(motion.m_vPos, m_vPos);
		VEC_COPY(motion.m_vVel, m_vVel);
		VEC_COPY(motion.m_vAccel, m_vAccel);
		motion.m_fTime = m_fTime;
		motion.m_pfnPath = m_pfnPath;
		motion.m_pPathUser = m_pPathUser;
		pMotion = CreateFallMotion(&motion);
	}
	else
	{
		PoolFallMotionInfo motion;
		VEC_COPY(motion.m_vPos, m_vPos);
		VEC_COPY(motion.m_vVel, m_vVel);
		VEC_COPY(motion.m_vAccel, m_vAccel);
		motion.m_fTime = m_fTime;
		pMotion = CreatePoolFallMotion(&motion);
	}

	FadeVisualInfo visual;
	visual.m_bLoop = false;
	visual.m_dwFlags = m_dwFlags | FLAG_VISIBLE;
	memcpy(visual.m_Filename, m_Filename.m_Text, sizeof(m_Filename));
	visual.m_fTime = m_fTime;
	VEC_COPY(visual.m_vScale, m_vScale);
	VEC_COPY(visual.m_vEndScale, m_vEndScale);
	VEC_COPY(visual.m_vPos, m_vPos);
	visual.m_fAlpha = 1.0f;
	visual.m_fEndAlpha = 0.0f;
	visual.m_pCanvas = pCanvas;
	visual.m_pSprite = pSprite;
	Visual *pVisual = CreateFadeVisual(&visual);
	return CreateCanvasParticle(pMotion, pVisual, 0, pCanvas, pSprite);
}


Particle* SmokeSpawn::Add(Canvas *pCanvas)
{
	Particle *pParticle = Create(pCanvas);
	if(!pParticle)
		return 0;

	if(pCanvas)
	{
		if(!pCanvas->Add((CanvasSprite*)pParticle))
			pParticle = 0;
	}
	else
	{
		if(!AddEffect(pParticle))
			pParticle = 0;
	}
	return pParticle;
}


SparkSpawn::SparkSpawn()
{
	m_fTime = 0.5f;
	m_fHalfWidth = 1.0f;
	VEC_SET(m_vAccel, 0.0f, -300.0f, 0.0f);
	m_fSpeed = 100.0f;
	m_fLength = 8.0f;
	m_pSprite = "sprites/weapons/magmacannon/magmatrail.spr";
}


Particle* SparkSpawn::Create(bool bAdd)
{
	AccelMotionInfo motion;
	motion.m_vPos = m_vPos;
	motion.m_fTime = m_fTime;
	motion.m_vDir = m_vDir;
	motion.m_vAccel = m_vAccel;
	motion.m_fSpeed = m_fSpeed;
	Motion *pMotion = CreateAccelMotion(&motion);
	if(!pMotion)
		return 0;

	TrailVisualInfo visual;
	visual.m_fTime = m_fTime;
	visual.m_vPos = m_vPos;
	visual.m_vDir = m_vDir;
	visual.m_fShrink = m_fSpeed;
	visual.m_fHalfWidth = m_fHalfWidth;
	visual.m_fLength = m_fLength;
	visual.m_pSprite = m_pSprite;
	Visual *pVisual = CreateTrailVisual(&visual);
	if(!pVisual)
	{
		delete pMotion;
		return 0;
	}

	Particle *pParticle = CreateParticle(pMotion, pVisual, 0);
	if(!pParticle)
		return 0;

	if(bAdd)
	{
		if(!AddEffect(pParticle))
			pParticle = 0;
	}
	return pParticle;
}


void SparkSpawn::Spread(float fYaw, float fPitch, float fRoll)
{
	Rotation rRot;
	DVector vUp(0.0f, 1.0f, 0.0f);
	DVector vRight;

	fRoll = Random(-fRoll, fRoll);
	fYaw = Random(-fYaw, fYaw);
	fPitch = Random(-fPitch, fPitch);

	g_pClientDE->AlignRotation(&rRot, &m_vDir, &vUp);
	g_pClientDE->EulerRotateX(&rRot, DEG_TO_RAD(fPitch));
	g_pClientDE->EulerRotateY(&rRot, DEG_TO_RAD(fYaw));
	g_pClientDE->EulerRotateZ(&rRot, DEG_TO_RAD(fRoll));
	rRot.GetVectors(&m_vDir, &vUp, &vRight);
}


void SparkSpawn::SpreadRange(float fYawMin, float fYawMax, float fPitchMin, float fPitchMax, float fRollMin, float fRollMax)
{
	Rotation rRot;
	DVector vUp(0.0f, 1.0f, 0.0f);
	DVector vRight;

	float fRoll = Random(fRollMin, fRollMax);
	float fYaw = Random(fYawMin, fYawMax);
	float fPitch = Random(fPitchMin, fPitchMax);

	g_pClientDE->AlignRotation(&rRot, &m_vDir, &vUp);
	g_pClientDE->EulerRotateX(&rRot, DEG_TO_RAD(fPitch));
	g_pClientDE->EulerRotateY(&rRot, DEG_TO_RAD(fYaw));
	g_pClientDE->EulerRotateZ(&rRot, DEG_TO_RAD(fRoll));
	rRot.GetVectors(&m_vDir, &vUp, &vRight);
}


FlameSpawn::FlameSpawn()
{
	VEC_INIT(m_vPos);
	VEC_INIT(m_vVel);
	VEC_SET(m_vAccel, 0.0f, -180.0f, 0.0f);
	VEC_SET(m_vScale, 0.4f, 0.4f, 0.4f);
	VEC_SET(m_vEndScale, 0.4f, 0.4f, 0.4f);
	m_fTime = 1.0f;
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
	m_dwFlags = 0;
	VEC_SET(m_vColor, 1.0f, 1.0f, 1.0f);
	VEC_SET(m_vEndColor, 1.0f, 1.0f, 1.0f);
	m_pSprite = "sprites/particles/torch.spr";
}


Particle* FlameSpawn::Create(Canvas *pCanvas)
{
	CanvasSprite *pSprite = 0;
	if(pCanvas)
	{
		pSprite = pCanvas->Alloc();
		if(!pSprite)
			return 0;
	}

	PoolFallMotionInfo motion;
	VEC_COPY(motion.m_vPos, m_vPos);
	VEC_COPY(motion.m_vVel, m_vVel);
	VEC_COPY(motion.m_vAccel, m_vAccel);
	motion.m_fTime = m_fTime;
	Motion *pMotion = CreatePoolFallMotion(&motion);

	ColorVisualInfo visual;
	visual.m_bLoop = false;
	visual.m_dwFlags = m_dwFlags | FLAG_VISIBLE;
	visual.SetFilename(m_pSprite);
	visual.m_fAlpha = m_fAlpha;
	visual.m_fEndAlpha = m_fEndAlpha;
	visual.m_fTime = m_fTime;
	visual.m_vColor = m_vColor;
	visual.m_vEndColor = m_vEndColor;
	VEC_COPY(visual.m_vScale, m_vScale);
	VEC_COPY(visual.m_vEndScale, m_vEndScale);
	VEC_COPY(visual.m_vPos, m_vPos);
	visual.m_pCanvas = pCanvas;
	visual.m_pSprite = pSprite;
	Visual *pVisual = CreateColorVisual(&visual);
	return CreateCanvasParticle(pMotion, pVisual, 0, pCanvas, pSprite);
}


CenterFlameSpawn::CenterFlameSpawn()
{
	VEC_INIT(m_vPos);
	VEC_INIT(m_vVel);
	VEC_SET(m_vAccel, 0.0f, -180.0f, 0.0f);
	VEC_SET(m_vScale, 0.4f, 0.4f, 0.4f);
	VEC_SET(m_vEndScale, 0.4f, 0.4f, 0.4f);
	m_fTime = 1.0f;
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
	m_dwFlags = 0;
	VEC_SET(m_vColor, 1.0f, 1.0f, 1.0f);
	VEC_SET(m_vEndColor, 1.0f, 1.0f, 1.0f);
	m_pSprite = "sprites/particles/torch.spr";
}


Particle* CenterFlameSpawn::Create(Canvas *pCanvas)
{
	CanvasSprite *pSprite = 0;
	if(pCanvas)
	{
		pSprite = pCanvas->Alloc();
		if(!pSprite)
			return 0;
	}

	CenterMotionInfo motion;
	VEC_COPY(motion.m_vDrift, m_vDrift);
	VEC_COPY(motion.m_vCenter, m_vCenter);
	VEC_COPY(motion.m_vPos, m_vPos);
	VEC_COPY(motion.m_vVel, m_vVel);
	VEC_COPY(motion.m_vAccel, m_vAccel);
	motion.m_fTime = m_fTime;
	Motion *pMotion = CreateCenterMotion(&motion);

	ColorVisualInfo visual;
	visual.m_bLoop = false;
	visual.m_dwFlags = m_dwFlags | FLAG_VISIBLE;
	visual.SetFilename(m_pSprite);
	visual.m_fAlpha = m_fAlpha;
	visual.m_fEndAlpha = m_fEndAlpha;
	visual.m_fTime = m_fTime;
	visual.m_vColor = m_vColor;
	visual.m_vEndColor = m_vEndColor;
	VEC_COPY(visual.m_vScale, m_vScale);
	VEC_COPY(visual.m_vEndScale, m_vEndScale);
	VEC_COPY(visual.m_vPos, m_vPos);
	visual.m_pCanvas = pCanvas;
	visual.m_pSprite = pSprite;
	Visual *pVisual = CreateColorVisual(&visual);
	return CreateCanvasParticle(pMotion, pVisual, 0, pCanvas, pSprite);
}


DriftFlameSpawn::DriftFlameSpawn()
{
	VEC_INIT(m_vPos);
	VEC_INIT(m_vVel);
	VEC_SET(m_vAccel, 0.0f, -180.0f, 0.0f);
	VEC_SET(m_vScale, 0.4f, 0.4f, 0.4f);
	VEC_SET(m_vEndScale, 0.4f, 0.4f, 0.4f);
	m_fTime = 1.0f;
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
	m_dwFlags = 0;
	VEC_SET(m_vColor, 1.0f, 1.0f, 1.0f);
	VEC_SET(m_vEndColor, 1.0f, 1.0f, 1.0f);
	m_pSprite = "sprites/particles/torch.spr";
}


Particle* DriftFlameSpawn::Create(Canvas *pCanvas)
{
	CanvasSprite *pSprite = 0;
	if(pCanvas)
	{
		pSprite = pCanvas->Alloc();
		if(!pSprite)
			return 0;
	}

	DriftMotionInfo motion;
	VEC_COPY(motion.m_vDrift, m_vDrift);
	VEC_COPY(motion.m_vCenter, m_vCenter);
	VEC_COPY(motion.m_vPos, m_vPos);
	VEC_COPY(motion.m_vVel, m_vVel);
	VEC_COPY(motion.m_vAccel, m_vAccel);
	motion.m_fTime = m_fTime;
	Motion *pMotion = CreateDriftMotion(&motion);

	ColorVisualInfo visual;
	visual.m_bLoop = false;
	visual.m_dwFlags = m_dwFlags | FLAG_VISIBLE;
	visual.SetFilename(m_pSprite);
	visual.m_fAlpha = m_fAlpha;
	visual.m_fEndAlpha = m_fEndAlpha;
	visual.m_fTime = m_fTime;
	visual.m_vColor = m_vColor;
	visual.m_vEndColor = m_vEndColor;
	VEC_COPY(visual.m_vScale, m_vScale);
	VEC_COPY(visual.m_vEndScale, m_vEndScale);
	VEC_COPY(visual.m_vPos, m_vPos);
	visual.m_pCanvas = pCanvas;
	visual.m_pSprite = pSprite;
	Visual *pVisual = CreateColorVisual(&visual);
	return CreateCanvasParticle(pMotion, pVisual, 0, pCanvas, pSprite);
}


SpriteInfo::SpriteInfo()
{
	m_Filename[0] = 0;
	VEC_SET(m_vScale, 1.0f, 1.0f, 1.0f);
	m_bLoop = true;
	m_bRandomFrame = false;
	m_dwFlags = 0x201;
}


void SpriteInfo::Fill(ObjectCreate *pCreate)
{
	pCreate->m_pStruct->m_ObjectType = OT_SPRITE;
	pCreate->SetFilename(m_Filename);
	*pCreate->m_pFlags = m_dwFlags;
	pCreate->SetScale(m_vScale);
}


void SpriteInfo::Apply(ObjectRef *pObject)
{
	g_pClientDE->SetObjectScale(pObject->m_hObject, &m_vScale);

	SpriteControl *pControl = GetSpriteControl(&pObject->m_hObject);
	if(!pControl)
		return;

	DDWORD dwFlags;
	if(pControl->GetFlags(dwFlags) == DE_OK)
	{
		if(m_bLoop == true)
			pControl->SetFlags(dwFlags | SPRITEFLAG_LOOP);
		else
			pControl->SetFlags(dwFlags & ~SPRITEFLAG_LOOP);
	}

	if(m_bRandomFrame == true)
	{
		DDWORD nFrames;
		if(pControl->GetNumFrames(0, nFrames) == DE_OK && nFrames > 0)
		{
			DDWORD nFrame = rand() % nFrames;
			pControl->SetCurPos(0, nFrame);
		}
	}
}
