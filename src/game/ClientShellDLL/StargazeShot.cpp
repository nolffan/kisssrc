// StargazeShot.cpp -- the star weapon of the Starbearer, and the stars that fall on its targets.
//
// cshell.dll 0x20090340 to 0x200933c0. The names are ours.

#include <math.h>
#include <string.h>
#include "StargazeShot.h"
#include "ExternalData.h"
#include "MsgIds.h"
#include "Random.h"
#include "Settings.h"
#include "VectorNorm.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/frametime.h"
#endif

typedef char CheckHandStar[sizeof(HandStar) == 0xb84 ? 1 : -1];
typedef char CheckStargaze[sizeof(StargazeWeapon) == 0x504 ? 1 : -1];
typedef char CheckFlyingStar[sizeof(FlyingStar) == 0x1c0 ? 1 : -1];
typedef char CheckStarHit[sizeof(StarHit) == 0x224 ? 1 : -1];
typedef char CheckStargazeShot[sizeof(StargazeShot) == 0x4c ? 1 : -1];

#define STAR_SPEED			800.0f

static float	s_fDamageDist = 1000.0f;		// 0x20112178: from the external data


StargazeWeapon::StargazeWeapon(CClientShell *pShell)
{
	m_pType = &g_Stargaze;
	SetShell(pShell);
	g_ExternalData.GetFloat("Stargaze", "DamageDist", &s_fDamageDist);
	m_nStars = 0;
	m_fNextStar = 0.0f;
	memset(m_pStars, 0, sizeof(m_pStars));
}


StargazeWeapon::~StargazeWeapon()
{
	HideLight();
}


void StargazeWeapon::HideLight()
{
	ClientWeapon::HideLight();
	StopSound(m_pType->m_pSounds[4]);
	RemoveAll();
}


bool StargazeWeapon::Select(int nWeapon, bool bSend)
{
	if(!ClientWeapon::Select(nWeapon, bSend))
		return false;
	HideLight();
	return true;
}


bool StargazeWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;

	char *pSprite = g_Stargaze.m_pSprites[2];
	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_LINESYSTEMSPRITE | FLAG_SOLIDLIGHT | FLAG_REALLYCLOSE;
	create.m_Flags2 = 0x10;
	if(g_pClientDE->GetObjectFlags(m_Model) & FLAG_VISIBLE)
		create.m_Flags |= FLAG_VISIBLE;
	if(pSprite)
	{
		create.m_Flags |= FLAG_LINESYSTEMSPRITE;
		strcpy(create.m_SkinName, pSprite);
	}
	m_hContainer.m_hObject = g_pClientDE->CreateObject(&create);

	m_vAngles = g_vZero;
	m_vPhase = g_vZero;
	m_nStars = 0;
	m_fNextStar = 0.0f;
	memset(m_pStars, 0, sizeof(m_pStars));
	m_Unknown324 = 2.0f;
	m_Unknown320 = 0.0f;
	m_bFast = false;
	m_bShowStars = true;
	m_ShowTimer.Start(1.0f);
	return true;
}


bool StargazeWeapon::Attack()
{
	if(!ClientWeapon::Attack())
		return false;
	m_bFast = true;
	m_AttackTimer.Start(0.733f);
	return true;
}


void StargazeWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	ClientWeapon::Update(fTime, pPos, pRot);
	m_ShowTimer.Update(fTime);
	m_ShrinkTimer.Update(fTime);
	m_AttackTimer.Update(fTime);
	UpdateGlow(fTime);
	UpdateStars(fTime);
}


