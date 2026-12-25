// Crosshair.cpp -- the crosshair, and the object that it is on.
//
// cshell.dll 0x200e2d40 to 0x200e3fb0. The names are ours.

#include <math.h>
#include "Crosshair.h"
#include "ClientShell.h"
#include "ConVar.h"
#include "DisplayMgr.h"
#include "Projection.h"
#include "RayCast.h"
#include "Settings.h"
#include "ShellParts.h"
#include "Trace.h"

extern DDWORD		g_nFrame;					// 0x201d2f98

// Where the trace ended, and the position of it on the screen.
static DVector	s_vAim;						// 0x201d89e0
static float	s_fAimY;					// 0x201d89ec
static float	s_fAimX;					// 0x201d89f0
float			g_fAimAngle;				// 0x201d89f4: the angle of the aim over the center, in degrees

static bool		s_bShow = true;				// 0x20123f88

// Nothing uses the last set.
static char *s_PictureNames[(NUM_CROSSHAIR_SETS+1) * NUM_CROSSHAIRS] =		// 0x20123f8c
{
	"", 0, 0, 0, 0, 0, 0, 0,
	"interface/crosshairs/default/neutral.pcx",
	"interface/crosshairs/default/target_near.pcx",
	"interface/crosshairs/default/target_near_center.pcx",
	"interface/crosshairs/default/target_locked.pcx",
	"interface/crosshairs/default/target_locked_center.pcx",
	"interface/crosshairs/default/clue_near.pcx",
	"interface/crosshairs/default/clue_locked.pcx",
	"interface/crosshairs/default/timer.pcx",
	"interface/crosshairs/triangle/neutral.pcx",
	"interface/crosshairs/triangle/target_near.pcx",
	"interface/crosshairs/triangle/target_near_center.pcx",
	"interface/crosshairs/triangle/target_locked.pcx",
	"interface/crosshairs/triangle/target_locked_center.pcx",
	"interface/crosshairs/triangle/clue_near.pcx",
	"interface/crosshairs/triangle/clue_locked.pcx",
	"interface/crosshairs/triangle/timer.pcx",
	"interface/crosshairs/custom/neutral.pcx",
	"interface/crosshairs/custom/target_near.pcx",
	"interface/crosshairs/custom/target_near_center.pcx",
	"interface/crosshairs/custom/target_locked.pcx",
	"interface/crosshairs/custom/target_locked_center.pcx",
	"interface/crosshairs/custom/clue_near.pcx",
	"interface/crosshairs/custom/clue_locked.pcx",
	"interface/crosshairs/custom/timer.pcx"
};


void HideCrosshair()
{
	s_bShow = false;
}


void ShowCrosshair()
{
	s_bShow = true;
}


void Crosshair::Draw()
{
	float fTargetX, fTargetY;
	int x, y;

	ReadVar();
	FindTarget();
	GetTargetPos(&fTargetX, &fTargetY);

	CrosshairPicture *pPicture = GetPicture();
	if(!pPicture)
		return;

	HSURFACE hScreen = m_hScreen = g_pClientDE->GetScreenSurface();

	if(g_fAimAngle != 0.0f)
	{
		x = ((int)s_fAimX - (int)(pPicture->m_nWidth / 2) + 1) & 0xfffe;
		y = ((int)s_fAimY - (int)(pPicture->m_nHeight / 2)) & 0xfffe;
	}
	else
	{
		x = (DDWORD)(m_rcScreen.right - pPicture->m_nWidth) / 2;
		y = (DDWORD)(m_rcScreen.bottom - pPicture->m_nHeight) / 2;
	}

	if(s_bShow)
		g_pClientDE->DrawSurfaceToSurfaceTransparent(hScreen, pPicture->m_hSurface, 0, x, y, pPicture->m_hTransparent);

	// The next picture goes to the center of the target if that is near.
	float fOffsetX = fTargetX - x;
	float fOffsetY = fTargetY - y;
	if((fOffsetX < 0.0f ? -fOffsetX : fOffsetX) > 40.0f || (fOffsetY < 0.0f ? -fOffsetY : fOffsetY) > 40.0f)
	{
		fOffsetY = 0.0f;
		fOffsetX = 0.0f;
	}

	if(s_bShow)
	{
		switch(m_nTarget)
		{
			case CROSSHAIR_TARGET_NEAR:
			case CROSSHAIR_TARGET_LOCKED:
				pPicture++;
				g_pClientDE->DrawSurfaceToSurfaceTransparent(m_hScreen, pPicture->m_hSurface, 0,
					x + (int)fOffsetX, y + (int)fOffsetY, pPicture->m_hTransparent);
				break;
		}
	}
}


