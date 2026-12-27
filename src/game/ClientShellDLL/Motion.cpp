// Motion.cpp -- how a particle moves.
//
// cshell.dll 0x2006a2d0 to 0x2006bd70 and 0x2006bf10 to 0x2006bf40. The names
// are ours.

#include <math.h>
#include "Motion.h"
#include "MotionList.h"
#include "PtrList.h"
#include "Random.h"
#include "VecMath.h"

#define MAX_MOTION_STEP		0.1f

#define ZERO_VEC(v)			((v).x = (v).y = (v).z = 0.0f)

PoolFallMotionInfo::PoolFallMotionInfo()
{
	ZERO_VEC(m_vPos);
	ZERO_VEC(m_vVel);
	m_vAccel.x = 0.0f;
	m_vAccel.y = -1200.0f;
	m_vAccel.z = 0.0f;
	m_fTime = 0.0f;
	m_pfnPath = 0;
}


PoolFallMotion::PoolFallMotion()
{
	ZERO_VEC(m_vPos);
	ZERO_VEC(m_vVel);
	ZERO_VEC(m_vAccel);
	m_fTime = 0.0f;
	m_fLeft = 0.0f;
	m_pfnPath = 0;
}


PoolFallMotion::~PoolFallMotion()
{
}


PoolFallMotion* CreatePoolFallMotion(PoolFallMotionInfo *pInfo)
{
	g_TickCounters.Start(g_nParticleDynamicTicks);
	PoolFallMotion *pMotion = new PoolFallMotion;
	g_TickCounters.Stop(g_nParticleDynamicTicks);

	if(!pMotion)
		return 0;

	VEC_COPY(pMotion->m_vPos, pInfo->m_vPos);
	VEC_COPY(pMotion->m_vVel, pInfo->m_vVel);
	VEC_COPY(pMotion->m_vAccel, pInfo->m_vAccel);
	pMotion->m_fTime = pInfo->m_fTime;
	pMotion->m_fLeft = pInfo->m_fTime;

	if(pInfo->m_pfnPath)
	{
		pMotion->m_pfnPath = pInfo->m_pfnPath;
		pMotion->m_pPathUser = pInfo->m_pPathUser;
		pMotion->m_vLastPath = DVector(0.0f, 0.0f, 0.0f);
		pMotion->m_pfnPath(&pMotion->m_vPath);
		pMotion->m_vPathStart = pMotion->m_vPath;
	}

	return pMotion;
}


void PoolFallMotion::Update(float fTime)
{
	if(fTime > MAX_MOTION_STEP)
		fTime = MAX_MOTION_STEP;

	m_fLeft -= fTime;
	if(IsDone() == true)
		return;

	DVector vStep;
	VEC_MULSCALAR(vStep, m_vAccel, fTime);
	VEC_ADD(m_vVel, m_vVel, vStep);
	VEC_MULSCALAR(vStep, m_vVel, fTime);
	VEC_ADD(m_vPos, m_vPos, vStep);

	if(m_pfnPath)
	{
		VEC_SUB(m_vPos, m_vPos, m_vLastPath);
		m_pfnPath(&m_vPath);

		// The particle goes to the start of the path. It goes faster when it is near.
		DVector vDelta = m_vPathStart - m_vPath;
		float fDist = VEC_MAG(vDelta);
		if(fDist <= 30.0f)
		{
			float fPart = fDist * (1.0f/30.0f);
			float fScale = 0.05f - fPart * 0.049f;
			VEC_MULSCALAR(vDelta, vDelta, fScale);
		}
		else
			VEC_MULSCALAR(vDelta, vDelta, 0.001f);

		VEC_ADD(vDelta, m_vPath, vDelta);
		m_vLastPath = m_vPath;
		VEC_ADD(m_vPos, m_vPos, vDelta);
	}
}


bool PoolFallMotion::IsDone()
{
	if(m_fLeft <= 0.0f)
		return true;
	return false;
}


void PoolFallMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	VEC_COPY(*pPos, m_vPos);
}


FallMotionInfo::FallMotionInfo()
{
	ZERO_VEC(m_vPos);
	ZERO_VEC(m_vVel);
	m_vAccel.x = 0.0f;
	m_vAccel.y = -1200.0f;
	m_vAccel.z = 0.0f;
	m_fTime = 0.0f;
	m_pfnPath = 0;
}


