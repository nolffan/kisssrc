// MenuListBox.cpp -- a list of texts with a scroll bar.
//
// cshell.dll 0x2001d9f0 to 0x2001f700. The names are ours.

#include <windows.h>
#include "MenuListBox.h"
#include "MenuCursor.h"
#include "MenuMgr.h"

#define LIST_BORDER				2
#define KEY_REPEAT_START		0.25f
#define KEY_REPEAT				0.075f


MenuListBox::MenuListBox()
{
	m_nTop = 0;
	m_nRow = 0;
	m_nHighlight = 0;
	m_bBackground = false;
	m_bClear = true;
	m_hBackground = 0;
	m_bDragging = false;
	m_bKeyDown = false;
	for(int i=0; i < NUM_LIST_PICTURES; i++)
		m_hPictures[i] = 0;
	m_bColumns = false;
	m_bFollowMouse = false;
	m_pfnSelect = 0;
}


MenuListBox::~MenuListBox()
{
	Term();
}


void MenuListBox::FindSize()
{
	m_nWidth = m_pFont->m_Data.m_nMaxWidth * m_nColumns + LIST_BORDER*2;
	m_nHeight = (m_pFont->m_Data.m_nHeight + 1) * m_nRows + LIST_BORDER*2;
}


bool MenuListBox::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, int x, int y, int nRows, int nColumns, bool bClear, bool bScrollBar)
{
	if(!pClientDE || !pMenuMgr || !pDisplay)
		return false;

	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pCursor = pMenuMgr->m_pCursor;
	m_pFont = &pMenuMgr->m_Font;
	m_pBoldFont = &pMenuMgr->m_BoldFont;
	m_nFontHeight = m_pFont->m_Data.m_nHeight;
	m_nFontWidth = m_pFont->m_Data.m_nMaxWidth;
	m_nBoldHeight = m_pBoldFont->m_Data.m_nHeight;
	m_nBoldWidth = m_pBoldFont->m_Data.m_nMaxWidth;
	m_nX = x;
	m_nY = y;
	m_nRows = nRows;
	m_nColumns = nColumns;
	m_bClear = bClear;
	m_bScrollBar = bScrollBar;
	m_bDragging = false;
	m_bKeyDown = false;
	FindSize();
	m_nTop = 0;
	m_nRow = 0;
	m_nHighlight = 0;
	m_bBackground = false;

	for(int i=0; i < NUM_LISTBOX_CONTROLS; i++)
		m_Controls[i].Init(pClientDE, pMenuMgr, pDisplay);
	return true;
}


bool MenuListBox::Load()
{
	int x = m_nX + m_nWidth;
	int y = m_nY;
	int nBottom = m_nHeight + m_nY;

	m_Controls[LISTBOX_UP].Load("menu/listbox_up_n.pcx", 0, "menu/listbox_up_mo.pcx");
	m_Controls[LISTBOX_UP].m_nX = x;
	m_Controls[LISTBOX_UP].m_nY = y;
	m_Controls[LISTBOX_DOWN].Load("menu/listbox_down_n.pcx", 0, "menu/listbox_down_mo.pcx");
	m_nDownHeight = m_Controls[LISTBOX_DOWN].m_nHeight;
	m_nUpHeight = m_Controls[LISTBOX_UP].m_nHeight;
	m_Controls[LISTBOX_DOWN].m_nX = x;
	m_Controls[LISTBOX_DOWN].m_nY = nBottom - m_Controls[LISTBOX_DOWN].m_nHeight;
	m_Controls[LISTBOX_THUMB].Load("menu/listbox_scrollbutton.pcx", 0, 0);
	m_Controls[LISTBOX_THUMB].m_nX = x;
	m_Controls[LISTBOX_THUMB].m_nY = m_Controls[LISTBOX_UP].m_nHeight + y + 1;

	HDECOLOR hTransparent = g_pClientDE->SetupColor2(1.0f, 0.0f, 1.0f, DTRUE);
	m_hPictures[LISTITEM_FOLDER] = m_pClientDE->CreateSurfaceFromBitmap("menu/listbox_folder.pcx");
	if(m_hPictures[LISTITEM_FOLDER])
		g_pClientDE->OptimizeSurface(m_hPictures[LISTITEM_FOLDER], hTransparent);
	m_hPictures[LISTITEM_BACK] = m_pClientDE->CreateSurfaceFromBitmap("menu/listbox_back.pcx");
	if(m_hPictures[LISTITEM_BACK])
		g_pClientDE->OptimizeSurface(m_hPictures[LISTITEM_BACK], hTransparent);
	m_hBar = m_pClientDE->CreateSurfaceFromBitmap("menu/listbox_scrollbar.pcx");
	if(m_hBar)
		g_pClientDE->OptimizeSurface(m_hBar, hTransparent);

	if(m_hBar)
	{
		m_pClientDE->GetSurfaceDims(m_hBar, &m_nBarWidth, (DDWORD*)&m_nTileHeight);
		m_nBarX = m_nX + m_nWidth;
		m_nBarY = m_nUpHeight + m_nY;
		m_nBarHeight = m_nHeight - m_nUpHeight - m_nDownHeight;
		m_bBackground = false;
		m_bDragging = false;
		return true;
	}
	return false;
}