Crosshair::Crosshair()
{
	for(int i=0; i < NUM_CROSSHAIR_SETS * NUM_CROSSHAIRS; i++)
	{
		CrosshairPicture *pPicture = &m_Pictures[0][i];
		pPicture->m_hSurface = 0;
		pPicture->m_nHeight = 0;
		pPicture->m_nWidth = 0;
		pPicture->m_hTransparent = 0;
	}

	m_hTraceObject = 0;
	m_hTarget = 0;
	g_pCommonLT->SetConVar2("show_trace_obj", "0", 0);
	g_pCommonLT->SetConVar2("move_trace_obj", "1", 0);
	m_hTraceObject = 0;
	Init();
}


void Crosshair::Init()
{
	for(int nSet=0; nSet < NUM_CROSSHAIR_SETS; nSet++)
	{
		for(int i=0; i < NUM_CROSSHAIRS; i++)
		{
			CrosshairPicture *pPicture = &m_Pictures[nSet][i];
			pPicture->m_pName = s_PictureNames[nSet * NUM_CROSSHAIRS + i];
			pPicture->m_hSurface = 0;
			pPicture->m_nWidth = 0;
			pPicture->m_nHeight = 0;
		}
	}

	m_nSet = 0;
	m_hTarget = 0;
	m_nTarget = 0;
	m_fNextTime = 0.0f;
}


bool Crosshair::LoadSet(int nSet)
{
	for(int i=0; i < NUM_CROSSHAIRS; i++)
	{
		if(!m_Pictures[nSet][i].Load())
		{
			UnloadSet(nSet);
			return false;
		}
	}
	return true;
}


void Crosshair::UnloadSet(int nSet)
{
	for(int i=0; i < NUM_CROSSHAIRS; i++)
		m_Pictures[nSet][i].Unload();
}


bool CrosshairPicture::Load()
{
	m_hSurface = g_pClientDE->CreateSurfaceFromBitmap(m_pName);
	if(!m_hSurface)
		return false;

	m_hTransparent = g_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);
	g_pClientDE->GetSurfaceDims(m_hSurface, &m_nWidth, &m_nHeight);
	g_pClientDE->OptimizeSurface(m_hSurface, m_hTransparent);
	return true;
}


void CrosshairPicture::Unload()
{
	if(m_hSurface)
	{
		g_pClientDE->DeleteSurface(m_hSurface);
		m_hSurface = 0;
	}
}


void Crosshair::ReadVar()
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("c_crosshair");
	int nSet = hVar ? (int)g_pCommonLT->GetVarValueFloat(hVar) : 0;

	if(m_nSet != nSet && nSet < NUM_CROSSHAIR_SETS && nSet >= 0)
	{
		m_nSet = nSet;
		if(nSet == 0)
			UnloadSet(0);
		else if(!LoadSet(nSet))
			m_nSet = 0;
	}
}


void Crosshair::SetTarget(int nTarget, HLOCALOBJ hObj)
{
	m_nTarget = nTarget;
	m_hTarget = hObj;
}


CrosshairPicture* Crosshair::GetPicture()
{
	if(!m_hTarget)
		return &m_Pictures[m_nSet][0];

	DVector vCamera, vTarget;
	float fWidth, fHeight;

	g_pClientShell->GetCameraPos(&vCamera);
	g_pClientDE->GetObjectPos(m_hTarget, &vTarget);

	// The result is not used.
	float fDist = VEC_DIST(vTarget, vCamera);
	GetViewSize(fDist, &fWidth, &fHeight);

	return &m_Pictures[m_nSet][m_nTarget];
}


