// WeaponEffects.cpp -- the effects of each weapon that another player has.
//
// cshell.dll 0x200df730 to 0x200e2020. The names are ours.

#include <math.h>
#include <string.h>
#include "WeaponEffect.h"
#include "ConVar.h"
#include "ObjectCreate.h"
#include "OtherParts.h"
#include "FlameColumn.h"
#include "Random.h"


ThornBladeEffect::ThornBladeEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pRibbon = 0;
	m_pType = &g_ThornBlade;
	m_bKeySound = true;
}


ThornBladeEffect::~ThornBladeEffect()
{
	ThornBladeEffect::Remove();
}


void ThornBladeEffect::Remove()
{
	WeaponEffect::Remove();
	for(int i=0; i < NUM_BLADE_RIBBONS; i++)
		m_Ribbons[i].Remove();
}


void ThornBladeEffect::Start()
{
	WeaponEffect::Start();
	for(int i=0; i < NUM_BLADE_RIBBONS; i++)
	{
		TimedRibbon *pRibbon = &m_Ribbons[i];

		pRibbon->m_hParent.m_hObject = m_hObject;
		pRibbon->m_pSource = this;
		pRibbon->m_pSprite = m_pType->m_pSprites[1];
		pRibbon->m_fLife = 0.35f;
		pRibbon->Create();
	}
}


void ThornBladeEffect::Stop()
{
	WeaponEffect::Stop();
}


void ThornBladeEffect::StartAttack()
{
	WeaponEffect::StartAttack();
}


bool ThornBladeEffect::StopAttack()
{
	return WeaponEffect::StopAttack() ? true : false;
}


void ThornBladeEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
	for(int i=0; i < NUM_BLADE_RIBBONS; i++)
	{
		if(m_Ribbons[i].IsActive())
			m_Ribbons[i].Update(fTime);
		if(g_pClientDE->GetObjectFlags(m_hObject) & FLAG_VISIBLE)
			m_Ribbons[i].Show(true);
		else
			m_Ribbons[i].Show(false);
	}
}


void ThornBladeEffect::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	Rotation rRot;
	ObjectHandle hObject = GetPart(EFFECTPART_0);

	char *pNode = hObject.FindNode("#top");
	if(!pNode)
		return;
	g_pClientDE->GetModelNodeTransform(hObject, pNode, pPos1, &rRot);

	pNode = hObject.FindNode("#base");
	if(!pNode)
		return;
	g_pClientDE->GetModelNodeTransform(hObject, pNode, pPos2, &rRot);
}


inline void ThornBladeEffect::StartRibbon()
{
	if(m_pRibbon)
		return;

	for(int i=0; i < NUM_BLADE_RIBBONS; i++)
	{
		if(!m_Ribbons[i].IsActive())
		{
			TimedRibbon *pRibbon = &m_Ribbons[i];
			float fAlpha = (m_pView->m_dwFlags & 0x40000000) ? 0.5f : 0.25f;
			pRibbon->m_Strip.m_Corners[3].m_Color.m_Color[3] =
				pRibbon->m_Strip.m_Corners[2].m_Color.m_Color[3] =
				pRibbon->m_Strip.m_Corners[1].m_Color.m_Color[3] =
				pRibbon->m_Strip.m_Corners[0].m_Color.m_Color[3] = fAlpha;
			pRibbon->Start();
			m_pRibbon = pRibbon;
			return;
		}
	}
}


inline void ThornBladeEffect::StopRibbon()
{
	if(m_pRibbon)
	{
		m_pRibbon->Stop();
		m_pRibbon = 0;
	}
}


void ThornBladeEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	WeaponEffect::OnModelKey(hObject, pArgs);

	char **ppArgs = pArgs->argv;
	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp(ppArgs[i], "swoosh_start") == 0)
			StartRibbon();
		else if(stricmp(ppArgs[i], "swoosh_stop") == 0)
			StopRibbon();
	}
}