bool MenuListBox::SaveBackground(HSURFACE hDest)
{
	if(!hDest)
		return false;

	int x, y, nWidth, nHeight;
	m_pMenuMgr->ScalePos(m_nX, m_nY, &x, &y);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	DRect rect;
	rect.left = x;
	rect.top = y;
	rect.right = x + nWidth;
	rect.bottom = y + nHeight;

	if(m_hBackground)
		m_pClientDE->DeleteSurface(m_hBackground);
	m_hBackground = m_pClientDE->CreateSurface(nWidth, nHeight);
	if(m_hBackground)
	{
		HDECOLOR hTransparent = g_pClientDE->SetupColor2(1.0f, 0.0f, 1.0f, DTRUE);
		g_pClientDE->OptimizeSurface(m_hBackground, hTransparent);
		m_pClientDE->DrawSurfaceToSurface(m_hBackground, hDest, &rect, 0, 0);
	}
	m_bBackground = true;
	return true;
}


void MenuListBox::Term()
{
	for(int i=0; i < NUM_LISTBOX_CONTROLS; i++)
		m_Controls[i].Term();

	if(m_hBackground)
	{
		m_pClientDE->DeleteSurface(m_hBackground);
		m_hBackground = 0;
	}
	m_nTop = 0;
	m_bBackground = false;
	Clear();
}


bool MenuListBox::DrawBackground(HSURFACE hDest)
{
	if(!m_hBackground)
		return false;

	int x, y;
	m_pMenuMgr->ScalePos(m_nX, m_nY, &x, &y);
	m_pClientDE->DrawSurfaceToSurface(hDest, m_hBackground, 0, x, y);
	return true;
}


int MenuListBox::GetRowAtMouse()
{
	DDWORD nLeft, nTop, nWidth, nHeight;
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
	nWidth -= (int)(m_pMenuMgr->GetScaleX() * 4.0f);
	if(x > nWidth + nLeft)
		return -1;
	return nRow;
}


void MenuListBox::Update()
{
	int nOld = m_nHighlight;
	int nNew = -1;

	for(int i=0; i < NUM_LISTBOX_CONTROLS; i++)
	{
		if(m_Controls[i].m_bCurrent != true)
		{
			m_Controls[i].OnMouseMove((int)m_pCursor->m_fX, (int)m_pCursor->m_fY);
			if(m_Controls[i].m_bHighlight == true)
			{
				if(m_bScrollBar == true || (i != LISTBOX_UP && i != LISTBOX_THUMB && i != LISTBOX_DOWN))
				{
					m_Controls[m_nHighlight].SetHighlight(false, false);
					nNew = i;
				}
			}
		}
	}

	if(nNew != -1)
	{
		m_nHighlight = nNew;
		m_Controls[nNew].SetHighlight(true, nOld != nNew);
	}
}


int MenuListBox::GetControlAtMouse()
{
	int x = (int)m_pCursor->m_fX;
	int y = (int)m_pCursor->m_fY;

	for(int i=0; i < NUM_LISTBOX_CONTROLS; i++)
	{
		if(m_Controls[i].IsInside(x, y))
			return i;
	}
	return -1;
}


int MenuListBox::DrawPicture(HSURFACE hDest, DDWORD x, DDWORD y, float fScaleX, float fScaleY, int nType)
{
	DDWORD nWidth, nHeight;
	DRect rect;

	m_pClientDE->GetSurfaceDims(m_hPictures[nType], &nWidth, &nHeight);
	rect.top = (int)(y * fScaleY);
	rect.left = (int)(x * fScaleX);
	rect.bottom = (int)(nHeight * fScaleY) + rect.top;
	rect.right = (int)(nWidth * fScaleX) + rect.left;
	HDECOLOR hTransparent = m_pClientDE->SetupColor2(1.0f, 0.0f, 1.0f, DTRUE);
	m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hPictures[nType], &rect, 0, hTransparent);
	return (int)(nWidth * 1.5);
}


