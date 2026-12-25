// ScourgeShot.cpp -- the whip, which also pulls the player, and its rays.
//
// cshell.dll 0x2008baa0 to 0x2008e5c0. The names are ours.

#include <stdio.h>
#include <string.h>
#include "ScourgeShot.h"
#include "ClientShell.h"
#include "ExternalData.h"
#include "MsgIds.h"
#include "PlayerDecls.h"
#include "Random.h"
#include "RayCast.h"
#include "Sound.h"
#include "VectorNorm.h"
#include "WeaponMgr.h"

typedef char CheckScourge[sizeof(ScourgeWeapon) == 0x4a8 ? 1 : -1];
typedef char CheckScourgeShot[sizeof(ScourgeShot) == 0x1d0 ? 1 : -1];
typedef char CheckScourgeGlow[sizeof(ScourgeGlowShot) == 0x30 ? 1 : -1];

#define ANIM_ATTACK				5
#define ANIM_RETURN				6
#define ANIM_FIRE				7
#define ANIM_REST				8
#define NUM_LINKS				14
#define USERFLAG2_GRAPPLE		0x10000000		// name ours: see Grapple.cpp of the server

static float	s_fMaxGrappleDist = 512.0f;		// 0x20111d24


ScourgeWeapon::ScourgeWeapon(CClientShell *pShell) : m_Chain(100)
{
	m_pType = &g_Scourge;
	SetShell(pShell);
	m_hContainer.m_hObject = 0;
	g_ExternalData.GetFloat("Scourge", "MaxGrappleDist", &s_fMaxGrappleDist);
}


ScourgeWeapon::~ScourgeWeapon()
{
	HideLight();
}


void ScourgeWeapon::HideLight()
{
	ClientWeapon::HideLight();
	RemoveChain();
}


bool ScourgeWeapon::Select(int nWeapon, bool bSend)
{
	if(m_nState != SCOURGE_IDLE && m_nState != SCOURGE_HOLD)
		return false;

	if(!ClientWeapon::Select(nWeapon, bSend))
	{
		CreateChain();
		return false;
	}
	if(m_nState == SCOURGE_HOLD)
		Release();
	m_nNextAnim = NO_ANIM;
	return true;
}


bool ScourgeWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;
	CreateChain();
	m_nNextAnim = NO_ANIM;
	return true;
}


bool ScourgeWeapon::Attack()
{
	if(m_nState != SCOURGE_IDLE)
	{
		m_nAttackFrame = g_nFrame;
		m_bAttack = true;
		return false;
	}
	return ClientWeapon::Attack() ? true : false;
}


void ScourgeWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	if(TryGrapple(vPos))
		return;

	ClientWeapon::Fire(nIndex, vPos, rRot);
	PlayAnim(ObjectRef(m_Model.m_hObject), false, m_nModel, ANIM_FIRE);
	if(GetAmmo() >= 2)
		m_FireTimer.Start(0.25f);

	if(g_pClientShell->IsNetClient())
	{
		DVector vForward, vUp, vRight;
		rRot.GetVectors(&vForward, &vUp, &vRight);

		RayHit hit;
		hit.Cast(vPos, vForward, 4000.0f, INTERSECT_OBJECTS | 0x04, FilterObject, g_pClientDE->GetClientObject(), 0x40c3);
		DVector vStart = vRight * 10.0f + vPos;
		ShotMgr::AddShot(&g_ShotMgr, ObjectRef(0), SHOT_SCOURGE, false, NO_SHOT_ID,
			g_NetClient.m_nID, vStart, hit.m_vPoint, hit.m_Plane.m_Normal, hit.m_hPoly, 0);
	}
}


void ScourgeWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	ClientWeapon::Update(fTime, pPos, pRot);
	if(m_nNextAnim != NO_ANIM)
	{
		PlayAnim(ObjectRef(m_Model.m_hObject), false, m_nModel, m_nNextAnim);
		m_nNextAnim = NO_ANIM;
	}
	UpdateChain();
	m_FireTimer.Update(fTime);

	if(m_hContainer)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_Model, &vPos);
		g_pClientDE->SetObjectPos(m_hContainer, &vPos);
	}
}


bool ScourgeWeapon::CanAttack()
{
	if(ClientWeapon::CanAttack() && m_nAnim != ANIM_RETURN && m_nAnim != ANIM_FIRE && m_nAnim != ANIM_REST)
		return true;
	return false;
}


void ScourgeWeapon::Show(bool bShow)
{
	ClientWeapon::Show(bShow);
	if(bShow && m_nState != SCOURGE_HOLD)
		m_hContainer.AddFlags(FLAG_VISIBLE);
	else
		m_hContainer.RemoveFlags(FLAG_VISIBLE);
}


void ScourgeWeapon::OnAnimEnd()
{
	if(m_nAnim == 1)
		HideLight();
	if(m_nAnim == 2)
		m_nNextAnim = ANIM_RETURN;
	if(m_nAnim == ANIM_FIRE)
	{
		if(m_bAttack)
			m_nNextAnim = ANIM_RETURN;
		else
			m_nNextAnim = ANIM_REST;
	}
}


void ScourgeWeapon::UpdateChain()
{
	if(!m_hContainer)
		return;

	m_Chain.DeleteAll();
	if(m_nState == SCOURGE_IDLE)
		UpdateIdleChain();
	else
		UpdateFlyingChain();

	DVector vScale;
	g_pClientDE->GetObjectScale(m_Model, &vScale);
	m_Chain.m_fScaleV = m_Chain.m_fMidLength * 0.8f / vScale.y;
	m_Chain.UpdateColors();
}


void ScourgeWeapon::UpdateIdleChain()
{
	m_Chain.DeleteAll();

	DVector vPos(0.0f, 0.0f, 0.0f);
	DVector vFirst(0.0f, 0.0f, 0.0f);
	for(int i=0; i < NUM_LINKS; i++)
	{
		DVector vLast = vPos;
		Rotation rRot;
		char name[16];
		sprintf(name, "#%i", i+1);
		char *pNode = m_Model.FindNode(name);
		if(!pNode)
			continue;

		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &vPos, &rRot);
		if(i == 0)
		{
			vFirst = vPos;
			continue;
		}

		DVector vScale;
		g_pClientDE->GetObjectScale(m_Model, &vScale);
		float fWidth = vScale.x * 0.25f;
		DVector v1(vLast.x - fWidth, vLast.y, vLast.z);
		DVector v2(vLast.x + fWidth, vLast.y, vLast.z);
		DVector v3(vPos.x - fWidth, vPos.y, vPos.z);
		DVector v4(vPos.x + fWidth, vPos.y, vPos.z);
		// The first two polygons stay with the model.
		float fAlpha = (i > 1) ? i * (1.0f/14.0f) : 0.0f;
		AddLink(v1, v2, v3, v4, fAlpha);
	}

	DVector vLine = vPos - vFirst;
	m_fLength = VEC_MAG(vLine);
}


