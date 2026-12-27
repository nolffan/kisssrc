// Visual.cpp -- how a particle looks.
//
// cshell.dll 0x20067d50 to 0x2006a2d0 and 0x2006bf40 to 0x2006bf70. The names
// are ours.

#include <math.h>
#include "Visual.h"
#include "Canvas.h"
#include "MotionMath.h"
#include "Random.h"
#include "SpriteControl.h"
#include "ClientUtil.h"
#include "VectorNorm.h"

#define NUM_ORBITS			40
#define ORBIT_STEPS			256
#define ORBIT_STEP			(MATH_PI*2.0f/ORBIT_STEPS)

static VectorObject	g_OrbitPoints[NUM_ORBITS][ORBIT_STEPS];		// 0x201a1090
static DVector	g_OrbitAxes[NUM_ORBITS];					// 0x201bf090


TrailVisualInfo::TrailVisualInfo()
{
	m_fLength = 0.0f;
	m_pSprite = "sprites/weapons/magmacannon/magmatrail.spr";
}


TrailVisual::TrailVisual() : m_Strip(20)
{
}


TrailVisual::~TrailVisual()
{
	m_Strip.DeleteAll();
	DeleteObjectRef(m_Object);
}


TrailVisual* CreateTrailVisual(TrailVisualInfo *pInfo)
{
	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE;

	HLOCALOBJ hObject = CreateObject(&create);
	if(!hObject)
		return 0;

	g_pClientDE->SetObjectPos(hObject, &pInfo->m_vPos);
	g_pClientDE->SetObjectFlags2(hObject, g_pClientDE->GetObjectFlags2(hObject) | 0x10);

	TrailVisual *pVisual = new TrailVisual;
	pVisual->m_Object.m_hObject = hObject;
	pVisual->m_fTime = pInfo->m_fTime;
	pVisual->m_fLeft = pInfo->m_fTime;
	((OwnerPtrList<StripPoly>*)&pVisual->m_Strip.m_nMax)->Create(20);
	pVisual->m_vLastPos = pInfo->m_vPos;
	pVisual->m_fShrink = pInfo->m_fShrink;
	pVisual->m_fHalfWidth = pInfo->m_fHalfWidth;
	pVisual->m_fLength = pInfo->m_fLength;
	pVisual->m_Strip.m_dwFlags |= 2;

	DVector vDir = pInfo->m_vDir;
	Normalize(&vDir);
	pVisual->m_pSprite = pInfo->m_pSprite;
	if(vDir.y != -1.0f && vDir.y != 1.0f)
	{
		pVisual->m_vLastSide.x = vDir.z;
		pVisual->m_vLastSide.y = vDir.y;
		pVisual->m_vLastSide.z = -vDir.x;
	}
	else
	{
		pVisual->m_vLastSide.x = 1.0f;
		pVisual->m_vLastSide.y = 0.0f;
		pVisual->m_vLastSide.z = 0.0f;
	}

	pVisual->m_vPolyPos = pInfo->m_vPos;
	pVisual->m_fPolyTime = 999.0f;
	return pVisual;
}