PunisherEffect::PunisherEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pRibbon = 0;
	m_pType = &g_Punisher;
	m_bKeySound = true;
}


PunisherEffect::~PunisherEffect()
{
	PunisherEffect::Remove();
}


void PunisherEffect::Remove()
{
	WeaponEffect::Remove();
	for(int i=0; i < NUM_BLADE_RIBBONS; i++)
		m_Ribbons[i].Remove();
}


void PunisherEffect::Start()
{
	WeaponEffect::Start();
	for(int i=0; i < NUM_BLADE_RIBBONS; i++)
	{
		TimedRibbon *pRibbon = &m_Ribbons[i];

		pRibbon->m_hParent.m_hObject = m_hObject;
		pRibbon->m_pSource = this;
		pRibbon->m_pSprite = m_pType->m_pSprites[1];
		pRibbon->m_fLife = 0.35f;
		pRibbon->Create();
	}
}


void PunisherEffect::Stop()
{
	WeaponEffect::Stop();
}


void PunisherEffect::StartAttack()
{
	WeaponEffect::StartAttack();
}


bool PunisherEffect::StopAttack()
{
	return WeaponEffect::StopAttack() ? true : false;
}


void PunisherEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
	for(int i=0; i < NUM_BLADE_RIBBONS; i++)
	{
		if(m_Ribbons[i].IsActive())
			m_Ribbons[i].Update(fTime);
		if(g_pClientDE->GetObjectFlags(m_hObject) & FLAG_VISIBLE)
			m_Ribbons[i].Show(true);
		else
			m_Ribbons[i].Show(false);
	}
}


void PunisherEffect::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	Rotation rRot;
	ObjectHandle hObject = GetPart(EFFECTPART_2);

	char *pNode = hObject.FindNode("#top");
	if(!pNode)
		return;
	g_pClientDE->GetModelNodeTransform(hObject, pNode, pPos1, &rRot);

	pNode = hObject.FindNode("#base");
	if(!pNode)
		return;
	g_pClientDE->GetModelNodeTransform(hObject, pNode, pPos2, &rRot);
}


inline void PunisherEffect::StartRibbon()
{
	if(m_pRibbon)
		return;

	for(int i=0; i < NUM_BLADE_RIBBONS; i++)
	{
		if(!m_Ribbons[i].IsActive())
		{
			TimedRibbon *pRibbon = &m_Ribbons[i];
			float fAlpha = (m_pView->m_dwFlags & 0x40000000) ? 0.5f : 0.25f;
			pRibbon->m_Strip.m_Corners[3].m_Color.m_Color[3] =
				pRibbon->m_Strip.m_Corners[2].m_Color.m_Color[3] =
				pRibbon->m_Strip.m_Corners[1].m_Color.m_Color[3] =
				pRibbon->m_Strip.m_Corners[0].m_Color.m_Color[3] = fAlpha;
			pRibbon->Start();
			m_pRibbon = pRibbon;
			return;
		}
	}
}


inline void PunisherEffect::StopRibbon()
{
	if(m_pRibbon)
	{
		m_pRibbon->Stop();
		m_pRibbon = 0;
	}
}


void PunisherEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	WeaponEffect::OnModelKey(hObject, pArgs);

	char **ppArgs = pArgs->argv;
	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp(ppArgs[i], "swoosh_start") == 0)
			StartRibbon();
		else if(stricmp(ppArgs[i], "swoosh_stop") == 0)
			StopRibbon();
	}
}


TwisterEffect::TwisterEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_Twister;
}


TwisterEffect::~TwisterEffect()
{
	TwisterEffect::Remove();
}


void TwisterEffect::Remove()
{
	WeaponEffect::Remove();
	m_Left.Remove();
	m_Right.Remove();
}


