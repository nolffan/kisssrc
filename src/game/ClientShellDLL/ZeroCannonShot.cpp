// ZeroCannonShot.cpp -- the ice gun, and its shot.
//
// cshell.dll 0x20098dc0 to 0x2009b7c0. The names are ours.

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "ZeroCannonShot.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "FormatString.h"
#include "PlayerDecls.h"
#include "Random.h"
#include "Trace.h"
#include "Sound.h"
#include "VectorNorm.h"
#include "WeaponMgr.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/frametime.h"
#endif

typedef char CheckZeroCannon[sizeof(ZeroCannonClientWeapon) == 0x3c0 ? 1 : -1];
typedef char CheckZeroCannonShot[sizeof(ZeroCannonShot) == 0x180 ? 1 : -1];

#define NUM_SMOKE_NODES			3
#define ZEROCANNON_RAYS			4
#define ZEROCANNON_RANGE		2000.0f
#define KEYFLAGS_ATTACK			0x17		// of ClientWeapon::m_nKeyFlags

// The flags of a hit.
#define HIT_MARK				0x01		// the ray ends on the world
#define HIT_CHARACTER			0x02
#define HIT_BACK				0x08		// the ray goes back
#define HIT_FIRST				0x10		// the first ray
#define HIT_METAL				0x20
#define HIT_RICOCHET			0x40

static DVector s_vSmokeNodes[NUM_SMOKE_NODES];		// 0x201c0db8


// The direction after the hit of a surface.
inline DVector GetReflected(DVector &vDir, DVector &vNormal)
{
	float fDot = ((Vector3*)&vDir)->DotPtr(&vNormal);
	return vDir - vNormal * DVector(fDot) * 2.0f;
}


ZeroCannonClientWeapon::ZeroCannonClientWeapon(CClientShell *pShell)
{
	m_pType = &g_ZeroCannon;
	SetShell(pShell);
	m_pCanvas = 0;
}


ZeroCannonClientWeapon::~ZeroCannonClientWeapon()
{
	HideLight();
}


void ZeroCannonClientWeapon::HideLight()
{
	ClientWeapon::HideLight();
	StopSound(m_pType->m_pSounds[4]);
	StopSound(m_pType->m_pSounds[5]);
	StopSound(m_pType->m_pSounds[2]);
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
}


void ZeroCannonClientWeapon::HideMuzzle()
{
	ClientWeapon::HideMuzzle();
	m_Model.HideNode("node6", true);
	m_Model.HideNode("node7", true);
}


// The second model is the ice on the gun.
bool ZeroCannonClientWeapon::Create()
{
	if(!ClientWeapon::Create())
		return false;

	ObjectCreateStruct create;
	create.m_ObjectType = OT_MODEL;
	create.m_Flags = 0x80040;
	create.m_Scale = m_pType->m_Unknown20;
	strcpy(create.m_Filename, m_pType->m_pModels[2].m_pModel);
	if(m_pType->m_pModels[2].m_pSkin)
		strcpy(create.m_SkinName, m_pType->m_pModels[2].m_pSkin);
	m_Model2.m_hObject = MakeObject(&create);
	return m_Model2.m_hObject ? true : false;
}


bool ZeroCannonClientWeapon::Select(int nWeapon, bool bSend)
{
	if(!ClientWeapon::Select(nWeapon, bSend))
		return false;
	HideLight();
	return true;
}


bool ZeroCannonClientWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;

	if(!m_pCanvas)
	{
		DVector vPos;
		DRotation rRot;
		g_pClientDE->GetObjectPos(m_Model, &vPos);
		g_pClientDE->GetObjectRotation(m_Model, &rRot);
		m_pCanvas = CreateCanvas(&vPos, &rRot, m_pType->m_pSprites[4], 0x2d1, DrawCanvas, 0x100);
	}
	m_Unknown320 = 0;
	m_LoopTimer.SetActive(false);
	m_IdleTimer.SetActive(false);
	m_AimTimer.SetActive(false);
	m_Unknown3ac = 1.0f;
	m_nKeyFlags = 0;
	m_fGlow = 0.0f;
	m_fGlowSpeed = 0.5f;
	m_fSmokeTime = g_pClientDE->GetTime();
	m_bSmoke = g_pClientShell->m_pWeaponMgr->m_bShow;
	return true;
}