void StargazeWeapon::UpdateGlow(float fTime)
{
	DVector vPos;
	Rotation rRot;
	char *pNode = m_Model.FindNode("#effect");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &vPos, &rRot);
	m_Glow.Remove();

	g_pClientDE->GetObjectRotation(m_Model, &rRot);
	g_pClientDE->EulerRotateX(&rRot, DEG_TO_RAD(m_vAngles.x));
	g_pClientDE->EulerRotateY(&rRot, DEG_TO_RAD(m_vAngles.y));
	g_pClientDE->EulerRotateZ(&rRot, DEG_TO_RAD(m_vAngles.z));
	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);

	m_vPhase.x += fTime;
	if(m_vPhase.x >= 360.0f)
		m_vPhase.x -= 360.0f;
	m_vPhase.y += fTime * 0.8f;
	if(m_vPhase.y >= 360.0f)
		m_vPhase.y -= 360.0f;
	m_vPhase.z += fTime * 0.5f;
	if(m_vPhase.z >= 360.0f)
		m_vPhase.z -= 360.0f;
	m_vAngles.x = (float)sin(m_vPhase.x) * 10.0f;
	m_vAngles.y = (float)sin(m_vPhase.y) * 15.0f;
	m_vAngles.z = (float)sin(m_vPhase.z) * 8.0f;

	DVector vScale;
	g_pClientDE->GetObjectScale(m_Model, &vScale);
	float fSize = vScale.x;
	if(m_ShrinkTimer.IsActive())
	{
		float fLeft = 1.0f - m_ShrinkTimer.GetFraction();
		fSize *= fLeft * fLeft;
	}

	m_Glow.m_Corners[0].m_vPos = vPos - vUp * fSize - vRight * fSize;
	m_Glow.m_Corners[1].m_vPos = vPos - vUp * fSize + vRight * fSize;
	m_Glow.m_Corners[2].m_vPos = vPos + vUp * fSize - vRight * fSize;
	m_Glow.m_Corners[3].m_vPos = vPos + vUp * fSize + vRight * fSize;

	float fAlpha = 0.9f;
	if(!GetAmmo())
		fAlpha = 0.2f;
	if(m_ShowTimer.IsActive())
		fAlpha *= m_ShowTimer.GetFraction();
	StripColor color(1.0f, 1.0f, 1.0f, fAlpha);
	m_Glow.m_Corners[0].m_Color = color;
	m_Glow.m_Corners[1].m_Color = color;
	m_Glow.m_Corners[2].m_Color = color;
	m_Glow.m_Corners[3].m_Color = color;

	DVector vModel;
	g_pClientDE->GetObjectPos(m_Model, &vModel);
	g_pClientDE->SetObjectPos(m_hContainer, &vModel);
	m_Glow.Create(m_hContainer);
}


void StargazeWeapon::UpdateStars(float fTime)
{
	m_fNextStar -= fTime;
	while(m_fNextStar <= 0.0f)
	{
		// The setting c_DetailParticles.
		int nMax = (int)(g_pSettings->m_Group0a2c[5].m_fValue * 32.0f);
		if(nMax > MAX_HAND_STARS)
			nMax = MAX_HAND_STARS;
		if(m_nStars < nMax && GetAmmo())
		{
			m_pStars[m_nStars] = new HandStar(this);
			m_nStars++;
		}
		m_fNextStar += 0.05f;
	}

	for(int i=0; i < m_nStars; i++)
	{
		if(m_pStars[i] && !m_pStars[i]->Update(fTime))
		{
			delete m_pStars[i];
			m_pStars[i] = 0;
			m_nStars--;
			memcpy(&m_pStars[i], &m_pStars[i+1], (m_nStars-i) * sizeof(HandStar*));
			i--;
		}
	}
}


void StargazeWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	AimFrame frame(&vPos, &rRot);
	ClientWeapon::Fire(-1, frame.m_vPos, frame.m_rRot);
	m_bFast = false;
}


void StargazeWeapon::Show(bool bShow)
{
	ClientWeapon::Show(bShow);
	if(bShow)
		m_hContainer.AddFlags(FLAG_VISIBLE);
	else
		m_hContainer.RemoveFlags(FLAG_VISIBLE);
}


void StargazeWeapon::OnAnimEnd()
{
	if(m_nAnim == m_nAwayAnim)
		RemoveAll();
	else if(m_nAnim == m_nAttackAnim)
	{
		if(g_pClientDE->GetObjectFlags(m_Model) & FLAG_VISIBLE)
			m_hContainer.AddFlags(FLAG_VISIBLE);
		m_ShowTimer.Start(1.0f);
		m_bShowStars = true;
	}
}


void StargazeWeapon::RemoveAll()
{
	if(m_hContainer.m_hObject)
	{
		m_Glow.Remove();
		DeleteHooked(m_hContainer.m_hObject);
	}
	for(int i=0; i < m_nStars; i++)
	{
		delete m_pStars[i];
		m_pStars[i] = 0;
	}
	m_nStars = 0;
}


int StargazeWeapon::OnOtherKey(int i, char **ppArgs, int nArgs)
{
	if(stricmp(ppArgs[i-1], "shrinkstar") == 0)
		m_ShrinkTimer.Start(0.1f);
	else if(stricmp(ppArgs[i-1], "attackending") == 0)
	{
	}
	else if(stricmp(ppArgs[i-1], "vectorattack") == 0)
	{
		m_hContainer.RemoveFlags(FLAG_VISIBLE);
		m_bShowStars = false;
	}
	return i;
}