void TwisterEffect::Start()
{
	WeaponEffect::Start();

	m_Left.Create(8, 6, m_pType->m_pSprites[1]);
	HLOCALOBJ hObject = m_Left.m_hObject;
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hObject);
	g_pClientDE->SetObjectFlags(hObject, dwFlags | 0x10);
	m_Left.m_fStart = 0.55f;

	m_Right.Create(8, 6, m_pType->m_pSprites[1]);
	hObject = m_Right.m_hObject;
	dwFlags = g_pClientDE->GetObjectFlags(hObject);
	g_pClientDE->SetObjectFlags(hObject, dwFlags | 0x10);
	m_Right.m_fStart = 0.55f;
}


void TwisterEffect::Stop()
{
	WeaponEffect::Stop();
}


void TwisterEffect::StartAttack()
{
	WeaponEffect::StartAttack();
}


bool TwisterEffect::StopAttack()
{
	if(!WeaponEffect::StopAttack())
		return false;
	m_Left.DeletePolys();
	m_Right.DeletePolys();
	return true;
}


void TwisterEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
	if(!m_bAttack)
		return;

	if(!(g_pClientDE->GetObjectFlags(m_hObject) & FLAG_VISIBLE))
	{
		m_Left.DeletePolys();
		m_Right.DeletePolys();
		return;
	}

	DVector vScale(4.5f, 4.5f, 4.5f);
	AimFrame frame;
	DVector vPos(0.0f, 0.0f, 0.0f);
	Rotation rRot;

	ObjectHandle hLeft = GetPart(EFFECTPART_2);
	char *pNode = hLeft.FindNode("#lnode");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(hLeft, pNode, &vPos, &rRot);

	frame.Set(&vPos, &rRot);
	float fMove = fTime * 10.0f;
	m_Left.m_Color = StripColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Left.m_fRepeatU = 6.0f;
	m_Left.m_fRepeatV = 6.0f;
	m_Left.m_fU -= fMove;
	if(m_Left.m_fU < 0.0f)
		m_Left.m_fU += 1.0f;
	float fTurn = fTime * 128.0f;
	m_Left.m_fTurn -= fTurn;
	if(m_Left.m_fTurn < 0.0f)
		m_Left.m_fTurn += 360.0f;
	m_Left.Update(frame, vScale);

	ObjectHandle hRight = GetPart(EFFECTPART_0);
	pNode = hRight.FindNode("#rnode");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(hRight, pNode, &vPos, &rRot);

	frame.Set(&vPos, &rRot);
	m_Right.m_Color = StripColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Right.m_fRepeatU = 6.0f;
	m_Right.m_fRepeatV = 6.0f;
	m_Right.m_fU -= fMove;
	if(m_Right.m_fU < 0.0f)
		m_Right.m_fU += 1.0f;
	m_Right.m_fTurn += fTurn;
	if(m_Right.m_fTurn >= 360.0f)
		m_Right.m_fTurn -= 360.0f;
	m_Right.Update(frame, vScale);
}


BeastClawsEffect::BeastClawsEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_BeastClaws;
}


BeastClawsEffect::~BeastClawsEffect()
{
	BeastClawsEffect::Remove();
}


void BeastClawsEffect::Remove()
{
	WeaponEffect::Remove();
	for(int i=0; i < NUM_CLAW_RIBBONS; i++)
		m_Ribbons[i].Remove();
}


void BeastClawsEffect::Start()
{
	WeaponEffect::Start();
	for(int i=0; i < NUM_CLAW_RIBBONS; i++)
	{
		m_Ribbons[i].m_hParent.m_hObject = m_hObject;
		m_Ribbons[i].m_pSource = this;
		m_Ribbons[i].m_pSprite = g_WindBlade.m_pSprites[2];
		m_Ribbons[i].m_fLife = 0.25f;
		m_Ribbons[i].m_fEmitTime = 0.367f;
		m_Ribbons[i].Create();
		m_Ribbons[i].m_Strip.m_dwFlags |= 2;
		if(m_Ribbons[i].m_Object)
		{
			m_Ribbons[i].m_Strip.m_Corners[0].SetColor(StripColor(0.4392f, 0.7411f, 0.0f, 0.05f));
			m_Ribbons[i].m_Strip.m_Corners[1].SetColor(StripColor(0.4392f, 0.7411f, 0.0f, 0.05f));
			m_Ribbons[i].m_Strip.m_Corners[2].SetColor(StripColor(0.4392f, 0.7411f, 0.0f, 0.2f));
			m_Ribbons[i].m_Strip.m_Corners[3].SetColor(StripColor(0.4392f, 0.7411f, 0.0f, 0.2f));
		}
	}
}


