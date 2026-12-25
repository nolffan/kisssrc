// MenuEditBox.h -- one line of text that the player can change.
//
// cshell.dll 0x20010d10 to 0x20011c30. The names are ours.

#ifndef __MENUEDITBOX_H__
#define __MENUEDITBOX_H__

#include "MenuControl.h"
#include "MenuFont.h"

#define MAX_EDIT_TEXT	128

// The characters that the player can use.
enum EditBoxType
{
	EDITBOX_LETTERS,
	EDITBOX_CAPITALS,
	EDITBOX_ADDRESS,			// digits and points
	EDITBOX_NUMBER,
	EDITBOX_ALL,
	EDITBOX_LETTERS2,
	EDITBOX_CUSTOM				// m_Characters has them already
};

// The size is 0x33c.
class MenuEditBox : public MenuControl
{
	public:

		typedef void	(*ChangeFn)(MenuEditBox *pEditBox);

						MenuEditBox();					// 0x20010d10
		virtual			~MenuEditBox();					// 0x20010e00

		virtual void	Draw(HSURFACE hDest);			// 0x20011940
		virtual void	Term();							// 0x20010fb0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x200117b0: false if the box uses the key
		virtual void	Reset();						// 0x20010db0: puts the old text back
		virtual void	OnClick(bool bSound);			// 0x20011c10
		virtual void	LoadBox(char *pLabel, char *pText, MenuMgr *pMenuMgr, DDWORD nWidth, int nType, bool bLabelAbove);	// 0x20010e50

		void			SetLabel(char *pLabel, bool bLabelAbove);	// 0x20010fc0
		void			SetText(char *pText);			// 0x20011010
		void			MakePicture(HSURFACE *pSurface, MenuFont *pFont, char *pLabel, char *pText);	// 0x20011060
		void			MakePictures();					// 0x20011210
		int				GetCursorPos(int nFirst);		// 0x20011290: pixels from the first character
		int				GetCursorWidth();				// 0x20011300
		void			FindPlaces();					// 0x20011340
		void			DeleteLeft();					// 0x200114e0
		void			DeleteRight();					// 0x20011570
		void			CursorLeft();					// 0x200115d0
		void			CursorRight();					// 0x20011600
		void			AddKey(int nKey);				// 0x20011620
		void			ToggleInsert();					// 0x20011750
		void			CursorHome();					// 0x20011770
		void			CursorEnd();					// 0x20011780

		// The characters that the player can use.
		void			SetCharacters(char *pCharacters)
		{
			if(pCharacters)
			{
				m_nType = EDITBOX_CUSTOM;
				strncpy(m_Characters, pCharacters, MAX_EDIT_TEXT-1);
				m_Characters[MAX_EDIT_TEXT-1] = 0;
			}
		}

		void			StartEdit()
		{
			if(m_bEditing == true)
				return;

			strncpy(m_OldText, m_Text, MAX_EDIT_TEXT-1);
			m_OldText[MAX_EDIT_TEXT-1] = 0;
			m_nCursor = strlen(m_Text);
			m_bReplace = true;
			m_bEditing = true;
			m_bInsert = true;
			MakePictures();
		}

		void			StopEdit()
		{
			if(m_bEditing)
			{
				CursorHome();
				m_bEditing = false;
				if(m_pfnChange)
					m_pfnChange(this);
			}
		}

		char			m_Label[MAX_EDIT_TEXT];	// +0xf4
		char			*m_pVisibleText;		// +0x174: in m_Text
		char			m_Text[MAX_EDIT_TEXT];	// +0x178
		char			m_OldText[MAX_EDIT_TEXT];	// +0x1f8
		MenuMgr			*m_pMgr;				// +0x278
		MenuFont		*m_pFont;				// +0x27c
		MenuFont		*m_pBoldFont;			// +0x280
		MenuFont		*m_pHighlightFont;		// +0x284
		DDWORD			m_nBoxWidth;			// +0x288
		int				m_nType;				// +0x28c: EDITBOX_
		int				m_nCursor;				// +0x290
		int				m_nFirst;				// +0x294: the first character that you can see
		int				m_nTextWidth;			// +0x298
		int				m_nTextRight;			// +0x29c
		int				m_nTextX;				// +0x2a0
		int				m_nLabelWidth;			// +0x2a4
		bool			m_bCursorOn;			// +0x2a8
		float			m_fCursorTime;			// +0x2ac
		bool			m_bReplace;				// +0x2b0: the next key removes all of the text
		bool			m_bEditing;				// +0x2b1
		bool			m_bInsert;				// +0x2b2
		char			m_Characters[MAX_EDIT_TEXT];	// +0x2b3
		ChangeFn		m_pfnChange;			// +0x334
		bool			m_bLabelAbove;			// +0x338
};

#endif  // __MENUEDITBOX_H__