HandStar::HandStar(StargazeWeapon *pWeapon)
{
	m_pWeapon = pWeapon;
	DVector vScale;
	g_pClientDE->GetObjectScale(pWeapon->m_Model, &vScale);
	m_fScale = vScale.x;
	m_Timer.Start(2.0f);
	m_Ribbon.m_pSource = this;
	ObjectHandle *pModel = pWeapon ? &pWeapon->m_Model : 0;
	m_Ribbon.m_hParent.m_hObject = pModel->m_hObject;
	m_Ribbon.m_pSprite = g_Stargaze.m_pSprites[3];
	m_Ribbon.m_fDuration = 2.0f;
	if(((Ribbon*)&m_Ribbon)->Create())
	{
		HLOCALOBJ hObject = m_Ribbon.m_Object.m_hObject;
		g_pClientDE->SetObjectFlags(hObject, g_pClientDE->GetObjectFlags(hObject) | FLAG_SOLIDLIGHT | FLAG_REALLYCLOSE);
		((Ribbon*)&m_Ribbon)->Start();
	}

	m_fWaveStart = Random(0.0f, 0.25f);
	m_fWaveEnd = Random(0.5f, 1.0f);
	m_fWaveSize = m_fWaveEnd - m_fWaveStart;
	m_fWaves = Random(0.25f, 4.0f);
	m_fAngleX = Random(0.0f, 360.0f);
	m_fAngleY = Random(0.0f, 360.0f);
	m_fRightPos = Random(-1.0f, 1.0f);
	m_fUpPos = Random(-1.0f, 1.0f);
	m_fForwardPos = Random(-1.0f, 1.0f);
	m_fSpeed = 1.0f;
	m_fForward = m_fScale * 0.8f;
	m_fUp = m_fScale * 0.2f;
	m_fWidth = m_fScale * 0.1f;
}


HandStar::~HandStar()
{
	((Ribbon*)&m_Ribbon)->Remove();
}


bool HandStar::Update(float fTime)
{
	if(m_Timer.IsDone(fTime))
		return false;

	float fAlpha = 1.0f - m_Timer.GetFraction();
	((Ribbon*)&m_Ribbon)->Update(fTime);
	fAlpha *= 0.9f;
	if(m_pWeapon->m_ShowTimer.IsActive())
		fAlpha *= m_pWeapon->m_ShowTimer.GetFraction();
	m_Ribbon.m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, 0.0f);
	m_Ribbon.m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, 0.0f);
	m_Ribbon.m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Ribbon.m_Strip.UpdateColors();

	if(m_pWeapon->m_bFast)
#ifdef KISSSRC_MODERN
		m_fSpeed *= (float)pow(1.06f, ModernFrames(fTime));
#else
		m_fSpeed *= 1.06f;
#endif
	else if(m_fSpeed > 1.0f)
	{
#ifdef KISSSRC_MODERN
		m_fSpeed *= (float)pow(0.96f, ModernFrames(fTime));
#else
		m_fSpeed *= 0.96f;
#endif
		if(m_fSpeed < 1.0f)
			m_fSpeed = 1.0f;
	}
	m_fAngleY += fTime * m_fSpeed * 250.0f;
	if(m_fAngleY >= 360.0f)
		m_fAngleY -= 360.0f;

	if(m_pWeapon->m_bShowStars)
	{
		if(g_pClientDE->GetObjectFlags(m_pWeapon->m_Model) & FLAG_VISIBLE)
			m_Ribbon.m_Object.AddFlags(FLAG_VISIBLE);
		else
			m_Ribbon.m_Object.RemoveFlags(FLAG_VISIBLE);
	}
	else
		m_Ribbon.m_Object.RemoveFlags(FLAG_VISIBLE);
	return true;
}