void ScourgeWeapon::UpdateFlyingChain()
{
	DVector vPos;
	Rotation rRot;
	MoveMgr *pMove = g_pClientShell->GetMoveMgr();
	char *pNode = m_Model.FindNode("#1");
	if(!pNode)
		return;

	g_pClientDE->GetModelNodeTransform(m_Model, pNode, &vPos, &rRot);
	DVector vLine = m_vTarget - vPos;
	DVector vLast = vPos;
	float fLength = VEC_MAG(vLine);

	switch(m_nState)
	{
		case SCOURGE_FLY:
			m_nState = SCOURGE_PULL;
			PlayAnim(ObjectRef(m_Model.m_hObject), false, m_nModel, ANIM_ATTACK);
			Grapple(m_vTarget);
			break;

		case SCOURGE_PULL:
		case SCOURGE_HOLD:
			if(pMove->IsBlocked())
			{
				if(pMove->IsAtTarget(100.0f, false) && m_bAttack)
				{
					m_nState = SCOURGE_HOLD;
					m_hContainer.RemoveFlags(FLAG_VISIBLE);
				}
				else
				{
					pMove->ClearTarget();
					m_nState = SCOURGE_IDLE;
					if(g_pClientDE->GetObjectFlags(m_Model) & FLAG_VISIBLE)
						m_hContainer.AddFlags(FLAG_VISIBLE);
					PlayAnim(ObjectRef(m_Model.m_hObject), false, m_nModel, 0);
					SendRelease();
				}
			}
			break;
	}

	DVector vDir = m_vTarget - vPos;
	float fStep = fLength * (1.0f/13.0f);
	Normalize(&vDir);
	for(int i=0; i < NUM_LINKS; i++)
	{
		DVector vScale;
		g_pClientDE->GetObjectScale(m_Model, &vScale);
		float fWidth = vScale.x * 0.25f;
		DVector v1(vLast.x - fWidth, vLast.y, vLast.z);
		DVector v2(vLast.x + fWidth, vLast.y, vLast.z);
		vLast += vDir * fStep;
		DVector v3(vLast.x - fWidth, vLast.y, vLast.z);
		DVector v4(vLast.x + fWidth, vLast.y, vLast.z);
		float fAlpha = (i > 1) ? i * (2.0f/7.0f) : 0.0f;
		AddLink(v1, v2, v3, v4, fAlpha);
	}
}


// fAlpha tells how much a corner moves with the hand of the player.
void ScourgeWeapon::AddLink(DVector v1, DVector v2, DVector v3, DVector v4, float fAlpha)
{
	if(fAlpha != 0.0f)
	{
		v1 -= m_Aim.m_vRight * (m_pType->m_Unknown14.x + m_fBobX) * fAlpha;
		v1 += m_Aim.m_vUp * (m_pType->m_Unknown14.y + m_fBobY) * fAlpha;
		v1 -= m_Aim.m_vForward * m_pType->m_Unknown14.z * fAlpha;
		v2 -= m_Aim.m_vRight * (m_pType->m_Unknown14.x + m_fBobX) * fAlpha;
		v2 += m_Aim.m_vUp * (m_pType->m_Unknown14.y + m_fBobY) * fAlpha;
		v2 -= m_Aim.m_vForward * m_pType->m_Unknown14.z * fAlpha;
		v3 -= m_Aim.m_vRight * (m_pType->m_Unknown14.x + m_fBobX) * fAlpha;
		v3 += m_Aim.m_vUp * (m_pType->m_Unknown14.y + m_fBobY) * fAlpha;
		v3 -= m_Aim.m_vForward * m_pType->m_Unknown14.z * fAlpha;
		v4 -= m_Aim.m_vRight * (m_pType->m_Unknown14.x + m_fBobX) * fAlpha;
		v4 += m_Aim.m_vUp * (m_pType->m_Unknown14.y + m_fBobY) * fAlpha;
		v4 -= m_Aim.m_vForward * m_pType->m_Unknown14.z * fAlpha;
	}

	m_Chain.m_Corners[0].m_vPos = v1;
	m_Chain.m_Corners[1].m_vPos = v2;
	m_Chain.m_Corners[2].m_vPos = v3;
	m_Chain.m_Corners[3].m_vPos = v4;
	StripColor color(0.8f, 0.8f, 0.8f, 1.0f);
	*(StripColor*)m_Chain.m_Corners[0].m_Color = color;
	*(StripColor*)m_Chain.m_Corners[1].m_Color = color;
	*(StripColor*)m_Chain.m_Corners[2].m_Color = color;
	*(StripColor*)m_Chain.m_Corners[3].m_Color = color;
	m_Chain.m_dwFlags |= 0x12;
	m_Chain.AddPoly(m_hContainer);
}


