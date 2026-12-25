// OtherParts.h -- small parts of classes that the menus use, and that other files must have.
//
// Remove a class from this file when its own header is in the tree. The names are ours.

#ifndef __OTHERPARTS_H__
#define __OTHERPARTS_H__

#include "ClientGlobals.h"
#include "ClientData.h"
#include "GameInfo.h"

// 0x200b73d0. The size is 0x10c.
class CameraSway
{
	public:

		DBYTE			m_Unknown000[0x108];
		bool			m_bStop;				// +0x108: true while the menus are open
};

// 0x2009f5b0. The size is 0x11c.
class HudMgr
{
	public:

		void			ReadKeys();				// 0x2009fa30
};

// 0x2009d890. The size is 0x80.
class WeaponMgr
{
	public:

		void			ReadSlots();			// 0x2009ed40
};

// The sound of the engine. The start of it is at 0x200dc4e0.
class SoundSetup
{
	public:

		void			Init();					// 0x200dc510
		void			Term();					// 0x200dc8c0

		void			SetVolume(int nVolume)
		{
			if(nVolume < 0)
				nVolume = 0;
			else if(nVolume > 100)
				nVolume = 100;
			m_nVolume = nVolume;
			g_pClientDE->SetSoundVolume(nVolume);
		}

		int				m_Unknown00[3];
		bool			m_bReady;				// +0x0c
		int				m_nVolume;				// +0x10: 0 to 100
};

extern SoundSetup	*g_pSoundSetup;		// 0x201d3104

#ifndef __NETCLIENT_H__
// The client in a network game. 0x200be850. The size is 0x2a98.
class NetClient
{
	public:

		bool			Init();								// 0x200bf6d0: finds the services
		char*			GetServiceName(char *pText);		// 0x200bf850: from the text for the player; 0 if there is none
		NetService*		FindService(char *pName);			// 0x200bf930: from the text for the player
		void			ReadGameSettings();					// 0x200bf990: from g_pSettings to m_Game

		NetService		*m_pServices;			// +0x0000
		NetHost			m_Host;					// +0x0004
		GameInfo		m_Game;					// +0x1050
		NetSession		*m_pJoin;				// +0x2964: the game to join
		NetSession		*m_pSessions;			// +0x2968
		DBYTE			m_Unknown296c[0x18];
		DBYTE			m_nID;					// +0x2984: of this client
		ClientData		m_Data;					// +0x2988
};

extern NetClient	g_NetClient;		// 0x201c5db0
#endif

#ifndef __PLAYERVIEW_H__
#define NUM_VIEW_PARTS			16
#define NUM_VIEW_ATTACHMENTS	5

// Another model on a node. The size is 0x0c.
struct ViewAttachment
{
	HLOCALOBJ		m_hObject;			// +0x00
	int				m_nNode;			// +0x04
	bool			m_bCopyAnim;		// +0x08
};

// A player as the clients see it. The size is 0x458.
class PlayerView
{
	public:

						PlayerView();							// 0x200bfff0
						~PlayerView();							// 0x200c0060

		void			CreateParts(DDWORD dwUserFlags, int nUnknown1, int nUnknown2);	// 0x200c0810: the arguments are not sure
		void			RemoveAll();							// 0x200c0e50: the armor and the weapons
		void			Update();								// 0x200c1560
		void			Term();									// 0x200c1ca0
		void			SetColor(DVector *pColor);				// 0x200c26e0

		DBYTE			m_nID;					// +0x00
		float			m_fScore;				// +0x04
		DDWORD			m_Unknown08;
		int				m_nCharacter;			// +0x0c: 0 to 3
		int				m_nWeapon;				// +0x10
		DDWORD			m_dwFlags;				// +0x14
		int				m_nColor;				// +0x18
		int				m_nPing;				// +0x1c
		DDWORD			m_dwUserFlags;			// +0x20
		DVector			m_vColor;				// +0x24
		char			m_Name[0x21];			// +0x30
		char			m_Title[0x41];			// +0x51
		HLOCALOBJ		m_hParts[NUM_VIEW_PARTS];	// +0x94
		ViewAttachment	m_Attachments[NUM_VIEW_ATTACHMENTS];	// +0xd4
		HLOCALOBJ		m_hObject;				// +0x110
		HLOCALOBJ		m_hTorso;				// +0x114
		DRotation		m_rWaist;				// +0x118
		DVector			m_vPos;					// +0x128
		DVector			m_Unknown134;
		DVector			m_Unknown140;
		DVector			m_Unknown14c;
		float			m_fPitch;				// +0x158
		float			m_fYaw;					// +0x15c
		float			m_fTorsoYaw;			// +0x160
		D_WORD			m_nAnim;				// +0x164
		bool			m_bLoop;				// +0x166
		bool			m_Unknown167;
		bool			m_bNewAnim;				// +0x168
		bool			m_Unknown169;
		bool			m_bDead;				// +0x16a
		bool			m_bMask;				// +0x16b: the mask of the character is on
		DBYTE			m_Unknown16c[0x2ec];
};
#endif

#ifndef __CONSOLECOMMANDS_H__
// The files of a character of the player. Character 0 to 3.
void		GetCharacterFiles(int nCharacter, char **ppModel, char **ppSkin, bool bMask);	// 0x200c3570
#endif

#ifndef __LOADINGSCREEN_H__
// The picture of a level, or the picture of the title.
HSURFACE	LoadLevelPicture(char *pWorld);			// 0x200ad7b0
#endif

// The names of the services in the string table: 4 items.
extern int			g_nServiceTexts[];	// 0x201169d0

#endif  // __OTHERPARTS_H__