FallMotion::FallMotion()
{
	ZERO_VEC(m_vPos);
	ZERO_VEC(m_vVel);
	ZERO_VEC(m_vAccel);
	m_fTime = 0.0f;
	m_fLeft = 0.0f;
	m_pfnPath = 0;
}


FallMotion::~FallMotion()
{
}


FallMotion* CreateFallMotion(FallMotionInfo *pInfo)
{
	FallMotion *pMotion = new FallMotion;
	if(!pMotion)
		return 0;

	VEC_COPY(pMotion->m_vPos, pInfo->m_vPos);
	VEC_COPY(pMotion->m_vVel, pInfo->m_vVel);
	VEC_COPY(pMotion->m_vAccel, pInfo->m_vAccel);
	pMotion->m_fTime = pInfo->m_fTime;
	pMotion->m_fLeft = pInfo->m_fTime;

	if(pInfo->m_pfnPath)
	{
		pMotion->m_pfnPath = pInfo->m_pfnPath;
		pMotion->m_pPathUser = pInfo->m_pPathUser;
		pMotion->m_vLastPath = DVector(0.0f, 0.0f, 0.0f);
		pMotion->m_pfnPath(&pMotion->m_vPath);
		pMotion->m_vPathStart = pMotion->m_vPath;
	}

	return pMotion;
}


void FallMotion::Update(float fTime)
{
	if(fTime > MAX_MOTION_STEP)
		fTime = MAX_MOTION_STEP;

	m_fLeft -= fTime;
	if(IsDone() == true)
		return;

	DVector vStep;
	VEC_MULSCALAR(vStep, m_vAccel, fTime);
	VEC_ADD(m_vVel, m_vVel, vStep);
	VEC_MULSCALAR(vStep, m_vVel, fTime);
	VEC_ADD(m_vPos, m_vPos, vStep);

	if(m_pfnPath)
	{
		VEC_SUB(m_vPos, m_vPos, m_vLastPath);
		m_pfnPath(&m_vPath);

		// The particle goes to the start of the path. It goes faster when it is near.
		DVector vDelta = m_vPathStart - m_vPath;
		float fDist = VEC_MAG(vDelta);
		if(fDist <= 30.0f)
		{
			float fPart = fDist * (1.0f/30.0f);
			float fScale = 0.05f - fPart * 0.049f;
			VEC_MULSCALAR(vDelta, vDelta, fScale);
		}
		else
			VEC_MULSCALAR(vDelta, vDelta, 0.001f);

		VEC_ADD(vDelta, m_vPath, vDelta);
		m_vLastPath = m_vPath;
		VEC_ADD(m_vPos, m_vPos, vDelta);
	}
}


bool FallMotion::IsDone()
{
	if(m_fLeft <= 0.0f)
		return true;
	return false;
}


void FallMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	*pPos = m_vPos;
}


DropMotion::DropMotion(DVector *pPos, DVector *pVel, float fFloor)
{
	m_vPos = *pPos;
	m_vVel = *pVel;
	m_fFloor = fFloor;
}


DropMotion::~DropMotion()
{
}


void DropMotion::Update(float fTime)
{
	m_vPos.x += m_vVel.x * fTime;
	m_vPos.z += m_vVel.z * fTime;
	float fVel = m_vVel.y - fTime * 570.0f;
	m_vPos.y += fVel * fTime;
	m_vVel.y = fVel;

	if(fVel < 0.0f && m_fFloor > m_vPos.y)
		SetFloat(m_vPos.y, m_fFloor);
}


bool DropMotion::IsDone()
{
	if(m_vVel.y <= 0.0f && m_vPos.y <= m_fFloor)
		return true;
	return false;
}


void DropMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	*pPos = m_vPos;
}


BounceMotion::BounceMotion(DVector *pPos, DVector *pVel, float fFloor, int nBounces)
	: DropMotion(pPos, pVel, fFloor)
{
	if(nBounces < 0)
		nBounces = 0;
	else if(nBounces > 10)
		nBounces = 10;
	m_nBounces = nBounces;
}


BounceMotion::~BounceMotion()
{
}


void BounceMotion::Update(float fTime)
{
	if(IsDone() == true)
		return;

	DropMotion::Update(fTime);

	if(IsDone() && m_nBounces >= 1)
	{
		m_vVel.y = RandomOffset(0.2f, -0.15f) * (float)fabs(m_vVel.y);
		m_vPos.y += 0.1f;
		m_nBounces--;
	}
}


