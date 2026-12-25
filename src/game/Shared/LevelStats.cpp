// LevelStats.cpp -- what the player did in a level.
//
// object.lto 0x100d1770 to 0x100d28c0.

#include "LevelStats.h"
#include "MsgIds.h"
#include "Print.h"
#include "SaveFile.h"
#include "SaveLoad.h"
#include "StrCopy.h"

LevelStats	g_LevelStats;		// 0x1015b4e8


// ----------------------------------------------------------------------- //
//	ROUTINE:	LevelStats::Init   [0x100d17a0]
// ----------------------------------------------------------------------- //

void LevelStats::Init()
{
	m_StartPoint[0] = 0;
	m_LastWorld[0] = 0;
	m_NextWorld[0] = 0;
	m_nCharacter = 0;
	m_nRealm = 0;
	m_nDifficulty = 2;
	m_fStartTime = 0.0f;
	ClearStats();
	m_nChanged = STATS_ALL;
	m_nSentMaxKills = 0;
	m_nSentPlayerKills = 0;
	m_nSentMaxItems = 0;
	m_nSentFoundItems = 0;
	m_nSentMaxSecrets = 0;
	m_nSentFoundSecrets = 0;
	m_nSentAccuracy = 0;
}


void LevelStats::ClearStats()
{
	m_nArmor = 0;
	m_nStartScore = 0;
	m_nEndScore = 0;
	m_nMaxKills = 0;
	m_nPlayerKills = 0;
	m_nMaxSecrets = 0;
	m_nFoundSecrets = 0;
	m_nMaxItems = 0;
	m_nFoundItems = 0;
	m_nShotsFired = 0;
	m_nShotsHit = 0;
	m_nDeaths = 0;
	m_fDistance = 0.0f;
	m_fEndTime = 0.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	LevelStats::Copy   [0x100d1870]
//
//	NOTE:		It does not copy m_fDistance.
// ----------------------------------------------------------------------- //

void LevelStats::Copy(LevelStats *pOther)
{
	m_nCharacter = pOther->m_nCharacter;
	m_nRealm = pOther->m_nRealm;
	CopyPathName(m_LastWorld, pOther->m_LastWorld);
	CopyPathName(m_NextWorld, pOther->m_NextWorld);
	CopyPathName(m_StartPoint, pOther->m_StartPoint);
	m_nDifficulty = pOther->m_nDifficulty;
	m_nArmor = pOther->m_nArmor;
	m_nStartScore = pOther->m_nStartScore;
	m_nEndScore = pOther->m_nEndScore;
	m_nMaxKills = pOther->m_nMaxKills;
	m_nPlayerKills = pOther->m_nPlayerKills;
	m_nMaxSecrets = pOther->m_nMaxSecrets;
	m_nFoundSecrets = pOther->m_nFoundSecrets;
	m_nMaxItems = pOther->m_nMaxItems;
	m_nFoundItems = pOther->m_nFoundItems;
	m_nShotsFired = pOther->m_nShotsFired;
	m_nShotsHit = pOther->m_nShotsHit;
	m_nDeaths = pOther->m_nDeaths;
	m_fStartTime = pOther->m_fStartTime;
	m_fEndTime = pOther->m_fEndTime;
}


#ifdef CLIENTSHELL
void LevelStats::WriteStart(HMESSAGEWRITE hWrite)
{
	g_pGameDE->WriteToMessageByte(hWrite, m_nDifficulty);
	g_pGameDE->WriteToMessageByte(hWrite, m_nRealm);
	g_pGameDE->WriteToMessageByte(hWrite, m_nCharacter);
}
#endif  // CLIENTSHELL


void LevelStats::ReadStart(HMESSAGEREAD hRead, bool bUnused)
{
	m_nDifficulty = g_pGameDE->ReadFromMessageByte(hRead);
	m_nRealm = g_pGameDE->ReadFromMessageByte(hRead);
	m_nCharacter = g_pGameDE->ReadFromMessageByte(hRead);
}


void LevelStats::WriteAll(HMESSAGEWRITE hWrite)
{
	g_pGameDE->WriteToMessageString(hWrite, m_LastWorld);
	g_pGameDE->WriteToMessageString(hWrite, m_NextWorld);
	g_pGameDE->WriteToMessageString(hWrite, m_StartPoint);
	g_pGameDE->WriteToMessageByte(hWrite, m_nDifficulty);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nArmor);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nStartScore);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nEndScore);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nMaxKills);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nPlayerKills);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nMaxSecrets);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nFoundSecrets);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nMaxItems);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nFoundItems);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nShotsFired);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nShotsHit);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nDeaths);
	SaveFloat(hWrite, m_fDistance);
	SaveFloat(hWrite, m_fStartTime);
	SaveFloat(hWrite, m_fEndTime);
}


