// NightmareHead.cpp -- CNightmareHead, the head of the CNightmareFetus.
//
// object.lto 0x1000c0a0 to 0x1000c190 and 0x1000fa20 to 0x1000fcb0. The names
// are ours, but for the name of the class.

#include "NightmareHead.h"
#include "NightmareFetus.h"
#include "ObjectCreate.h"


BEGIN_CLASS(CNightmareHead)
END_CLASS_DEFAULT_FLAGS(CNightmareHead, CBaseClass, NULL, NULL, CF_HIDDEN)


CNightmareHead::CNightmareHead() : CBaseClass(OT_NORMAL)
{
	m_hFetus = 0;
	m_Unknown58 = -1;
}


CNightmareHead::~CNightmareHead()
{
	HOBJECT hFetus = m_hFetus;
	CNightmareFetus *pFetus = CNightmareFetus::FromHandle(hFetus);
	if(pFetus && pFetus->m_hHeadAttachment)
	{
		g_pServerDE->RemoveAttachment(pFetus->m_hHeadAttachment);
		pFetus->m_hHeadAttachment = 0;
	}
}


void CNightmareHead::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->SetName("FetusHead");
	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	pCreate->SetFilename("models/creatures/child3_head.abc");
	pCreate->SetSkinName("skins/creatures/nightmarehead.dtx");
	*pCreate->m_pFlags = 0xa2089;
}


void CNightmareHead::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	SetClipFlags(0);
	SetClipToFlags(0);

	HOBJECT hObject = m_hObject;
	DVector vDims, vMin;
	g_pServerDE->Common()->GetModelAnimUserDims(hObject, &vMin, &vDims, g_pServerDE->GetModelAnimation(hObject));
	g_pPhysicsLT->SetObjectDims(hObject, &vMin, &vDims, 0);
}


void CNightmareHead::Unknown20(DamageInfo *pDamage)
{
	HOBJECT hFetus = m_hFetus;
	CNightmareFetus *pFetus = CNightmareFetus::FromHandle(hFetus);
	if(pFetus)
		pFetus->Unknown20(pDamage);
}


bool CNightmareHead::Unknown22()
{
	HOBJECT hFetus = m_hFetus;
	CNightmareFetus *pFetus = CNightmareFetus::FromHandle(hFetus);
	if(pFetus)
		return pFetus->Unknown22();
	return false;
}