bool ZeroCannonClientWeapon::Attack()
{
	m_IdleTimer.SetActive(false);
	m_SteamTimer.SetActive(false);
	m_LoopTimer.SetActive(false);
	m_nKeyFlags &= ~KEYFLAGS_ATTACK;

	m_Unknown58 -= (float)cos(DEG_TO_RAD(m_fKick)) * 0.75f;
	if(m_Unknown58 < -2.0f)
		m_Unknown58 = -2.0f;

	if(!m_bAttacking)
		m_AimTimer.Start(3.0f);
	if(!m_bFirstShot && !m_bAttack)
		m_bFirstShot = true;
	return ClientWeapon::Attack();
}


void ZeroCannonClientWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	ClientWeapon::Update(fTime, pPos, pRot);

	if(m_bAttacking)
	{
#ifdef KISSSRC_MODERN
		m_fKick += ModernFrames(fTime) * 20.0f;
#else
		m_fKick += 20.0f;
#endif
		if(m_fKick > 84.0f)
			m_fKick = 84.0f;
	}
	else
	{
		m_fKick = 0.0f;
		if(m_Unknown58 < 0.0f)
		{
#ifdef KISSSRC_MODERN
			m_Unknown58 += ModernFrames(fTime) * 0.25f;
#else
			m_Unknown58 += 0.25f;
#endif
			if(m_Unknown58 > 0.0f)
				m_Unknown58 = 0.0f;
		}
	}

	if(m_LoopTimer.IsDone(fTime))
		g_pClientDE->SetModelLooping(m_Model, DFALSE);
	if(m_SteamTimer.IsDone(fTime))
	{
		PlayAnim(m_Model.m_hObject, false, m_nModel, 6);
		PlaySound(RandomInt(1) + 6, 1, 0);
	}
	UpdateSmoke();

	m_fGlow += fTime * m_fGlowSpeed;
	if(m_fGlow > 1.0f)
	{
		m_fGlow = 1.0f;
		m_fGlowSpeed = -m_fGlowSpeed;
	}
	else if(m_fGlow < 0.0f)
	{
		m_fGlow = 0.0f;
		m_fGlowSpeed = -m_fGlowSpeed;
	}
	g_pClientDE->SetObjectColor(m_Model2, 1.0f, 1.0f, 1.0f, m_fGlow * 0.9f);
	m_AimTimer.Update(fTime);
}


void ZeroCannonClientWeapon::UpdateAlways(float fTime)
{
	if(m_pCanvas)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_Model, &vPos);
		Rotation rRot;
		g_pClientDE->GetObjectRotation(m_Model, &rRot);
		m_pCanvas->Move(&vPos, &rRot, fTime);
	}
}


void ZeroCannonClientWeapon::Show(bool bShow)
{
	ClientWeapon::Show(bShow);
	m_bSmoke = bShow;
	if(m_pCanvas)
		m_pCanvas->Clear();
}


void ZeroCannonClientWeapon::OnAnimEnd()
{
	switch(m_nAnim)
	{
		case 2:
			StopSound(m_pType->m_pSounds[5]);
			PlayAnim(m_Model.m_hObject, false, m_nModel, 5);
			m_nKeyFlags &= ~KEYFLAGS_ATTACK;
			break;
	}
}


void ZeroCannonClientWeapon::StopAttack(bool b)
{
	ClientWeapon::StopAttack(b);
	StopSound(m_pType->m_pSounds[2]);
	m_nKeyFlags |= KEYFLAGS_ATTACK;
	if(!m_LoopTimer.IsActive())
	{
		if(b)
		{
			g_pClientDE->SetModelLooping(m_Model, DFALSE);
			g_pClientDE->SetModelLooping(m_Model2, DFALSE);
			m_nAnim = NO_ANIM;
		}
		else
			m_LoopTimer.Start(0.4f);
	}
	m_IdleTimer.Start(RandomInt(2) + 2.0f);
	PlaySound(15, 1, 0);
	m_SteamTimer.Start(Random(10.0f, 20.0f));
}


void ZeroCannonClientWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	AimFrame aim(&vPos, &rRot);
	float fAngle;
	if(m_AimTimer.IsActive() && !m_bFirstShot)
		fAngle = (1.0f - m_AimTimer.GetFraction()) * 6.0f;
	else
	{
		m_bFirstShot = false;
		fAngle = 0.0f;
	}
	m_Unknown310 = (fAngle != 0.0f);

	Rotation rAim = rRot;
	AimAtTarget(aim.m_vPos, &rAim);
	AimFrame frame(&aim.m_vPos, &rAim);
	char nID;
	if(g_pClientShell->IsNetClient())
	{
		frame.Spread(m_pType->m_vSpread, fAngle, m_pType->m_Unknown14);
		FireRays(&frame);
		nID = NO_SHOT_ID;
	}
	else
	{
		TraceInfo hit;
		frame.Spread(m_pType->m_vSpread, fAngle, m_pType->m_Unknown14);
		hit.TraceDir(frame.m_vPos, frame.m_vForward, ZEROCANNON_RANGE, INTERSECT_OBJECTS | 0x04, FilterObject, m_Model, 0x40c3);
		DBYTE nClient = g_NetClient.m_nID;
		Shot *pShot = ShotMgr::AddShot(&g_ShotMgr, 0, SHOT_ZEROCANNON, false, NO_SHOT_ID, nClient,
			aim.m_vPos, hit.m_vPoint, hit.m_Plane.m_Normal, 0, HIT_BACK);
		nID = pShot ? pShot->m_nID : NO_SHOT_ID;
	}
	ClientWeapon::Fire(nID, frame.m_vPos, frame.m_rRot);
}


void ZeroCannonClientWeapon::UpdateSmoke()
{
	Rotation rRots[NUM_SMOKE_NODES];
	char *pNodes[NUM_SMOKE_NODES] = {"node1", "node6", "node7"};
	for(int i=0; i < NUM_SMOKE_NODES; i++)
	{
		char *pNode = m_Model.FindNode(pNodes[i]);
		if(pNode)
			g_pClientDE->GetModelNodeTransform(m_Model, pNode, &s_vSmokeNodes[i], &rRots[i]);
	}

	float fTime = g_pClientDE->GetFrameTime();
	if(fTime > 1.0f)
		fTime = 1.0f;

	if(m_nAnim == m_nAttackAnim)
	{
		int nSmoke = (int)(fTime * 80.0f);
		if(nSmoke)
		{
			while(nSmoke--)
			{
				// Retail bug: the position and the rotation are of the node before the node of the smoke.
				int nNode = RandomInt(1);
				AddNodeSmoke(s_vSmokeNodes[nNode], rRots[nNode], nNode + 1);
			}
			m_fSmokeTime = g_pClientDE->GetTime();
		}
	}
	else
	{
		int nSmoke = (int)(fTime * 40.0f);
		if(!nSmoke)
			nSmoke = 1;
		while(nSmoke--)
			AddBarrelSmoke(s_vSmokeNodes[0], rRots[0]);
		m_fSmokeTime = g_pClientDE->GetTime();
	}
}


// The smoke follows the node. The number of the node is 0x28 bytes after the point.
static void GetSmokeNodePos(DVector *pPos)		// 0x2009a020
{
	*pPos = s_vSmokeNodes[((int*)pPos)[10]];
}


void ZeroCannonClientWeapon::AddBarrelSmoke(DVector vPos, Rotation rRot)
{
	if(!m_bSmoke)
		return;

	DVector vDir;
	rRot.GetForward(&vDir);
	SmokeSpawn smoke;
	vPos.x = Random(-0.1f, 0.1f);
	vPos.y = 0.1f;
	vPos.z = Random(-0.1f, 0.1f);
	smoke.m_vPos = vPos;
	float f = (float)(Random(0.005f, 0.01f) * 1.25);
	VEC_SET(smoke.m_vScale, f, f, f);
	f = Random(0.01f, 0.04f) * 1.25f;
	VEC_SET(smoke.m_vEndScale, f, f, f);
	f = Random(1.0f, 2.0f);
	smoke.m_vAccel = vDir * f;
	smoke.m_vAccel.y -= f;
	smoke.m_pfnPath = GetSmokeNodePos;
	smoke.m_pPathUser = 0;
	smoke.m_fTime = Random(1.0f, 1.25f);
	smoke.m_dwFlags = 0xd0;
	if(m_pCanvas)
	{
		CanvasSprite *pSprite = (CanvasSprite*)smoke.Create(m_pCanvas);
		if(pSprite)
			m_pCanvas->Add(pSprite);
	}
}


