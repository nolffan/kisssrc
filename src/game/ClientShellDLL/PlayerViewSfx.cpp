// PlayerViewSfx.cpp -- see PlayerViewSfx.h
//
// cshell.dll 0x20062fe0 to 0x20063320.

#include "PlayerViewSfx.h"
#include "NetClient.h"

static PlayerViewCreator	g_PlayerViews;
static SfxRegister			g_RegisterPlayerViews(SFX_PLAYERVIEW, &g_PlayerViews);


PlayerViewCreator::PlayerViewCreator()
{
}


PlayerViewCreator::~PlayerViewCreator()
{
	Clear();
}


void PlayerViewCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vOffset;

	DBYTE nPlayer = g_pClientDE->ReadFromMessageByte(hMessage);
	int nCharacter = g_pClientDE->ReadFromMessageByte(hMessage);
	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(!pViews)
		return;
	PlayerView *pView = pViews->Add(nPlayer);
	if(!pView)
		return;

	pView->m_nCharacter = nCharacter;
	pView->m_hObject = object.m_hObject;
	DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(object.m_hObject);
	VEC_SET(vOffset, 0.0f, (dwFlags & VIEWFLAG_ARMOR_FEET) ? 0.0f : -6.0f, 0.0f);
	g_pClientDE->SetModelUnknown_0x1a0(pView->m_hObject, &vOffset);
	pView->ShowNodes();
	pView->SetFlags(dwFlags & VIEWFLAG_VIEW, 0, false);
	pView->m_dwUserFlags = dwFlags;
}


void PlayerViewCreator::Update(float fTime)
{
	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(!pViews)
		return;
	for(PlayerViewItem *pItem = pViews->m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		if(!pItem->m_View.m_hObject)
			continue;
		DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(pItem->m_View.m_hObject);
		DDWORD dwNew = dwFlags & VIEWFLAG_VIEW;
		DDWORD dwOld = pItem->m_View.m_dwUserFlags & VIEWFLAG_VIEW;
		if(dwNew != dwOld)
			pItem->m_View.SetFlags(dwNew, dwOld, false);
		pItem->m_View.m_dwUserFlags = dwFlags;
		pItem->m_View.Update();
	}
}


void PlayerViewCreator::OnObjectRemove(ObjectRef &object)
{
	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(!pViews)
		return;
	HLOCALOBJ hObject = object.m_hObject;
	for(PlayerViewItem *pItem = pViews->m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		PlayerView *pView = &pItem->m_View;
		if(pView && pView->m_hObject == hObject)
		{
			RemoveBody(pView);
			pView->m_Unknown1b8 = true;
		}
	}
}


void PlayerViewCreator::Clear()
{
	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(pViews)
		pViews->DeleteAll();
}


void PlayerViewCreator::RemoveBody(PlayerView *pView)
{
	pView->m_hObject = 0;
	pView->Term();
}