bool ScourgeWeapon::CreateChain()
{
	bool bShow = g_pClientShell->m_pWeaponMgr->m_bShow;
	if(!m_hContainer)
	{
		ObjectCreateStruct create;
		create.Clear();
		create.m_ObjectType = OT_LINESYSTEM;
		create.m_Flags = FLAG_VISIBLE | FLAG_LINESYSTEMSPRITE | FLAG_REALLYCLOSE;
		create.m_Flags2 = 0x10;
		strcpy(create.m_SkinName, m_pType->m_pSprites[1]);
		m_hContainer = MakeObject(&create);
		if(!m_hContainer)
			return false;
	}

	DDWORD dwFlags;
	if(bShow)
		dwFlags = g_pClientDE->GetObjectFlags(m_hContainer) | FLAG_VISIBLE;
	else
		dwFlags = g_pClientDE->GetObjectFlags(m_hContainer) & ~FLAG_VISIBLE;
	g_pClientDE->SetObjectFlags(m_hContainer, dwFlags);
	m_nState = SCOURGE_IDLE;
	return true;
}


void ScourgeWeapon::RemoveChain()
{
	if(m_hContainer.m_hObject)
	{
		m_Chain.DeleteAll();
		DeleteHooked(m_hContainer.m_hObject);
	}
}


bool ScourgeWeapon::TryGrapple(DVector vPos)
{
	if(m_nState == SCOURGE_IDLE)
	{
		RayHit hit;
		hit.Cast(vPos, m_Aim.m_vForward, s_fMaxGrappleDist, INTERSECT_OBJECTS | 0x04, FilterObject, 0, 0x6003);
		if(!(g_pClientDE->GetObjectUserFlags2(hit.m_hObject) & USERFLAG2_GRAPPLE))
			return false;

		m_nState = SCOURGE_FLY;
		m_vTarget = hit.m_vPoint;
		m_GrappleTimer.Start(0.25f);
		m_Unknown46c = m_fLength;
	}
	return true;
}


void ScourgeWeapon::SendGrapple()
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_START_GRAPPLE_SOUNDS);
	g_pClientDE->WriteToMessageByte(hWrite, g_NetClient.m_nID);
	g_pClientDE->EndMessage(hWrite);
}


void ScourgeWeapon::SendRelease()
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_STOP_GRAPPLE_SOUNDS);
	g_pClientDE->WriteToMessageByte(hWrite, g_NetClient.m_nID);
	g_pClientDE->EndMessage(hWrite);
}


void ScourgeWeapon::Grapple(DVector vTarget)
{
	MoveMgr *pMove = g_pClientShell->GetMoveMgr();
	pMove->SetTarget(vTarget);
	pMove->SetTargetSpeed(800.0f);
	SendGrapple();
}


void ScourgeWeapon::Release()
{
	g_pClientShell->GetMoveMgr()->ClearTarget();
	SendRelease();
}


bool ScourgeWeapon::CanIdle()
{
	return m_nState == SCOURGE_IDLE;
}


ScourgeShot::ScourgeShot() : Shot(m_Object), m_Strip(32)
{
}


void ScourgeShot::Init(va_list args)
{
	char nID = (char)va_arg(args, int);
	ARG_VECTOR(args, m_vStart)
	ARG_VECTOR(args, m_vEnd)
	ARG_VECTOR(args, m_vNormal)
	m_hPoly = va_arg(args, HPOLY);
	m_nHitFlags = (char)va_arg(args, int);
	m_pType = &g_Scourge;

	if(nID == (char)g_NetClient.m_nID && IsPlayerCamera())
		return;

	PlayerView *pView = g_NetClient.m_Views.Find(nID);
	if(pView && pView->m_pWeapons[5] && pView->m_pWeapons[5]->m_pModel)
		g_pClientDE->GetObjectPos(pView->m_pWeapons[5]->m_pModel->m_hModels[0], &m_vStart);
}