DriftMotionInfo::DriftMotionInfo()
{
	ZERO_VEC(m_vPos);
	ZERO_VEC(m_vVel);
	m_vAccel.x = 0.0f;
	m_vAccel.y = -1200.0f;
	m_vAccel.z = 0.0f;
	m_fTime = 0.0f;
}


DriftMotion::DriftMotion()
{
	ZERO_VEC(m_vDrift);
	ZERO_VEC(m_vPos);
	ZERO_VEC(m_vVel);
	ZERO_VEC(m_vAccel);
	m_fTime = 0.0f;
	m_fLeft = 0.0f;
}


DriftMotion::~DriftMotion()
{
}


DriftMotion* CreateDriftMotion(DriftMotionInfo *pInfo)
{
	DriftMotion *pMotion = new DriftMotion;
	if(!pMotion)
		return 0;

	VEC_COPY(pMotion->m_vPos, pInfo->m_vPos);
	VEC_COPY(pMotion->m_vVel, pInfo->m_vVel);
	VEC_COPY(pMotion->m_vAccel, pInfo->m_vAccel);
	VEC_COPY(pMotion->m_vDrift, pInfo->m_vDrift);
	pMotion->m_fTime = pInfo->m_fTime;
	pMotion->m_fLeft = pInfo->m_fTime;
	return pMotion;
}


void DriftMotion::Update(float fTime)
{
	if(fTime > MAX_MOTION_STEP)
		fTime = MAX_MOTION_STEP;

	m_fLeft -= fTime;
	if(IsDone() == true)
		return;

	DVector vStep;
	VEC_MULSCALAR(vStep, m_vAccel, fTime);
	VEC_ADD(m_vVel, m_vVel, vStep);
	VEC_MULSCALAR(vStep, m_vVel, fTime);
	VEC_ADD(m_vPos, m_vPos, vStep);
	VEC_MULSCALAR(vStep, m_vDrift, fTime);
	VEC_ADD(m_vPos, m_vPos, vStep);
}


bool DriftMotion::IsDone()
{
	if(m_fLeft <= 0.0f)
		return true;
	return false;
}


void DriftMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	VEC_COPY(*pPos, m_vPos);
}


ObjectMotionInfo::ObjectMotionInfo()
{
}


ObjectMotion::ObjectMotion()
{
}


ObjectMotion::~ObjectMotion()
{
	m_Object.m_hObject = 0;
	RemoveObjectMotion(this);
}


ObjectMotion* CreateObjectMotion(ObjectMotionInfo *pInfo)
{
	ObjectMotion *pMotion = new ObjectMotion;
	pMotion->m_Object.m_hObject = pInfo->m_Object.m_hObject;
	AddObjectMotion(pMotion);
	g_pClientDE->SetObjectClientFlags(pMotion->m_Object.m_hObject, g_pClientDE->GetObjectClientFlags(pMotion->m_Object.m_hObject) | CF_NOTIFYREMOVE);
	return pMotion;
}


void ObjectMotion::Update(float fTime)
{
}


bool ObjectMotion::IsDone()
{
	if(m_Object.m_hObject)
		return false;
	return true;
}


void ObjectMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	g_pClientDE->GetObjectPos(m_Object.m_hObject, pPos);
	g_pClientDE->GetObjectRotation(m_Object.m_hObject, pRot);
}


void ObjectMotion::ClearObject()
{
	m_Object.m_hObject = 0;
}


static OwnerPtrList<ObjectMotion>	g_ObjectMotions;		// 0x201bf278
static int							g_nObjectMotions;		// 0x201bf284

// Makes the list before the game starts.
class ObjectMotionInit
{
	public:

			ObjectMotionInit();		// 0x2006b1b0
};

static ObjectMotionInit	g_ObjectMotionInit;		// 0x201bf270


ObjectMotionInit::ObjectMotionInit()
{
	g_ObjectMotions.Create(1000);
}


void AddObjectMotion(ObjectMotion *pMotion)
{
	if(g_ObjectMotions.AddItem(pMotion))
		g_nObjectMotions++;
	else
		pMotion->ClearObject();
}


void RemoveObjectMotion(ObjectMotion *pMotion)
{
	g_ObjectMotions.RemoveItem(g_ObjectMotions.FindItem(pMotion));
}


