// MenuMgr.h -- the menus: which one is open, the background, the fonts and the messages.
//
// cshell.dll 0x2002a3e0 to 0x2002c160. The names are ours.

#ifndef __MENUMGR_H__
#define __MENUMGR_H__

#include "ClientGlobals.h"
#include "DisplayMgr.h"
#include "KeyBindings.h"
#include "MenuCursor.h"
#include "MenuFont.h"

class Menu;
class MenuCursor;
class MenuDialog;
struct MusicState;

enum MenuState
{
	MENUSTATE_NONE,
	MENUSTATE_READY,
	MENUSTATE_OPEN,
	MENUSTATE_CLOSED
};

enum MenuType
{
	MENUTYPE_MAIN,
	MENUTYPE_TITLE,
	MENUTYPE_INTERMISSION
};

// The numbers for ShowDialog.
enum MenuDialogNumber
{
	MENUDIALOG_QUIT = 0,
	MENUDIALOG_KEEPMODE = 1,	// it closes after 10 seconds
	MENUDIALOG_NEWGAME = 2,		// write over the old games of the player
	MENUDIALOG_REPLACEGAME = 3,
	MENUDIALOG_DELETEGAME = 4,
	MENUDIALOG_LEAVEGAME = 5,	// the player is in a game
	MENUDIALOG_CHARACTER = 6,	// the player selected a character that is not the first one
	MENUDIALOG_MESSAGE = 7,
	MENUDIALOG_LOADGAME = 9,
	MENUDIALOG_LOADING = 10,
	MENUDIALOG_STARTING = 11,
	MENUDIALOG_CONNECTING = 12,
	MENUDIALOG_JOINING = 13
};

MusicState*		GetGameMusic();							// 0x2002c150: the music from before the menus

// The size is 0x105c.
class MenuMgr
{
	public:

						MenuMgr();						// 0x2002a3e0
						~MenuMgr();						// 0x2002a4e0

		void			Term();							// 0x2002a560
		bool			Init(ClientDE *pClientDE, CClientShell *pShell);	// 0x2002a5f0
		bool			Open(int nType, int nMode);		// 0x2002a6f0
		void			LoadBackground(char *pName);	// 0x2002a930
		bool			OpenTitle();					// 0x2002a970
		bool			OpenIntermission();				// 0x2002aab0
		bool			OpenMain();						// 0x2002abf0
		bool			Close(bool bForce);				// 0x2002ad20

		void			ScalePos(DDWORD x, DDWORD y, int *pX, int *pY);	// 0x2002ae50
		float			GetScaleX();					// 0x2002aed0
		float			GetScaleY();					// 0x2002af10
		float			GetInvScaleX();					// 0x2002af50
		float			GetInvScaleY();					// 0x2002af90

		void			Draw();							// 0x2002b000
		bool			OnKey(int nKey);				// 0x2002b1b0
		void			Update();						// 0x2002b470
		void			SetMenu(Menu *pMenu);			// 0x2002b520
		void			ResetCursor();					// 0x2002b590
		void			GetDialogPos(int *pX, int *pY);	// 0x2002b5f0
		void			ShowMessage(char *pText);		// 0x2002b630
		void			ShowIntermissionMessage(char *pText);	// 0x2002b710