void TrailVisual::Update(float fTime, DVector *pPos, DRotation *pRot)
{
	m_fLeft -= fTime;

	DVector vDir = *pPos - m_vLastPos;
	Normalize(&vDir);

	DVector vSide;
	vSide.x = vDir.z;
	vSide.y = vDir.y;
	vSide.z = -vDir.x;

	// The end is at the last place, and the start is at the particle.
	m_Strip.m_Corners[0].m_vPos = m_vLastPos - m_vLastSide * m_fHalfWidth;
	m_Strip.m_Corners[1].m_vPos = m_vLastPos + m_vLastSide * m_fHalfWidth;
	m_Strip.m_Corners[2].m_vPos = *pPos - vSide * m_fHalfWidth;
	m_Strip.m_Corners[3].m_vPos = *pPos + vSide * m_fHalfWidth;

	for(int i=0; i < 4; i++)
	{
		m_Strip.m_Corners[i].m_Color.m_Color[0] = 1.0f;
		m_Strip.m_Corners[i].m_Color.m_Color[1] = 1.0f;
		m_Strip.m_Corners[i].m_Color.m_Color[2] = 1.0f;
		m_Strip.m_Corners[i].m_Color.m_Color[3] = 1.0f;
	}

	float fAlpha = m_fLeft / m_fTime;
	m_Strip.m_Corners[0].m_Color.m_Color[3] = fAlpha * 0.5f;
	m_Strip.m_Corners[1].m_Color.m_Color[3] = fAlpha * 0.5f;
	m_Strip.m_Corners[2].m_Color.m_Color[3] = fAlpha;
	m_Strip.m_Corners[3].m_Color.m_Color[3] = fAlpha;
	m_Strip.UpdateColors();

	DVector vMove = *pPos - m_vPolyPos;
	m_fPolyTime += fTime;

	if(((Vector3*)&vMove)->Length() > m_fLength || m_fPolyTime > 0.05f)
	{
		if(m_Strip.AddPoly(m_Object.m_hObject, m_pSprite))
		{
			m_vLastSide = vSide;
			m_vLastPos = *pPos;
		}
		m_vPolyPos = *pPos;
		m_fPolyTime = 0.0f;
	}

	m_Strip.Shorten(3, fTime * m_fShrink * 0.85f);

	StripPoly *pPoly = m_Strip.GetFirst();
	if(pPoly && pPoly->m_fMidLength <= 0.0f)
		m_Strip.DeletePoly(pPoly);
}


FadeVisualInfo::FadeVisualInfo()
{
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
	m_fTime = 1.0f;
	m_fAngle = 0.0f;
	m_fSpin = 0.0f;
	m_pCanvas = 0;
	m_pSprite = 0;
	m_vEndScale.Init(1.0f, 1.0f, 1.0f);
}


FadeVisual::FadeVisual()
{
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
	m_fTime = 1.0f;
	m_fAge = 1.0f;
	m_fAngle = 0.0f;
	m_fSpin = 0.0f;
	VEC_SET(m_vScale, 1.0f, 1.0f, 1.0f);
	VEC_SET(m_vEndScale, 1.0f, 1.0f, 1.0f);
}


void FadeVisual::Init()
{
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
	m_fTime = 1.0f;
	m_fAge = 1.0f;
	m_fAngle = 0.0f;
	m_fSpin = 0.0f;
	VEC_SET(m_vScale, 1.0f, 1.0f, 1.0f);
	VEC_SET(m_vEndScale, 1.0f, 1.0f, 1.0f);
}


void FadeVisual::Term()
{
	m_Object.m_hObject = 0;
}


