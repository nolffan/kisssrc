// CharacterMenu.h -- the menu to select the character for a new game.
//
// cshell.dll 0x20008120 to 0x20009e40. The names are ours.

#ifndef __CHARACTERMENU_H__
#define __CHARACTERMENU_H__

#include <stdio.h>
#include "CharacterModels.h"
#include "GameTables.h"
#include "Menu.h"
#include "SceneLight.h"

class CRotatingCamera;
class MenuControl;
class MenuFont;

enum CharacterMenuItem
{
	CHARACTERMENU_START,
	CHARACTERMENU_LEFT,
	CHARACTERMENU_RIGHT,
	CHARACTERMENU_BACK,
	NUM_CHARACTERMENU_ITEMS
};

#define MAX_CHARACTERMENU_LINES		16
#define MAX_CHARACTERMENU_LINE		128

// The size is 0x8f8.
class CharacterMenu : public Menu
{
	public:

						CharacterMenu();	// 0x20008150
		virtual			~CharacterMenu();	// 0x20008230

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x200082a0
		virtual void	Load();							// 0x200082d0
		virtual void	Term();							// 0x200088a0
		virtual void	Draw(HSURFACE hDest);			// 0x20008b90
		virtual void	Update();						// 0x20009030
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20009270
		virtual void	Start();						// 0x200093f0
		virtual bool	IsMouseOverItem();				// 0x200090f0
		virtual void	OnDialog(int nDialog, int nAnswer);	// 0x20009db0
		virtual void	OnMessage(int nMessage);		// 0x20009dd0

		void			DrawMessage(HSURFACE hDest, MenuFont *pFont);	// 0x20008a90
		void			ClearArea(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x20008f90
		bool			IsEasyCharacter();				// 0x20009150: only the first one
		void			AskCharacter();					// 0x20009160
		void			SetMessage(char *pText, float fTime);	// 0x20009170: with '\n' between the lines
		void			DrawScene();					// 0x20009400
		bool			CreateScene();					// 0x20009500
		void			FreeScene();					// 0x20009720
		bool			TurnLeft();						// 0x20009780
		bool			TurnRight();					// 0x20009860
		void			UpdateTurn(float fTime);		// 0x20009940
		bool			PrepareGame();					// 0x20009a60: makes the folder of the saved games; no function calls it
		char*			GetWorld(int nRealm);			// 0x20009bd0
		void			StartLoading();					// 0x20009c90
		bool			StartGame();					// 0x20009cc0
		void			NextCharacter();				// 0x20009e00
		void			PrevCharacter();				// 0x20009e20

		// Puts back the values from before Load.
		void			RestoreFog()
		{
			char sCommand[0x40];

			if(m_bFogOff == true)
			{
				_snprintf(sCommand, sizeof(sCommand)-1, "FogEnable %.2f", m_fFog);
				g_pCommonLT->RunConsoleString(sCommand);
				_snprintf(sCommand, sizeof(sCommand)-1, "FarZ %.2f", m_fFarZ);
				g_pCommonLT->RunConsoleString(sCommand);
				m_bFogOff = false;
			}
		}

		void			FreeLights()
		{
			if(m_pLights)
			{
				delete m_pLights;
				m_pLights = 0;
			}
		}

		MenuControl		*m_pItems[NUM_CHARACTERMENU_ITEMS];			// +0x64
		int				m_nButton;			// +0x74
		Avatar			*m_pAvatars[NUM_CHARACTERS];			// +0x78
		AvatarHead		*m_pHeads[NUM_CHARACTERS];			// +0x88
		RenderList		*m_pObjects;			// +0x98
		CRotatingCamera	*m_pCamera;			// +0x9c
		SceneLights		*m_pLights;			// +0xa0
		bool			m_bTurning;			// +0xa4
		bool			m_bRight;			// +0xa5: the direction of the turn
		float			m_fStartYaw;			// +0xa8: of the turn
		float			m_fYaw;			// +0xac: after the turn
		float			m_fTurn;			// +0xb0: 0 to pi/2 during the turn
		float			m_fTurnSpeed;			// +0xb4
		int				m_nCharacter;			// +0xb8: 0 to 3
		AvatarCube		m_Cube;			// +0xbc
		float			m_fCameraDist;			// +0xc4
		float			m_fCameraPitch;			// +0xc8
		bool			m_bPlaySound;			// +0xcc: the sound of the character
		float			m_fMessageTime;			// +0xd0: the end of the message
		char			m_Message[MAX_CHARACTERMENU_LINES][MAX_CHARACTERMENU_LINE];			// +0xd4
		int				m_nLines;			// +0x8d4: of the message
		float			m_fShowTime;			// +0x8d8: when to show the head of the first character
		bool			m_bShowHead;			// +0x8dc
		HSURFACE		m_hLoading;			// +0x8e0: the picture of the level
		bool			m_bStartGame;			// +0x8e4: the next Draw starts the game
		int				m_nFrames;			// +0x8e8
		float			m_fFog;			// +0x8ec: the value of FogEnable before the menu
		float			m_fFarZ;			// +0x8f0
		bool			m_bFogOff;			// +0x8f4
};

#endif  // __CHARACTERMENU_H__
