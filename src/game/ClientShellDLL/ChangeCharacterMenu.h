// ChangeCharacterMenu.h -- the menu to select the character between two levels.
//
// cshell.dll 0x20009e40 to 0x2000b870. The names are ours.

#ifndef __CHANGECHARACTERMENU_H__
#define __CHANGECHARACTERMENU_H__

#include <stdio.h>
#include "CharacterModels.h"
#include "GameTables.h"
#include "Menu.h"
#include "SceneLight.h"

class CRotatingCamera;
class MenuControl;
class MenuFont;

enum ChangeCharacterMenuItem
{
	CHANGEMENU_START,
	CHANGEMENU_LEFT,
	CHANGEMENU_RIGHT,
	NUM_CHANGEMENU_ITEMS
};

#define MAX_CHANGEMENU_LINES		16
#define MAX_CHANGEMENU_LINE		128

// The size is 0x8f8.
class ChangeCharacterMenu : public Menu
{
	public:

						ChangeCharacterMenu();	// 0x20009e70
		virtual			~ChangeCharacterMenu();	// 0x20009f60

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20009fc0
		virtual void	Load();							// 0x20009ff0
		virtual void	Term();							// 0x2000a570
		virtual void	Draw(HSURFACE hDest);			// 0x2000a840
		virtual void	Update();						// 0x2000ab10
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2000ad50
		virtual void	Start();						// 0x2000ae60
		virtual bool	IsMouseOverItem();				// 0x2000abd0
		virtual void	OnDialog(int nDialog, int nAnswer);	// 0x2000b810

		void			DrawMessage(HSURFACE hDest, MenuFont *pFont);	// 0x2000a740
		void			ClearArea(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x2000aa70
		bool			IsEasyCharacter();				// 0x2000ac30: always true
		void			AskCharacter();					// 0x2000ac40
		void			SetMessage(char *pText, float fTime);	// 0x2000ac50: with '\n' between the lines
		void			DrawScene();					// 0x2000ae70
		bool			CreateScene();					// 0x2000af60
		void			FreeScene();					// 0x2000b180
		bool			TurnLeft();						// 0x2000b1e0
		bool			TurnRight();					// 0x2000b2c0
		void			UpdateTurn(float fTime);		// 0x2000b3a0
		bool			PrepareGame();					// 0x2000b4c0: makes the folder of the saved games; no function calls it
		char*			GetWorld(int nRealm);			// 0x2000b630
		void			StartLoading();					// 0x2000b6f0
		bool			StartGame();					// 0x2000b720
		void			NextCharacter();				// 0x2000b830
		void			PrevCharacter();				// 0x2000b850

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

		MenuControl		*m_pItems[NUM_CHANGEMENU_ITEMS];			// +0x64
		int				m_nButton;			// +0x70
		Avatar			*m_pAvatars[NUM_CHARACTERS];			// +0x74
		AvatarHead		*m_pHeads[NUM_CHARACTERS];			// +0x84
		RenderList		*m_pObjects;			// +0x94
		CRotatingCamera	*m_pCamera;			// +0x98
		SceneLights		*m_pLights;			// +0x9c
		bool			m_bTurning;			// +0xa0
		bool			m_bRight;			// +0xa1: the direction of the turn
		float			m_fStartYaw;			// +0xa4: of the turn
		float			m_fYaw;			// +0xa8: after the turn
		float			m_fTurn;			// +0xac: 0 to pi/2 during the turn
		float			m_fTurnSpeed;			// +0xb0
		int				m_nCharacter;			// +0xb4: 0 to 3
		AvatarCube		m_Cube;			// +0xb8
		float			m_fCameraDist;			// +0xc0
		float			m_fCameraPitch;			// +0xc4
		bool			m_bPlaySound;			// +0xc8: the sound of the character
		float			m_fMessageTime;			// +0xcc: the end of the message
		char			m_Message[MAX_CHANGEMENU_LINES][MAX_CHANGEMENU_LINE];			// +0xd0
		int				m_nLines;			// +0x8d0: of the message
		float			m_fShowTime;			// +0x8d4: when to show the head of the first character
		bool			m_bShowHead;			// +0x8d8
		HSURFACE		m_hLoading;			// +0x8dc: the picture of the level
		bool			m_bStartGame;			// +0x8e0: the next Draw starts the game
		int				m_nFrames;			// +0x8e4
		bool			m_bLoaded;			// +0x8e8
		float			m_fFog;			// +0x8ec: the value of FogEnable before the menu
		float			m_fFarZ;			// +0x8f0
		bool			m_bFogOff;			// +0x8f4
};

#endif  // __CHANGECHARACTERMENU_H__