void HandStar::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	DVector vPos(0.0f, 0.0f, 0.0f);
	Rotation rRot;
	char *pNode = m_pWeapon->m_Model.FindNode("#effect");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_pWeapon->m_Model, pNode, &vPos, &rRot);

	float fPart = m_Timer.GetFraction();
	float fWave = (float)sin(DEG_TO_RAD(m_fWaves * m_fWaveSize * fPart * 360.0f + m_fWaveStart));
	g_pClientDE->GetObjectRotation(m_pWeapon->m_Model, &rRot);
	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);
	vPos += vForward * m_fForwardPos + vRight * m_fRightPos + vUp * m_fUpPos;

	g_pClientDE->EulerRotateX(&rRot, DEG_TO_RAD(m_fAngleX));
	g_pClientDE->EulerRotateY(&rRot, DEG_TO_RAD(m_fAngleY));
	rRot.GetVectors(&vForward, &vUp, &vRight);
	vPos += vForward * m_fForward * fPart + vUp * fWave * m_fUp;

	*pPos1 = vPos + vRight * m_fWidth * 0.5f;
	*pPos2 = vPos - vRight * m_fWidth * 0.5f;
}


StargazeShot::StargazeShot() : Shot(m_Object)
{
	m_hOwner = 0;
	m_pStar = 0;
	m_pHit = 0;
}


StargazeShot::~StargazeShot()
{
	RemoveStar();
	RemoveHit();
	if(m_hOwner)
	{
		DestroyObject(m_hOwner.m_hObject);
		m_hOwner = 0;
	}
}


void StargazeShot::Init(va_list args)
{
	ARG_VECTOR(args, m_vPos)
	ARG_VECTOR(args, m_vDir)
	m_hTarget.m_hObject = va_arg(args, HLOCALOBJ);
	m_vPos.y -= 24.0f;
}


bool StargazeShot::Start(bool bServer)
{
	m_pStar = new FlyingStar(m_vPos, m_vDir, m_hTarget);
	return m_pStar ? true : false;
}


void StargazeShot::UpdateShot(float fTime)
{
	if(m_pStar)
	{
		bool bHit = false;
		if(!m_pStar->Update(fTime))
		{
			RemoveStar();
			bHit = true;
		}
		else if(m_pStar->IsHit())
			bHit = true;

		if(!m_pHit && bHit)
			m_pHit = new StarHit(m_vPos, m_hTarget);
	}

	if(m_pHit && !m_pHit->Update(fTime))
		RemoveHit();
	if(!m_pStar && !m_pHit)
		m_bDone = true;
}


void StargazeShot::RemoveStar()
{
	if(m_pStar)
	{
		delete m_pStar;
		m_pStar = 0;
	}
}


void StargazeShot::RemoveHit()
{
	if(m_pHit)
	{
		delete m_pHit;
		m_pHit = 0;
	}
}


FlyingStar::FlyingStar(DVector vPos, DVector vDir, ObjectRef target)
{
	DVector vMin, vMax;
	g_pPhysicsLT->GetObjectDims(target.m_hObject, &vMin, &vMax);
	m_fTop = vMax.y;
	m_fHeight = vMax.y - vMin.y;
	float fWidth = vMax.x - vMin.x;
	float fDepth = vMax.z - vMin.z;
	m_fSize = ((fWidth > fDepth) ? fWidth : fDepth) * 0.75f;
	m_hTarget.m_hObject = target.m_hObject;
	m_vPos = vPos;
	m_vVel = vDir * STAR_SPEED;

	DVector vTarget;
	g_pClientDE->GetObjectPos(target.m_hObject, &vTarget);
	m_fDist = VEC_DIST(vTarget, vPos);
	m_fDistPart = m_fDist / s_fDamageDist;
	SetState(STAR_FLY);

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_LINESYSTEMSPRITE | FLAG_SOLIDLIGHT;
	create.m_Flags2 = 0x10;
	strcpy(create.m_SkinName, g_Stargaze.m_pSprites[2]);
	m_hContainer.m_hObject = g_pClientDE->CreateObject(&create);

	m_bHit = false;
	m_fRoll = Random(0.0f, 360.0f);
	m_fSin1 = 0.0f;
	m_fSin2 = 0.0f;
	m_fPhase1 = Random(-45.0f, 45.0f);
	m_fPhase2 = Random(-45.0f, 45.0f);
}


FlyingStar::~FlyingStar()
{
	if(m_hContainer.m_hObject)
	{
		DestroyObject(m_hContainer.m_hObject);
		m_hContainer.m_hObject = 0;
	}
}