static inline void GetView(int *pWidth, int *pHeight, float *pFovX, float *pFovY)
{
	*pWidth = g_pClientShell->m_pDisplay->m_nWidth;
	*pHeight = g_pClientShell->m_pDisplay->m_nHeight;
	*pFovX = 0.0f;
	*pFovY = 0.0f;
	if(g_pClientShell->m_hCamera)
		g_pClientDE->GetCameraFOV(g_pClientShell->m_hCamera, pFovX, pFovY);
}


void Crosshair::GetViewSize(float fDist, float *pWidth, float *pHeight)
{
	DDWORD nWidth = g_pClientShell->m_pDisplay->m_nWidth;
	DDWORD nHeight = g_pClientShell->m_pDisplay->m_nHeight;
	float fFovX = 0.0f;
	float fFovY = 0.0f;
	if(g_pClientShell->m_hCamera)
		g_pClientDE->GetCameraFOV(g_pClientShell->m_hCamera, &fFovX, &fFovY);

	float fHalfX = fFovX * 0.5f;
	float fHalfY = fFovY * -0.5f;

	*pHeight = (float)tan(fHalfY) * fDist * 2.0f / nHeight;
	*pHeight = *pHeight < 0.0f ? -*pHeight : *pHeight;
	*pWidth = (float)tan(fHalfX) * fDist * 2.0f / nWidth;
	*pWidth = *pWidth < 0.0f ? -*pWidth : *pWidth;
}


static DBOOL FilterNotPlayer(HOBJECT hObj, void *pUserData)		// 0x200e3360
{
	if(!hObj)
		return DFALSE;
	if(hObj == (HOBJECT)pUserData)
		return DFALSE;
	if(hObj == g_pClientDE->GetClientObject())
		return DFALSE;
	return DTRUE;
}


#define AIM_LENGTH		3000.0f
#define NUM_AIM_TRACES	5

// Five traces: the center, and the corners of a square of 50 units. The object
// in the center is locked, the others are near.
void Crosshair::FindTarget()
{
	float offsets[NUM_AIM_TRACES][2] =
	{
		{0.0f, 0.0f},
		{0.0f, 25.0f},
		{0.0f, -25.0f},
		{25.0f, 0.0f},
		{-25.0f, 0.0f}
	};

	if(g_pClientDE->GetTime() < m_fNextTime)
		return;
	m_fNextTime = g_pClientDE->GetTime() + 0.05f;

	float fAngle = m_nSet == 0 ? 0.0f : g_fAimAngle;

	m_nTarget = -1;
	m_hTarget = 0;

	DVector vCamera, vForward, vUp, vRight, vFrom;
	Rotation rCamera;

	g_pClientShell->GetCameraPos(&vCamera);
	g_pClientShell->GetCameraRotation(&rCamera);
	g_pClientDE->EulerRotateX(&rCamera, (float)(-fAngle * MATH_PI) * (1.0f/180.0f));
	rCamera.GetVectors(&vForward, &vUp, &vRight);

	HLOCALOBJ hLocked = 0;
	int nLocked = -1;
	float fLockedDist = 10000.0f;
	HLOCALOBJ hNear = 0;
	int nNear = -1;

	s_vAim = vCamera + vForward * 20000.0f;

	for(int i=0; i < NUM_AIM_TRACES; i++)
	{
		vFrom = vCamera + vRight * offsets[i][0] + vUp * offsets[i][1];

		RayHit hit;
		hit.Cast(vFrom, vForward, AIM_LENGTH, INTERSECT_OBJECTS | INTERSECT_HPOLY, FilterNotPlayer, 0, 0x6007);
		HLOCALOBJ hObj = hit.m_hObject;

		if(i == 0)
		{
			if(GetVarFloat("show_trace_obj") != 0.0f)
			{
				if(!m_hTraceObject)
				{
					ObjectCreateStruct ocs;
					INIT_OBJECTCREATESTRUCT(ocs);
					ocs.m_ObjectType = OT_SPRITE;
					ocs.m_Flags = FLAG_VISIBLE;
					strcpy(ocs.m_Filename, "sprites/flares/whiteflare.spr");
					m_hTraceObject = MakeObject(&ocs);
				}
				if(m_hTraceObject && GetVarFloat("move_trace_obj") != 0.0f)
				{
					DVector vPos = hit.m_vPoint;
					g_pClientDE->SetObjectPos(m_hTraceObject, &vPos);
				}
			}
			else if(m_hTraceObject)
			{
				DeleteHooked(m_hTraceObject);
			}
		}

		HLOCALOBJ hWorld;
		g_pPhysicsLT->GetWorldObject(&hWorld);
		if(hObj == hWorld)
		{
			// The weapons aim at the hit, but not nearer than 100 units.
			DVector vAim = hit.m_fDist < 100.0f ? vFrom + vForward * 100.0f : hit.m_vPoint;
			if(i == 0 && g_pClientShell->m_pWeaponMgr)
				g_pClientShell->m_pWeaponMgr->m_vAimPoint = vAim;
			continue;
		}

		DDWORD dwFlags = g_pClientDE->GetObjectUserFlags2(hObj);
		int nTarget = -1;
		if(dwFlags & 0x40000000)
			nTarget = i == 0 ? CROSSHAIR_TARGET_LOCKED : CROSSHAIR_TARGET_NEAR;
		else if(dwFlags & 0x80000000)
			nTarget = i == 0 ? CROSSHAIR_CLUE_LOCKED : CROSSHAIR_CLUE_NEAR;

		switch(nTarget)
		{
			case CROSSHAIR_TARGET_NEAR:
			case CROSSHAIR_TARGET_LOCKED:
				if(nLocked != CROSSHAIR_TARGET_LOCKED)
				{
					hLocked = hObj;
					nLocked = nTarget;
					fLockedDist = hit.m_fDist;
				}
				break;
			case CROSSHAIR_CLUE_NEAR:
			case CROSSHAIR_CLUE_LOCKED:
				if(nNear != CROSSHAIR_CLUE_LOCKED)
				{
					hNear = hObj;
					nNear = nTarget;
				}
				break;
		}

		if(i == 0 && g_pClientShell->m_pWeaponMgr)
		{
			if(dwFlags & 0xc0000000)
				hit.Cast(vFrom, vForward, AIM_LENGTH, INTERSECT_OBJECTS | INTERSECT_HPOLY, FilterNotPlayer, 0, 0x6003);
			g_pClientShell->m_pWeaponMgr->m_vAimPoint = hit.m_vPoint;
		}
	}

	if(nLocked != -1)
	{
		m_nTarget = nLocked;
		m_hTarget = hLocked;
		m_fTargetDist = fLockedDist;
	}
	else if(nNear != -1)
	{
		m_nTarget = nNear;
		m_fTargetDist = fLockedDist;
		m_hTarget = hNear;
	}
}


