// ClientData.cpp -- the data of the client for the server.
//
// cshell.dll 0x200b98f0 to 0x200b99b0. The names are ours.

#include <string.h>
#include "ClientData.h"
#include "Settings.h"


ClientData::ClientData()
{
	m_nCharacter = 0;
}


ClientData::~ClientData()
{
}


void ClientData::Read()
{
	m_nCharacter = (int)g_pSettings->m_Group1110[5].m_fValue;
	strncpy(m_Name, g_pSettings->m_Group1110[0].m_Text, sizeof(m_Name)-1);
	m_Name[sizeof(m_Name)-1] = 0;
	strncpy(m_Title, g_pSettings->m_Group1110[1].m_Text, 0x7e);
	m_Title[0x7e] = 0;
	m_fColor = g_pSettings->m_Group1110[2].GetFloat();
	m_fBrightness = g_pSettings->m_Group1110[3].GetFloat();
	m_nTeam = (DBYTE)(int)g_pSettings->m_Group1110[4].m_fValue;
}
