// MenuDialog.h -- a question or a message in front of the menus.
//
// cshell.dll 0x20022b80 to 0x20023930. The names are ours.

#ifndef __MENUDIALOG_H__
#define __MENUDIALOG_H__

#include "Menu.h"
#include "MenuButton.h"

class MenuFont;

#define MAX_DIALOG_LINES	10
#define MAX_DIALOG_LINE		64

enum DialogType
{
	DIALOG_YESNO,				// the first button is in use at the start
	DIALOG_NOYES,				// the second button is in use at the start
	DIALOG_OKAY,
	DIALOG_CANCEL,
	DIALOG_WAIT					// no buttons
};

// What OnDialogKey gives.
enum DialogAnswer
{
	ANSWER_NONE,
	ANSWER_OKAY,
	ANSWER_YES,
	ANSWER_NO,
	ANSWER_CANCEL
};

// The size is 0x5bc.
class MenuDialog : public Menu
{
	public:

						MenuDialog();					// 0x20022b80
		virtual			~MenuDialog();					// 0x20022c30

		virtual void	Term();							// 0x20023210
		virtual void	Draw(HSURFACE hDest);			// 0x20023830
		virtual void	Update();						// 0x20023250
		virtual bool	IsMouseOverItem();				// 0x20023300

		bool			InitDialog(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay);	// 0x20022ca0
		bool			Open(char *pName, int nType, int x, int y, char *pText);	// 0x20022d40
		int				OnDialogKey(int nKey);			// 0x20023370: gives an ANSWER_
		void			FindLinePlaces();				// 0x20023580
		void			SetText(char *pText);			// 0x20023660
		void			SetFont(MenuFont *pFont);		// 0x20023790
		int				DrawLines(HSURFACE hDest);		// 0x200237b0: gives the height of the lines

		int				m_nButton;				// +0x64: the one that is in use
		int				m_Unknown68;
		HSURFACE		m_hWindow;				// +0x6c
		DDWORD			m_nWidth;				// +0x70
		DDWORD			m_nHeight;				// +0x74
		MenuButton		m_Buttons[2];			// +0x78
		int				m_nX;					// +0x2d0
		int				m_nY;					// +0x2d4
		int				m_nType;				// +0x2d8: DIALOG_
		bool			m_bVisible;				// +0x2dc
		int				m_nLines;				// +0x2e0
		int				m_nLineX[MAX_DIALOG_LINES];	// +0x2e4
		int				m_nLineY[MAX_DIALOG_LINES];	// +0x30c
		char			m_Lines[MAX_DIALOG_LINES][MAX_DIALOG_LINE];	// +0x334
		MenuFont		*m_pFont;				// +0x5b4
		DDWORD			m_nMaxLineWidth;		// +0x5b8
};

#endif  // __MENUDIALOG_H__