void MenuListBox::DrawItems(HSURFACE hDest)
{
	LinkedList<ListItem>::Node *pNode = m_Items.m_pHead;
	int i;

	for(i=0; i < m_nTop; i++)
		pNode = pNode->m_pNext;

	if(!m_pMenuMgr->IsDialogOpen() && m_bFollowMouse == true)
	{
		int nRow = GetRowAtMouse();
		if(nRow >= 0)
			m_nRow = nRow;
	}

	float fScaleX = m_pMenuMgr->GetScaleX();
	float fScaleY = m_pMenuMgr->GetScaleY();
	int nRowHeight = m_pFont->m_Data.m_nHeight + 1;
	float fRowHeight = (float)nRowHeight;
	DDWORD x = m_nX + LIST_BORDER;
	float y = (float)(DDWORD)(m_nY + LIST_BORDER);

	for(i=0; pNode && i < m_nRows; i++)
	{
		ListItem *pItem = pNode->m_pItem;
		int nPicture = 0;

		if(pItem->m_nType < NUM_LIST_PICTURES)
			nPicture = DrawPicture(hDest, x, (int)y, fScaleX, fScaleY, pItem->m_nType);

		if(m_nRow == i)
		{
			DRect rect;
			int nFontHeight = m_pFont->m_Data.m_nHeight;
			rect.top = (int)(y * fScaleY);
			rect.bottom = (int)(nFontHeight * fScaleY) + rect.top;
			rect.left = (int)(x * fScaleX);
			rect.right = (int)((DDWORD)m_nWidth * fScaleX) - (int)(fScaleX * 4.0f) + rect.left;
			HDECOLOR hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 1.0f, DFALSE);
			g_pClientDE->FillRect(hDest, &rect, hColor);

			int nY;
			if(m_bColumns == true)
			{
				nY = (int)y;
				m_pBoldFont->DrawScaled2(hDest, x + nPicture, nY, pItem->m_Text, m_nWidth1 - nPicture);
				if(m_nWidth2 > 0)
					m_pBoldFont->DrawScaled2(hDest, x + nPicture + m_nWidth1, nY, pItem->m_Text2, m_nWidth2);
				if(m_nWidth3 > 0)
					m_pBoldFont->DrawScaled2(hDest, x + nPicture + m_nWidth2 + m_nWidth1, nY, pItem->m_Text3, m_nWidth3);
			}
			else
			{
				nY = (int)y;
				m_pBoldFont->DrawScaled(hDest, x + nPicture, nY, pItem->m_Text);
			}

			if(pItem->m_nType < NUM_LIST_PICTURES)
				DrawPicture(hDest, x, nY, fScaleX, fScaleY, pItem->m_nType);
		}
		else if(m_bColumns == true)
		{
			int nY = (int)y;
			m_pBoldFont->DrawScaled2(hDest, x, nY, pItem->m_Text, m_nWidth1);
			if(m_nWidth2 > 0)
				m_pBoldFont->DrawScaled2(hDest, x + m_nWidth1, nY, pItem->m_Text2, m_nWidth2);
			if(m_nWidth3 > 0)
				m_pBoldFont->DrawScaled2(hDest, x + m_nWidth2 + m_nWidth1, nY, pItem->m_Text3, m_nWidth3);
		}
		else
		{
			m_pFont->DrawScaled(hDest, x + nPicture, (int)y, pItem->m_Text);
		}

		pNode = pNode->m_pNext;
		y += fRowHeight;
	}
}


void MenuListBox::DrawBarEnd(HSURFACE hDest, int x, int y, int nWidth, int nHeight, DDWORD nBarHeight)
{
	DRect dest, src;

	dest.left = x;
	dest.right = x + nWidth;
	dest.top = y;
	dest.bottom = (int)(m_pMenuMgr->GetScaleY() * nBarHeight) + y;

	src.left = 0;
	src.right = m_nBarWidth;
	src.top = 0;
	src.bottom = nBarHeight;

	m_pClientDE->ScaleSurfaceToSurface(hDest, m_hBar, &dest, &src);
}