#ifdef CLIENTSHELL
void LevelStats::ReadAll(HMESSAGEREAD hRead)
{
	CopyPathName(m_LastWorld, g_pGameDE->ReadFromMessageString(hRead));
	CopyPathName(m_NextWorld, g_pGameDE->ReadFromMessageString(hRead));
	CopyPathName(m_StartPoint, g_pGameDE->ReadFromMessageString(hRead));
	m_nDifficulty = g_pGameDE->ReadFromMessageByte(hRead);
	m_nArmor = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nStartScore = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nEndScore = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nMaxKills = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nPlayerKills = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nMaxSecrets = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nFoundSecrets = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nMaxItems = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nFoundItems = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nShotsFired = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nShotsHit = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nDeaths = g_pGameDE->ReadFromMessageDWord(hRead);
	m_fDistance = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fStartTime = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fEndTime = g_pGameDE->ReadFromMessageFloat(hRead);
}
#endif  // CLIENTSHELL


// ----------------------------------------------------------------------- //
//	ROUTINE:	LevelStats::ReadFile   [0x100d1c00]
//
//	NOTE:		Some of the messages have the wrong text.
// ----------------------------------------------------------------------- //

bool LevelStats::ReadFile(HANDLE hFile)
{
	DBYTE nByte;

	if(!g_SaveIO.ReadByte(hFile, &nByte))
	{
		ConsolePrintf("Error reading save world object player class.");
		return false;
	}
	m_nCharacter = nByte;

	if(!g_SaveIO.ReadByte(hFile, &nByte))
	{
		ConsolePrintf("Error writing save world object realm.");
		return false;
	}
	m_nRealm = nByte;

	if(!g_SaveIO.ReadRaw(hFile, m_LastWorld, MAX_WORLDNAME))
	{
		ConsolePrintf("Error writing save world object last world name.");
		return false;
	}

	if(!g_SaveIO.ReadRaw(hFile, m_NextWorld, MAX_WORLDNAME))
	{
		ConsolePrintf("Error writing save world object next world name.");
		return false;
	}

	if(!g_SaveIO.ReadRaw(hFile, m_StartPoint, MAX_WORLDNAME))
	{
		ConsolePrintf("Error writing save world object start point name.");
		return false;
	}

	if(!g_SaveIO.ReadByte(hFile, &nByte))
	{
		ConsolePrintf("Error reading save world object start score.");
		return false;
	}
	m_nDifficulty = nByte;

	if(!g_SaveIO.ReadDWord(hFile, &m_nArmor))
	{
		ConsolePrintf("Error reading save world object armor flags.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nStartScore))
	{
		ConsolePrintf("Error reading save world object start score.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nEndScore))
	{
		ConsolePrintf("Error reading save world object end score.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nMaxKills))
	{
		ConsolePrintf("Error reading save world object max kills.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nPlayerKills))
	{
		ConsolePrintf("Error reading save world object player kills.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nMaxSecrets))
	{
		ConsolePrintf("Error reading save world object max secrets.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nFoundSecrets))
	{
		ConsolePrintf("Error reading save world object found secrets.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nMaxItems))
	{
		ConsolePrintf("Error reading save world object max items.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nFoundItems))
	{
		ConsolePrintf("Error reading save world object found items.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, (DDWORD*)&m_nShotsFired))
	{
		ConsolePrintf("Error reading save world object shots fired.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, (DDWORD*)&m_nShotsHit))
	{
		ConsolePrintf("Error reading save world object shots hit.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nDeaths))
	{
		ConsolePrintf("Error reading save world object deaths.");
		return false;
	}

	if(!g_SaveIO.ReadFloat(hFile, &m_fDistance))
	{
		ConsolePrintf("Error reading save world object distance traveled.");
		return false;
	}

	if(!g_SaveIO.ReadFloat(hFile, &m_fStartTime))
	{
		ConsolePrintf("Error reading save world object start level time.");
		return false;
	}

	if(!g_SaveIO.ReadFloat(hFile, &m_fEndTime))
	{
		ConsolePrintf("Error reading save world object end level time.");
		return false;
	}

	return true;
}


bool LevelStats::WriteFile(HANDLE hFile)
{
	if(!g_SaveIO.WriteByte(hFile, m_nCharacter))
	{
		ConsolePrintf("Error writing save world object player class.");
		return false;
	}

	if(!g_SaveIO.WriteByte(hFile, m_nRealm))
	{
		ConsolePrintf("Error writing save world object realm.");
		return false;
	}

	if(!g_SaveIO.WriteRaw(hFile, m_LastWorld, MAX_WORLDNAME))
	{
		ConsolePrintf("Error writing save world object last world name.");
		return false;
	}

	if(!g_SaveIO.WriteRaw(hFile, m_NextWorld, MAX_WORLDNAME))
	{
		ConsolePrintf("Error writing save world object next world name.");
		return false;
	}

	if(!g_SaveIO.WriteRaw(hFile, m_StartPoint, MAX_WORLDNAME))
	{
		ConsolePrintf("Error writing save world object start point name.");
		return false;
	}

	if(!g_SaveIO.WriteByte(hFile, m_nDifficulty))
	{
		ConsolePrintf("Error writing save world object start score.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nArmor))
	{
		ConsolePrintf("Error writing save world object armor flags.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nStartScore))
	{
		ConsolePrintf("Error writing save world object start score.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nEndScore))
	{
		ConsolePrintf("Error writing save world object end score.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nMaxKills))
	{
		ConsolePrintf("Error writing save world object max kills.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nPlayerKills))
	{
		ConsolePrintf("Error writing save world object player kills.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nMaxSecrets))
	{
		ConsolePrintf("Error writing save world object max secrets.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nFoundSecrets))
	{
		ConsolePrintf("Error writing save world object found secrets.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nMaxItems))
	{
		ConsolePrintf("Error writing save world object max items.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nFoundItems))
	{
		ConsolePrintf("Error writing save world object found items.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nShotsFired))
	{
		ConsolePrintf("Error writing save world object shots fired.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nShotsHit))
	{
		ConsolePrintf("Error writing save world object shots hit.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nDeaths))
	{
		ConsolePrintf("Error writing save world object deaths.");
		return false;
	}

	if(!g_SaveIO.WriteFloat(hFile, m_fDistance))
	{
		ConsolePrintf("Error writing save world object distance traveled.");
		return false;
	}

	if(!g_SaveIO.WriteFloat(hFile, m_fStartTime))
	{
		ConsolePrintf("Error writing save world object start level time.");
		return false;
	}

	if(!g_SaveIO.WriteFloat(hFile, m_fEndTime))
	{
		ConsolePrintf("Error writing save world object end level time.");
		return false;
	}

	return true;
}


int LevelStats::GetSize()
{
	return 0x1bc;
}


#ifndef CLIENTSHELL
void LevelStats::Write(HMESSAGEWRITE hWrite)
{
	g_pGameDE->WriteToMessageByte(hWrite, m_nCharacter);
	g_pGameDE->WriteToMessageByte(hWrite, m_nRealm);
	g_pGameDE->WriteToMessageString(hWrite, m_LastWorld);
	g_pGameDE->WriteToMessageString(hWrite, m_NextWorld);
	g_pGameDE->WriteToMessageString(hWrite, m_StartPoint);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nArmor);
	g_pGameDE->WriteToMessageByte(hWrite, m_nDifficulty);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nStartScore);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nEndScore);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nMaxKills);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nPlayerKills);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nMaxSecrets);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nFoundSecrets);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nMaxItems);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nFoundItems);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nShotsFired);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nShotsHit);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nDeaths);
	SaveFloat(hWrite, m_fDistance);
	SaveFloat(hWrite, m_fStartTime);
	SaveFloat(hWrite, m_fEndTime);
}
void LevelStats::Read(HMESSAGEREAD hRead)
{
	m_nCharacter = g_pGameDE->ReadFromMessageByte(hRead);
	m_nRealm = g_pGameDE->ReadFromMessageByte(hRead);
	CopyName(m_LastWorld, g_pGameDE->ReadFromMessageString(hRead));
	CopyName(m_NextWorld, g_pGameDE->ReadFromMessageString(hRead));
	CopyName(m_StartPoint, g_pGameDE->ReadFromMessageString(hRead));
	m_nArmor = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nDifficulty = g_pGameDE->ReadFromMessageByte(hRead);
	m_nStartScore = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nEndScore = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nMaxKills = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nPlayerKills = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nMaxSecrets = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nFoundSecrets = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nMaxItems = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nFoundItems = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nShotsFired = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nShotsHit = g_pGameDE->ReadFromMessageDWord(hRead);
	m_nDeaths = g_pGameDE->ReadFromMessageDWord(hRead);
	m_fDistance = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fStartTime = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fEndTime = g_pGameDE->ReadFromMessageFloat(hRead);
}
#endif  // CLIENTSHELL


#ifdef CLIENTSHELL
// The values of SendChanges.
void LevelStats::ReadChanges(HMESSAGEREAD hRead)
{
	DBYTE nChanged = g_pGameDE->ReadFromMessageByte(hRead);

	if(nChanged & STATS_MAXKILLS)
		m_nSentMaxKills = (D_WORD)g_pGameDE->ReadFromMessageWord(hRead);
	if(nChanged & STATS_PLAYERKILLS)
		m_nSentPlayerKills = (D_WORD)g_pGameDE->ReadFromMessageWord(hRead);
	if(nChanged & STATS_MAXITEMS)
		m_nSentMaxItems = (D_WORD)g_pGameDE->ReadFromMessageWord(hRead);
	if(nChanged & STATS_FOUNDITEMS)
		m_nSentFoundItems = (D_WORD)g_pGameDE->ReadFromMessageWord(hRead);
	if(nChanged & STATS_MAXSECRETS)
		m_nSentMaxSecrets = (D_WORD)g_pGameDE->ReadFromMessageWord(hRead);
	if(nChanged & STATS_FOUNDSECRETS)
		m_nSentFoundSecrets = (D_WORD)g_pGameDE->ReadFromMessageWord(hRead);
	if(nChanged & STATS_ACCURACY)
		m_nSentAccuracy = (DBYTE)g_pGameDE->ReadFromMessageByte(hRead);
}
#endif  // CLIENTSHELL


// ----------------------------------------------------------------------- //
//	ROUTINE:	LevelStats::SendChanges   [0x100d26b0]
//
//	PURPOSE:	Sends the values that are not the same as in the last message.
// ----------------------------------------------------------------------- //

#ifndef CLIENTSHELL
void LevelStats::SendChanges()
{
	DBYTE nChanged = m_nChanged;

	int nAccuracy = (char)((float)m_nShotsHit / m_nShotsFired * 100.0f);
	if(nAccuracy < 0)
		nAccuracy = 0;
	else if(nAccuracy > 100)
		nAccuracy = 100;

	if(m_nMaxKills != m_nSentMaxKills)
		nChanged |= STATS_MAXKILLS;
	if(m_nPlayerKills != m_nSentPlayerKills)
		nChanged |= STATS_PLAYERKILLS;
	if(m_nMaxItems != m_nSentMaxItems)
		nChanged |= STATS_MAXITEMS;
	if(m_nFoundItems != m_nSentFoundItems)
		nChanged |= STATS_FOUNDITEMS;
	if(m_nMaxSecrets != m_nSentMaxSecrets)
		nChanged |= STATS_MAXSECRETS;
	if(m_nFoundSecrets != m_nSentFoundSecrets)
		nChanged |= STATS_FOUNDSECRETS;
	if(m_nSentAccuracy != nAccuracy)
		nChanged |= STATS_ACCURACY;

	m_nSentMaxKills = m_nMaxKills;
	m_nSentPlayerKills = m_nPlayerKills;
	m_nSentMaxSecrets = m_nMaxSecrets;
	m_nSentFoundSecrets = m_nFoundSecrets;
	m_nSentMaxItems = m_nMaxItems;
	m_nSentFoundItems = m_nFoundItems;
	m_nSentAccuracy = nAccuracy;

	if(nChanged)
	{
		HMESSAGEWRITE hWrite = g_pGameDE->StartMessage(0, MID_UPDATE_STATS);
		g_pGameDE->WriteToMessageByte(hWrite, nChanged);
		if(nChanged & STATS_MAXKILLS)
			g_pGameDE->WriteToMessageWord(hWrite, (D_WORD)m_nMaxKills);
		if(nChanged & STATS_PLAYERKILLS)
			g_pGameDE->WriteToMessageWord(hWrite, (D_WORD)m_nPlayerKills);
		if(nChanged & STATS_MAXITEMS)
			g_pGameDE->WriteToMessageWord(hWrite, (D_WORD)m_nMaxItems);
		if(nChanged & STATS_FOUNDITEMS)
			g_pGameDE->WriteToMessageWord(hWrite, (D_WORD)m_nFoundItems);
		if(nChanged & STATS_MAXSECRETS)
			g_pGameDE->WriteToMessageWord(hWrite, (D_WORD)m_nMaxSecrets);
		if(nChanged & STATS_FOUNDSECRETS)
			g_pGameDE->WriteToMessageWord(hWrite, (D_WORD)m_nFoundSecrets);
		if(nChanged & STATS_ACCURACY)
			g_pGameDE->WriteToMessageByte(hWrite, nAccuracy);
		g_pGameDE->EndMessage(hWrite);
	}

	m_nChanged = 0;
}
#endif  // CLIENTSHELL
