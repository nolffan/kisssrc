// UserMapsMenu.cpp -- the menu to play the maps of other people.
//
// cshell.dll 0x20031310 to 0x20031fc0. The names are ours.

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "UserMapsMenu.h"
#include "ClientShell.h"
#include "LevelStats.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "Settings.h"
#include "StringTable.h"


UserMapsMenu::UserMapsMenu()
{
	m_nButton = 0;
	m_nItems = NUM_USERMAPSMENU_ITEMS;
}


UserMapsMenu::~UserMapsMenu()
{
	UserMapsMenu::Term();
}


void UserMapsMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pCursor = pMenuMgr->m_pCursor;

	for(int i=0; i < NUM_USERMAPSMENU_ITEMS; i++)
		m_Items[i].Init(pClientDE, pMenuMgr, pDisplay);
	m_List.Init(pClientDE, pMenuMgr, pDisplay, 188, 154, 16, 28, true, true);
}


void UserMapsMenu::SetFolder(char *pFolder)
{
	Term();
	Menu::Load();

	m_Items[USERMAPSMENU_BACK].Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_Items[USERMAPSMENU_BACK].SetLeft(543);
	m_Items[USERMAPSMENU_BACK].SetTop(431);
	m_Items[USERMAPSMENU_BACK].SetToolTip(GetTableString(38));

	m_nButton = 0;
	if(_snprintf(m_FirstFolder, sizeof(m_FirstFolder), "%s", pFolder) < 0)
		m_FirstFolder[sizeof(m_FirstFolder)-1] = 0;

	m_List.Load();
	m_List.m_bFollowMouse = true;
	ReadFolder(pFolder);
}


void UserMapsMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_USERMAPSMENU_ITEMS; i++)
		m_Items[i].Term();
	DeleteMaps();
	m_List.Term();
}


void UserMapsMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	m_List.Draw(hDest);
	for(int i=0; i < NUM_USERMAPSMENU_ITEMS; i++)
		m_Items[i].Draw(hDest);
}


void UserMapsMenu::Update()
{
	if(!m_bActive)
		return;

	int nOld = m_nButton;

	for(int i=0; i < m_nItems; i++)
	{
		if(m_Items[i].m_bCurrent != true)
		{
			m_Items[i].OnMouseMove((int)m_pCursor->m_fX, (int)m_pCursor->m_fY);
			if(m_Items[i].m_bHighlight == true)
			{
				m_Items[m_nButton].SetHighlight(false, false);
				m_nButton = i;
			}
		}
	}

	m_Items[m_nButton].SetHighlight(true, nOld != m_nButton);
}


bool UserMapsMenu::IsMouseOverItem()
{
	if(m_bActive)
	{
		int x = (int)m_pCursor->m_fX;
		int y = (int)m_pCursor->m_fY;

		for(int i=0; i < m_nItems; i++)
		{
			if(m_Items[i].IsInside(x, y) == true)
				return true;
		}
	}
	return false;
}


void UserMapsMenu::Start()
{
	if(m_bActive)
	{
		m_nButton = 0;
		for(int i=0; i < NUM_USERMAPSMENU_ITEMS; i++)
			m_Items[i].Reset();
	}
}


void UserMapsMenu::FillList()
{
	char sText[512];

	m_List.Clear();
	for(LinkedList<MapEntry>::Node *pNode=m_Maps.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		MapEntry *pMap = pNode->m_pItem;
		if(_snprintf(sText, sizeof(sText), "%s", pMap->m_Name) < 0)
			sText[sizeof(sText)-1] = 0;
		m_List.AddItem(sText, pMap->m_nType, true, false);
	}
}


// 0x200317b0
static int CompareMaps(MapEntry *pMap1, MapEntry *pMap2)
{
	char sName2[MAX_MAP_PATH];
	char sName1[MAX_MAP_PATH];

	if(pMap1->m_nType < pMap2->m_nType)
		return -1;
	if(pMap1->m_nType > pMap2->m_nType)
		return 1;

	sprintf(sName1, "%s%s", pMap1->m_Name, pMap1->m_Ext);
	sprintf(sName2, "%s%s", pMap2->m_Name, pMap2->m_Ext);
	return stricmp(sName1, sName2);
}