bool FlyingStar::Update(float fTime)
{
	switch(m_nState)
	{
		case STAR_FLY:		UpdateFly(fTime); break;
		case STAR_HOLD:		UpdateHold(fTime); break;
		case STAR_FALL:		UpdateFall(fTime); break;
	}

	float fStep = fTime * 256.0f;
	m_fPhase1 += fStep;
	if(m_fPhase1 >= 360.0f)
		m_fPhase1 -= 360.0f;
	m_fSin1 = (float)sin(DEG_TO_RAD(m_fPhase1));
	m_fPhase2 += fStep;
	if(m_fPhase2 >= 360.0f)
		m_fPhase2 -= 360.0f;
	m_fSin2 = (float)sin(DEG_TO_RAD(m_fPhase2));

	g_pClientDE->EulerRotateY(&m_rRot, DEG_TO_RAD(m_fRoll * 2.0f));
	g_pClientDE->EulerRotateX(&m_rRot, DEG_TO_RAD(m_fSin1 * 4.0f));
	g_pClientDE->EulerRotateZ(&m_rRot, DEG_TO_RAD(m_fSin2 * 4.0f));
	m_Frame.Set(&m_vPos, &m_rRot);
	UpdatePoly();
	return m_nState != STAR_END;
}


void FlyingStar::UpdateFly(float fTime)
{
	DVector vTarget;
	g_pClientDE->GetObjectPos(m_hTarget.m_hObject, &vTarget);
	vTarget.y += m_fTop;
	DVector vDir = vTarget - m_vPos;
	float fDist = VEC_MAG(vDir);
	float fSpeed = fTime * STAR_SPEED;
	Normalize(&vDir);
	m_vVel += vDir * fSpeed;
	float fMove = VEC_MAG(m_vVel);
	m_vPos += m_vVel;
	m_vVel *= 0.5f;

	DVector vNewDir = vTarget - m_vPos;
	Normalize(&vNewDir);
	Normalize(&m_vVel);
	float fDot = ((Vector3*)&m_vVel)->DotPtr(&vNewDir);
	if(fDist < fMove || fDot < 0.0f)
	{
		fDist = 0.0f;
		m_vPos = vTarget;
		SetState(STAR_FALL);
	}

	float fPart = m_fDist / s_fDamageDist;
	if(fPart < 0.0f)
		fPart = 0.0f;
	else if(fPart > 1.0f)
		fPart = 1.0f;
	fPart *= fDist / m_fDist;
	if(fPart < 0.0f)
		fPart = 0.0f;
	else if(fPart > 1.0f)
		fPart = 1.0f;
	m_fAlpha = 1.0f;
	m_fRoll = (fPart * 256.0f + 128.0f) * fTime;
}


void FlyingStar::UpdateHold(float fTime)
{
	m_fAlpha = 1.0f;
	if(m_HoldTimer.IsDone(fTime))
	{
		SetState(STAR_FALL);
		return;
	}

	float fPart = m_HoldTimer.GetFraction();
	DVector vPos;
	g_pClientDE->GetObjectPos(m_hTarget.m_hObject, &vPos);
	vPos.y += m_fTop;
	m_vPos = vPos;
	m_fRoll = (fPart * 256.0f + 128.0f) * fTime;
}


void FlyingStar::UpdateFall(float fTime)
{
	float fPart = m_FallTimer.GetFraction(fTime);
	if(fPart > 0.75f)
		m_bHit = true;
	if(fPart == 1.0f)
		SetState(STAR_END);

	DVector vPos;
	g_pClientDE->GetObjectPos(m_hTarget.m_hObject, &vPos);
	vPos.y = vPos.y + m_fTop - fPart * m_fHeight * fPart;
	m_vPos = vPos;
	m_fRoll = fTime * 384.0f;
}


void FlyingStar::UpdatePoly()
{
	m_Poly.Remove();
	m_Poly.m_Corners[0].m_vPos = m_Frame.m_vPos - m_Frame.m_vForward * m_fSize - m_Frame.m_vRight * m_fSize;
	m_Poly.m_Corners[1].m_vPos = m_Frame.m_vPos - m_Frame.m_vForward * m_fSize + m_Frame.m_vRight * m_fSize;
	m_Poly.m_Corners[2].m_vPos = m_Frame.m_vPos + m_Frame.m_vForward * m_fSize - m_Frame.m_vRight * m_fSize;
	m_Poly.m_Corners[3].m_vPos = m_Frame.m_vPos + m_Frame.m_vForward * m_fSize + m_Frame.m_vRight * m_fSize;
	StripColor color(1.0f, 1.0f, 1.0f, m_fAlpha);
	m_Poly.m_Corners[0].m_Color = color;
	m_Poly.m_Corners[1].m_Color = color;
	m_Poly.m_Corners[2].m_Color = color;
	m_Poly.m_Corners[3].m_Color = color;
	g_pClientDE->SetObjectPos(m_hContainer.m_hObject, &m_Frame.m_vPos);
	m_Poly.Create(m_hContainer.m_hObject);
}