FadeVisual* CreateFadeVisual(FadeVisualInfo *pInfo)
{
	ObjectRef object;

	if(!pInfo->m_pCanvas)
	{
		g_ObjectCreate.Clear();
		g_ObjectCreate.m_pStruct->m_ObjectType = OT_SPRITE;
		g_ObjectCreate.SetPos(pInfo->m_vPos);
		pInfo->Fill(&g_ObjectCreate);

		g_TickCounters.Start(g_nParticleCreateTicks);
		object = CreateObject(&g_ObjectCreate);
		if(!object.m_hObject)
			return 0;
		g_TickCounters.Stop(g_nParticleCreateTicks);
	}
	else
	{
		g_pClientDE->AddCanvasSprite(pInfo->m_pCanvas->m_Object.m_hObject, pInfo->m_Filename, &pInfo->m_pSprite->m_hSprite);
		pInfo->m_pSprite->m_vPos = pInfo->m_vPos;
		pInfo->m_pSprite->m_vScale = pInfo->m_vScale;
		pInfo->m_pSprite->m_fAlpha = pInfo->m_fAlpha;
		pInfo->m_pSprite->m_fAngle = pInfo->m_fAngle;
		pInfo->m_pSprite->m_dwFlags |= pInfo->m_dwFlags;
	}

	g_TickCounters.Start(g_nParticleDynamicTicks);
	FadeVisual *pVisual = new FadeVisual;
	g_TickCounters.Stop(g_nParticleDynamicTicks);

	if(!pInfo->m_pCanvas)
	{
		pVisual->m_Object.m_hObject = object.m_hObject;
		pInfo->Apply(&object);
	}

	pVisual->m_vScale = pInfo->m_vScale;
	pVisual->m_vEndScale = pInfo->m_vEndScale;
	pVisual->m_vScaleChange = pVisual->m_vEndScale - pVisual->m_vScale;
	pVisual->m_fTime = pInfo->m_fTime;
	pVisual->m_fAge = 0.0f;
	pVisual->m_fAlpha = pInfo->m_fAlpha;
	pVisual->m_fEndAlpha = pInfo->m_fEndAlpha;
	pVisual->m_fAlphaChange = pVisual->m_fEndAlpha - pVisual->m_fAlpha;
	pVisual->m_fAngle = pInfo->m_fAngle;
	pVisual->m_fSpin = pInfo->m_fSpin;
	return pVisual;
}


void FadeVisual::Update(float fTime, DVector *pPos, DRotation *pRot)
{
	if(!m_Object.m_hObject)
		return;

	float fFraction;
	m_fAge += fTime;
	if(m_fAge > m_fTime)
		fFraction = 1.0f;
	else
		fFraction = m_fAge / m_fTime;

	float fAlpha = fFraction * m_fAlphaChange + m_fAlpha;
	float c[4];
	g_pClientDE->GetObjectColor(m_Object.m_hObject, &c[0], &c[1], &c[2], &c[3]);
	c[3] = fAlpha;
	g_pClientDE->SetObjectColor(m_Object.m_hObject, c[0], c[1], c[2], c[3]);

	DVector vScale;
	vScale.x = fFraction * m_vScaleChange.x + m_vScale.x;
	vScale.y = fFraction * m_vScaleChange.y + m_vScale.y;
	vScale.z = fFraction * m_vScaleChange.z + m_vScale.z;
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);

	if(m_fSpin != 0.0f)
	{
		float fAngle = fTime * m_fSpin + m_fAngle;
		m_fAngle = fAngle;
		g_pClientDE->SetSpriteUnknown_0x160(m_Object.m_hObject, fAngle);
	}

	SpriteVisual::Update(fTime, pPos, pRot);
}


void FadeVisual::UpdateSprite(CanvasSprite *pSprite, float fTime, DVector *pPos, DRotation *pRot)
{
	if(m_Object.m_hObject || !pSprite)
		return;

	float fFraction;
	m_fAge += fTime;
	if(m_fAge > m_fTime)
		fFraction = 1.0f;
	else
		fFraction = m_fAge / m_fTime;

	pSprite->m_fAlpha = fFraction * m_fAlphaChange + m_fAlpha;

	DVector vScale;
	vScale.x = fFraction * m_vScaleChange.x + m_vScale.x;
	vScale.y = fFraction * m_vScaleChange.y + m_vScale.y;
	vScale.z = fFraction * m_vScaleChange.z + m_vScale.z;
	VEC_COPY(pSprite->m_vScale, vScale);

	if(m_fSpin != 0.0f)
		pSprite->m_fAngle += fTime * m_fSpin;

	VEC_COPY(pSprite->m_vPos, *pPos);
}


ColorVisualInfo::ColorVisualInfo()
{
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
	m_fTime = 1.0f;
	VEC_SET(m_vEndScale, 1.0f, 1.0f, 1.0f);
	m_pCanvas = 0;
	m_pSprite = 0;
}


