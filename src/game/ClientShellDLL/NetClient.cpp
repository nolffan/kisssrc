// NetClient.cpp -- the client in a network game: the players, the options of the game and the services.
//
// cshell.dll 0x200be810 to 0x200bfed0. The names are ours.

#include <stdio.h>
#include <string.h>
#include "NetClient.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "MsgIds.h"
#include "ScreenText.h"
#include "Settings.h"
#include "StringTable.h"

#define NAME_LEN		0x20
#define TITLE_LEN		0x40
#define NUM_SERVICES	4

NetClient	g_NetClient;			// 0x201c5db0

static char *s_ServiceNames[NUM_SERVICES] =			// 0x201169c0
{
	"Internet TCP/IP",
	"Serial Connection For DirectPlay",
	"Modem Connection For DirectPlay",
	"IPX Connection For DirectPlay"
};

static int s_nServiceTexts[NUM_SERVICES] = {6, 7, 8, 9};	// 0x201169d0

struct TeamColor
{
	float			r, g, b;
};

static TeamColor s_TeamColors[8] =					// 0x201169e0
{
	{0.0f, 1.0f, 0.0f},
	{0.6f, 0.75f, 1.0f},
	{1.0f, 0.0f, 0.0f},
	{0.9f, 0.0f, 1.0f},
	{1.0f, 1.0f, 0.0f},
	{0.0f, 0.0f, 1.0f},
	{1.0f, 1.0f, 1.0f},
	{0.1f, 0.1f, 0.1f}
};


NetClient::NetClient()
{
	m_pServices = 0;
	m_pSessions = 0;
}


NetClient::~NetClient()
{
	if(g_pClientDE && m_pServices)
	{
		g_pClientDE->FreeServiceList(m_pServices);
		m_pServices = 0;
	}
}