bool FlyingStar::IsHit()
{
	return m_bHit;
}


void FlyingStar::SetState(int nState)
{
	switch(nState)
	{
		case STAR_FLY:
			m_nState = STAR_FLY;
			break;

		case STAR_HOLD:
			m_nState = STAR_HOLD;
			m_HoldTimer.Start(0.25f);
			break;

		case STAR_FALL:
			m_nState = STAR_FALL;
			m_FallTimer.Start(0.2f);
			break;

		case STAR_END:
			m_nState = STAR_END;
			break;
	}
}


StarHit::StarHit(DVector vPos, ObjectRef target)
{
	m_hTarget = 0;
	m_hContainer = 0;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_LINESYSTEMSPRITE | FLAG_SOLIDLIGHT;
	strcpy(create.m_SkinName, g_Stargaze.m_pSprites[3]);
	m_hContainer = g_pClientDE->CreateObject(&create);
	m_Strip.SetContainer(ObjectRef(m_hContainer));

	m_vUp = DVector(0.0f, 1.0f, 0.0f);
	m_vRight = DVector(1.0f, 0.0f, 0.0f);
	m_vForward = DVector(0.0f, 0.0f, 1.0f);
	m_vStart = vPos;
	m_vPos = vPos;
	m_hTarget = target.m_hObject;
	m_Timer.Start(0.5f);
	m_Strip.SetMax(10);
	m_Top.m_fAngle = Random(0.0f, 360.0f);

	DVector vMin, vMax;
	g_pPhysicsLT->GetObjectDims(target.m_hObject, &vMin, &vMax);
	m_vBase = DVector(0.0f, vMin.y, 0.0f);
	m_fHeight = vMax.y - vMin.y;
	float fWidth = vMax.x - vMin.x;
	float fDepth = vMax.z - vMin.z;
	m_fWidth = (fWidth > fDepth) ? fWidth : fDepth;
	if(m_fWidth > 32.0f)
		m_fWidth = 32.0f;
	m_vTopPos = m_vUp * Random(1.5f, 3.0f) + m_vBase;
	m_vBottomPos = m_vBase;

	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_UFLAG2_WP_TRIGGER);
	g_pClientDE->WriteToMessageObject(hWrite, target.m_hObject);
	g_pClientDE->EndMessage(hWrite);
	g_pClientDE->GetObjectPos(m_hTarget, &m_vPos);
}


StarHit::~StarHit()
{
	m_Strip.DeleteAll();
	if(m_hContainer)
	{
		DestroyObject(m_hContainer);
		m_hContainer = 0;
	}
}


bool StarHit::Update(float fTime)
{
	if(m_Timer.IsDone(fTime))
		return false;

	float fLeft = m_Timer.GetFractionLeft();
	float fPart = 1.0f - fLeft;
	m_Strip.DeleteAll();
	DVector vTarget;
	g_pClientDE->GetObjectPos(m_hTarget, &vTarget);

	float fAlpha = fLeft * 0.65f + 0.25f;
	m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, fAlpha);

	DVector vMove(0.0f, fPart * 384.0f, 0.0f);
	DVector vTop = m_vTopPos + m_vPos;
	m_Top.m_vCenter = DVector(vTop.x, vTop.y + 128.0f, vTop.z) + vMove;
	m_Top.m_vUp = m_vForward;
	m_Top.m_fHeight = m_fWidth;
	m_Top.m_vRight = m_vRight;
	m_Top.m_fWidth = m_fWidth;
	m_Bottom = m_Top;
	m_Bottom.m_fHeight *= 0.8f;
	m_Bottom.m_fWidth *= 0.8f;
	m_Bottom.m_vCenter = m_vBottomPos + m_vPos;
	m_Strip.AddStar(&m_Top, &m_Bottom);
	g_pClientDE->SetObjectPos(m_Strip.m_hStrip, &vTarget);

#ifdef KISSSRC_MODERN
	m_Top.m_fAngle += ModernFrames(fTime) * 10.0f;
#else
	m_Top.m_fAngle += 10.0f;
#endif
	if(m_Top.m_fAngle >= 360.0f)
		m_Top.m_fAngle -= 360.0f;
	return true;
}
