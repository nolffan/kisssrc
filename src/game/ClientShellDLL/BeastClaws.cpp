// BeastClaws.cpp -- the claws of the Beast King.
//
// cshell.dll 0x200830d0 to 0x200836b0. The names are ours.

#include <string.h>
#include "BeastClaws.h"

typedef char CheckBeastClaws[sizeof(BeastClawsWeapon) == 0x845c ? 1 : -1];


BeastClawsWeapon::BeastClawsWeapon(CClientShell *pShell)
{
	m_pType = &g_BeastClaws;
	SetShell(pShell);
	m_Unknown320 = false;
	m_Unknown321 = true;
}


BeastClawsWeapon::~BeastClawsWeapon()
{
	HideLight();
}


void BeastClawsWeapon::HideLight()
{
	ClientWeapon::HideLight();
	RemoveRibbons();
}


bool BeastClawsWeapon::Select(int nWeapon, bool bSend)
{
	if(!ClientWeapon::Select(nWeapon, bSend))
	{
		CreateRibbons();
		return false;
	}
	HideLight();
	return true;
}


bool BeastClawsWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;
	CreateRibbons();
	return true;
}


void BeastClawsWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	ClientWeapon::Update(fTime, pPos, pRot);
	for(int i=0; i < NUM_CLAWS; i++)
	{
		if(m_Ribbons[i].IsActive())
			m_Ribbons[i].Update(fTime);
	}
}


int BeastClawsWeapon::OnOtherKey(int i, char **ppArgs, int nArgs)
{
	if(!stricmp(ppArgs[i-1], "right_trail_start"))
		StartRibbons(0, NUM_CLAWS/2);
	else if(!stricmp(ppArgs[i-1], "right_trail_stop"))
		StopRibbons(0, NUM_CLAWS/2);
	else if(!stricmp(ppArgs[i-1], "left_trail_start"))
		StartRibbons(NUM_CLAWS/2, NUM_CLAWS);
	else if(!stricmp(ppArgs[i-1], "left_trail_stop"))
		StopRibbons(NUM_CLAWS/2, NUM_CLAWS);
	return i;
}


void BeastClawsWeapon::Show(bool bShow)
{
	ClientWeapon::Show(bShow);
	for(int i=0; i < NUM_CLAWS; i++)
		m_Ribbons[i].Show(bShow);
}


void BeastClawsWeapon::CreateRibbons()
{
	for(int i=0; i < NUM_CLAWS; i++)
	{
		TimedRibbon *pRibbon = &m_Ribbons[i];
		pRibbon->m_hParent.m_hObject = m_Model.m_hObject;
		pRibbon->m_pSource = this;
		pRibbon->m_pSprite = g_WindBlade.m_pSprites[2];
		pRibbon->m_fLife = 0.25f;
		pRibbon->Create();
		pRibbon->m_Strip.m_dwFlags |= 2;
		pRibbon->m_Object.AddFlags(FLAG_REALLYCLOSE);
		if(pRibbon->m_Object.m_hObject)
		{
			pRibbon->m_Strip.m_Corners[0].SetColor(0.4392f, 0.7411f, 0.0f, 0.05f);
			pRibbon->m_Strip.m_Corners[1].SetColor(0.4392f, 0.7411f, 0.0f, 0.05f);
			pRibbon->m_Strip.m_Corners[2].SetColor(0.4392f, 0.7411f, 0.0f, 0.2f);
			pRibbon->m_Strip.m_Corners[3].SetColor(0.4392f, 0.7411f, 0.0f, 0.2f);
		}
	}
}


void BeastClawsWeapon::RemoveRibbons()
{
	for(int i=0; i < NUM_CLAWS; i++)
		m_Ribbons[i].Remove();
}


void BeastClawsWeapon::GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2)
{
	char *pNodes[NUM_CLAWS] =
	{
		"#node1", "#node2", "#node3", "#node4", "#node5",
		"#node6", "#node7", "#node8", "#node9", "#node10"
	};

	// Retail bug: this divides by the size of Ribbon, and not by the size of TimedRibbon.
	// So the ribbons 7 and 8 get the nodes of 8 and 9, and the last one reads after the array.
	int nClaw = pRibbon - m_Ribbons;
	DVector vPos;
	Rotation rRot;
	char *pNode = m_Model.FindNode(pNodes[nClaw]);
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &vPos, &rRot);

	*pPos1 = DVector(vPos.x + 0.5f, vPos.y, vPos.z);
	*pPos2 = DVector(vPos.x - 0.5f, vPos.y, vPos.z);
}