void NetClient::ReadMultiplayerInit(HMESSAGEREAD hRead)
{
	if(g_pClientShell && g_pClientDE)
	{
		if(!g_pClientShell->IsNetClient())
		{
			ConsolePrintf("Got a MULTIPLAYER_INIT message in singleplayer!");
			return;
		}

		m_nCharacter = g_pClientDE->ReadFromMessageByte(hRead);
		m_nID = g_pClientDE->ReadFromMessageByte(hRead);
		m_Game.Read(hRead);
		SendPlayerInfo();
		SendAlwaysWalk();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	NetClient::ReadSingleplayerInit   [0x200beaf0]
//
//	NOTE:		RETAIL BUG: it uses pView after the test for NULL.
// ----------------------------------------------------------------------- //

void NetClient::ReadSingleplayerInit(HMESSAGEREAD hRead)
{
	if(g_pClientShell && g_pClientDE)
	{
		if(g_pClientShell->IsNetClient() == true)
		{
			ConsolePrintf("Got a SINGLEPLAYER_INIT message in multiplayer!");
			return;
		}

		m_nCharacter = g_pClientDE->ReadFromMessageByte(hRead);
		m_nID = g_pClientDE->ReadFromMessageByte(hRead);

		PlayerView *pView = m_Views.Add(m_nID);
		if(pView)
			pView->m_nCharacter = m_nCharacter;
		pView->m_bGone = false;

		SendInit();
		SendAlwaysWalk();
	}
}


void NetClient::ReadAddPlayer(HMESSAGEREAD hRead)
{
	if(g_pClientShell && g_pClientDE)
	{
		char *pName = g_pClientDE->ReadFromMessageString(hRead);
		char *pTitle = g_pClientDE->ReadFromMessageString(hRead);
		DBYTE nID = g_pClientDE->ReadFromMessageByte(hRead);
		float fScore = g_pClientDE->ReadFromMessageFloat(hRead);
		DDWORD dwUnknown = g_pClientDE->ReadFromMessageDWord(hRead);
		DBYTE r = g_pClientDE->ReadFromMessageByte(hRead);
		DBYTE g = g_pClientDE->ReadFromMessageByte(hRead);
		DBYTE b = g_pClientDE->ReadFromMessageByte(hRead);
		int nCharacter = g_pClientDE->ReadFromMessageByte(hRead);
		int nColor = g_pClientDE->ReadFromMessageByte(hRead);

		if(nID == m_nID)
			m_nCharacter = nCharacter;
		if(g_pClientShell->IsNetClient() == true)
			g_ScreenText.Print(FormatTableString(0x25a, pName, pTitle), 5.0f, 0, 1);

		DVector vColor(r * (1.0f/255.0f), g * (1.0f/255.0f), b * (1.0f/255.0f));
		AddPlayer(pName, pTitle, nID, fScore, dwUnknown, vColor, nCharacter, nColor);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	NetClient::ReadPlayerData   [0x200bedd0]
//	PURPOSE:	The first byte after the number shows which data come
//
//	NOTE:		RETAIL BUG: with a new color it uses pView before the test for NULL.
// ----------------------------------------------------------------------- //

void NetClient::ReadPlayerData(HMESSAGEREAD hRead)
{
	if(g_pClientShell && g_pClientDE)
	{
		PlayerView *pView = m_Views.Find(g_pClientDE->ReadFromMessageByte(hRead));
		DBYTE nFlags = g_pClientDE->ReadFromMessageByte(hRead);

		char *pName = 0;
		char *pTitle = 0;
		if(nFlags & 0x01)
			pName = g_pClientDE->ReadFromMessageString(hRead);
		if(nFlags & 0x02)
			pTitle = g_pClientDE->ReadFromMessageString(hRead);

		DVector vColor(0.0f, 0.0f, 0.0f);
		DBYTE bColor = nFlags & 0x04;
		if(bColor)
		{
			DBYTE r = g_pClientDE->ReadFromMessageByte(hRead);
			DBYTE g = g_pClientDE->ReadFromMessageByte(hRead);
			DBYTE b = g_pClientDE->ReadFromMessageByte(hRead);
			vColor.x = r * (1.0f/255.0f);
			vColor.y = g * (1.0f/255.0f);
			vColor.z = b * (1.0f/255.0f);
			GetTeamColor(pView->m_nColor, &vColor);
		}

		int nCharacter = 0;
		DBYTE bCharacter = nFlags & 0x08;
		if(bCharacter)
			nCharacter = g_pClientDE->ReadFromMessageByte(hRead);

		int nPing = 0;
		DBYTE bPing = nFlags & 0x10;
		if(bPing)
			nPing = g_pClientDE->ReadFromMessageWord(hRead);

		if(!pView)
			return;

		if(pName)
		{
			strncpy(pView->m_Name, pName, NAME_LEN);
			pView->m_Name[NAME_LEN] = 0;
		}
		if(pTitle)
		{
			strncpy(pView->m_Title, pTitle, TITLE_LEN);
			pView->m_Title[TITLE_LEN] = 0;
		}
		if(bColor)
			VEC_COPY(pView->m_vColor, vColor);
		if(bPing)
			pView->m_nPing = nPing;
		if(bCharacter)
		{
			int nOld = pView->m_nCharacter;
			pView->m_nCharacter = nCharacter;
			if(pView->m_hObject && nOld != nCharacter)
			{
				pView->HideNodes(0, true);
				pView->Term();
				DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(pView->m_hObject);
				pView->SetFlags(dwFlags & VIEWFLAG_VIEW, 0, true);
				pView->m_dwUserFlags = dwFlags;
			}
		}
	}
}


void NetClient::ReadPlayerClass(HMESSAGEREAD hRead)
{
	if(g_pClientShell && g_pClientDE)
	{
		DBYTE nID = g_pClientDE->ReadFromMessageByte(hRead);
		int nCharacter = g_pClientDE->ReadFromMessageByte(hRead);
		if(nID == m_nID)
			m_nCharacter = nCharacter;

		PlayerView *pView = m_Views.Find(nID);
		if(pView)
		{
			pView->m_nCharacter = nCharacter;
			if(pView->m_hObject)
			{
				pView->HideNodes(0, true);
				pView->Term();
				DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(pView->m_hObject);
				pView->SetFlags(dwFlags & VIEWFLAG_VIEW, 0, true);
				pView->m_dwUserFlags = dwFlags;
			}
		}
	}
}


void NetClient::ReadRemovePlayer(HMESSAGEREAD hRead)
{
	if(g_pClientShell && g_pClientDE)
	{
		DBYTE nID = g_pClientDE->ReadFromMessageByte(hRead);
		PlayerView *pView = m_Views.Find(nID);
		if(pView)
		{
			if(g_pClientShell->IsNetClient() == true)
				g_ScreenText.Print(FormatTableString(0x25b, pView->m_Name, pView->m_Title), 5.0f, 0, 1);
			RemovePlayer(nID);
		}
	}
}


// It does not use nMessage.
void NetClient::ReadScore(HMESSAGEREAD hRead, DBYTE nMessage)
{
	DBYTE nID = g_pClientDE->ReadFromMessageByte(hRead);
	char nScore = g_pClientDE->ReadFromMessageByte(hRead);

	PlayerView *pView = m_Views.Find(nID);
	if(pView)
	{
		pView->m_fScore += (float)nScore;
		if(g_pClientShell->AreScoresOn() == true)
			m_Views.Sort();
	}
}


void NetClient::ReadTorsoAnim(HMESSAGEREAD hRead)
{
	if(g_pClientShell && g_pClientDE)
	{
		PlayerView *pView = m_Views.Find(g_pClientDE->ReadFromMessageByte(hRead));
		if(pView)
		{
			D_WORD nAnim = g_pClientDE->ReadFromMessageWord(hRead);
			bool bLoop = (nAnim >> 15) & 1;
			bool bRestart = (nAnim >> 14) & 1;
			bool bMask = (nAnim >> 13) & 1;
			if(pView->m_Unknown1b8)
			{
				bRestart = true;
				pView->m_Unknown1b8 = false;
			}
			pView->PlayAnim(nAnim & 0x1fff, bLoop, bRestart, bMask);
		}
	}
}


void NetClient::SendPlayerInfo()
{
	if(g_pClientShell && g_pClientDE)
	{
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_PLAYER_MULTIPLAYER_INIT);
		g_pClientDE->WriteToMessageString(hWrite, g_pSettings->m_Group1110[0].m_Text);
		g_pClientDE->WriteToMessageString(hWrite, g_pSettings->m_Group1110[1].m_Text);
		g_pClientDE->WriteToMessageFloat(hWrite, g_pSettings->m_Group1110[2].GetFloat());
		g_pClientDE->WriteToMessageFloat(hWrite, g_pSettings->m_Group1110[3].GetFloat());
		g_pClientDE->WriteToMessageByte(hWrite, (DBYTE)(int)g_pSettings->m_Group1110[4].m_fValue);
		g_pClientDE->EndMessage(hWrite);
	}
}


void NetClient::SendInit()
{
	if(g_pClientShell && g_pClientDE)
	{
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_PLAYER_SINGLEPLAYER_INIT);
		g_pClientDE->EndMessage(hWrite);
	}
}


void NetClient::SendAlwaysWalk()
{
	if(g_pClientShell && g_pClientDE)
	{
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_PLAYER_INITVARS);
		g_pClientDE->WriteToMessageByte(hWrite, (DBYTE)(int)g_pSettings->m_Group0[7].m_fValue);
		g_pClientDE->EndMessage(hWrite);
	}
}


void NetClient::StopEffects()
{
	for(PlayerViewItem *pItem = m_Views.m_pFirst; pItem; pItem = pItem->m_pNext)
		pItem->m_View.StopEffects();
}


void NetClient::GetTeamColor(int nTeam, DVector *pColor)
{
	if(m_Game.m_nTeams)
	{
		pColor->x = s_TeamColors[nTeam].r;
		pColor->y = s_TeamColors[nTeam].g;
		pColor->z = s_TeamColors[nTeam].b;
	}
}


void NetClient::AddPlayer(char *pName, char *pTitle, DBYTE nID, float fScore, DDWORD p5,
	DVector vColor, int nCharacter, int nColor)
{
	PlayerView *pView = m_Views.Add(nID);
	if(!pView)
		return;

	strncpy(pView->m_Name, pName, NAME_LEN);
	pView->m_Name[NAME_LEN] = 0;
	strncpy(pView->m_Title, pTitle, TITLE_LEN);
	pView->m_Title[TITLE_LEN] = 0;
	pView->m_fScore = fScore;
	pView->m_Unknown08 = p5;
	pView->m_nCharacter = nCharacter;
	pView->m_nColor = nColor;
	pView->m_bGone = false;
	GetTeamColor(nColor, &vColor);
	VEC_COPY(pView->m_vColor, vColor);

	if(pView->m_hObject)
	{
		DDWORD dwFlags = g_pClientDE->GetObjectUserFlags(pView->m_hObject);
		pView->SetFlags(dwFlags & VIEWFLAG_VIEW, 0, true);
		pView->m_dwUserFlags = dwFlags;
	}
}


void NetClient::RemovePlayer(DBYTE nID)
{
	m_Views.Remove(nID);
}


bool NetClient::Init()
{
	char text[16];
	int nPrediction = g_pSettings->m_Group1110[6].m_fValue != 0.0f ? 1 : 0;
	sprintf(text, "%f", (float)(char)nPrediction);
	g_pCommonLT->SetConVar("prediction", text);
	g_pClientDE->SetPaused(false);

	if(g_pClientDE->InitNetworking(0, 0) != DE_OK)
		return false;

	if(m_pServices)
	{
		g_pClientDE->FreeServiceList(m_pServices);
		m_pServices = 0;
	}
	g_pClientDE->GetServiceList(m_pServices);
	m_Views.DeleteAll();
	return true;
}


char* NetClient::GetServiceText(char *pName)
{
	for(int i=0; i < NUM_SERVICES; i++)
	{
		char *pServiceName = s_ServiceNames[i];
		char *pText = GetTableString(s_nServiceTexts[i]);
		if(!stricmp(pName, pServiceName))
			return pText;
	}
	return 0;
}


char* NetClient::GetServiceName(char *pText)
{
	for(int i=0; i < NUM_SERVICES; i++)
	{
		char *pName = s_ServiceNames[i];
		if(!stricmp(pText, GetTableString(s_nServiceTexts[i])))
			return pName;
	}
	return 0;
}


NetService* NetClient::FindServiceByName(char *pName)
{
	for(NetService *pService = m_pServices; pService; pService = pService->m_pNext)
	{
		if(!stricmp(pService->m_sName, pName))
			return pService;
	}
	return 0;
}


NetService* NetClient::FindServiceByText(char *pText)
{
	for(NetService *pService = m_pServices; pService; pService = pService->m_pNext)
	{
		char *pName = GetServiceName(pText);
		if(pName && !stricmp(pService->m_sName, pName))
			return pService;
	}
	return 0;
}


NetService* NetClient::FindService(char *pName)
{
	NetService *pService = FindServiceByName(pName);
	if(!pService)
	{
		pService = FindServiceByText(pName);
		if(!pService)
		{
			for(int i=0; i < NUM_SERVICES; i++)
			{
				char *pServiceName = s_ServiceNames[i];
				if(strstr(pServiceName, pName))
				{
					pService = FindServiceByName(pServiceName);
					if(pService)
						break;
				}
			}
		}
	}
	return pService;
}


void NetClient::ReadGameSettings()
{
	GameInfo *pGame = &m_Game;
	int i;

	InitGameInfo(pGame);
	pGame->m_nType = (DBYTE)(int)g_pSettings->m_Group1458[5].m_fValue;

	i = (int)g_pSettings->m_Group1458[2].m_fValue;
	if(i < 0)
		i = 0;
	pGame->m_nFragLimit = i;

	float fTime = g_pSettings->m_Group1458[1].m_fValue;
	if(fTime < 0.0f)
		fTime = 0.0f;
	pGame->m_fTimeLimit = fTime;

	pGame->m_fSuicidePenalty = g_pSettings->m_Group1458[8].m_fValue;
	pGame->m_fTeamPenalty = (float)(int)(DBYTE)(int)g_pSettings->m_Group1458[9].m_fValue;
	pGame->m_bAllowFOVChange = (char)(int)g_pSettings->m_Group1458[10].m_fValue;
	pGame->m_bAutoRespawn = (char)(int)g_pSettings->m_Group1458[0].m_fValue;
	i = (DBYTE)(int)g_pSettings->m_Group1458[3].m_fValue;
	if(i < 0 || i > 3)
		i = 0;
	pGame->m_nTeams = i;
	i = (DBYTE)(int)g_pSettings->m_Group1458[6].m_fValue;
	if(i < 0 || i > 2)
		i = 0;
	pGame->m_nRespawnMode = i;
	i = (DBYTE)(int)g_pSettings->m_Group1458[7].m_fValue;
	if(i < 0 || i > 5)
		i = 0;
	pGame->m_nRespawnType = i;
	i = (DBYTE)(int)g_pSettings->m_Group1458[11].m_fValue;
	if(i < 0 || i > 3)
		i = 0;
	pGame->m_nCharacterSelection = i;
	i = (DBYTE)(int)g_pSettings->m_Group1458[12].m_fValue;
	if(i < 0 || i > 3)
		i = 0;
	pGame->m_nCharacterChange = i;
	pGame->m_Unknown34 = (char)(int)g_pSettings->m_Group1458[4].m_fValue;
	pGame->m_Unknown38 = (char)(int)g_pSettings->m_Group1458[17].m_fValue;

	if((char)(int)g_pSettings->m_Group1458[20].m_fValue == 1)
		pGame->m_Unknown3c |= 1;
	else
		pGame->m_Unknown3c &= ~1;
	if((char)(int)g_pSettings->m_Group1458[21].m_fValue == 1)
		pGame->m_Unknown3c |= 2;
	else
		pGame->m_Unknown3c &= ~2;
	pGame->m_nMaxPlayers = (DBYTE)(int)g_pSettings->m_Group1458[14].m_fValue;
}


// ----------------------------------------------------------------------- //
//	PlayerViewList   [0x200bfc10 to 0x200bfed0]
// ----------------------------------------------------------------------- //

// 1 if the first player comes before the second.
static int CompareScores(PlayerView *pView1, PlayerView *pView2)			// 0x200bfce0
{
	if(pView1->m_fScore > pView2->m_fScore)
		return 1;
	if(pView1->m_fScore < pView2->m_fScore)
		return -1;
	return 0;
}


// Nothing calls it.
int CompareUnknown08(PlayerView *pView1, PlayerView *pView2)				// 0x200bfd10
{
	int n1 = pView1->m_Unknown08;
	int n2 = pView2->m_Unknown08;
	if(n1 > n2)
		return 1;
	if(n1 < n2)
		return -1;
	return 0;
}


void PlayerViewList::Sort()
{
	PlayerViewItem *pItems[MAX_PLAYER_VIEWS];
	int i, j;

	if(m_nCount < 1)
		return;

	PlayerViewItem **ppItem = pItems;
	for(PlayerViewItem *pItem = m_pFirst; pItem; pItem = pItem->m_pNext)
		*ppItem++ = pItem;

	int nGap = m_nCount / 2;
	while(nGap > 0)
	{
		for(i=nGap; i < m_nCount; i++)
		{
			PlayerViewItem *pMove = pItems[i];
			for(j=i; j >= nGap; j -= nGap)
			{
				if(CompareScores(&pMove->m_View, &pItems[j-nGap]->m_View) != 1)
					break;
				pItems[j] = pItems[j-nGap];
			}
			pItems[j] = pMove;
		}

		if(nGap == 2)
			nGap = 1;
		else
			nGap = (int)((float)nGap * (1.0f/2.2f));
	}

	m_pFirst = pItems[0];
	pItems[0]->m_pNext = pItems[1];
	for(i=1; i < m_nCount-1; i++)
		pItems[i]->m_pNext = pItems[i+1];
	pItems[m_nCount-1]->m_pNext = 0;
}