ColorVisual::ColorVisual()
{
	m_fAlpha = 1.0f;
	m_fEndAlpha = 1.0f;
	VEC_SET(m_vScale, 1.0f, 1.0f, 1.0f);
	VEC_SET(m_vEndScale, 1.0f, 1.0f, 1.0f);
	m_fTime = 1.0f;
	m_fAge = 1.0f;
}


ColorVisual* CreateColorVisual(ColorVisualInfo *pInfo)
{
	ObjectRef object;

	if(!pInfo->m_pCanvas)
	{
		ObjectCreate create(OT_SPRITE);
		create.SetPos(pInfo->m_vPos);
		pInfo->Fill(&create);

		object = CreateObject(&create);
		if(!object.m_hObject)
			return 0;

		g_pClientDE->SetObjectColor(object.m_hObject, pInfo->m_vColor.x, pInfo->m_vColor.y, pInfo->m_vColor.z, pInfo->m_fAlpha);
	}
	else
	{
		g_pClientDE->AddCanvasSprite(pInfo->m_pCanvas->m_Object.m_hObject, pInfo->m_Filename, &pInfo->m_pSprite->m_hSprite);
		VEC_COPY(pInfo->m_pSprite->m_vPos, pInfo->m_vPos);
		VEC_COPY(pInfo->m_pSprite->m_vScale, pInfo->m_vScale);
		pInfo->m_pSprite->SetColor(pInfo->m_vColor.x, pInfo->m_vColor.y, pInfo->m_vColor.z, pInfo->m_fAlpha);
		pInfo->m_pSprite->m_dwFlags |= pInfo->m_dwFlags;
	}

	g_TickCounters.Start(g_nParticleDynamicTicks);
	ColorVisual *pVisual = new ColorVisual;
	g_TickCounters.Stop(g_nParticleDynamicTicks);

	if(!pInfo->m_pCanvas)
	{
		pVisual->m_Object.m_hObject = object.m_hObject;
		pInfo->Apply(&object);
	}

	pVisual->m_vScale = pInfo->m_vScale;
	pVisual->m_vEndScale = pInfo->m_vEndScale;
	pVisual->m_vScaleChange = pVisual->m_vEndScale - pVisual->m_vScale;
	pVisual->m_vColor = pInfo->m_vColor;
	pVisual->m_vEndColor = pInfo->m_vEndColor;
	pVisual->m_vColorChange = pVisual->m_vEndColor - pVisual->m_vColor;
	pInfo->Apply(&object);
	pVisual->m_fTime = pInfo->m_fTime;
	pVisual->m_fAge = 0.0f;
	pVisual->m_fAlpha = pInfo->m_fAlpha;
	pVisual->m_fEndAlpha = pInfo->m_fEndAlpha;
	pVisual->m_fAlphaChange = pVisual->m_fEndAlpha - pVisual->m_fAlpha;
	return pVisual;
}


void ColorVisual::Update(float fTime, DVector *pPos, DRotation *pRot)
{
	if(!m_Object.m_hObject)
		return;

	float fFraction;
	m_fAge += fTime;
	if(m_fAge > m_fTime)
		fFraction = 1.0f;
	else
		fFraction = m_fAge / m_fTime;

	float fAlpha = fFraction * m_fAlphaChange + m_fAlpha;

	DVector vScale;
	vScale.x = fFraction * m_vScaleChange.x + m_vScale.x;
	vScale.y = fFraction * m_vScaleChange.y + m_vScale.y;
	vScale.z = fFraction * m_vScaleChange.z + m_vScale.z;
	g_pClientDE->SetObjectScale(m_Object.m_hObject, &vScale);

	g_pClientDE->SetObjectColor(m_Object.m_hObject,
		fFraction * m_vColorChange.x + m_vColor.x,
		fFraction * m_vColorChange.y + m_vColor.y,
		fFraction * m_vColorChange.z + m_vColor.z,
		fAlpha);

	SpriteVisual::Update(fTime, pPos, pRot);
}


