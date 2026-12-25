// TiberiusWhip.cpp -- see TiberiusWhip.h
//
// cshell.dll 0x2004e000 to 0x2004e550.

#include "TiberiusWhip.h"
#include "ClientShell.h"
#include "MoveMgr.h"
#include "Rotation.h"

#define WHIP_HALFWIDTH		5.0f

static TiberiusWhipCreator	g_TiberiusWhip;
static SfxRegister			g_RegisterTiberiusWhip(SFX_TIBERIUSWHIP, &g_TiberiusWhip);

static char *s_pNodes[NUM_WHIP_NODES] =			// 0x2010d8c0
{
	"#Whip1", "#Whip2", "#Whip3", "#Whip4", "#Whip5", "#Whip6",
	"#Whip7", "#Whip8", "#Whip9", "#Whip10", "#Whip11", "#Whip12"
};


void TiberiusWhipCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	switch(g_pClientDE->ReadFromMessageByte(hMessage))
	{
		case 0:
			m_hBoss.m_hObject = object.m_hObject;
			CreateWhip();
			break;
		case 1:
			m_hTarget.m_hObject = object.m_hObject;
			break;
		case 2:
			m_hPlayer.m_hObject = object.m_hObject;
			break;
	}
}


void TiberiusWhipCreator::Update(float fTime)
{
	if(!m_hBoss.m_hObject)
		return;

	UpdateWhip(fTime);
	if(m_hPlayer.m_hObject)
	{
		DVector vPos;
		g_pClientDE->GetObjectPos(m_hPlayer.m_hObject, &vPos);
		g_pClientShell->GetMoveMgr()->MoveTo(&vPos);
	}
}


void TiberiusWhipCreator::OnObjectRemove(ObjectRef &object)
{
	if(object.m_hObject == m_hBoss.m_hObject)
	{
		m_hBoss.m_hObject = 0;
		m_Strip.Clear();
	}
	if(object.m_hObject == m_hTarget.m_hObject)
		m_hTarget.m_hObject = 0;
	if(object.m_hObject == m_hPlayer.m_hObject)
		m_hPlayer.m_hObject = 0;
}


void TiberiusWhipCreator::Clear()
{
}


void TiberiusWhipCreator::UpdateWhip(float fTime)
{
	for(int i=0; i < m_Strip.m_nMax; i++)
	{
		StripQuad *pQuad = m_Strip.GetLine(i);
		if(!pQuad)
			continue;

		DVector vFrom, vTo;
		Rotation rot;
		g_pClientDE->GetModelNodeTransform(m_hBoss.m_hObject, s_pNodes[i], &vFrom, &rot);
		if(m_hTarget.m_hObject)
		{
			if(i != 0)
			{
				pQuad->m_Corners[0].m_Color.m_Color[3] = 0.0f;
				pQuad->m_Corners[1].m_Color.m_Color[3] = 0.0f;
				pQuad->m_Corners[2].m_Color.m_Color[3] = 0.0f;
				pQuad->m_Corners[3].m_Color.m_Color[3] = 0.0f;
				continue;
			}
			g_pClientDE->GetObjectPos(m_hTarget.m_hObject, &vTo);
		}
		else
		{
			pQuad->m_Corners[0].m_Color.m_Color[3] = 1.0f;
			pQuad->m_Corners[1].m_Color.m_Color[3] = 1.0f;
			pQuad->m_Corners[2].m_Color.m_Color[3] = 1.0f;
			pQuad->m_Corners[3].m_Color.m_Color[3] = 1.0f;
			g_pClientDE->GetModelNodeTransform(m_hBoss.m_hObject, s_pNodes[i+1], &vTo, &rot);
		}
		pQuad->m_Corners[0].m_vPos = DVector(vFrom.x + WHIP_HALFWIDTH, vFrom.y, vFrom.z);
		pQuad->m_Corners[1].m_vPos = DVector(vFrom.x - WHIP_HALFWIDTH, vFrom.y, vFrom.z);
		pQuad->m_Corners[2].m_vPos = DVector(vTo.x + WHIP_HALFWIDTH, vTo.y, vTo.z);
		pQuad->m_Corners[3].m_vPos = DVector(vTo.x - WHIP_HALFWIDTH, vTo.y, vTo.z);
	}
}


void TiberiusWhipCreator::CreateWhip()
{
	m_Strip.SetMax(NUM_WHIP_NODES-1);
	m_Strip.m_dwFlags |= 0x12;
	m_Strip.m_fScaleV = 20.0f;
	for(int i=0; i < m_Strip.m_nMax; i++)
	{
		DVector vFrom, vTo;
		Rotation rot;
		g_pClientDE->GetModelNodeTransform(m_hBoss.m_hObject, s_pNodes[i], &vFrom, &rot);
		g_pClientDE->GetModelNodeTransform(m_hBoss.m_hObject, s_pNodes[i+1], &vTo, &rot);
		m_Strip.m_Corners[0].m_vPos = DVector(vFrom.x + WHIP_HALFWIDTH, vFrom.y, vFrom.z);
		m_Strip.m_Corners[1].m_vPos = DVector(vFrom.x - WHIP_HALFWIDTH, vFrom.y, vFrom.z);
		// Retail uses the x of the first node also for the second node.
		m_Strip.m_Corners[2].m_vPos = DVector(vFrom.x + WHIP_HALFWIDTH, vTo.y, vTo.z);
		m_Strip.m_Corners[3].m_vPos = DVector(vFrom.x - WHIP_HALFWIDTH, vTo.y, vTo.z);
		m_Strip.AddPoly("sprites/weapons/scourge/whip.spr");
	}
}
