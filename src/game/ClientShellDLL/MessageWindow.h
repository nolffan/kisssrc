// MessageWindow.h -- the line where a player writes a message for the other players.
//
// cshell.dll 0x200d7420 to 0x200d8610. The names are ours. The class has a copy
// of the code of MenuEditBox, and it has its own fonts. It does not use MenuMgr.

#ifndef __MESSAGEWINDOW_H__
#define __MESSAGEWINDOW_H__

#include "MenuEditBox.h"
#include "MenuFont.h"

class MessageWindow;

typedef void	(*MessageDoneFn)(MessageWindow *pWindow);

// The size is 0x12f4.
class MessageWindow : public MenuControl
{
	public:

						MessageWindow();					// 0x200d7420
		virtual			~MessageWindow();					// 0x200d75a0

		virtual void	Draw(HSURFACE hDest);			// 0x200d8200
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x200d8040: false if the box uses the key
		virtual void	Reset();						// 0x200d7550: puts the old text back
		virtual void	OnClick(bool bSound);			// 0x200d84c0
		virtual void	LoadBox(char *pLabel, char *pText, DDWORD nWidth, int nType, bool bLabelAbove);	// 0x200d7620
		virtual void	Unload();						// 0x200d7820: nothing calls it

		void			SetLabel(char *pLabel, bool bLabelAbove);	// 0x200d7850
		void			SetText(char *pText);			// 0x200d78a0
		void			MakePicture(HSURFACE *pSurface, MenuFont *pFont, char *pLabel, char *pText);	// 0x200d78f0
		void			MakePictures();					// 0x200d7aa0
		int				GetCursorPos(int nFirst);		// 0x200d7b20: pixels from the first character
		int				GetCursorWidth();				// 0x200d7b90
		void			FindPlaces();					// 0x200d7bd0
		void			DeleteLeft();					// 0x200d7d70
		void			DeleteRight();					// 0x200d7e00
		void			CursorLeft();					// 0x200d7e60
		void			CursorRight();					// 0x200d7e90
		void			AddKey(int nKey);				// 0x200d7eb0
		void			ToggleInsert();					// 0x200d7fe0
		void			CursorHome();					// 0x200d8000
		void			CursorEnd();					// 0x200d8010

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

		void			ScalePos(DDWORD x, DDWORD y, int *pX, int *pY);	// 0x200d84e0
		float			GetScaleX();					// 0x200d8570
		float			GetScaleY();					// 0x200d85b0
		bool			IsOpen();						// 0x200d85f0
		void			SetOpen(bool bOpen);			// 0x200d8600

		char			m_Label[MAX_EDIT_TEXT];	// +0xf4
		char			*m_pVisibleText;		// +0x174: in m_Text
		char			m_Text[MAX_EDIT_TEXT];	// +0x178
		char			m_OldText[MAX_EDIT_TEXT];	// +0x1f8
		DisplayMgr		*m_pScreen;				// +0x278
		MenuFont		m_NormalFont;			// +0x27c
		MenuFont		m_BoldFont;				// +0x7b8
		MenuFont		m_HighlightFont;		// +0xcf4
		MenuFont		*m_pFont;				// +0x1230
		MenuFont		*m_pBoldFont;			// +0x1234
		MenuFont		*m_pHighlightFont;		// +0x1238
		DDWORD			m_nBoxWidth;			// +0x123c
		int				m_nType;				// +0x1240: EDITBOX_
		int				m_nCursor;				// +0x1244
		int				m_nFirst;				// +0x1248: the first character that you can see
		int				m_nTextWidth;			// +0x124c
		int				m_nTextRight;			// +0x1250
		int				m_nTextX;				// +0x1254
		int				m_nLabelWidth;			// +0x1258
		bool			m_bCursorOn;			// +0x125c
		float			m_fCursorTime;			// +0x1260
		bool			m_bReplace;				// +0x1264: the next key removes all of the text
		bool			m_bEditing;				// +0x1265
		bool			m_bInsert;				// +0x1266
		char			m_Characters[MAX_EDIT_TEXT];	// +0x1267
		MessageDoneFn	m_pfnDone;				// +0x12e8
		bool			m_bLabelAbove;			// +0x12ec
		bool			m_bOpen;				// +0x12ed
		float			m_fCloseTime;			// +0x12f0
};

#endif  // __MESSAGEWINDOW_H__
