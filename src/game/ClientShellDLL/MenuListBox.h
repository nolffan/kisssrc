// MenuListBox.h -- a list of texts with a scroll bar. Three columns are possible.
//
// cshell.dll 0x2001d9f0 to 0x2001f700. The names are ours.

#ifndef __MENULISTBOX_H__
#define __MENULISTBOX_H__

#include "LinkedList.h"
#include "MenuControl.h"
#include "MenuFont.h"

#define MAX_LIST_TEXT		64
#define NUM_LIST_PICTURES	2

// The pictures at the start of a line, and the order of the lines.
enum ListItemType
{
	LISTITEM_BACK,
	LISTITEM_FOLDER,
	LISTITEM_FILE,				// no picture
	LISTITEM_NONE = 3			// no picture
};

enum ListBoxControl
{
	LISTBOX_UP,
	LISTBOX_THUMB,
	LISTBOX_DOWN,
	NUM_LISTBOX_CONTROLS
};

// The size is 0xc4.
struct ListItem
{
	char			m_Text[MAX_LIST_TEXT];		// +0x00
	char			m_Text2[MAX_LIST_TEXT];		// +0x40
	char			m_Text3[MAX_LIST_TEXT];		// +0x80
	int				m_nType;					// +0xc0: LISTITEM_
};

// By the type, then alphabetical.
int				CompareItems(ListItem *pItem1, ListItem *pItem2);	// 0x2001ebc0

// The size is 0x398. The coordinates are for a screen of 640 x 480.
class MenuListBox
{
	public:

		typedef void	(*SelectFn)(MenuListBox *pList);

						MenuListBox();					// 0x2001d9f0
						~MenuListBox();					// 0x2001da80

		virtual bool	OnKey(int nKey);				// 0x2001f260
		virtual void	Down();							// 0x2001f470
		virtual void	Up();							// 0x2001f4d0

		void			FindSize();						// 0x2001db20
		bool			Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, int x, int y, int nRows, int nColumns, bool bClear, bool bScrollBar);	// 0x2001db60
		bool			Load();							// 0x2001dc90
		bool			SaveBackground(HSURFACE hDest);	// 0x2001de60
		void			Term();							// 0x2001df80
		bool			DrawBackground(HSURFACE hDest);	// 0x2001dfe0
		int				GetRowAtMouse();				// 0x2001e050: or -1
		void			Update();						// 0x2001e190: the control below the mouse
		int				GetControlAtMouse();			// 0x2001e270: LISTBOX_, or -1
		int				DrawPicture(HSURFACE hDest, DDWORD x, DDWORD y, float fScaleX, float fScaleY, int nType);	// 0x2001e2c0: gives the width
		void			DrawItems(HSURFACE hDest);		// 0x2001e3d0
		void			DrawBarEnd(HSURFACE hDest, int x, int y, int nWidth, int nHeight, DDWORD nBarHeight);	// 0x2001e790: nHeight has no effect
		void			DrawBar(HSURFACE hDest);		// 0x2001e830
		void			Draw(HSURFACE hDest);			// 0x2001e950
		void			Clear();						// 0x2001eb20
		LinkedList<ListItem>::Node*	FindNode(char *pText);	// 0x2001eb80
		bool			AddItem(char *pText, int nType, bool bSorted, bool bSameText);	// 0x2001ec00: false if the list has the text and bSameText is false
		bool			AddItem(char *pText, char *pText2, char *pText3, int nType, bool bSorted, bool bSameText);	// 0x2001eca0
		bool			RemoveItem(char *pText);		// 0x2001ed70
		void			PlaceThumb();					// 0x2001ee00
		void			ReadThumb();					// 0x2001ee70
		void			PageUp();						// 0x2001ef40
		void			PageDown();						// 0x2001ef70
		bool			OnBarClick();					// 0x2001efa0
		void			DragThumb();					// 0x2001f0c0
		bool			OnControl(int nControl);		// 0x2001f200
		char*			GetText(int nItem);				// 0x2001f3f0
		int				GetType(int nItem);				// 0x2001f420: LISTITEM_
		char*			GetSelectedText();				// 0x2001f450
		ListItem*		GetItem(int nItem);				// 0x2001f500
		int				Find(int nColumn, char *pText);	// 0x2001f530: 0 also if the list does not have the text

		int				GetSelected()		{return m_nTop + m_nRow;}

		void			SetColumns(int nWidth1, int nWidth2, int nWidth3)
		{
			m_nWidth1 = nWidth1;
			m_nWidth2 = nWidth2;
			m_nWidth3 = nWidth3;
			m_bColumns = true;
		}

		void			GoToTop()
		{
			m_nRow = 0;
			m_nTop = 0;
			m_nHighlight = 0;
		}

		void			Reset()
		{
			Clear();
			m_nRow = 0;
			m_nTop = 0;
			m_nHighlight = 0;
		}

		void			SetSelect(SelectFn pfnSelect)	{m_pfnSelect = pfnSelect;}

		bool			m_bDragging;			// +0x04
		MenuControl		m_Controls[NUM_LISTBOX_CONTROLS];	// +0x08
		ClientDE		*m_pClientDE;			// +0x2e4
		MenuMgr			*m_pMenuMgr;			// +0x2e8
		DisplayMgr		*m_pDisplay;			// +0x2ec
		MenuCursor		*m_pCursor;				// +0x2f0
		MenuFont		*m_pFont;				// +0x2f4
		MenuFont		*m_pBoldFont;			// +0x2f8
		int				m_nFontHeight;			// +0x2fc
		int				m_nFontWidth;			// +0x300
		int				m_nBoldHeight;			// +0x304
		int				m_nBoldWidth;			// +0x308
		int				m_nX;					// +0x30c
		int				m_nY;					// +0x310
		int				m_nRows;				// +0x314
		int				m_nColumns;				// +0x318: characters in a line
		int				m_nWidth;				// +0x31c
		int				m_nHeight;				// +0x320
		int				m_nTop;					// +0x324: the first item that you can see
		int				m_nRow;					// +0x328: the item of the player, from m_nTop
		int				m_nHighlight;			// +0x32c: LISTBOX_
		HSURFACE		m_hBackground;			// +0x330: the screen below the list
		bool			m_bBackground;			// +0x334: m_hBackground is ready
		bool			m_bClear;				// +0x335: black, without m_hBackground
		int				m_nItems;				// +0x338
		bool			m_bScrollBar;			// +0x33c
		float			m_fKeyTime;				// +0x340
		bool			m_bKeyDown;				// +0x344
		float			m_fRepeatTime;			// +0x348
		bool			m_bRepeat;				// +0x34c
		HSURFACE		m_hPictures[NUM_LIST_PICTURES];	// +0x350
		LinkedList<ListItem>	m_Items;		// +0x358
		HSURFACE		m_hBar;					// +0x360
		int				m_nBarX;				// +0x364
		int				m_nBarY;				// +0x368
		DDWORD			m_nBarWidth;			// +0x36c
		int				m_nBarHeight;			// +0x370
		int				m_nTileHeight;			// +0x374: of m_hBar
		int				m_nUpHeight;			// +0x378
		int				m_nDownHeight;			// +0x37c
		bool			m_bColumns;				// +0x380: the list has the 3 columns
		int				m_nWidth1;				// +0x384
		DDWORD			m_nWidth2;				// +0x388
		DDWORD			m_nWidth3;				// +0x38c
		bool			m_bFollowMouse;			// +0x390: m_nRow is the item below the mouse, without a click
		SelectFn		m_pfnSelect;			// +0x394: after a click on an item
};

#endif  // __MENULISTBOX_H__
