// ClientData.h -- the data of the client for the server. The names are ours.

#ifndef __CLIENTDATA_H__
#define __CLIENTDATA_H__

// What cshell.dll gives when the player comes into the level.
// The size is 0x110.
struct ClientData
{
				ClientData();		// 0x100d66c0, 0x200b98f0
				~ClientData();		// 0x200b9900
#ifdef CLIENTSHELL
	void		Read();				// 0x200b9910: from the settings
#endif

	float		GetColor()			{return m_fColor;}
	float		GetBrightness()		{return m_fBrightness;}

	int			m_nCharacter;			// +0x00
	char		m_Name[0x7f];			// +0x04
	char		m_Title[0x81];			// +0x83
	float		m_fColor;				// +0x104
	float		m_fBrightness;			// +0x108
	int			m_nTeam;				// +0x10c
};
extern ClientData	g_ClientData;		// 0x1015ba58: only object.lto has it

#endif  // __CLIENTDATA_H__