bool ScourgeShot::Start(bool bServer)
{
	DDWORD dwSurface;
	g_pClientDE->GetPolyTextureFlags(m_hPoly, &dwSurface);
	if(dwSurface & 0x8000)
		m_nHitFlags |= 2;

	if(!(m_nHitFlags & 3))
	{
		AddGrowingMark(m_vEnd + m_vNormal * 20.0f, m_vNormal, m_pType->m_pSprites[2], (HPOLY)INVALID_HPOLY, 13,
			Random(0.3f, 0.5f), Random(0.1f, 0.25f), Random(1.0f, 1.25f));
	}

	m_Unknown1c8 = 0.0f;
	m_ShowTimer.Start(0.75f);
	m_bFirst = true;
	m_bFade = false;
	SoundInfo sound;
	sound.Play3D(m_pType->m_pSounds[5], &m_vEnd, 1, SOUNDRADIUS_LARGE, 0);
	return true;
}


// The strip goes from the end to the start of the ray in 32 steps, and turns around it.
void ScourgeShot::AddPolys(float fRoll)
{
	DVector vLine = m_vStart - m_vEnd;
	float fLength = VEC_MAG(vLine);
	DVector vDir = vLine;
	Normalize(&vDir);
	float fStep = fLength * (1.0f/32.0f);

	DVector vPos = m_vEnd;
	DVector vOffset = g_vZero;
	DVector vWidth(1.0f, 0.0f, 0.0f);
	Rotation rRot;
	rRot.Align(&vDir, &g_vUp);
	g_pClientDE->EulerRotateZ(&rRot, fRoll);
	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);
	float fPhase = m_ShowTimer.GetFraction() * 1440.0f;

	for(float f=0.0f; f < 32.0f; f += 1.0f)
	{
		float fNext = f + 1.0f;
		float fSize = 0.002f;
		float fSize2 = 0.0005f;
		float fAngle = fNext * 45.0f + fPhase;
		int nTurns = (int)fAngle / 360;
		fAngle -= nTurns * 360.0f;
		if(nTurns % 6 == 3)
		{
			fSize = 0.01f;
			fSize2 = 0.0025f;
		}

		DVector vLast = vPos;
		vPos = m_vEnd + vDir * (fNext * fStep);

		DVector vLastOffset = vOffset;
		float fSin = (float)sin(DEG_TO_RAD(fAngle));
		vOffset = vRight * fSin * (fSize * fLength);
		DVector vLastWidth = vWidth;
		vWidth = vUp * fSin * (fSize2 * fLength);

		if(f >= 28.0f)
		{
			float fScale = (32.0f - f) * 0.25f;
			vLastOffset *= fScale;
			vLastWidth *= fScale;
			vOffset *= fScale;
			vWidth *= fScale;
		}

		DVector v1 = DVector(vLast.x - 1.0f, vLast.y, vLast.z) + vLastOffset + vLastWidth;
		DVector v2 = DVector(vLast.x + 1.0f, vLast.y, vLast.z) + vLastOffset + vLastWidth;
		DVector v3 = DVector(vPos.x - 1.0f, vPos.y, vPos.z) + vOffset + vWidth;
		DVector v4 = DVector(vPos.x + 1.0f, vPos.y, vPos.z) + vOffset + vWidth;
		m_Strip.m_Corners[0].m_vPos = v1;
		m_Strip.m_Corners[1].m_vPos = v2;
		m_Strip.m_Corners[2].m_vPos = v3;
		m_Strip.m_Corners[3].m_vPos = v4;
		m_Strip.m_dwFlags |= 0x12;
		m_Strip.AddPoly(g_Scourge.m_pSprites[3]);
	}

	if(m_Strip.m_hContainer)
		g_pClientDE->SetObjectPos(m_Strip.m_hContainer, &m_vStart);
	HLOCALOBJ hContainer = m_Strip.m_hContainer;
	g_pClientDE->SetObjectFlags(hContainer, g_pClientDE->GetObjectFlags(hContainer) | FLAG_SOLIDLIGHT);
	if(m_bFirst)
	{
		m_bFirst = false;
		m_Unknown1c4 = m_Strip.m_Unknown118[0];
	}
}