void MenuListBox::DrawBar(HSURFACE hDest)
{
	int x, y, nWidth, nHeight;

	m_pMenuMgr->ScalePos(m_nBarX, m_nBarY, &x, &y);
	m_pMenuMgr->ScalePos(m_nBarWidth, m_nTileHeight, &nWidth, &nHeight);

	int nBarHeight = m_nBarHeight;
	DRect rect;
	rect.left = x;
	rect.right = x + nWidth;
	while(nBarHeight > m_nTileHeight)
	{
		rect.top = y;
		rect.bottom = y + nHeight;
		m_pClientDE->ScaleSurfaceToSurface(hDest, m_hBar, &rect, 0);
		y += (int)(m_pMenuMgr->GetScaleY() * (DDWORD)m_nTileHeight);
		nBarHeight -= m_nTileHeight;
	}
	DrawBarEnd(hDest, x, y, nWidth, nHeight, nBarHeight);
}


void MenuListBox::Draw(HSURFACE hDest)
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
	float fBorderX = m_pMenuMgr->GetScaleX() * 2.0f;
	float fBorderY = m_pMenuMgr->GetScaleY() * 2.0f;

	if(m_bClear == true)
	{
		DRect rect;
		rect.left = x;
		rect.top = y;
		rect.right = x + nWidth;
		rect.bottom = y + nHeight;
		HDECOLOR hColor = m_pClientDE->SetupColor2(1.0f, 0.5f, 0.0f, DFALSE);
		m_pClientDE->FillRect(hDest, &rect, hColor);

		rect.left += (int)fBorderX;
		rect.right -= (int)fBorderX;
		rect.top += (int)fBorderY;
		rect.bottom -= (int)fBorderY;
		hColor = m_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
		m_pClientDE->FillRect(hDest, &rect, hColor);
	}

	DrawItems(hDest);

	if(!m_pMenuMgr->IsDialogOpen() && m_bFollowMouse == true)
		Update();

	if(m_bScrollBar == true)
	{
		DrawBar(hDest);
		m_Controls[LISTBOX_UP].DrawClicked(hDest);
		m_Controls[LISTBOX_DOWN].DrawClicked(hDest);
		m_Controls[LISTBOX_THUMB].DrawNormal(hDest);
	}
}


void MenuListBox::Clear()
{
	for(LinkedList<ListItem>::Node *pNode=m_Items.m_pHead; pNode; pNode=pNode->m_pNext)
		delete pNode->m_pItem;
	m_Items.Clear();
	m_nItems = 0;
}


LinkedList<ListItem>::Node* MenuListBox::FindNode(char *pText)
{
	if(!m_Items.m_pHead)
		return 0;

	LinkedList<ListItem>::Node *pNode = m_Items.m_pHead;
	while(pNode)
	{
		if(stricmp(pNode->m_pItem->m_Text, pText) == 0)
			break;
		pNode = pNode->m_pNext;
	}
	return pNode;
}


int CompareItems(ListItem *pItem1, ListItem *pItem2)
{
	if(pItem1->m_nType < pItem2->m_nType)
		return -1;
	if(pItem1->m_nType > pItem2->m_nType)
		return 1;
	return stricmp(pItem1->m_Text, pItem2->m_Text);
}


bool MenuListBox::AddItem(char *pText, int nType, bool bSorted, bool bSameText)
{
	if(!bSameText && FindNode(pText))
		return false;

	ListItem *pItem = new ListItem;
	strncpy(pItem->m_Text, pText, MAX_LIST_TEXT-1);
	pItem->m_Text[MAX_LIST_TEXT-1] = 0;
	pItem->m_nType = nType;

	if(bSorted)
		m_Items.AddSorted(pItem, CompareItems);
	else
		m_Items.Add(pItem);
	m_nItems = m_Items.m_nItems;
	return true;
}


bool MenuListBox::AddItem(char *pText, char *pText2, char *pText3, int nType, bool bSorted, bool bSameText)
{
	if(!bSameText && FindNode(pText))
		return false;

	ListItem *pItem = new ListItem;
	strncpy(pItem->m_Text, pText, MAX_LIST_TEXT-1);
	pItem->m_Text[MAX_LIST_TEXT-1] = 0;
	if(pText2)
	{
		strncpy(pItem->m_Text2, pText2, MAX_LIST_TEXT-1);
		pItem->m_Text2[MAX_LIST_TEXT-1] = 0;
	}
	else
		pItem->m_Text2[0] = 0;
	if(pText3)
	{
		strncpy(pItem->m_Text3, pText3, MAX_LIST_TEXT-1);
		pItem->m_Text3[MAX_LIST_TEXT-1] = 0;
	}
	else
		pItem->m_Text3[0] = 0;
	pItem->m_nType = nType;

	if(bSorted)
		m_Items.AddSorted(pItem, CompareItems);
	else
		m_Items.Add(pItem);
	m_nItems = m_Items.m_nItems;
	return true;
}