void BeastClawsEffect::Stop()
{
	WeaponEffect::Stop();
}


void BeastClawsEffect::StartAttack()
{
	WeaponEffect::StartAttack();
}


bool BeastClawsEffect::StopAttack()
{
	return WeaponEffect::StopAttack() ? true : false;
}


void BeastClawsEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
	for(int i=0; i < NUM_CLAW_RIBBONS; i++)
	{
		if(m_Ribbons[i].IsActive())
			m_Ribbons[i].Update(fTime);
	}
}


void BeastClawsEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	WeaponEffect::OnModelKey(hObject, pArgs);

	char **ppArgs = pArgs->argv;
	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp(ppArgs[i], "right_trail_start") == 0)
			StartRibbons(0, NUM_CLAW_RIBBONS/2);
		else if(stricmp(ppArgs[i], "right_trail_stop") == 0)
			StopRibbons(0, NUM_CLAW_RIBBONS/2);
		else if(stricmp(ppArgs[i], "left_trail_start") == 0)
			StartRibbons(NUM_CLAW_RIBBONS/2, NUM_CLAW_RIBBONS);
		else if(stricmp(ppArgs[i], "left_trail_stop") == 0)
			StopRibbons(NUM_CLAW_RIBBONS/2, NUM_CLAW_RIBBONS);
	}
}


void BeastClawsEffect::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	// This uses the size of Ribbon, and not of TimedRibbon: from the eighth ribbon,
	// the number is too large, and the last one is not in the table. (Retail.)
#ifdef KISSSRC_MODERN
	int nRibbon = (TimedRibbon*)pRibbon - m_Ribbons;
#else
	int nRibbon = pRibbon - m_Ribbons;
#endif
	char *pNodes[NUM_CLAW_RIBBONS] =
	{
		"#rnode1", "#rnode2", "#rnode3", "#rnode4", "#rnode5",
		"#lnode1", "#lnode2", "#lnode3", "#lnode4", "#lnode5"
	};
	DVector vPos;
	Rotation rRot;
	ObjectHandle hObject;

	if(m_pParts)
	{
		hObject = (nRibbon < NUM_CLAW_RIBBONS/2) ? m_pParts[EFFECTPART_0] : m_pParts[EFFECTPART_2];
	}

	char *pNode = hObject.FindNode(pNodes[nRibbon]);
	if(pNode)
		g_pClientDE->GetModelNodeTransform(hObject, pNode, &vPos, &rRot);

	*pPos1 = vPos + DVector(0.5f, 0.0f, 0.0f);
	*pPos2 = vPos - DVector(0.5f, 0.0f, 0.0f);
}


MagmaCannonEffect::MagmaCannonEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_MagmaCannon;
}


void MagmaCannonEffect::Remove()
{
	WeaponEffect::Remove();
}


void MagmaCannonEffect::Start()
{
	WeaponEffect::Start();
}


void MagmaCannonEffect::Stop()
{
	WeaponEffect::Stop();
}


void MagmaCannonEffect::StartAttack()
{
	WeaponEffect::StartAttack();
	if(!(g_pClientDE->GetObjectFlags(m_hObject) & FLAG_VISIBLE))
		return;

	ObjectHandle hObject;
	hObject = GetPart(EFFECTPART_1);
	char *pNode = hObject.FindNode("#muzzle");
	if(pNode)
	{
		Rotation rRot;
		DVector vPos, vForward;

		g_pClientDE->GetModelNodeTransform(hObject, pNode, &vPos, &rRot);
		rRot.GetForward(&vForward);
		g_FlameColumns.Add(&vPos, &vForward, m_pType->m_pSprites[9], 0.15f, 4.0f);
	}
}