// The player can see the folders of the game ("Realm") if a setting permits it.
bool UserMapsMenu::ReadFolder(char *pFolder)
{
	char sDrive[4];
	char sExt[256];
	char sDir[256];
	FileEntry *pFiles;

	m_List.m_nRow = 0;
	m_List.m_nTop = 0;
	m_List.m_nHighlight = 0;
	m_Maps.Clear();

	if(pFolder && (strstr(pFolder, "Realm") || strstr(pFolder, "REALM") || strstr(pFolder, "realm")))
	{
		if(!(int)g_pSettings->m_Group0444[16].GetFloat())
			pFiles = 0;
		else
			pFiles = m_pClientDE->GetFileList(pFolder);
	}
	else
		pFiles = m_pClientDE->GetFileList(pFolder);

	if(pFiles)
	{
		for(FileEntry *pFile=pFiles; pFile; pFile=pFile->m_pNext)
		{
			bool bFolder = false;
			if(pFile->m_Type == TYPE_DIRECTORY)
			{
				bFolder = true;
				if(!(int)g_pSettings->m_Group0444[16].GetFloat() && strstr(pFile->m_pFullFilename, "Realm"))
					continue;
			}
			else
			{
				_splitpath(pFile->m_pFullFilename, NULL, NULL, NULL, sExt);
				if(stricmp(sExt, ".DAT") != 0)
					continue;
			}

			MapEntry *pMap = new MapEntry;
			_splitpath(pFile->m_pFullFilename, NULL, NULL, pMap->m_Name, pMap->m_Ext);
			if(bFolder == true)
				pMap->m_nType = LISTITEM_FOLDER;
			else
				pMap->m_nType = LISTITEM_NONE;
			m_Maps.AddSorted(pMap, CompareMaps);
		}
	}
	g_pClientDE->FreeFileList(pFiles);

	_splitpath(pFolder, sDrive, sDir, NULL, NULL);
	if(_snprintf(m_Folder, sizeof(m_Folder), "%s%s", sDrive, sDir) < 0)
	{
		m_Folder[sizeof(m_Folder)-1] = 0;
		return false;
	}

	if(stricmp("worlds\\", m_Folder) != 0)
	{
		MapEntry *pMap = new MapEntry;
		sprintf(pMap->m_Name, GetTableString(310));
		memset(pMap->m_Ext, 0, sizeof(pMap->m_Ext));
		pMap->m_nType = LISTITEM_BACK;
		m_Maps.AddSorted(pMap, CompareMaps);
	}
	FillList();
	return true;
}


void UserMapsMenu::DeleteMaps()
{
	for(LinkedList<MapEntry>::Node *pNode=m_Maps.m_pHead; pNode; pNode=pNode->m_pNext)
		delete pNode->m_pItem;
	m_Maps.Clear();
}


MapEntry* UserMapsMenu::GetMap(int nMap)
{
	return m_Maps.GetItem(nMap);
}


bool UserMapsMenu::StartMap()
{
	char sWorld[260];
	char *pMap = m_List.GetSelectedText();

	if(!pMap)
		return false;

	sprintf(sWorld, "%s%s", m_Folder, pMap);
	g_LevelStats.m_nRealm = g_pClientShell->GetWorldRealm(sWorld);
	g_LevelStats.m_nDifficulty = (int)g_pSettings->m_Group0444[15].GetFloat();
	g_LevelStats.m_nCharacter = (int)g_pSettings->m_Group1110[5].GetFloat();
	return g_pClientShell->StartGame(sWorld, 0, 1, 0, 0, 1) == true ? true : false;
}


int UserMapsMenu::OpenSelected()
{
	char sFolder[MAX_MAP_PATH];
	MapEntry *pMap = GetMap(m_List.GetSelected());
	int i;

	if(pMap->m_nType == LISTITEM_FOLDER)
	{
		if(_snprintf(sFolder, sizeof(sFolder), "%s%s%s\\", m_Folder, pMap->m_Name, pMap->m_Ext) < 0)
			return MAPRESULT_FOLDER;
		ReadFolder(sFolder);
		return MAPRESULT_FOLDER;
	}

	if(pMap->m_nType == LISTITEM_BACK)
	{
		strcpy(sFolder, m_Folder);
		for(i=strlen(sFolder)-2; i > 0; i--)
		{
			if(sFolder[i] == '\\' || sFolder[i] == '/')
			{
				sFolder[i+1] = 0;
				break;
			}
		}
		ReadFolder(sFolder);
		return MAPRESULT_FOLDER;
	}

	m_pMenuMgr->ShowDialog(MENUDIALOG_STARTING);
	m_pCursor->SetPicture(1);
	for(i=0; i < m_pDisplay->m_nBuffers; i++)
		g_pClientShell->Draw();
	return StartMap() == true ? MAPRESULT_STARTED : MAPRESULT_ERROR;
}


bool UserMapsMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		m_List.OnKey(nKey);

		if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
		{
			g_pSettings->SetText(SETTINGS_FILE, 0, m_Folder);
			m_pMenuMgr->SetMenu(m_pParent);
			Term();
		}

		if(nKey == VK_UP)
		{
			m_List.Up();
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_List.Down();
			return true;
		}
		else if(nKey == VK_LBUTTON)
		{
			if(IsMouseOverItem() && m_nButton == USERMAPSMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
		else if(nKey == VK_RETURN || (nKey == KEY_MOUSE_FIRST && m_List.GetRowAtMouse() >= 0))
		{
			m_Items[m_nButton].OnClick(true);
			int nResult = OpenSelected();
			if(nResult == MAPRESULT_STARTED)
				g_pSettings->SetText(SETTINGS_FILE, 0, m_Folder);
			else if(nResult == MAPRESULT_ERROR)
			{
				m_pCursor->SetPicture(0);
				m_pMenuMgr->ShowMessage(GetTableString(539));
			}
		}
	}
	return true;
}