void Crosshair::GetTargetPos(float *pX, float *pY)
{
	*pY = 0.0f;
	*pX = 0.0f;
	if(!g_nFrame)
		return;

	int nWidth = g_pClientShell->m_pDisplay->m_nWidth;
	int nHeight = g_pClientShell->m_pDisplay->m_nHeight;
	float fFovX = 0.0f;
	float fFovY = 0.0f;
	if(g_pClientShell->m_hCamera)
		g_pClientDE->GetCameraFOV(g_pClientShell->m_hCamera, &fFovX, &fFovY);

	Projection projection;
	projection.Init(nWidth, nHeight, 0, 0, fFovX * 180.0f * (1.0f/MATH_PI), fFovY * 180.0f * (1.0f/MATH_PI));

	DVector vCamera, vView;
	Rotation rCamera;
	g_pClientShell->GetCameraPos(&vCamera);
	g_pClientShell->GetCameraRotation(&rCamera);
	projection.SetCamera(&rCamera, &vCamera);
	projection.Project(&s_vAim, &s_fAimX, &s_fAimY, &vCamera);

	// Setting 14 is c_AutoAim.
	if((m_nTarget == CROSSHAIR_TARGET_LOCKED || m_nTarget == CROSSHAIR_TARGET_NEAR) &&
		(DBYTE)g_pSettings->m_Group0444[14].m_fValue)
	{
		DVector vTarget, vMin, vMax;
		g_pClientDE->GetObjectPos(m_hTarget, &vTarget);
		g_pPhysicsLT->GetObjectDims(m_hTarget, &vMin, &vMax);
		vTarget.y += vMax.y * 0.8f;
		projection.Project(&vTarget, pX, pY, &vView);
	}
}