void ScourgeShot::UpdateShot(float fTime)
{
	float fAlpha;
	float fPart;
	if(m_bFade)
		fPart = m_FadeTimer.GetFraction(fTime);
	else
		fPart = m_ShowTimer.GetFraction(fTime);
	fAlpha = 1.0f - fPart;

	m_Strip.DeleteAll();
	AddPolys(90.0f);
	m_Unknown1c8 += fTime * 30.0f;
	StripColor color(1.0f, 1.0f, 1.0f, fAlpha * 0.9f);
	StripColor color2(1.0f, 1.0f, 1.0f, fAlpha * 0.45f);
	if(m_bFade)
		*(StripColor*)m_Strip.m_Corners[0].m_Color = color;
	else
		*(StripColor*)m_Strip.m_Corners[0].m_Color = color;
	*(StripColor*)m_Strip.m_Corners[1].m_Color = color;
	*(StripColor*)m_Strip.m_Corners[2].m_Color = color2;
	*(StripColor*)m_Strip.m_Corners[3].m_Color = color2;
	m_Strip.UpdateColors();

	if(fPart == 1.0f)
	{
		m_Strip.Clear();
		m_bDone = true;
		m_bFade = true;
		m_FadeTimer.Start(0.25f);
	}
}


ScourgeGlowShot::ScourgeGlowShot() : Shot(m_Object)
{
}


ScourgeGlowShot::~ScourgeGlowShot()
{
}


void ScourgeGlowShot::Init(va_list args)
{
	m_nIndex = (char)va_arg(args, int);
}


bool ScourgeGlowShot::Start(bool bServer)
{
	m_hSound = 0;
	if(m_nIndex == g_NetClient.m_nID && IsPlayerCamera())
	{
		SoundInfo sound;
		m_hSound = sound.PlayLocalVolume(g_Scourge.m_pSounds[7], 0, 255, 0);
	}
	else
	{
		PlayerViewList *pViews = &g_NetClient.m_Views;
		if(pViews)
		{
			PlayerView *pView = pViews->Find(m_nIndex);
			if(pView)
			{
				SoundInfo sound;
				m_hSound = sound.PlayAttachedVolume(g_Scourge.m_pSounds[7], pView->m_hParts[11], 0, SOUNDRADIUS_MEDIUM, 255, 0);
			}
		}
	}
	return true;
}


void ScourgeGlowShot::UpdateShot(float fTime)
{
	// After the first sound, the second sound repeats.
	if(!m_bDone && g_pClientDE->IsDone(m_hSound))
	{
		if(m_nIndex == g_NetClient.m_nID && IsPlayerCamera())
		{
			SoundInfo sound;
			m_hSound = sound.PlayLocalVolume(g_Scourge.m_pSounds[8], 0, 255, PLAYSOUND_LOOP);
		}
		else
		{
			PlayerViewList *pViews = &g_NetClient.m_Views;
			if(pViews)
			{
				PlayerView *pView = pViews->Find(m_nIndex);
				if(pView)
				{
					SoundInfo sound;
					m_hSound = sound.PlayAttachedVolume(g_Scourge.m_pSounds[8], pView->m_hParts[11], 0, SOUNDRADIUS_MEDIUM, 255, PLAYSOUND_LOOP);
				}
			}
		}
	}
}


void ScourgeGlowShot::End()
{
	m_bDone = true;
	g_pClientDE->KillSound(m_hSound);
}