// The number of items is not correct after this function removes an item, and
// the memory of the item stays in use. (Retail.)
bool MenuListBox::RemoveItem(char *pText)
{
	LinkedList<ListItem>::Node *pNode = FindNode(pText);
	if(pNode && stricmp(pNode->m_pItem->m_Text, pText) == 0)
	{
		m_Items.Remove(pNode);
		return true;
	}
	m_nItems = m_Items.m_nItems;
	return false;
}


void MenuListBox::PlaceThumb()
{
	if(m_bScrollBar)
	{
		int nPlaces = m_nItems - m_nRows + 1;
		DDWORD nRange = m_nBarHeight - m_Controls[LISTBOX_THUMB].m_nHeight;
		m_Controls[LISTBOX_THUMB].m_nY = (int)((float)nRange / nPlaces * m_nTop + (DDWORD)m_nBarY);
	}
}


void MenuListBox::ReadThumb()
{
	int nPlaces = m_nItems - m_nRows + 1;
	DDWORD nY = m_Controls[LISTBOX_THUMB].m_nY;

	if(nPlaces > 0 && nY >= (DDWORD)m_nBarY)
		m_nTop = (int)((nY - m_nBarY) / ((float)(m_nBarHeight - m_Controls[LISTBOX_THUMB].m_nHeight) / nPlaces));
	else
		m_nTop = 0;

	if(m_nRow < m_nTop)
		m_nRow = 0;
	else if(m_nItems > m_nRows-1)
	{
		if(m_nRow > m_nRows-1)
			m_nRow = m_nRows-1;
	}
	else if(m_nRow > m_nItems-1)
		m_nRow = m_nItems-1;
}


void MenuListBox::PageUp()
{
	for(int i=0; i < m_nRows; i++)
		Up();
}


void MenuListBox::PageDown()
{
	for(int i=0; i < m_nRows; i++)
		Down();
}


bool MenuListBox::OnBarClick()
{
	DDWORD nLeft, nTop, nWidth, nHeight;

	if(!m_bScrollBar)
		return false;

	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;
	m_pMenuMgr->ScalePos(m_nBarX, m_nBarY, (int*)&nLeft, (int*)&nTop);
	m_pMenuMgr->ScalePos(m_nBarWidth, m_nBarHeight, (int*)&nWidth, (int*)&nHeight);
	if(x < nLeft || x >= nWidth + nLeft || y < nTop || y >= nHeight + nTop)
		return false;

	float fScale = m_pMenuMgr->GetScaleY();
	DDWORD nThumb = (DDWORD)(m_Controls[LISTBOX_THUMB].m_nY * fScale);
	if(y < nThumb)
	{
		PageUp();
		return true;
	}
	if(y > (DDWORD)(m_Controls[LISTBOX_THUMB].m_nHeight * fScale) + nThumb)
	{
		PageDown();
		return true;
	}
	return false;
}


void MenuListBox::DragThumb()
{
	DDWORD nLeft, nTop, nWidth, nHeight;

	if(!m_bScrollBar)
		return;

	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;
	m_pMenuMgr->ScalePos(m_nBarX, m_nBarY, (int*)&nLeft, (int*)&nTop);
	m_pMenuMgr->ScalePos(m_nBarWidth, m_nBarHeight, (int*)&nWidth, (int*)&nHeight);
	if((x < nLeft || x >= nWidth + nLeft) && !m_bDragging)
		return;
	if((y < nTop || y >= nHeight + nTop) && !m_bDragging)
		return;

	float fScale = m_pMenuMgr->GetScaleY();
	DDWORD nHalf = (DDWORD)(m_Controls[LISTBOX_THUMB].m_nHeight * fScale) / 2;
	if(y + nHalf > nHeight + nTop - 1)
		y = nHeight - nHalf + nTop - 1;
	else if(y < nHalf + nTop)
		y = nHalf + nTop;

	m_Controls[LISTBOX_THUMB].m_nY = (int)(m_pMenuMgr->GetInvScaleY() * (y - nHalf));
	m_bDragging = true;
	ReadThumb();
}


