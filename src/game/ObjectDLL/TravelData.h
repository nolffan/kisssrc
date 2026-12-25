// TravelData.h -- the data that goes with the player to the next level. Not complete.
//
// object.lto 0x100d1a80. The names are ours.

#ifndef __TRAVELDATA_H__
#define __TRAVELDATA_H__

#include "cpp_server_de.h"
#include "StrCopy.h"

class TravelData
{
	public:

		void		Write(HMESSAGEWRITE hWrite);		// 0x100d1a80

		void		SetUnknown1c4(float fVal)			{m_Unknown1c4 = fVal;}
		void		SetUnknown1c8(float fVal)			{m_Unknown1c8 = fVal;}

		DBYTE		m_Unknown000[0x0c];
		char		m_World[PATHNAME_LEN];				// +0x0c
		char		m_NextWorld[PATHNAME_LEN];			// +0x8b
		char		m_StartPoint[PATHNAME_LEN];			// +0x10a
		DBYTE		m_Unknown189[3];
		DDWORD		m_UserFlags;						// +0x18c
		DBYTE		m_Unknown190[8];
		DDWORD		m_Unknown198;						// +0x198
		DBYTE		m_Unknown19c[8];
		int			m_nSecrets;							// +0x1a4: in the level
		int			m_nSecretsFound;					// +0x1a8
		DBYTE		m_Unknown1ac[0x18];
		float		m_Unknown1c4;						// +0x1c4
		float		m_Unknown1c8;						// +0x1c8
};

extern TravelData	g_TravelData;		// 0x1015b4e8

void	ExitToMenu(int nType);			// 0x100f9150: 1 at the end of the game

#endif  // __TRAVELDATA_H__