bool MagmaCannonEffect::StopAttack()
{
	return WeaponEffect::StopAttack() ? true : false;
}


void MagmaCannonEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
}


void MagmaCannonEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	WeaponEffect::OnModelKey(hObject, pArgs);
}


ZeroCannonEffect::ZeroCannonEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_ZeroCannon;
}


void ZeroCannonEffect::Remove()
{
	WeaponEffect::Remove();
	StopSound(EFFECTSOUND_LOOP);
}


void ZeroCannonEffect::Start()
{
	WeaponEffect::Start();
	PlaySound(EFFECTSOUND_LOOP, true);
}


void ZeroCannonEffect::Stop()
{
	WeaponEffect::Stop();
	StopSound(EFFECTSOUND_LOOP);
}


void ZeroCannonEffect::StartAttack()
{
	WeaponEffect::StartAttack();
}


bool ZeroCannonEffect::StopAttack()
{
	return WeaponEffect::StopAttack() ? true : false;
}


void ZeroCannonEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
	if(!m_bAttack)
		return;
	if(!(g_pClientDE->GetObjectFlags(m_hObject) & FLAG_VISIBLE))
		return;

	ObjectHandle hObject = GetPart(EFFECTPART_1);
	char *pNodes[6] = {"#muzzle1", "#muzzle2", "#muzzle3", "#muzzle4", "#muzzle5", "#muzzle6"};
	char *pNode = hObject.FindNode(pNodes[RandomInt(5)]);
	if(pNode)
	{
		DVector vPos, vForward;
		Rotation rRot;

		g_pClientDE->GetModelNodeTransform(hObject, pNode, &vPos, &rRot);
		rRot.GetForward(&vForward);
		g_FlameColumns.Add(&vPos, &vForward, m_pType->m_pSprites[6], 0.15f, 0.35f);
	}
}


void ZeroCannonEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	WeaponEffect::OnModelKey(hObject, pArgs);
}


DracoEffect::DracoEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_Draco;
	m_pShot = 0;
	g_pCommonLT->SetConVar2("dw_fwd", "-20", 0);
	g_pCommonLT->SetConVar2("dw_rt", "0", 0);
	g_pCommonLT->SetConVar2("dw_up", "0", 0);
}


DracoEffect::~DracoEffect()
{
	DracoEffect::Remove();
}


// This does not call the function of the base class: the sounds and m_bAttack stay. (Retail.)
void DracoEffect::Remove()
{
	if(m_pShot)
	{
		m_pShot->Remove();
		m_pShot = 0;
	}
	StopSound(EFFECTSOUND_DRACOLOOP);
}


void DracoEffect::Start()
{
	WeaponEffect::Start();
	if(!m_pShot)
	{
		m_pShot = (DracoShot*)ShotMgr::AddShot(&g_ShotMgr, 0, SHOT_DRACO, false, NO_SHOT_ID, 0);
		if(m_pShot)
			m_pShot->SetSource(this);
	}
	m_bStartLoop = false;
}


void DracoEffect::Stop()
{
	WeaponEffect::Stop();
}


void DracoEffect::StartAttack()
{
	if(!m_bAttack)
	{
		WeaponEffect::StartAttack();
		m_Timer.Start(0.933f);
	}
}


bool DracoEffect::StopAttack()
{
	if(!WeaponEffect::StopAttack())
		return false;
	m_Timer.SetActive(false);
	if(m_pShot)
		m_pShot->StopFire();
	StopSound(EFFECTSOUND_DRACOLOOP);
	m_bStartLoop = true;
	return true;
}


void DracoEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
	if(m_Timer.IsActive() && m_Timer.IsDone(fTime) && m_pShot)
		m_pShot->StartFire();
	UpdateScale();
	if(m_bAttack && m_bStartLoop)
	{
		HSOUNDDE hSound = m_hAttackSound;
		if(g_pClientDE->IsDone(hSound))
		{
			PlaySound(EFFECTSOUND_DRACOLOOP, true);
			m_bStartLoop = false;
		}
	}
}