		MenuFont		*GetBoldFont()				{return &m_BoldFont;}
		// The pointer goes into a char: the result is false for an address that ends with 00. (Retail.)
		DBOOL			IsDialogOpen()				{return (DBOOL)m_pDialog;}
		void			ShowDialog(int nDialog);		// 0x2002b800
		void			CloseDialog();					// 0x2002bb40
		void			SendMessage5();					// 0x2002bb80
		void			OnMessage(int nMessage);		// 0x2002bba0
		void			OnDialogAnswer(int nAnswer);	// 0x2002bc30
		void			FillRect(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight, DVector *pColor);	// 0x2002bd10
		void			DrawFrame(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x2002bdb0
		void			OnNewMode();					// 0x2002bea0
		void			OpenDisplayMenu(int bAsk);			// 0x2002bf40
		void			OpenLoadMenu();					// 0x2002bf70
		void			OpenSaveMenu();					// 0x2002bf90
		void			OpenGameMenu();					// 0x2002bfb0
		void			OpenViewMenu();					// 0x2002bfd0
		void			StartMusic();					// 0x2002bff0
		void			StopMusic();					// 0x2002c090

		HSURFACE		GetBackground()		{return m_hOtherBackground ? m_hOtherBackground : m_hBackground;}

		// The menus do not get the keys.
		void			SetIgnoreKeys(bool bIgnore)
		{
			m_bIgnoreKeys = bIgnore;
			if(!m_pClientDE)
				m_fKeyTime = 0;
			else if(!bIgnore)
				m_fKeyTime = m_pClientDE->GetTime();
		}

		// Puts the cursor back after the player used keys.
		void			ShowCursor()
		{
			if(m_pCursor)
			{
				m_pCursor->m_bHidden = false;
				m_pCursor->m_fX = (float)m_nMouseX;
				m_pCursor->m_fY = (float)m_nMouseY;
				m_bKeys = false;
			}
		}

		// The player uses keys.
		void			HideCursor()
		{
			if(m_pCursor)
			{
				m_nMouseX = (DDWORD)m_pCursor->m_fX;
				m_nMouseY = (DDWORD)m_pCursor->m_fY;
				m_pCursor->m_fX = (float)(m_nWidth - m_pCursor->GetWidth());
				m_pCursor->m_fY = 0;
				if(m_nKeyMode == 2)
					m_pCursor->m_bHidden = true;
				m_bKeys = true;
			}
		}

		// The next Draw does it.
		void			ChangeType(int nType)
		{
			m_nNextType = nType;
			m_bChangeType = true;
		}

		ClientDE		*m_pClientDE;			// +0x00
		CClientShell	*m_pClientShell;		// +0x04
		DisplayMgr		*m_pDisplay;			// +0x08
		KeyBindings		m_KeyBindings;			// +0x0c
		MenuCursor		*m_pCursor;				// +0x18
		MenuFont		m_Font;					// +0x1c
		MenuFont		m_BoldFont;				// +0x558
		MenuFont		m_HighlightFont;		// +0xa94
		int				m_nState;				// +0xfd0: MENUSTATE_
		HSURFACE		m_hBackground;			// +0xfd4
		DRect			m_ScreenRect;			// +0xfd8
		DRect			m_BackgroundRect;		// +0xfe8
		DDWORD			m_nWidth;				// +0xff8: of the screen
		DDWORD			m_nHeight;				// +0xffc
		int				m_Unknown1000;
		Menu			*m_pRoot;				// +0x1004
		int				m_nType;				// +0x1008: MENUTYPE_
		bool			m_bChangeType;			// +0x100c
		int				m_nNextType;			// +0x1010
		Menu			*m_pCurrent;			// +0x1014
		int				m_nKeyMode;				// +0x1018: 2 = the cursor goes away while the player uses keys
		bool			m_bKeys;				// +0x101c: the player uses keys
		DDWORD			m_nMouseX;				// +0x1020: from the last press of the button
		DDWORD			m_nMouseY;				// +0x1024
		DDWORD			m_Unknown1028;
		DDWORD			m_Unknown102c;
		bool			m_bIgnoreKeys;			// +0x1030
		float			m_fKeyTime;				// +0x1034
		MenuDialog		*m_pDialog;				// +0x1038
		int				m_nDialog;				// +0x103c: or -1
		float			m_fDialogTime;			// +0x1040
		bool			m_bDrawRoot;			// +0x1044
		bool			m_bDrawBackground;		// +0x1045
		HSURFACE		m_hOtherBackground;		// +0x1048
		int				m_nOpenMode;			// +0x104c: 1 = from a game, 2 = from the intermission
		float			m_fFogEnable;			// +0x1050
		int				m_Unknown1054;
		bool			m_bFogSaved;			// +0x1058
		bool			m_bNewMenu;				// +0x1059: the button is still down from the last menu
};

#endif  // __MENUMGR_H__
