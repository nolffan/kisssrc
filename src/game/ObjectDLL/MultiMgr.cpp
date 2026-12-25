// MultiMgr.cpp -- the state of a multiplayer game: the scores, the limits and the levels.
//
// object.lto 0x100fbdf0 to 0x100fc690. The names are ours.

#include <stdio.h>
#include <string.h>
#include "../Shared/MsgIds.h"
#include "CharMgr.h"
#include "MultiMgr.h"
#include "PlayerObj.h"
#include "Print.h"
#include "StringTable.h"

extern ServerDE	*g_pServerDE;
extern char		*g_TeamNames[];			// 0x1013fee8

MultiMgr	g_MultiMgr;


MultiMgr::MultiMgr()
{
	m_bLimit = false;
	m_bLimitShown = false;
	m_bTimeShown = false;
	m_fStartTime = 0.0f;
	m_nLevel = 0;
}


void MultiMgr::SetLevel(int nLevel)
{
	m_nLevel = nLevel;
}


void MultiMgr::SendPlayer(HCLIENT hClient, CPlayerObj *pPlayer)
{
	float r, g, b, a;

	DBYTE nId = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);
	g_pServerDE->GetObjectColor(pPlayer->m_hObject, &r, &g, &b, &a);

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_PLAYER_ADDED);
	g_pServerDE->WriteToMessageString(hWrite, pPlayer->m_Name);
	g_pServerDE->WriteToMessageString(hWrite, pPlayer->m_Title);
	g_pServerDE->WriteToMessageByte(hWrite, nId);
	g_pServerDE->WriteToMessageFloat(hWrite, (float)pPlayer->m_nScore);
	g_pServerDE->WriteToMessageDWord(hWrite, pPlayer->m_Unknown254);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)(r * 255.0f));
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)(g * 255.0f));
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)(b * 255.0f));
	g_pServerDE->WriteToMessageByte(hWrite, pPlayer->GetCharacter());
	g_pServerDE->WriteToMessageByte(hWrite, pPlayer->GetTeam());
	g_pServerDE->EndMessage(hWrite);

	if(!hClient)
		ServerAppPrintf(1, "Sent MID_PLAYER_ADDED to all clients.\n");
	else
		ServerAppPrintf(1, "Sent MID_PLAYER_ADDED to client id #%d\n", g_pServerDE->GetClientID(hClient));
}


void MultiMgr::SendUpdateToAll(CPlayerObj *pPlayer)
{
	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hOther = hObject;
		CPlayerObj *pOther = CPlayerObj::FromHandle(hOther);
		SendUpdate(pOther->m_hClient, pPlayer);
		hObject = g_pCharMgr->GetNext(hObject, CHAR_PLAYER);
	}

	pPlayer->m_nChanged = 0;
}


void MultiMgr::SendUpdate(HCLIENT hClient, CPlayerObj *pPlayer)
{
	float r, g, b, a;

	char *pTitle = pPlayer->m_Title;
	DBYTE nId = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);
	g_pServerDE->GetObjectColor(pPlayer->m_hObject, &r, &g, &b, &a);

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_PLAYER_UPDATE_DATA);
	g_pServerDE->WriteToMessageByte(hWrite, nId);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)pPlayer->m_nChanged);

	if(pPlayer->m_nChanged & PLAYERCHANGE_NAME)
		g_pServerDE->WriteToMessageString(hWrite, pPlayer->m_Name);
	if(pPlayer->m_nChanged & PLAYERCHANGE_TITLE)
		g_pServerDE->WriteToMessageString(hWrite, pTitle);
	if(pPlayer->m_nChanged & PLAYERCHANGE_COLOR)
	{
		ServerDE *pServerDE = g_pServerDE;
		pServerDE->WriteToMessageByte(hWrite, (DBYTE)(r * 255.0f));
		pServerDE = g_pServerDE;
		pServerDE->WriteToMessageByte(hWrite, (DBYTE)(g * 255.0f));
		pServerDE = g_pServerDE;
		pServerDE->WriteToMessageByte(hWrite, (DBYTE)(b * 255.0f));
	}
	if(pPlayer->m_nChanged & PLAYERCHANGE_CHARACTER)
		g_pServerDE->WriteToMessageByte(hWrite, pPlayer->GetCharacter());
	if(pPlayer->m_nChanged & PLAYERCHANGE_UNKNOWN10)
		g_pServerDE->WriteToMessageWord(hWrite, pPlayer->GetUnknownf4());

	g_pServerDE->EndMessage2(hWrite, DTRUE);
}


void MultiMgr::SendCharacter(HCLIENT hClient, CPlayerObj *pPlayer)
{
	DBYTE nId = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_PLAYER_UPDATE_CLASS);
	g_pServerDE->WriteToMessageByte(hWrite, nId);
	g_pServerDE->WriteToMessageByte(hWrite, pPlayer->GetCharacter());
	g_pServerDE->EndMessage2(hWrite, DTRUE);
}


