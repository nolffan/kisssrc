// PunisherWeapon.cpp -- the punisher of the Demon: a blade that the player swings.
//
// cshell.dll 0x2008adb0 to 0x2008b770. The names are ours.

#include <string.h>
#include "PunisherWeapon.h"
#include "ClientShell.h"
#include "PlayerDecls.h"
#include "WeaponMgr.h"

typedef char CheckPunisher[sizeof(PunisherWeapon) == 0x2fec ? 1 : -1];

#define MODEL_SWING				2		// the entry in WeaponType::m_pModels
#define ANIM_RETURN				6
#define PLAYERFLAG_VISIBLE		0x40000000


PunisherWeapon::PunisherWeapon(CClientShell *pShell)
{
	m_pType = &g_Punisher;
	SetShell(pShell);
	m_bReturn = false;
}


PunisherWeapon::~PunisherWeapon()
{
	HideLight();
}


void PunisherWeapon::HideLight()
{
	ClientWeapon::HideLight();
	RemoveSwing();
}


bool PunisherWeapon::Attack()
{
	if(!m_bReturn && m_nAnim != m_nSwingAnim && ClientWeapon::Attack())
	{
		m_bReturn = false;
		g_pClientDE->SetModelLooping(m_Swing, DFALSE);
		g_pClientDE->SetModelAnimation(m_Swing, GetAnim(ObjectRef(m_Swing.m_hObject), MODEL_SWING, m_nAttackAnim));

		FadeRibbon *pRibbon = GetFree();
		if(pRibbon)
		{
			pRibbon->Start();
			// Retail bug: Find can give NULL.
			PlayerView *pView = g_NetClient.m_Views.Find(g_NetClient.m_nID);
			float fAlpha = (pView->m_dwFlags & PLAYERFLAG_VISIBLE) ? 1.0f : 0.25f;
			pRibbon->m_Strip.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
			pRibbon->m_Strip.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
			pRibbon->m_Strip.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
			pRibbon->m_Strip.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
		}
		return true;
	}
	return false;
}


bool PunisherWeapon::Select(int nWeapon, bool bSend)
{
	if(!ClientWeapon::Select(nWeapon, bSend))
	{
		CreateSwing();
		return false;
	}
	HideLight();
	return true;
}


bool PunisherWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;
	m_nSwingAnim = 0;
	CreateSwing();
	return true;
}


void PunisherWeapon::OnAnimEnd()
{
	ClientWeapon::OnAnimEnd();
	switch(m_nAnim)
	{
		case 5:
		{
			Ribbon *pRibbon = GetEmitting();
			if(pRibbon)
				pRibbon->Stop();
		}
		// It continues with the next case.
		case 2:
			m_bReturn = true;
			break;

		case ANIM_RETURN:
		{
			Ribbon *pRibbon = GetEmitting();
			if(pRibbon)
				pRibbon->Stop();
			break;
		}

		case 1:
			m_nModel = 0;
			m_nAttackAnim = 2;
			break;
	}
}


void PunisherWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	ClientWeapon::Update(fTime, pPos, pRot);
	for(int i=0; i < NUM_PUNISHER_RIBBONS; i++)
		m_Ribbons[i].Update(fTime);

	if(m_bReturn)
	{
		Ribbon *pRibbon = GetEmitting();
		if(pRibbon)
			pRibbon->Stop();

		m_nSwingAnim = ANIM_RETURN;
		PlayAnim(ObjectRef(m_Model.m_hObject), false, m_nModel, ANIM_RETURN);
		if(m_nSwingAnim == ANIM_RETURN)
			PlayAnim(ObjectRef(m_Swing.m_hObject), false, MODEL_SWING, ANIM_RETURN);
		m_nAttackAnim = 2;
		m_bReturn = false;
	}
}


void PunisherWeapon::SetPos(DVector *pPos, Rotation *pRot)
{
	ClientWeapon::SetPos(pPos, pRot);

	Rotation rRot;
	g_pClientDE->GetObjectRotation(m_Model, &rRot);
	g_pClientDE->SetObjectRotation(m_Swing, &rRot);
	DVector vPos;
	g_pClientDE->GetObjectPos(m_Model, &vPos);
	g_pClientDE->SetObjectPos(m_Swing, &vPos);
}


void PunisherWeapon::Show(bool bShow)
{
	ClientWeapon::Show(bShow);
	for(int i=0; i < NUM_PUNISHER_RIBBONS; i++)
		m_Ribbons[i].Show(bShow);
}


bool PunisherWeapon::CreateSwing()
{
	bool bShow = g_pClientShell->m_pWeaponMgr->m_bShow;
	if(!m_Swing)
	{
		ObjectCreateStruct create;
		create.Clear();
		create.m_Flags2 = 0;
		create.m_Scale = m_pType->m_Unknown20;
		create.m_ObjectType = OT_MODEL;
		create.m_Flags = 0;
		VEC_COPY(create.m_Scale, m_pType->m_Unknown20);
		strcpy(create.m_Filename, m_pType->m_pModels[MODEL_SWING].m_pModel);
		m_Swing.m_hObject = MakeObject(&create);
		if(!m_Swing)
			return false;
		g_pClientDE->SetModelLooping(m_Swing, DFALSE);
	}

	for(int i=0; i < NUM_PUNISHER_RIBBONS; i++)
	{
		FadeRibbon *pRibbon = &m_Ribbons[i];
		pRibbon->m_Timer.SetMaxStep(2.0f);
		pRibbon->m_hParent.m_hObject = m_Model.m_hObject;
		pRibbon->m_pSource = this;
		pRibbon->m_fDuration = 2.0f;
		pRibbon->m_pSprite = m_pType->m_pSprites[1];
		if(pRibbon->Create())
		{
			if(m_pShell->m_pWeaponMgr->m_bShow)
				pRibbon->m_Object.AddFlags(FLAG_VISIBLE | FLAG_REALLYCLOSE);
			g_pClientDE->SetObjectFlags2(pRibbon->m_Object, g_pClientDE->GetObjectFlags2(pRibbon->m_Object) | 8);
			pRibbon->Show(bShow);
		}
	}
	return true;
}


void PunisherWeapon::RemoveSwing()
{
	for(int i=0; i < NUM_PUNISHER_RIBBONS; i++)
		m_Ribbons[i].Remove();
	DELETE_OBJECT(m_Swing);
}


FadeRibbon* PunisherWeapon::GetEmitting()
{
	for(int i=0; i < NUM_PUNISHER_RIBBONS; i++)
	{
		if(m_Ribbons[i].m_bActive && m_Ribbons[i].m_bEmit)
			return &m_Ribbons[i];
	}
	return 0;
}


FadeRibbon* PunisherWeapon::GetFree()
{
	for(int i=0; i < NUM_PUNISHER_RIBBONS; i++)
	{
		if(!m_Ribbons[i].m_Timer.IsActive())
			return &m_Ribbons[i];
	}
	return 0;
}


void PunisherWeapon::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	Rotation rRot;
	char *pNode = m_Swing.FindNode("node1");
	if(pNode)
	{
		g_pClientDE->GetModelNodeTransform(m_Swing, pNode, pPos1, &rRot);
		pNode = m_Swing.FindNode("node2");
		if(pNode)
			g_pClientDE->GetModelNodeTransform(m_Swing, pNode, pPos2, &rRot);
	}
}
