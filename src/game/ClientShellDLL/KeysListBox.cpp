// KeysListBox.cpp -- the list of the actions and their keys.
//
// cshell.dll 0x2001ccb0 to 0x2001d9f0. The names are ours.

#include <string.h>
#include "KeysListBox.h"
#include "ActionNames.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "StringTable.h"

#define LIST_BORDER		2


KeysListBox::KeysListBox()
{
}


KeysListBox::~KeysListBox()
{
	Term();
}


void KeysListBox::Term()
{
	MenuListBox::Term();
}


int KeysListBox::GetRowAtMouse()
{
	DDWORD nLeft, nTop, nWidth, nHeight;

	if(m_pMenuMgr->IsDialogOpen())
		return -1;

	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;

	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, (int*)&nWidth, (int*)&nHeight);
	m_pMenuMgr->ScalePos(m_nX, m_nY, (int*)&nLeft, (int*)&nTop);
	if(x < nLeft || y < nTop || x > nLeft + nWidth || y > nTop + nHeight)
		return -1;

	int nFontHeight = m_pFont->m_Data.m_nHeight;
	float fRow = m_pMenuMgr->GetScaleY() * nFontHeight + 1.0f;
	int nY = y - nTop;
	if(nY < 0)
		return -1;
	if((int)(x - nLeft) < 0)
		return -1;

	int nRow = (int)(nY / fRow);
	if(!GetText(m_nTop + nRow))
		return -1;
	m_pMenuMgr->GetScaleX();
	if(x > nLeft + nWidth)
		return -1;

	KeyItem *pItem = GetKey(m_nTop + nRow);
	if(!pItem || pItem->m_bTitle == true)
		return m_nRow;
	return nRow;
}


void KeysListBox::DrawItems(HSURFACE hDest)
{
	LinkedList<KeyItem>::Node *pNode = m_Keys.m_pHead;
	int i;

	for(i=0; i < m_nTop; i++)
		pNode = pNode->m_pNext;

	int nRow = GetRowAtMouse();
	if(nRow >= 0)
		m_nRow = nRow;

	float fScaleY = m_pMenuMgr->GetScaleY();
	float fScaleX = m_pMenuMgr->GetScaleX();
	int nRowHeight = m_pFont->m_Data.m_nHeight + 1;
	float fRowHeight = (float)nRowHeight;
	DDWORD x = m_nX + LIST_BORDER;
	DDWORD nKeyX = x + (DDWORD)m_nWidth / 2;
	float y = (float)(DDWORD)m_nY + (float)LIST_BORDER;

	for(i=0; pNode && i < m_nRows; i++)
	{
		KeyItem *pItem = pNode->m_pItem;

		if(!pItem->m_bTitle)
		{
			DDWORD nHalf = (DDWORD)m_nWidth / 2;

			if(m_nRow == i)
			{
				DRect rect;
				// Retail uses the scale of y for the width.
				int nWidth = (int)(m_pMenuMgr->GetScaleY() * (DDWORD)m_nWidth);
				int nFontHeight = m_pFont->m_Data.m_nHeight;
				int nHeight = (int)(m_pMenuMgr->GetScaleY() * nFontHeight);
				rect.top = (int)(y * fScaleY);
				rect.bottom = rect.top + nHeight;
				rect.left = (int)(x * fScaleX);
				rect.right = rect.left - (int)(fScaleX * 4.0f) + nWidth;
				HDECOLOR hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 1.0f, DFALSE);
				g_pClientDE->FillRect(hDest, &rect, hColor);

				int nY = (int)y;
				m_pBoldFont->DrawScaled2(hDest, x, nY, GetTableString(g_nActionTexts[pItem->m_nAction]), nHalf);
				m_pBoldFont->DrawScaled2(hDest, nKeyX, nY, pItem->m_Text, nHalf);
			}
			else
			{
				int nY = (int)y;
				m_pFont->DrawScaled2(hDest, x, nY, GetTableString(g_nActionTexts[pItem->m_nAction]), nHalf);
				m_pFont->DrawScaled2(hDest, nKeyX, nY, pItem->m_Text, nHalf);
			}
		}
		else
		{
			DDWORD nTextWidth, nTextHeight;
			m_pBoldFont->GetTextSize(pItem->m_Text, (int*)&nTextWidth, (int*)&nTextHeight);
			m_pBoldFont->DrawScaled2(hDest, nKeyX - nTextWidth / 2, (int)y, pItem->m_Text, (DDWORD)m_nWidth / 2);
		}

		pNode = pNode->m_pNext;
		y += fRowHeight;
	}
}


void KeysListBox::Draw(HSURFACE hDest)
{
	if(!hDest)
		return;

	if(!m_bClear)
	{
		if(!m_bBackground)
			SaveBackground(hDest);
		DrawBackground(hDest);
	}

	int x, y, nWidth, nHeight;
	m_pMenuMgr->ScalePos(m_nX, m_nY, &x, &y);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	if(m_bClear == true)
	{
		DRect rect;
		rect.left = x;
		rect.top = y;
		rect.right = x + nWidth;
		rect.bottom = y + nHeight;
		HDECOLOR hColor = m_pClientDE->SetupColor2(1.0f, 0.5f, 0.0f, DFALSE);
		m_pClientDE->FillRect(hDest, &rect, hColor);

		m_pMenuMgr->ScalePos(m_nX + LIST_BORDER, m_nY + LIST_BORDER, &x, &y);
		m_pMenuMgr->ScalePos(m_nWidth - 2*LIST_BORDER, m_nHeight - 2*LIST_BORDER, &nWidth, &nHeight);
		rect.left = x;
		rect.top = y;
		rect.right = x + nWidth;
		rect.bottom = y + nHeight;
		hColor = m_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
		m_pClientDE->FillRect(hDest, &rect, hColor);
	}

	DrawItems(hDest);
	Update();

	if(m_bScrollBar == true)
	{
		DrawBar(hDest);
		m_Controls[LISTBOX_UP].DrawClicked(hDest);
		m_Controls[LISTBOX_DOWN].DrawClicked(hDest);
		m_Controls[LISTBOX_THUMB].DrawNormal(hDest);
	}
}