void MultiMgr::SendRemoved(HCLIENT hClient)
{
	DBYTE nId = (DBYTE)g_pServerDE->GetClientID(hClient);

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_PLAYER_REMOVED);
	g_pServerDE->WriteToMessageByte(hWrite, nId);
	g_pServerDE->EndMessage(hWrite);
}


void MultiMgr::SendFrag(HCLIENT hClient, DBYTE nPoints)
{
	DBYTE nId = (DBYTE)g_pServerDE->GetClientID(hClient);

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MULTI_ADD_FRAG);
	g_pServerDE->WriteToMessageByte(hWrite, nId);
	g_pServerDE->WriteToMessageByte(hWrite, nPoints);
	g_pServerDE->EndMessage(hWrite);
}


int MultiMgr::GetConquerPoints(CPlayerObj *pKiller, CPlayerObj *pVictim)
{
	if(pKiller == pVictim)
		return -1;

	int nHigh = -99999;
	int nLow = 99999;
	int nPlayers = 0;

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject && nPlayers < 32)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		int nScore = pPlayer->m_nScore;
		if(nScore > nHigh)
			nHigh = nScore;
		if(nScore < nLow)
			nLow = nScore;
		nPlayers++;
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	int nScore = pVictim->m_nScore;
	if(nScore == nHigh)
		return 3;
	return (nScore == nLow) ? -3 : 1;
}


int MultiMgr::GetPoints(CPlayerObj *pKiller, CPlayerObj *pVictim, bool *pHighest, bool *pLowest)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;

	if(pInfo->m_nTeams == 2 && pKiller != pVictim && pKiller->m_nTeam == pVictim->m_nTeam)
		return -(int)pInfo->m_fTeamPenalty;

	if(pInfo->m_nType == GAMETYPE_CONQUER)
	{
		int nPoints = GetConquerPoints(pKiller, pVictim);
		if(nPoints == 3)
		{
			*pHighest = true;
			*pLowest = false;
		}
		else if(nPoints == -3)
		{
			*pHighest = false;
			*pLowest = true;
		}
		return nPoints;
	}

	if(pKiller == pVictim)
		return -(int)pInfo->m_fSuicidePenalty;

	return 1;
}


void MultiMgr::CheckScore(CPlayerObj *pPlayer)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;

	if(pInfo->m_nType && !pInfo->m_nTeams && pInfo->m_nFragLimit > 0 && pPlayer->m_nScore >= pInfo->m_nFragLimit)
	{
		m_bLimit = true;
		m_hWinner = pPlayer->m_hObject;
	}
}


void MultiMgr::CheckTeams()
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	int nScores[MAX_TEAMS];
	bool bUsed[MAX_TEAMS];

	memset(nScores, 0, sizeof(nScores));
	memset(bUsed, 0, sizeof(bUsed));

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
		{
			nScores[pPlayer->m_nTeam] += pPlayer->m_nScore;
			bUsed[pPlayer->m_nTeam] = true;
		}
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	for(int i=0; i < MAX_TEAMS; i++)
	{
		if(bUsed[i] == true && nScores[i] >= pInfo->m_nFragLimit)
		{
			m_bLimit = true;
			m_nWinnerTeam = i;
		}
	}
}


void MultiMgr::Update()
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	bool bEnd = false;

	if(pInfo->m_nTeams)
		CheckTeams();

	if(m_bLimit == true && !m_bLimitShown)
	{
		char szTeam[128];
		char *pName;

		if(!pInfo->m_nTeams)
		{
			HOBJECT hPlayer = m_hWinner;
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
			if(!pPlayer)
				goto Shown;
			pName = pPlayer->m_Name;
		}
		else
		{
			_snprintf(szTeam, 127, "Team %s", g_TeamNames[m_nWinnerTeam]);
			pName = szTeam;
		}

		PrintColor(0, 1, 5.0f, FormatTableString(5, pName));

	Shown:
		m_bLimitShown = true;
		bEnd = true;
	}

	float fLimit = g_pServerShell->m_GameInfo.m_fTimeLimit * 60.0f;
	if(fLimit > 0.0f && !m_bTimeShown && g_pServerDE->GetTime() - m_fStartTime >= fLimit)
	{
		PrintColor(0, 1, 5.0f, GetTableString(6));
		m_bTimeShown = true;
		bEnd = true;
	}

	if(bEnd == true)
		g_pServerShell->StartIntermission();
}


char* MultiMgr::GetNextLevel()
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;

	m_nLevel++;
	if(m_nLevel > pInfo->m_nLevels - 1)
		m_nLevel = 0;

	return GetLevel(pInfo);
}