bool RemoveObjectMotion(ObjectRef &object)
{
	bool bFound = false;

	for(int i=0; i < g_ObjectMotions.m_nItems; i++)
	{
		ObjectMotion *pMotion = g_ObjectMotions.m_pItems[i];
		if(pMotion->m_Object.m_hObject == object.m_hObject)
		{
			g_nObjectMotions--;
			pMotion->ClearObject();
			g_ObjectMotions.RemoveItem(i);
			i--;
			bFound = true;
		}
	}

	return bFound;
}


void ClearObjectMotions()
{
	g_ObjectMotions.m_nItems = 0;
}


void TermObjectMotions()
{
	g_ObjectMotions.m_nItems = 0;
}


BlendMotionInfo::BlendMotionInfo()
{
	m_fTime = 1.0f;
}


BlendMotion::BlendMotion()
{
	m_fLeft = 0.0f;
}


BlendMotion::~BlendMotion()
{
}


BlendMotion* CreateBlendMotion(BlendMotionInfo *pInfo)
{
	BlendMotion *pMotion = new BlendMotion;
	if(!pMotion)
		return 0;

	pMotion->m_vVel = pInfo->m_vVel;
	pMotion->m_vPos = pInfo->m_vPos;
	pMotion->m_vEndVel = pInfo->m_vEndVel;
	pMotion->m_fLeft = pInfo->m_fTime;
	pMotion->m_fTime = pInfo->m_fTime;
	return pMotion;
}


void BlendMotion::Update(float fTime)
{
	if(fTime > MAX_MOTION_STEP)
		fTime = MAX_MOTION_STEP;

	m_fLeft -= fTime;
	if(IsDone() == true)
		return;

	float fFraction = m_fLeft / m_fTime;
	DVector vVel;
	VEC_LERP(vVel, m_vEndVel, m_vVel, fFraction);
	VEC_ADDSCALED(m_vPos, m_vPos, vVel, fTime);
}


bool BlendMotion::IsDone()
{
	return m_fLeft < 0.0f;
}


void BlendMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	*pPos = m_vPos;
}


StaticMotion::StaticMotion()
{
}


StaticMotion::~StaticMotion()
{
}


StaticMotion* CreateStaticMotion(DVector *pPos, DRotation *pRot)
{
	StaticMotion *pMotion = new StaticMotion;
	if(!pMotion)
		return 0;

	pMotion->m_vPos = *pPos;
	ROT_COPY(pMotion->m_Rot, *pRot);
	return pMotion;
}


void StaticMotion::Update(float fTime)
{
}


bool StaticMotion::IsDone()
{
	return false;
}


void StaticMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	*pPos = m_vPos;
	ROT_COPY(*pRot, m_Rot);
}


TimedMotion::TimedMotion()
{
	m_fLeft = 0.0f;
}


TimedMotion::~TimedMotion()
{
}


TimedMotion* CreateTimedMotion(DVector *pPos, DRotation *pRot, float fTime)
{
	TimedMotion *pMotion = new TimedMotion;
	pMotion->m_vPos = *pPos;
	ROT_COPY(pMotion->m_Rot, *pRot);
	pMotion->m_fLeft = fTime;
	return pMotion;
}


void TimedMotion::Update(float fTime)
{
	m_fLeft -= fTime;
	StaticMotion::Update(fTime);
}


bool TimedMotion::IsDone()
{
	return m_fLeft <= 0.0f;
}


CenterMotionInfo::CenterMotionInfo()
{
	ZERO_VEC(m_vPos);
	ZERO_VEC(m_vVel);
	m_vAccel.x = 0.0f;
	m_vAccel.y = -1200.0f;
	m_vAccel.z = 0.0f;
	m_fTime = 0.0f;
}


CenterMotion::CenterMotion()
{
	ZERO_VEC(m_vDrift);
	ZERO_VEC(m_vPos);
	ZERO_VEC(m_vVel);
	ZERO_VEC(m_vAccel);
	m_fTime = 0.0f;
	m_fLeft = 0.0f;
}


CenterMotion::~CenterMotion()
{
}