void KeysListBox::Clear()
{
	for(LinkedList<KeyItem>::Node *pNode=m_Keys.m_pHead; pNode; pNode=pNode->m_pNext)
		delete pNode->m_pItem;
	m_Keys.Clear();
	m_nItems = 0;
}


LinkedList<KeyItem>::Node* KeysListBox::FindNode(char *pName)
{
	if(!m_Keys.m_pHead)
		return 0;

	LinkedList<KeyItem>::Node *pNode;
	for(pNode=m_Keys.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		KeyItem *pItem = pNode->m_pItem;
		if(!pItem->m_bTitle && stricmp(g_InputCommands[pItem->m_nAction], pName) == 0)
			break;
	}
	return pNode;
}


int CompareKeys(KeyItem *pItem1, KeyItem *pItem2)
{
	if(pItem1->m_bTitle != pItem2->m_bTitle)
		return 1;
	if(pItem1->m_nAction < pItem2->m_nAction)
		return -1;
	return pItem1->m_nAction > pItem2->m_nAction;
}


int CompareKeyTexts(KeyItem *pItem1, KeyItem *pItem2)
{
	if(pItem1->m_bTitle == true || pItem2->m_bTitle == true)
		return -1;
	return stricmp(GetTableString(g_nActionTexts[pItem1->m_nAction]), GetTableString(g_nActionTexts[pItem2->m_nAction]));
}


bool KeysListBox::AddKey(int nAction, char *pText)
{
	KeyItem *pItem = new KeyItem;
	pItem->SetKey(nAction, pText);

	for(LinkedList<KeyItem>::Node *pNode=m_Keys.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		if(CompareKeys(pItem, pNode->m_pItem) == 0)
		{
			delete pItem;
			return false;
		}
	}

	m_Keys.AddLast(pItem);
	m_nItems = m_Keys.m_nItems;
	return true;
}


bool KeysListBox::AddTitle(char *pText, int nGroup)
{
	KeyItem *pItem = new KeyItem;
	pItem->SetTitle(pText, nGroup);
	m_Keys.AddLast(pItem);
	m_nItems = m_Keys.m_nItems;
	return true;
}


// The new number of the items is not in m_nItems if the function removes an item. (Retail.)
bool KeysListBox::RemoveItem(char *pName)
{
	LinkedList<KeyItem>::Node *pNode = FindNode(pName);
	if(pNode)
	{
		KeyItem *pItem = pNode->m_pItem;
		if((pItem->m_bTitle == true && stricmp(pItem->m_Text, pName) == 0) ||
			(!pItem->m_bTitle && stricmp(g_InputCommands[pItem->m_nAction], pName) == 0))
		{
			m_Keys.Remove(pNode);
			return true;
		}
	}
	m_nItems = m_Keys.m_nItems;
	return false;
}


char* KeysListBox::GetText(int nItem)
{
	LinkedList<KeyItem>::Node *pNode = m_Keys.m_pHead;
	for(int i=0; pNode; i++)
	{
		if(i == nItem)
		{
			KeyItem *pItem = pNode->m_pItem;
			if(pItem->m_bTitle == true)
				return pItem->m_Text;
			return g_InputCommands[pItem->m_nAction];
		}
		pNode = pNode->m_pNext;
	}
	return 0;
}


KeyItem* KeysListBox::GetKey(int nItem)
{
	return m_Keys.GetItem(nItem);
}


char* KeysListBox::GetSelectedText()
{
	return GetText(GetSelected());
}


// Goes to the next line that is not a title.
void KeysListBox::Down()
{
	if(m_nTop + m_nRow < m_nItems-1)
	{
		int nOld = m_nRow;
		while(1)
		{
			m_nRow++;
			bool bTitle = GetKey(m_nTop + m_nRow)->m_bTitle;
			if(m_nTop + m_nRow >= m_nItems-1)
			{
				if(bTitle == true)
				{
					m_nRow = nOld;
					return;
				}
				break;
			}
			if(bTitle != true)
				break;
		}

		while(m_nRow >= m_nRows)
		{
			m_nRow--;
			if(m_nRow < 0)
				m_nRow = 0;
			m_nTop++;
			PlaceThumb();
		}
	}
}


void KeysListBox::Up()
{
	int nOldTop = m_nTop;
	int nOldRow = m_nRow;

	while(1)
	{
		m_nRow--;
		int nItem = m_nTop + m_nRow;
		if(nItem < 0)
			nItem = 0;
		bool bTitle = GetKey(nItem)->m_bTitle;
		if(m_nRow + m_nTop <= 0)
		{
			if(bTitle == true)
			{
				if(m_nTop == 0)
				{
					m_nRow = nOldRow;
					PlaceThumb();
					return;
				}
				m_nRow = nOldTop;
				m_nTop = 0;
				PlaceThumb();
				return;
			}
			break;
		}
		if(bTitle != true)
			break;
	}

	while(m_nRow < 0)
	{
		m_nRow++;
		if(m_nTop > 0)
		{
			m_nTop--;
			PlaceThumb();
		}
	}
}