void ColorVisual::UpdateSprite(CanvasSprite *pSprite, float fTime, DVector *pPos, DRotation *pRot)
{
	if(m_Object.m_hObject || !pSprite)
		return;

	float fFraction;
	m_fAge += fTime;
	if(m_fAge > m_fTime)
		fFraction = 1.0f;
	else
		fFraction = m_fAge / m_fTime;

	pSprite->m_fAlpha = fFraction * m_fAlphaChange + m_fAlpha;

	DVector vScale;
	vScale.x = fFraction * m_vScaleChange.x + m_vScale.x;
	vScale.y = fFraction * m_vScaleChange.y + m_vScale.y;
	vScale.z = fFraction * m_vScaleChange.z + m_vScale.z;
	VEC_COPY(pSprite->m_vScale, vScale);

	DVector vColor;
	vColor.x = fFraction * m_vColorChange.x + m_vColor.x;
	vColor.y = fFraction * m_vColorChange.y + m_vColor.y;
	vColor.z = fFraction * m_vColorChange.z + m_vColor.z;
	pSprite->SetColor(vColor.x, vColor.y, vColor.z, pSprite->m_fAlpha);

	VEC_COPY(pSprite->m_vPos, *pPos);
}


SwarmGroup::SwarmGroup()
{
	m_nSprites = 20;
	m_fSpeedRange = 0.0f;
	m_fRadiusRange = 0.0f;
	m_fAlpha = 1.0f;
	m_fSpeed = MATH_PI * 2.0f;
	m_fRadius = 16.0f;
}


SwarmVisualInfo::SwarmVisualInfo()
{
	VEC_INIT(m_vPos);
}


SwarmVisual::SwarmVisual()
{
}


SwarmVisual::~SwarmVisual()
{
}


SwarmVisual* CreateSwarmVisual(SwarmVisualInfo *pInfo)
{
	int nFirst = pInfo->m_First.m_nSprites;
	int nSecond = pInfo->m_Second.m_nSprites;

	if(nFirst < 1)
		nFirst = 1;
	else if(nFirst > 200)
		nFirst = 200;
	if(nSecond < 1)
		nSecond = 1;
	else if(nSecond > 200)
		nSecond = 200;
	int nMax = nFirst + nSecond;

	SwarmVisual *pVisual = new SwarmVisual;
	if(!pVisual)
		return 0;

	if(nMax < 1)
		nMax = 1;
	else if(nMax > 10000)
		nMax = 10000;
	pVisual->m_Items.Create(nMax);

	OrbitVisualInfo info;
	OrbitVisual *pItem;
	int i;

	info.m_fAlpha = pInfo->m_First.m_fAlpha;
	info.m_vPos = pInfo->m_vPos;
	*(SpriteInfo*)&info = pInfo->m_First;
	for(i=0; i < nFirst; i++)
	{
		RandomDirection(&info.m_vAxis);
		info.m_fSpeed = Random() * pInfo->m_First.m_fSpeedRange + pInfo->m_First.m_fSpeed;
		info.m_fRadius = Random() * pInfo->m_First.m_fRadiusRange + pInfo->m_First.m_fRadius;
		pItem = CreateOrbitVisual(&info);
		if(pItem)
		{
			if(!pVisual->m_Items.AddItem(pItem))
				delete pItem;
		}
	}

	info.m_fAlpha = pInfo->m_Second.m_fAlpha;
	info.m_vPos = pInfo->m_vPos;
	*(SpriteInfo*)&info = pInfo->m_Second;
	for(i=0; i < nSecond; i++)
	{
		RandomDirection(&info.m_vAxis);
		info.m_fSpeed = Random() * pInfo->m_Second.m_fSpeedRange + pInfo->m_Second.m_fSpeed;
		info.m_fRadius = Random() * pInfo->m_Second.m_fRadiusRange + pInfo->m_Second.m_fRadius;
		pItem = CreateOrbitVisual(&info);
		if(pItem)
		{
			if(!pVisual->m_Items.AddItem(pItem))
				delete pItem;
		}
	}

	return pVisual;
}


