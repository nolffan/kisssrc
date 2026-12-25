// PlayerMenu.h -- the screen with the player of the network games.
//
// cshell.dll 0x20027710 to 0x20029b20. The names are ours.

#ifndef __PLAYERMENU_H__
#define __PLAYERMENU_H__

#include "Menu.h"
class MouseCamera;
class PlayerView;
class RenderList;
class SceneLights;
class MenuControl;

enum PlayerMenuItem
{
	PLAYERMENU_NAME,		// c_PlayerName
	PLAYERMENU_TITLE,
	PLAYERMENU_HUE,		// the color
	PLAYERMENU_LIGHT,		// the brightness of the color
	PLAYERMENU_CHARACTER,
	PLAYERMENU_TITLECOLOR,
	PLAYERMENU_PREDICTION,
	PLAYERMENU_RATE,
	PLAYERMENU_LIMITFPS,
	PLAYERMENU_ROTATE,
	PLAYERMENU_LIGHTS,
	PLAYERMENU_BACK,
	NUM_PLAYERMENU_ITEMS
};

// The size is 0xb8.
class PlayerMenu : public Menu
{
	public:

						PlayerMenu();				// 0x200279e0
		virtual			~PlayerMenu();			// 0x20027a60

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20027ab0
		virtual void	Load();							// 0x20027ae0
		virtual void	Term();							// 0x200289a0
		virtual void	Draw(HSURFACE hDest);			// 0x20028ab0
		virtual void	Update();						// 0x20028cf0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20028ef0
		virtual void	Start();						// 0x200291e0
		virtual bool	IsMouseOverItem();				// 0x200291f0

		bool			OnEditBoxKey(int nKey, bool bFirst);	// 0x20028e50
		void			OnSliderKey(int nKey, bool bFirst);	// 0x20028dd0
		void			OnListKey(int nKey, bool bFirst);	// 0x20028e10
		bool			OnCheckBoxKey(int nKey, bool bFirst);	// 0x20028ea0
		virtual void	Apply();						// 0x20029250

		void			SaveSettings();					// 0x20029270
		void			ReadSettings();					// 0x200292f0
		bool			CreateBody(int nCharacter);		// 0x20029360
		bool			LoadView();						// 0x20029560
		void			FreeView();						// 0x200297a0
		void			DrawView();						// 0x20029810
		void			FreeLights();					// 0x20029a00
		void			FreeCamera();					// 0x20029a60
		void			ReloadView();					// 0x20029a90: for a new character

		MenuControl		*m_pItems[NUM_PLAYERMENU_ITEMS];	// +0x64
		int				m_nButton;				// +0x94
		int				m_Unknown98;
		MouseCamera		*m_pCamera;				// +0x9c
		SceneLights		*m_pLights;				// +0xa0
		RenderList		*m_pObjects;			// +0xa4
		PlayerView		*m_pView;				// +0xa8
		float			m_fFog;					// +0xac: the value of FogEnable before the menu
		float			m_fFarZ;				// +0xb0
		bool			m_bFogOff;				// +0xb4
};

#endif  // __PLAYERMENU_H__
