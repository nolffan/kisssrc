// Gib.cpp -- CGib, a part of a body or a model that flies, bounces and fades.
//
// object.lto 0x100db370 to 0x100dbd60.

#include <math.h>
#include "Gib.h"
#include "Gibs.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "ObjectFlags.h"
#include "BossCommon.h"
#include "Random.h"
#include "Print.h"

#define GIB_LIFETIME		3.0f
#define GIB_STOPSPEED		125.0f
#define SPLAT_DISTANCE		4.0f

#define SURFACE_SPLAT		8


BEGIN_CLASS(CGib)
END_CLASS_DEFAULT_FLAGS(CGib, CBaseClass, NULL, NULL, CF_HIDDEN)

IMPLEMENT_CREATE(CGib)


CGib::CGib(DBYTE nType) : CBaseClass(nType)
{
	m_fAlpha = 1.0f;
	m_hOwner = 0;
	m_bStartFade = true;
	m_fFadeTime = 0.0f;
	m_bMoving = true;
	VEC_INIT(m_vSplat);
	m_nBlood = BLOOD_RED;
	m_bBounced = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGib::~CGib   [0x100db520]
// ----------------------------------------------------------------------- //
CGib::~CGib()
{
}


CGib* CreateGib(ObjectCreateStruct *pStruct, HOBJECT hOwner, DVector *pPos, DRotation *pRot, DVector *pVel, int nBlood)
{
	CGib *pGib = CGib::Create(pStruct);
	if(pGib)
	{
		ObjectMessage msg(pGib);
		msg.WriteByte(4);
		if(nBlood == BLOOD_GREEN)
			msg.WriteByte(3);
		else
			msg.WriteByte(0);
		msg.SetSFXMessage();

		g_pServerDE->Physics()->SetVelocity(pGib->m_hObject, pVel);
		pGib->m_hOwner = hOwner;
		g_pServerDE->SetObjectPos(pGib->m_hObject, pPos);
		g_pServerDE->SetObjectRotation(pGib->m_hObject, pRot);
		pGib->m_nBlood = nBlood;
	}
	return pGib;
}


void CGib::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	*pCreate->m_pFlags = 0x30009;
}


void CGib::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	SetClipFlags(0);
	SetClipToFlags(0x4001);
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
	m_fEndTime = g_pServerDE->GetTime() + GIB_LIFETIME;
	g_pServerDE->SetNextUpdate(m_hObject, GIB_LIFETIME);
}


void CGib::Update()
{
	float fTime = g_pServerDE->GetTime();

	if(m_bBounced == true)
	{
		float fNext = m_fEndTime - fTime;
		m_bBounced = false;
		if(fNext <= 0.0f)
			fNext = 0.001f;
		g_pServerDE->SetNextUpdate(m_hObject, fNext);
		DDWORD dwFlags2 = g_pServerDE->GetObjectFlags2(m_hObject) & ~2;
		g_pServerDE->SetObjectFlags2(m_hObject, dwFlags2);
		if(g_pServerDE->GetObjectFlags(m_hObject) & FLAG_VISIBLE)
			return;
	}

	if(m_bStartFade == true)
	{
		m_bStartFade = false;
		m_fFadeTime = fTime;
	}

	float fAlpha = 1.0f - (fTime - m_fFadeTime);
	m_fAlpha = fAlpha;
	if(fAlpha > 0.01f)
	{
		g_pServerDE->SetObjectColor(m_hObject, 0.0f, 0.0f, 0.0f, fAlpha);
		g_pServerDE->SetNextUpdate(m_hObject, 0.05f);
	}
	else
		g_pServerDE->RemoveObject(m_hObject);
}


// The point where the line goes through the plane of the surface.
inline bool HitPlane(DVector *pStart, DVector *pEnd, DPlane *pPlane, DVector *pHit)
{
	static DVector vDir;

	VEC_SUB(vDir, *pEnd, *pStart);

	DVector vPoint;
	VEC_MULSCALAR(vPoint, pPlane->m_Normal, pPlane->m_Dist);

	float fDot = VEC_DOT(vDir, pPlane->m_Normal);
	float fDist = VEC_DOT(*pStart, pPlane->m_Normal) - VEC_DOT(vPoint, pPlane->m_Normal);
	if(fDot == 0.0f)
		return fDist == 0.0f;

	float t = -(fDist / fDot);
	if(t < 0.0f || t > 1.0f)
		return false;

	pHit->x = t * vDir.x + pStart->x;
	pHit->y = t * vDir.y + pStart->y;
	pHit->z = t * vDir.z + pStart->z;
	return true;
}


void CGib::TouchNotify(ObjectRef hObject, float fForce)
{
	if(!m_bMoving)
		return;

	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);
	if(!info.m_hObject)
	{
		DebugPrintf("CGIB:TouchNotify:  NULL object");
		return;
	}

	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
		return;

	if(info.m_hObject == m_hOwner)
	{
		DebugPrintf("  hit owner");
		return;
	}

	if(!(g_pServerDE->GetObjectFlags(info.m_hObject) & FLAG_SOLID))
	{
		if(info.m_hObject != g_pServerDE->GetWorldObject())
			return;
	}

	DVector vVel;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	float fSpeed = VEC_MAG(vVel);
	if(fSpeed < GIB_STOPSPEED && info.m_Plane.m_Normal.y > 0.5f)
	{
		g_pPhysicsLT->SetVelocity(m_hObject, &g_vZero);
		g_pPhysicsLT->SetAcceleration(m_hObject, &g_vZero);
		g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
		g_pServerDE->SetObjectFlags(m_hObject, g_pServerDE->GetObjectFlags(m_hObject) & ~(FLAG_GRAVITY | FLAG_TOUCH_NOTIFY));
		m_bMoving = false;
		return;
	}

	DVector vDir, vNew;
	float fInv = 1.0f / fSpeed;
	VEC_MULSCALAR(vVel, vVel, fInv);
	vDir = vVel;
	float fDot = VEC_DOT(vVel, info.m_Plane.m_Normal);
	vNew = vDir - info.m_Plane.m_Normal * fDot * 2.0f;
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	fSpeed *= 0.5f;
	VEC_MULSCALAR(vNew, vNew, fSpeed);
	g_pPhysicsLT->SetVelocity(m_hObject, &vNew);

	g_pServerDE->SetObjectFlags2(m_hObject, g_pServerDE->GetObjectFlags2(m_hObject) | 2);
	m_bBounced = true;
	g_pServerDE->SetNextUpdate(m_hObject, 0.05f);

	if(m_nBlood && info.m_hObject == g_pServerDE->GetWorldObject())
	{
		DVector vPos, vEnd, vHit;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		VEC_MULSCALAR(vEnd, vVel, 128.0f);
		VEC_ADD(vEnd, vPos, vEnd);
		VEC_INIT(vHit);

		if(HitPlane(&vPos, &vEnd, &info.m_Plane, &vHit))
		{
			if(VEC_DIST(vHit, m_vSplat) > SPLAT_DISTANCE)
			{
				char *pSprite;
				if(m_nBlood == BLOOD_GREEN)
					pSprite = g_GreenSplats[RandomInt(0, NUM_GREENSPLATS-1)];
				else
					pSprite = g_RedSplats[RandomInt(0, NUM_SPLATS-1)];
				AddSurfaceSprite(info.m_hPoly, &info.m_Plane.m_Normal, SURFACE_SPLAT, &vHit, pSprite);
				m_vSplat = vHit;
			}
		}
	}
}