void ZeroCannonClientWeapon::AddNodeSmoke(DVector vPos, Rotation rRot, int nNode)
{
	if(!m_bSmoke)
		return;

	DVector vDir;
	rRot.GetForward(&vDir);
	SmokeSpawn smoke;
	vPos.x = Random(-0.1f, 0.1f);
	vPos.y = 0.1f;
	vPos.z = Random(-0.1f, 0.1f);
	smoke.m_vPos = vPos;
	float f = Random(0.005f, 0.01f) * 1.25f;
	VEC_SET(smoke.m_vScale, f, f, f);
	f = Random(0.01f, 0.04f) * 1.25f;
	VEC_SET(smoke.m_vEndScale, f, f, f);
	f = Random(1.0f, 2.0f);
	smoke.m_vAccel = vDir * f;
	smoke.m_pfnPath = GetSmokeNodePos;
	smoke.m_pPathUser = (void*)nNode;
	smoke.m_fTime = Random(1.25f, 1.75f);
	smoke.m_dwFlags = 0xd0;
	if(m_pCanvas)
	{
		CanvasSprite *pSprite = (CanvasSprite*)smoke.Create(m_pCanvas);
		if(pSprite)
			m_pCanvas->Add(pSprite);
	}
}


ZeroCannonShot::ZeroCannonShot()
	: Shot(m_Object)
{
	m_nPieces = 0;
	m_pType = &g_ZeroCannon;
	m_pCanvas = 0;
}


ZeroCannonShot::~ZeroCannonShot()
{
	if(m_hOwner)
	{
		m_Poly.Remove();
		DeleteHooked(m_hOwner.m_hObject);
	}
	if(m_pCanvas)
	{
		delete m_pCanvas;
		m_pCanvas = 0;
	}
	Stop();
}


void ZeroCannonShot::Init(va_list args)
{
	char nID = (char)va_arg(args, int);
	ARG_VECTOR(args, m_vStart)
	ARG_VECTOR(args, m_vEnd)
	ARG_VECTOR(args, m_vNormal)
	m_hPoly = va_arg(args, HPOLY);
	m_nHitFlags = (char)va_arg(args, int);

	// The first ray of another player starts at the gun that this client shows.
	if((m_nHitFlags & HIT_FIRST) && !(nID == (char)g_NetClient.m_nID && IsPlayerCamera()))
	{
		PlayerView *pView = g_NetClient.m_Views.Find(nID);
		if(pView && pView->m_pWeapons[7] && pView->m_pWeapons[7]->m_pParts)
		{
			Rotation rRot;
			ObjectHandle model(pView->m_pWeapons[7]->m_pParts[1]);
			char *pMuzzles[6] = {"#muzzle1", "#muzzle2", "#muzzle3", "#muzzle4", "#muzzle5", "#muzzle6"};
			char *pNode = model.FindNode(pMuzzles[RandomInt(5)]);
			if(pNode)
				g_pClientDE->GetModelNodeTransform(model.m_hObject, pNode, &m_vStart, &rRot);
		}
	}

	if(m_nHitFlags & HIT_MARK)
	{
		Rotation rRot;
		m_pCanvas = CreateCanvas(&g_vZero, &rRot, m_pType->m_pSprites[3], 0x211, DrawCanvas, 0x30);
	}
}


bool ZeroCannonShot::Start(bool bServer)
{
	if((m_nHitFlags & HIT_MARK) && !m_nPieces)
		CreatePieces();

	if(!m_hOwner)
	{
		CreateLine((m_nHitFlags & HIT_BACK) == HIT_BACK);
		m_Timer.Start(0.5f);
	}
	else if(m_bLast && !(m_nHitFlags & HIT_BACK))
		m_Poly.SetSprite(m_pType->m_pSprites[1]);

	if(bServer && !(m_nHitFlags & HIT_CHARACTER))
		AddMark(m_vEnd, m_vNormal, m_hPoly);

	// Retail bug: a hit that is not on metal and does not go back has no name for the sound.
	SoundInfo sound;
	char name[0x40];
	if(m_nHitFlags & HIT_METAL)
		_snprintf(name, sizeof(name)-1, "sounds/weapons/zerocannon/metalhit%d.wav", RandomInt(3) + 1);
	else if(m_nHitFlags & HIT_RICOCHET)
		_snprintf(name, sizeof(name)-1, g_ZeroCannon.m_pSounds[8 + RandomInt(6)]);
#ifdef KISSSRC_MODERN
	else
		return true;
	name[sizeof(name)-1] = 0;
#endif
	sound.Play3D(name, &m_vEnd, 1, SOUNDRADIUS_LARGE, 0);
	return true;
}