CenterMotion* CreateCenterMotion(CenterMotionInfo *pInfo)
{
	CenterMotion *pMotion = new CenterMotion;
	if(!pMotion)
		return 0;

	VEC_COPY(pMotion->m_vPos, pInfo->m_vPos);
	VEC_COPY(pMotion->m_vVel, pInfo->m_vVel);
	VEC_COPY(pMotion->m_vAccel, pInfo->m_vAccel);
	VEC_COPY(pMotion->m_vDrift, pInfo->m_vDrift);
	VEC_COPY(pMotion->m_vCenter, pInfo->m_vCenter);
	VEC_SUB(pMotion->m_vOffset, pMotion->m_vPos, pMotion->m_vCenter);
	pMotion->m_fTime = pInfo->m_fTime;
	pMotion->m_fLeft = pInfo->m_fTime;
	return pMotion;
}


void CenterMotion::Update(float fTime)
{
	if(fTime > MAX_MOTION_STEP)
		fTime = MAX_MOTION_STEP;

	m_fLeft -= fTime;
	if(IsDone() == true)
		return;

	DVector vPos, vStep;
	VEC_ADD(vPos, m_vOffset, m_vCenter);
	VEC_MULSCALAR(vStep, m_vAccel, fTime);
	VEC_ADD(m_vVel, m_vVel, vStep);
	VEC_MULSCALAR(vStep, m_vVel, fTime);
	VEC_ADD(m_vPos, vPos, vStep);
	VEC_MULSCALAR(vStep, m_vDrift, fTime);
	VEC_ADD(m_vPos, m_vPos, vStep);
	VEC_SUB(m_vOffset, m_vPos, m_vCenter);
}


bool CenterMotion::IsDone()
{
	if(m_fLeft <= 0.0f)
		return true;
	return false;
}


void CenterMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	VEC_COPY(*pPos, m_vPos);
}


OffsetMotion::OffsetMotion()
{
	m_pMotion = 0;
	m_pTarget = 0;
	m_fFraction = 1.0f;
}


OffsetMotion::~OffsetMotion()
{
	if(m_pMotion)
	{
		delete m_pMotion;
		m_pMotion = 0;
	}
}


void OffsetMotion::Update(float fTime)
{
	m_pMotion->Update(fTime);
}


bool OffsetMotion::IsDone()
{
	return m_pMotion->IsDone();
}


void OffsetMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	m_pMotion->GetPos(pPos, pRot);
	VEC_ADD(*pPos, *pPos, m_vOffset);

	DVector vDelta;
	VEC_SUB(vDelta, *m_pTarget, m_vOffset);
	float fFraction = m_fFraction;
	VEC_MULSCALAR(vDelta, vDelta, fFraction);
	VEC_ADD(*pPos, *pPos, vDelta);
}


OffsetMotion* CreateOffsetMotion(Motion *pMotion, DVector *pOffset, DVector *pTarget, float fFraction)
{
	if(!pMotion)
		return 0;
	if(!pTarget)
		return 0;

	if(fFraction < 0.0f)
		fFraction = 0.0f;
	else if(fFraction > 1.0f)
		fFraction = 1.0f;

	OffsetMotion *pNew = new OffsetMotion;
	pNew->m_pMotion = pMotion;
	pNew->m_vOffset = *pOffset;
	pNew->m_pTarget = pTarget;
	pNew->m_fFraction = fFraction;
	return pNew;
}


AccelMotionInfo::AccelMotionInfo()
{
}


AccelMotion::AccelMotion()
{
}


AccelMotion::~AccelMotion()
{
}


AccelMotion* CreateAccelMotion(AccelMotionInfo *pInfo)
{
	AccelMotion *pMotion = new AccelMotion;
	if(!pMotion)
		return 0;

	pMotion->m_vPos = pInfo->m_vPos;
	pMotion->m_vVel = pInfo->m_vDir * pInfo->m_fSpeed;
	pMotion->m_fTime = pInfo->m_fTime;
	pMotion->m_fLeft = pInfo->m_fTime;
	pMotion->m_vAccel = pInfo->m_vAccel;
	return pMotion;
}


void AccelMotion::Update(float fTime)
{
	m_fLeft -= fTime;
	m_vVel += m_vAccel * fTime;
	m_vPos += m_vVel * fTime;
}


bool AccelMotion::IsDone()
{
	return m_fLeft <= 0.0f;
}


void AccelMotion::GetPos(DVector *pPos, DRotation *pRot)
{
	*pPos = m_vPos;
}


Motion::~Motion()
{
}
