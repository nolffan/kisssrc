// PlayerRespawn.cpp -- what a client shows when a player dies in pieces or comes back.
//
// See PlayerRespawn.h.

#include "PlayerRespawn.h"
#include "ClientUtil.h"
#include "IndexFile.h"
#include "PlayerDecls.h"

static PlayerRespawnCreator	g_PlayerRespawn;												// 0x201bf800
static SfxRegister			g_RegisterGib(SFX_GIBPLAYER, &g_PlayerRespawn);					// 0x201bf7f9
static SfxRegister			g_RegisterRespawn(SFX_RESPAWNPLAYER, &g_PlayerRespawn);			// 0x201bf7f8


PlayerRespawnCreator::PlayerRespawnCreator()
{
	m_nSprite = -1;
}


PlayerRespawnCreator::~PlayerRespawnCreator()
{
}


void PlayerRespawnCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DBYTE nPlayer = g_pClientDE->ReadFromMessageByte(hMessage);
	if(nId == SFX_GIBPLAYER)
		GibPlayer(nPlayer);
	else
	{
		DVector vPos;
		g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
		RespawnPlayer(object.m_hObject, nPlayer, &vPos);
	}
}


void PlayerRespawnCreator::GibPlayer(DBYTE nPlayer)
{
	if(m_nSprite < 0)
		m_nSprite = g_pSpriteIndices->FindFile("sprites/effects/grinderdeath.spr");

	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(!pViews)
		return;
	PlayerView *pView = pViews->Find(nPlayer);
	if(!pView)
		return;

	pView->Gib();
	DVector vPos;
	g_pClientDE->GetObjectPos(pView->m_hObject, &vPos);
	g_GibClouds.CreateCloud(&vPos, &g_vPlayerMin, &g_vPlayerMax, 1.0f);
}


void PlayerRespawnCreator::RespawnPlayer(HLOCALOBJ hObject, DBYTE nPlayer, DVector *pPos)
{
	ConsolePrintf("Respawn Player");
	OnSfxObjectRemove(hObject, true);

	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(!pViews)
	{
		ConsolePrintf("RespawnPlayer - no player list");
		return;
	}

	PlayerView *pView = pViews->Find(nPlayer);
	if(!pView)
	{
		ConsolePrintf("RespawnPlayer - no matching client ID");
		return;
	}

	pView->m_bGone = false;
	if(!hObject)
	{
		ConsolePrintf("RespawnPlayer - no hObject");
		return;
	}

	pView->ShowNodes();
	pView->Show(true);
	pView->SetFlags(pView->m_dwUserFlags, 0, false);
	if(m_nSprite >= 0)
	{
		pPos->y += g_vPlayerMin.y;
		g_GrinderBlasts.CreateBlast(hObject, pPos, m_nSprite);
	}
}