void DracoEffect::UpdateScale()
{
	float fScale;
	if(m_pView->m_dwFlags & 0x40000000)
		fScale = 1.1f;
	else
		fScale = 1.0f;
	SetObjectScale(m_pParts ? m_pParts[EFFECTPART_15] : ObjectHandle(0), fScale, fScale, fScale);
}


void DracoEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	WeaponEffect::OnModelKey(hObject, pArgs);
}


void DracoEffect::GetAim(DVector *pPos, DRotation *pRot)
{
	if(!m_pParts)
		return;

	DVector vOffset;
	vOffset.x = GetVarFloat("dw_fwd");
	vOffset.y = GetVarFloat("dw_rt");
	vOffset.z = GetVarFloat("dw_up");

	if(m_pParts)
	{
		char *pNode = m_pParts[EFFECTPART_15].FindNode("#muzzle");
		if(pNode)
			g_pClientDE->GetModelNodeTransform(m_pParts[EFFECTPART_15], pNode, pPos, pRot);
		// Only the position is from the node.
		g_pClientDE->GetObjectRotation(m_pParts[EFFECTPART_14], pRot);
	}

	((Rotation*)pRot)->SetEuler(m_pView->m_fYaw + MATH_PI, -m_pView->m_fPitch, 0.0f);

	DVector vUp, vRight, vForward;
	((Rotation*)pRot)->GetVectors(&vForward, &vUp, &vRight);
	*pPos += vForward * vOffset.x;
	*pPos += vRight * vOffset.y;
	*pPos += vUp * vOffset.z;
}


void DracoEffect::OnShotGone()
{
	m_pShot = 0;
}


StargazeEffect::StargazeEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_Stargaze;
}


StargazeEffect::~StargazeEffect()
{
	StargazeEffect::Remove();
}


// This does not call the function of the base class: the other sounds and m_bAttack stay. (Retail.)
void StargazeEffect::Remove()
{
	RemoveStar();
	StopSound(EFFECTSOUND_LOOP);
}


void StargazeEffect::Start()
{
	WeaponEffect::Start();

	char *pSprite = g_Stargaze.m_pSprites[2];
	ObjectCreateStruct create;
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = FLAG_VISIBLE | FLAG_LINESYSTEMSPRITE | 0x10;
	create.m_Flags2 = 0x10;
	if(pSprite)
	{
		create.m_Flags |= FLAG_LINESYSTEMSPRITE;
		strcpy(create.m_SkinName, pSprite);
	}
	m_hStar = g_pClientDE->CreateObject(&create);

	m_vAngles = g_vZero;
	m_vPhases = g_vZero;
	PlaySound(EFFECTSOUND_LOOP, true);
}


void StargazeEffect::Stop()
{
	WeaponEffect::Stop();
	StopSound(EFFECTSOUND_LOOP);
}


void StargazeEffect::StartAttack()
{
	WeaponEffect::StartAttack();
}


bool StargazeEffect::StopAttack()
{
	return WeaponEffect::StopAttack() ? true : false;
}


void StargazeEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
	m_ShrinkTimer.Update(fTime);
	m_Unknown150.Update(fTime);

	// The star is between the hands.
	DVector vPos1(0.0f, 0.0f, 0.0f);
	DVector vPos2(0.0f, 0.0f, 0.0f);
	if(m_pParts)
	{
		g_pClientDE->GetObjectPos(m_pParts[EFFECTPART_2], &vPos1);
		g_pClientDE->GetObjectPos(m_pParts[EFFECTPART_0], &vPos2);
	}
	DVector vCenter = (vPos2 - vPos1) * 0.5f + vPos1;

	m_Star.Remove();

	Rotation rRot;
	g_pClientDE->GetObjectRotation(m_hObject, &rRot);
	g_pClientDE->EulerRotateX(&rRot, DEG_TO_RAD(m_vAngles.x));
	g_pClientDE->EulerRotateY(&rRot, DEG_TO_RAD(m_vAngles.y));
	g_pClientDE->EulerRotateZ(&rRot, DEG_TO_RAD(m_vAngles.z));

	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);

	m_vPhases.x += fTime;
	if(m_vPhases.x >= 360.0f)
		m_vPhases.x -= 360.0f;
	m_vPhases.y += fTime * 0.8f;
	if(m_vPhases.y >= 360.0f)
		m_vPhases.y -= 360.0f;
	m_vPhases.z += fTime * 0.5f;
	if(m_vPhases.z >= 360.0f)
		m_vPhases.z -= 360.0f;
	m_vAngles.x = (float)sin(m_vPhases.x) * 10.0f;
	m_vAngles.y = (float)sin(m_vPhases.y) * 15.0f;
	m_vAngles.z = (float)sin(m_vPhases.z) * 8.0f;

	m_Star.m_Corners[0].m_vPos = vCenter - vUp * 5.0f - vRight * 5.0f;
	m_Star.m_Corners[1].m_vPos = vCenter - vUp * 5.0f + vRight * 5.0f;
	m_Star.m_Corners[2].m_vPos = vCenter + vUp * 5.0f - vRight * 5.0f;
	m_Star.m_Corners[3].m_vPos = vCenter + vUp * 5.0f + vRight * 5.0f;

	StripColor color(1.0f, 1.0f, 1.0f, 0.9f);
	m_Star.m_Corners[0].SetColor(color);
	m_Star.m_Corners[1].SetColor(color);
	m_Star.m_Corners[2].SetColor(color);
	m_Star.m_Corners[3].SetColor(color);

	g_pClientDE->SetObjectPos(m_hStar, &vCenter);
	m_Star.Create(m_hStar);
}


void StargazeEffect::RemoveStar()
{
	if(m_hStar)
	{
		m_Star.Remove();
		if(g_pObjectHook)
			g_pObjectHook->OnDelete(m_hStar.m_hObject);
		g_pClientDE->DeleteObject(m_hStar);
		m_hStar = 0;
	}
}


void StargazeEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	WeaponEffect::OnModelKey(hObject, pArgs);

	char **ppArgs = pArgs->argv;
	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp(ppArgs[i], "shrinkstar") == 0)
			m_ShrinkTimer.Start(0.1f);
	}
}


ScourgeEffect::ScourgeEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_Scourge;
}


// This does not call the function of the base class: the sounds and m_bAttack stay. (Retail.)
void ScourgeEffect::Remove()
{
}


void ScourgeEffect::Start()
{
	WeaponEffect::Start();
	PlayAnim("static");
}


void ScourgeEffect::Stop()
{
	WeaponEffect::Stop();
}


void ScourgeEffect::StartAttack()
{
	WeaponEffect::StartAttack();
	PlayAnim("attack");
}


bool ScourgeEffect::StopAttack()
{
	return WeaponEffect::StopAttack() ? true : false;
}


void ScourgeEffect::Update(float fTime)
{
	WeaponEffect::Update(fTime);
}


void ScourgeEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	WeaponEffect::OnModelKey(hObject, pArgs);
}


FistsEffect::FistsEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_Fists;
}


WindBladeEffect::WindBladeEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_WindBlade;
}


GalaxionEffect::GalaxionEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_Galaxion;
}


void GalaxionEffect::Remove()
{
	WeaponEffect::Remove();
	StopSound(EFFECTSOUND_LOOP);
}


void GalaxionEffect::Start()
{
	WeaponEffect::Start();
	PlaySound(EFFECTSOUND_LOOP, true);
}


void GalaxionEffect::Stop()
{
	WeaponEffect::Stop();
	StopSound(EFFECTSOUND_LOOP);
}


SpiritLanceEffect::SpiritLanceEffect(PlayerView *pView) : WeaponEffect(pView)
{
	m_pType = &g_SpiritLance;
}