void ZeroCannonShot::CreateLine(bool bLast)
{
	if(m_hOwner)
		return;

	m_vDir = m_vEnd - m_vStart;
	m_vLine = m_vDir;
	m_fLength = m_fDist = VEC_MAG(m_vDir);
	Normalize(&m_vDir);

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_SOLIDLIGHT;
	create.m_Pos = m_vStart - m_vDir;
	m_hOwner.m_hObject = MakeObject(&create);
	if(!m_hOwner)
		return;

	m_fWidth = 8.0f;
	if(m_fDist * 0.125f < 10.0f)
		m_fWidth = m_fDist * 0.1f;

	m_Poly.m_Corners[0].m_vPos = m_vStart - DVector(m_fWidth * 0.5f, 0.0f, 0.0f);
	m_Poly.m_Corners[1].m_vPos = m_vStart + DVector(m_fWidth * 0.5f, 0.0f, 0.0f);
	m_Poly.m_Corners[2].m_vPos = m_vEnd - DVector(m_fWidth * 0.5f, 0.0f, 0.0f);
	m_Poly.m_Corners[3].m_vPos = m_vEnd + DVector(m_fWidth * 0.5f, 0.0f, 0.0f);
	m_Poly.m_dwFlags |= 2;
	m_bLast = bLast;
	m_Poly.Create(m_hOwner, bLast ? m_pType->m_pSprites[2] : m_pType->m_pSprites[1]);
}


void ZeroCannonShot::CreatePieces()
{
	AimFrame frame;
	Rotation rRot;
	DVector vUp(0.0f, 1.0f, 0.0f);
	m_nPieces++;
	DVector vNormal = m_vNormal;
	vNormal = GetReflected(m_vDir, m_vNormal);
	rRot.Align(&vNormal, &vUp);
	if(m_pCanvas)
		g_pClientDE->SetObjectPos(m_pCanvas->m_Object, &m_vEnd);

	DVector vOffset(0.0f, 0.0f, 0.0f);
	for(int i=0; i < 8; i++)
	{
		frame.Set(&m_vEnd, &rRot);
		DVector vSpread(Random(-24.0f, 24.0f), Random(-24.0f, 24.0f), Random(-24.0f, 24.0f));
		frame.Spread(vSpread, Random(25.0f, 65.0f), vOffset);
		AddPiece(frame.m_vPos, frame.m_vForward);
	}
}


// vDir is not used.
void ZeroCannonShot::AddPiece(DVector vPos, DVector vDir)
{
	g_TickCounters.Start(g_nMiscTicks);
	CanvasSprite *pSprite = 0;
	if(m_pCanvas)
	{
		pSprite = m_pCanvas->Alloc();
		if(!pSprite)
			return;
	}

	PoolFallMotionInfo fall;
	fall.m_vPos = vPos;
	fall.m_vVel = m_vNormal * Random(15.0f, 60.0f);
	fall.m_vAccel.y = Random(-125.5f, -200.0f);
	fall.m_vAccel.x = 0.0f;
	fall.m_vAccel.z = 0.0f;
	fall.m_fTime = Random(0.75f, 1.5f);
	Motion *pMotion = CreatePoolFallMotion(&fall);

	FadeVisualInfo fade;
	fade.m_vEndScale.x = fade.m_vEndScale.y = fade.m_vEndScale.z = 0.01f;
	fade.m_vPos = m_vEnd;
	fade.m_fAlpha = 1.0f;
	fade.m_fEndAlpha = 0.0f;
	fade.m_fTime = fall.m_fTime;
	fade.m_vScale.x = fade.m_vScale.y = fade.m_vScale.z = 0.04125f;
	FormatText(fade.m_Filename, m_pType->m_pSprites[3]);
	fade.m_bLoop = false;
	fade.m_bRandomFrame = false;
	fade.m_dwFlags = FLAG_VISIBLE;
	fade.m_pCanvas = m_pCanvas;
	fade.m_pSprite = pSprite;
	FadeVisual *pVisual = CreateFadeVisual(&fade);
	if(m_pCanvas && pSprite)
	{
		pSprite->m_pMotion = pMotion;
		pSprite->m_pVisual = (Visual*)pVisual;
		pSprite->m_pTrail = 0;
		m_pCanvas->Add(pSprite);
	}
	g_TickCounters.Stop(g_nMiscTicks);
}


