// GameInfo.cpp -- the options of a game that the server sends to a client.
//
// object.lto 0x100eac20, cshell.dll 0x200d9fc0 to 0x200da030. The names are ours.

#include "GameInfo.h"

void GameInfo::Write(HMESSAGEWRITE hWrite)
{
	int nTeams = m_nTeams;
	g_pGameDE->WriteToMessageByte(hWrite, (DBYTE)nTeams);
	int nType = m_nType;
	g_pGameDE->WriteToMessageByte(hWrite, (DBYTE)nType);
}


#ifdef CLIENTSHELL
void GameInfo::Read(HMESSAGEREAD hRead)
{
	int nTeams = g_pGameDE->ReadFromMessageByte(hRead);
	if(nTeams < 0 || nTeams > 3)
		nTeams = 0;
	m_nTeams = nTeams;
	m_nType = g_pGameDE->ReadFromMessageByte(hRead);
}
#endif
