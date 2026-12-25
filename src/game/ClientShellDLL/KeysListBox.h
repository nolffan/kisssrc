// KeysListBox.h -- the list of the actions and their keys.
//
// cshell.dll 0x2001ccb0 to 0x2001d9f0. The names are ours.

#ifndef __KEYSLISTBOX_H__
#define __KEYSLISTBOX_H__

#include "MenuListBox.h"

// A line of the list. The size is 0x48.
struct KeyItem
{
	KeyItem()
	{
		m_bTitle = false;
		m_nAction = 0;
		m_Text[0] = 0;
	}

	void SetText(char *pText)
	{
		int nLen = strlen(pText);
		if(nLen >= MAX_LIST_TEXT)
			nLen = MAX_LIST_TEXT-1;
		strncpy(m_Text, pText, nLen);
		m_Text[nLen] = 0;
	}

	void SetKey(int nAction, char *pText)
	{
		m_nAction = nAction;
		m_bTitle = false;
		if(!pText)
			m_Text[0] = 0;
		else
			SetText(pText);
	}

	void SetTitle(char *pText, int nGroup)
	{
		m_nAction = nGroup;
		m_bTitle = true;
		SetText(pText);
	}

	int				m_nAction;				// +0x00: or the group, if m_bTitle is true
	char			m_Text[MAX_LIST_TEXT];	// +0x04: the keys, or the title
	bool			m_bTitle;				// +0x44: the player cannot select the line
};

int		CompareKeys(KeyItem *pItem1, KeyItem *pItem2);		// 0x2001d460: 0 if the action is the same
int		CompareKeyTexts(KeyItem *pItem1, KeyItem *pItem2);	// 0x2001d490: nothing uses it

// The size is 0x3a0.
class KeysListBox : public MenuListBox
{
	public:

						KeysListBox();					// 0x2001ccb0
						~KeysListBox();					// 0x2001ccd0

		virtual void	Down();							// 0x2001d840
		virtual void	Up();							// 0x2001d900

		void			Term();							// 0x2001cd60
		int				GetRowAtMouse();				// 0x2001cd70
		void			DrawItems(HSURFACE hDest);		// 0x2001cee0
		void			Draw(HSURFACE hDest);			// 0x2001d1e0
		void			Clear();						// 0x2001d3b0
		LinkedList<KeyItem>::Node*	FindNode(char *pName);	// 0x2001d410: from the name of the action
		bool			AddKey(int nAction, char *pText);	// 0x2001d4e0: false if the list has the action
		bool			AddTitle(char *pText, int nGroup);	// 0x2001d610
		bool			RemoveItem(char *pName);		// 0x2001d6f0
		char*			GetText(int nItem);				// 0x2001d7b0: the title, or the name of the action
		KeyItem*		GetKey(int nItem);				// 0x2001d7f0
		char*			GetSelectedText();				// 0x2001d820

		LinkedList<KeyItem>	m_Keys;				// +0x398
};

#endif  // __KEYSLISTBOX_H__