void SwarmVisual::Update(float fTime, DVector *pPos, DRotation *pRot)
{
	for(int i=0; i < m_Items.m_nItems; i++)
		m_Items.m_pItems[i]->Update(fTime, pPos, pRot);
}


PlayOnceVisual::PlayOnceVisual()
{
	m_nLastFrame = 0;
}


PlayOnceVisual::~PlayOnceVisual()
{
}


PlayOnceVisual* CreatePlayOnceVisual(SpriteVisualInfo *pInfo)
{
	ObjectCreate create(OT_SPRITE);
	create.SetPos(pInfo->m_vPos);
	pInfo->Fill(&create);

	ObjectRef object = CreateObject(&create);
	if(!object.m_hObject)
		return 0;

	PlayOnceVisual *pVisual = new PlayOnceVisual;
	pVisual->m_Object.m_hObject = object.m_hObject;
	pInfo->m_bLoop = false;
	pInfo->Apply(&object);

	SpriteControl *pControl = GetSpriteControl(&object.m_hObject);
	if(pControl)
	{
		pControl->GetNumFrames(0, pVisual->m_nLastFrame);
		pVisual->m_nLastFrame--;
	}
	return pVisual;
}


bool PlayOnceVisual::IsDone()
{
	SpriteControl *pControl = GetSpriteControl(&m_Object.m_hObject);
	if(!pControl)
		return true;

	DDWORD nAnim, nFrame;
	if(pControl->GetCurPos(nAnim, nFrame) == DE_OK)
		return nFrame >= m_nLastFrame;
	return false;
}


// Gives the rotation that turns the X axis to pDir.
static void AlignToAxis(DVector *pDir, Rotation *pRot)			// 0x20069980
{
	pRot->SetAxis(&g_vUp, 0.0f);
	if(pDir->y > 0.999f || pDir->y < -0.999f)
		return;

	DVector vAxis;
	CrossVec(&vAxis, pDir, &g_vUp);
	Normalize(&vAxis);

	float fAngle = (float)acos(((Vector3*)pDir)->DotPtr(&g_vUp));
	if(pDir->x * -vAxis.z + vAxis.x * pDir->z + pDir->y * vAxis.y >= 0.0f)
		fAngle = -fAngle;
	pRot->SetAxis(&vAxis, fAngle);
}


// Gives the orbit with an axis that is nearest to pAxis.
static DBYTE FindOrbit(DVector *pAxis)							// 0x20069ad0
{
	DBYTE nBest = 0;
	float fBest = (float)fabs(VEC_DOT(g_OrbitAxes[0], *pAxis));

	for(DBYTE i=1; i < NUM_ORBITS; i++)
	{
		float fDot = (float)fabs(VEC_DOT(g_OrbitAxes[i], *pAxis));
		if(fDot > fBest)
		{
			fBest = fDot;
			nBest = i;
		}
	}
	return nBest;
}


static bool InitOrbits()										// 0x20069b40
{
	DVector *pPoint = &g_OrbitPoints[0][0];

	for(int i=0; i < NUM_ORBITS; i++)
	{
		RandomDirection(&g_OrbitAxes[i]);
		Normalize(&g_OrbitAxes[i]);

		Rotation rRot;
		AlignToAxis(&g_OrbitAxes[i], &rRot);

		for(int j=0; j < ORBIT_STEPS; j++)
		{
			Rotation rStep;
			ROT_COPY(rStep, rRot);
			rStep.RotateAroundAxis(&g_OrbitAxes[i], j * ORBIT_STEP);
			rStep.GetForward(pPoint);
			pPoint++;
		}
	}
	return true;
}


OrbitVisualInfo::OrbitVisualInfo()
{
	m_fRadius = 16.0f;
	m_vAxis.Init(1.0f, 0.0f, 0.0f);
	VEC_INIT(m_vPos);
	m_fSpeed = MATH_PI * 2.0f;
	m_fAlpha = 1.0f;
}