bool MenuListBox::OnControl(int nControl)
{
	if(nControl != LISTBOX_UP && nControl != LISTBOX_DOWN)
		return OnBarClick();

	m_Controls[nControl].OnClick(true);
	if(nControl == LISTBOX_UP)
	{
		Up();
		return true;
	}
	if(nControl == LISTBOX_DOWN)
	{
		Down();
		return true;
	}
	return false;
}


bool MenuListBox::OnKey(int nKey)
{
	if(nKey == VK_LBUTTON)
	{
		if(!OnControl(GetControlAtMouse()))
		{
			if(!m_pMenuMgr->IsDialogOpen() && !m_bFollowMouse)
			{
				int nRow = GetRowAtMouse();
				if(nRow >= 0)
				{
					m_nRow = nRow;
					if(m_pfnSelect)
						m_pfnSelect(this);
				}
			}
		}
	}
	else if(nKey == KEY_MOUSE_FIRST+3)
	{
		int nControl = GetControlAtMouse();
		if(nControl != LISTBOX_THUMB && m_bDragging != true)
		{
			float fTime = m_pClientDE->GetTime();
			if(!m_bKeyDown)
			{
				m_bRepeat = false;
				m_fKeyTime = fTime;
				m_bKeyDown = true;
				return true;
			}
			if(!m_bRepeat && fTime - m_fKeyTime >= KEY_REPEAT_START)
			{
				OnControl(nControl);
				m_bRepeat = true;
				m_fRepeatTime = fTime;
				m_bKeyDown = true;
				return true;
			}
			if(m_bRepeat == true && fTime - m_fRepeatTime >= KEY_REPEAT)
			{
				OnControl(nControl);
				m_fRepeatTime = fTime;
				m_bKeyDown = true;
				return true;
			}
		}
		else
			DragThumb();

		m_bKeyDown = true;
		return true;
	}

	m_bDragging = false;
	m_bKeyDown = false;
	if(nKey == VK_NEXT)
	{
		PageDown();
		return true;
	}
	if(nKey == VK_PRIOR)
	{
		PageUp();
		return true;
	}
	return true;
}


char* MenuListBox::GetText(int nItem)
{
	LinkedList<ListItem>::Node *pNode = m_Items.m_pHead;
	for(int i=0; pNode; i++)
	{
		if(i == nItem)
			return pNode->m_pItem->m_Text;
		pNode = pNode->m_pNext;
	}
	return 0;
}


int MenuListBox::GetType(int nItem)
{
	LinkedList<ListItem>::Node *pNode = m_Items.m_pHead;
	for(int i=0; pNode; i++)
	{
		if(i == nItem)
			return pNode->m_pItem->m_nType;
		pNode = pNode->m_pNext;
	}
	return LISTITEM_NONE;
}


char* MenuListBox::GetSelectedText()
{
	return GetText(m_nTop + m_nRow);
}


void MenuListBox::Down()
{
	if(m_nTop + m_nRow < m_nItems-1)
	{
		m_nRow++;
		if(m_nRow >= m_nRows)
		{
			m_nRow = m_nRows-1;
			if(m_nRow < 0)
				m_nRow = 0;
			m_nTop++;
			PlaceThumb();
		}
	}
}


void MenuListBox::Up()
{
	m_nRow--;
	if(m_nRow < 0)
	{
		m_nRow = 0;
		if(m_nTop > 0)
		{
			m_nTop--;
			PlaceThumb();
		}
	}
}


ListItem* MenuListBox::GetItem(int nItem)
{
	LinkedList<ListItem>::Node *pNode = m_Items.m_pHead;
	for(int i=0; pNode; i++)
	{
		if(i == nItem)
			return pNode->m_pItem;
		pNode = pNode->m_pNext;
	}
	return 0;
}


int MenuListBox::Find(int nColumn, char *pText)
{
	if(pText)
	{
		int i = 0;
		for(LinkedList<ListItem>::Node *pNode=m_Items.m_pHead; pNode; pNode=pNode->m_pNext, i++)
		{
			ListItem *pItem = pNode->m_pItem;
			if(nColumn == 0)
			{
				if(stricmp(pItem->m_Text, pText) == 0)
					return i;
			}
			else if(nColumn == 1)
			{
				if(stricmp(pItem->m_Text2, pText) == 0)
					return i;
			}
			else if(nColumn == 2)
			{
				if(stricmp(pItem->m_Text3, pText) == 0)
					return i;
			}
		}
	}
	return 0;
}
