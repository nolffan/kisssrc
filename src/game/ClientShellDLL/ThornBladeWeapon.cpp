// ThornBladeWeapon.cpp -- the sword of the Starbearer.
//
// cshell.dll 0x200936f0 to 0x20093d20. The names are ours.

#include <string.h>
#include "ThornBladeWeapon.h"
#include "ClientShell.h"
#include "PlayerDecls.h"
#include "WeaponMgr.h"

typedef char CheckThornBlade[sizeof(ThornBladeWeapon) == 0x2fe4 ? 1 : -1];

#define PLAYERFLAG_VISIBLE		0x40000000
#define ATTACK_PUSHRIGHT		0x01		// for the server: the direction of the push


ThornBladeWeapon::ThornBladeWeapon(CClientShell *pShell)
{
	m_pType = &g_ThornBlade;
	SetShell(pShell);
}


ThornBladeWeapon::~ThornBladeWeapon()
{
	HideLight();
}


void ThornBladeWeapon::HideLight()
{
	ClientWeapon::HideLight();
	RemoveRibbons();
}


bool ThornBladeWeapon::Create()
{
	return ClientWeapon::Create() ? true : false;
}


bool ThornBladeWeapon::Attack()
{
	if(!ClientWeapon::Attack())
		return false;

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
	m_bPushRight = false;
	return true;
}


bool ThornBladeWeapon::Select(int nWeapon, bool bSend)
{
	if(!ClientWeapon::Select(nWeapon, bSend))
	{
		CreateRibbons();
		return false;
	}
	HideLight();
	return true;
}


bool ThornBladeWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;
	return CreateRibbons();
}


void ThornBladeWeapon::OnAnimEnd()
{
	ClientWeapon::OnAnimEnd();
	switch(m_nAnim)
	{
		case 2:
		{
			Ribbon *pRibbon = GetEmitting();
			if(pRibbon)
				pRibbon->Stop();
			break;
		}
	}
}


void ThornBladeWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	ClientWeapon::Update(fTime, pPos, pRot);
	for(int i=0; i < NUM_THORNBLADE_RIBBONS; i++)
	{
		Ribbon *pRibbon = &m_Ribbons[i];
		if(pRibbon->IsActive())
			pRibbon->Update(fTime);
	}
}


void ThornBladeWeapon::Show(bool bShow)
{
	ClientWeapon::Show(bShow);
	for(int i=0; i < NUM_THORNBLADE_RIBBONS; i++)
		m_Ribbons[i].Show(bShow);
}


void ThornBladeWeapon::SendAttack(int nIndex, DVector vPos, Rotation rRot, DDWORD dwFlags)
{
	if(m_bPushRight)
		dwFlags |= ATTACK_PUSHRIGHT;
	ClientWeapon::SendAttack(nIndex, vPos, rRot, dwFlags);
}


int ThornBladeWeapon::OnOtherKey(int i, char **ppArgs, int nArgs)
{
	if(stricmp(ppArgs[i-1], "pushright") == 0)
		m_bPushRight = true;
	return i;
}


bool ThornBladeWeapon::CreateRibbons()
{
	bool bShow = g_pClientShell->m_pWeaponMgr->m_bShow;
	for(int i=0; i < NUM_THORNBLADE_RIBBONS; i++)
	{
		Ribbon *pRibbon = &m_Ribbons[i];
		pRibbon->m_hParent.m_hObject = m_Model.m_hObject;
		pRibbon->m_pSource = this;
		pRibbon->m_pSprite = m_pType->m_pSprites[1];
		((FadeRibbon*)pRibbon)->m_fDuration = 2.0f;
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


void ThornBladeWeapon::RemoveRibbons()
{
	for(int i=0; i < NUM_THORNBLADE_RIBBONS; i++)
	{
		Ribbon *pRibbon = &m_Ribbons[i];
		pRibbon->Remove();
	}
}


FadeRibbon* ThornBladeWeapon::GetEmitting()
{
	for(int i=0; i < NUM_THORNBLADE_RIBBONS; i++)
	{
		Ribbon *pRibbon = &m_Ribbons[i];
		if(pRibbon->IsActive() && pRibbon->m_bEmit)
			return &m_Ribbons[i];
	}
	return 0;
}


FadeRibbon* ThornBladeWeapon::GetFree()
{
	for(int i=0; i < NUM_THORNBLADE_RIBBONS; i++)
	{
		Ribbon *pRibbon = &m_Ribbons[i];
		if(!pRibbon->IsActive())
			return &m_Ribbons[i];
	}
	return 0;
}


void ThornBladeWeapon::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	Rotation rRot;
	char *pNode = m_Model.FindNode("#top");
	if(pNode)
	{
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, pPos1, &rRot);
		pNode = m_Model.FindNode("#bottom");
		if(pNode)
			g_pClientDE->GetModelNodeTransform(m_Model, pNode, pPos2, &rRot);
	}
}