OrbitVisual::OrbitVisual()
{
	m_fSpeed = MATH_PI * 2.0f;
	m_nAxis = 0;
	m_fAngle = 0.0f;
}


OrbitVisual::~OrbitVisual()
{
	DeleteObjectRef(m_Object);
}


OrbitVisual* CreateOrbitVisual(OrbitVisualInfo *pInfo)
{
	static int nFirst = 1;				// 0x2010e704
	if(nFirst-- == 1)
		InitOrbits();

	ObjectCreate create(OT_SPRITE);
	create.SetPos(pInfo->m_vPos);
	pInfo->Fill(&create);

	ObjectRef object = CreateObject(&create);
	if(!object.m_hObject)
		return 0;
	pInfo->Apply(&object);

	OrbitVisual *pVisual = new OrbitVisual;
	pVisual->m_Object.m_hObject = object.m_hObject;
	pVisual->m_nAxis = FindOrbit(&pInfo->m_vAxis);
	pVisual->SetSpeed(pInfo->m_fSpeed);
	pVisual->SetCenter(&pInfo->m_vPos);
	pVisual->SetRadius(pInfo->m_fRadius);

	float r, g, b, a;
	float fAlpha = pInfo->m_fAlpha;
	g_pClientDE->GetObjectColor(object.m_hObject, &r, &g, &b, &a);
	a = fAlpha;
	g_pClientDE->SetObjectColor(object.m_hObject, r, g, b, a);

	Rotation rRot;
	pVisual->Update(0.0f, &pInfo->m_vPos, &rRot);
	return pVisual;
}


void OrbitVisual::Update(float fTime, DVector *pPos, DRotation *pRot)
{
	m_vCenter = *pPos;
	m_fAngle += fTime * m_fSpeed;

	while(m_fAngle < 0.0f)
		m_fAngle += ORBIT_STEPS;
	while(m_fAngle >= ORBIT_STEPS)
		m_fAngle -= ORBIT_STEPS;

	int nPoint = m_nAxis * ORBIT_STEPS + (DBYTE)m_fAngle;
	float fRadius = m_fRadius;
	DVector vPoint = g_OrbitPoints[0][nPoint];
	DVector vPos;
	vPos.x = vPoint.x * fRadius + m_vCenter.x;
	vPos.y = vPoint.y * fRadius + m_vCenter.y;
	vPos.z = vPoint.z * fRadius + m_vCenter.z;
	g_pClientDE->SetObjectPos(m_Object.m_hObject, &vPos);
}


bool OrbitVisual::IsDone()
{
	return false;
}


void OrbitVisual::SetRadius(float fRadius)
{
	m_fRadius = fRadius;
}


void OrbitVisual::SetCenter(DVector *pPos)
{
	m_vCenter = *pPos;
}


void OrbitVisual::SetSpeed(float fSpeed)
{
	m_fSpeed = fSpeed * (ORBIT_STEPS / (MATH_PI*2.0f));
}


SpriteVisualInfo::SpriteVisualInfo()
{
}


SpriteVisual::SpriteVisual()
{
}


SpriteVisual::~SpriteVisual()
{
	DeleteObjectRef(m_Object);
}


SpriteVisual* CreateSpriteVisual(SpriteVisualInfo *pInfo)
{
	ObjectCreate create(OT_SPRITE);
	create.SetPos(pInfo->m_vPos);
	pInfo->Fill(&create);

	ObjectRef object = CreateObject(&create);
	if(!object.m_hObject)
		return 0;

	SpriteVisual *pVisual = new SpriteVisual;
	pVisual->m_Object.m_hObject = object.m_hObject;
	pInfo->Apply(&object);
	return pVisual;
}


void SpriteVisual::Update(float fTime, DVector *pPos, DRotation *pRot)
{
	g_pClientDE->SetObjectPos(m_Object.m_hObject, pPos);
}


Visual::~Visual()
{
}