void ZeroCannonShot::UpdateShot(float fTime)
{
	m_Poly.MoveContainer();
	if(m_pCanvas)
		m_pCanvas->Update(fTime);

	float fPart = m_Timer.GetFraction(fTime);
	if(fPart == 1.0f)
	{
		UpdateLine(fPart);
		if(m_hOwner)
		{
			m_Poly.Remove();
			DeleteHooked(m_hOwner.m_hObject);
		}
		Stop();
	}
	else
		UpdateLine(fPart);
}


void ZeroCannonShot::UpdateLine(float fPart)
{
	StripQuad *pLine = m_Poly.m_pLine;
	if(!pLine)
		return;

	float fAlpha = 1.0f - fPart;
	DVector vStart = m_vStart;
	vStart.y -= fPart * 3.0f;
	DVector vEnd = m_vEnd;
	float fHalf = m_fWidth * fAlpha * 0.5f;
	pLine->m_Corners[0].m_vPos = vStart - DVector(fHalf, 0.0f, 0.0f);
	pLine->m_Corners[1].m_vPos = vStart + DVector(fHalf, 0.0f, 0.0f);
	pLine->m_Corners[2].m_vPos = vEnd - DVector(fHalf, 0.0f, 0.0f);
	pLine->m_Corners[3].m_vPos = vEnd + DVector(fHalf, 0.0f, 0.0f);
	pLine->m_Corners[2].m_Color.m_Color[3] = pLine->m_Corners[3].m_Color.m_Color[3] = fAlpha;
	pLine->m_Corners[0].m_Color.m_Color[3] = pLine->m_Corners[1].m_Color.m_Color[3] = fAlpha * 0.5f;
}


void ZeroCannonShot::AddMark(DVector vPos, DVector vNormal, HPOLY hPoly)
{
	if(hPoly == (HPOLY)INVALID_HPOLY)
		return;

	DDWORD dwSurface;
	g_pClientDE->GetPolyTextureFlags(hPoly, &dwSurface);
	if((dwSurface & 0x8000) || (!(dwSurface & 0x7fff) && dwSurface))
		return;

	char *pSprite = m_pType->m_pSprites[5];
	AddTimedWallMark(vPos, vNormal, pSprite, hPoly, 12, Random(1.0f, 2.0f));
}


void ZeroCannonClientWeapon::FireRays(AimFrame *pAim)
{
	TraceInfo hit;
	HLOCALOBJ hOwner = 0;
	float fMinDot = -0.1736f;
	float fTotal = 0.0f;
	char nRays = ZEROCANNON_RAYS;
	DVector vPos = pAim->m_vPos;
	DVector vDir = pAim->m_vForward;

	do
	{
		char nHitFlags = 0;
		if(nRays == ZEROCANNON_RAYS)
			nHitFlags |= HIT_FIRST;

		hit.TraceDir(vPos, vDir, ZEROCANNON_RANGE, INTERSECT_OBJECTS | 0x04, FilterObject, hOwner, 0x40c3);
		DVector vRay = vPos - hit.m_vPoint;
		DVector vNormal = hit.m_Plane.m_Normal;
		fTotal += VEC_MAG(vRay);

		HLOCALOBJ hWorld = 0;
		g_pPhysicsLT->GetWorldObject(&hWorld);
		if(VEC_DOT(hit.m_Plane.m_Normal, vDir) > fMinDot && hit.m_hObject == hWorld)
		{
			nRays--;
			fMinDot = (float)(fMinDot * 0.5);
		}
		else
			nRays = 0;

		DDWORD dwSurface;
		g_pClientDE->GetPolyTextureFlags(hit.m_hPoly, &dwSurface);
		if(dwSurface & 2)
			nHitFlags |= HIT_METAL;
		else if(nRays)
			nHitFlags |= HIT_RICOCHET;

		if(nRays)
			nHitFlags |= HIT_BACK;
		else if(!(nHitFlags & HIT_CHARACTER))
			nHitFlags |= HIT_MARK;

		HPOLY hPoly = hit.m_hPoly;
		if(hit.m_hObject != hWorld)
			hPoly = (HPOLY)INVALID_HPOLY;
		if(dwSurface & 0x8000)
			break;

		DBYTE nClient = g_NetClient.m_nID;
		ShotMgr::AddShot(&g_ShotMgr, 0, SHOT_ZEROCANNON, false, NO_SHOT_ID, nClient,
			vPos, hit.m_vPoint, vNormal, hPoly, nHitFlags);

		if(nRays)
		{
			vPos = hit.m_vPoint;
			vDir = GetReflected(vDir, vNormal);
			hOwner = hit.m_hObject;
		}
	}
	while(nRays);
}
