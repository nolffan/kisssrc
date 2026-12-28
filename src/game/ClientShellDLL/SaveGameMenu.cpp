// SaveGameMenu.cpp -- the menu to save a game.
//
// cshell.dll 0x2002c880 to 0x2002e610. The names are ours.

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include "SaveGameMenu.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "MenuEditBox.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "OtherParts.h"
#include "Settings.h"
#include "StringTable.h"


static char s_WeaponIcons[NUM_SAVE_WEAPONS][32] =
{
	"hud/weapons/icon_thornblade",
	"hud/weapons/icon_beastclaws",
	"hud/weapons/icon_twister",
	"hud/weapons/icon_punisher",
	"hud/weapons/icon_zerocannon",
	"hud/weapons/icon_scourge",
	"hud/weapons/icon_windblade",
	"hud/weapons/icon_magmacannon",
	"hud/weapons/icon_stargaze",
	"hud/weapons/icon_spiritlance",
	"hud/weapons/icon_galaxion",
	"hud/weapons/icon_draco"
};

static char s_ArmorIcons[NUM_SAVE_ARMOR][32] =
{
	"hud/armor/icon_gauntlets",
	"hud/armor/icon_boots",
	"hud/armor/icon_belt",
	"hud/armor/icon_torso",
	"hud/armor/icon_shoulder",
	"hud/armor/icon_mask"
};

// Water, earth, air and fire: the characters 0 to 3.
static char *s_pArmorKinds[NUM_CHARACTERS] = {"w", "e", "a", "f"};


static int			g_nEditBoxes[] = {SAVEGAMEMENU_NAME};		// 0x201286c0
static SaveGameMenu	*g_pSaveMenu;								// 0x201286c4


// 0x2002c880
static void OnName(MenuEditBox *pEditBox)
{
}


// 0x2002c890
static void OnSelect(MenuListBox *pList)
{
	g_pSaveMenu->SetName(pList->GetSelectedText());
}


SaveGameMenu::SaveGameMenu()
{
	m_nButton = 0;
	m_nItems = NUM_SAVEGAMEMENU_ITEMS;
	int i;
	for(i=0; i < NUM_SAVE_WEAPONS; i++)
	{
		m_hWeapons[i][0] = 0;
		m_hWeapons[i][1] = 0;
	}
	for(i=0; i < NUM_SAVE_ARMOR; i++)
	{
		for(int j=0; j < NUM_CHARACTERS; j++)
			m_hArmor[i][j] = 0;
		m_hArmor[i][NUM_CHARACTERS] = 0;
	}
	for(i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
	m_hPicture = 0;
	m_bInList = false;
	m_World[0] = 0;
	m_Title[0] = 0;
}


SaveGameMenu::~SaveGameMenu()
{
	SaveGameMenu::Term();
}


void SaveGameMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
	m_List.Init(pClientDE, pMenuMgr, pDisplay, 436, 136, 14, 11, true, true);
}


void SaveGameMenu::Load()
{
	int i;

	g_pSaveMenu = this;
	Term();
	Menu::Load();

	m_pItems[SAVEGAMEMENU_NAME] = new MenuEditBox;
	m_pItems[SAVEGAMEMENU_SAVE] = new MenuControl;
	m_pItems[SAVEGAMEMENU_DELETE] = new MenuControl;
	m_pItems[SAVEGAMEMENU_BACK] = new MenuControl;
	for(i=0; i < m_nItems; i++)
		m_pItems[i]->Init(g_pClientDE, m_pMenuMgr, m_pDisplay);

	MenuEditBox *pName = (MenuEditBox*)m_pItems[SAVEGAMEMENU_NAME];
	pName->LoadBox(GetTableString(279), g_pSettings->m_Group0444[13].m_Text, m_pMenuMgr, 180, EDITBOX_ALL, true);
	pName->SetCharacters("-0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ");
	pName->m_nX = 436;
	pName->m_nY = 356;
	pName->SetToolTip(GetTableString(280));
	pName->m_pfnChange = OnName;

	m_pItems[SAVEGAMEMENU_SAVE]->Load("menu/saveload_s_n.pcx", "menu/saveload_s_mo.pcx", 0);
	m_pItems[SAVEGAMEMENU_SAVE]->SetLeft(436);
	m_pItems[SAVEGAMEMENU_SAVE]->SetTop(404);
	m_pItems[SAVEGAMEMENU_SAVE]->SetToolTip(GetTableString(281));

	m_pItems[SAVEGAMEMENU_DELETE]->Load("menu/saveload_d_n.pcx", "menu/saveload_d_mo.pcx", 0);
	m_pItems[SAVEGAMEMENU_DELETE]->SetLeft(528);
	m_pItems[SAVEGAMEMENU_DELETE]->SetTop(404);
	m_pItems[SAVEGAMEMENU_DELETE]->SetToolTip(GetTableString(282));

	m_pItems[SAVEGAMEMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[SAVEGAMEMENU_BACK]->SetLeft(543);
	m_pItems[SAVEGAMEMENU_BACK]->SetTop(431);
	m_pItems[SAVEGAMEMENU_BACK]->SetToolTip(GetTableString(38));

	m_nButton = SAVEGAMEMENU_SAVE;

	for(i=0; i < NUM_SAVE_WEAPONS; i++)
	{
		char sPath[0x40];
		sprintf(sPath, "%s.pcx", s_WeaponIcons[i]);
		m_hWeapons[i][0] = g_pClientDE->CreateSurfaceFromBitmap(sPath);
		sprintf(sPath, "%s_gray.pcx", s_WeaponIcons[i]);
		m_hWeapons[i][1] = g_pClientDE->CreateSurfaceFromBitmap(sPath);
	}

	for(i=0; i < NUM_SAVE_ARMOR; i++)
	{
		char sPath[0x40];
		for(int j=0; j < NUM_CHARACTERS; j++)
		{
			sprintf(sPath, "%s_%s.pcx", s_ArmorIcons[i], s_pArmorKinds[j]);
			m_hArmor[i][j] = g_pClientDE->CreateSurfaceFromBitmap(sPath);
		}
		sprintf(sPath, "%s_gray.pcx", s_ArmorIcons[i]);
		m_hArmor[i][NUM_CHARACTERS] = g_pClientDE->CreateSurfaceFromBitmap(sPath);
	}

	m_List.Load();
	m_List.m_bFollowMouse = false;
	m_List.SetSelect(OnSelect);
	FillGames();
	ReadGame(m_List.GetSelectedText(), true);
	m_bInList = false;
}


void SaveGameMenu::Term()
{
	Menu::Term();

	int i;
	for(i=0; i < NUM_SAVEGAMEMENU_ITEMS; i++)
	{
		if(m_pItems[i])
		{
			delete m_pItems[i];
			m_pItems[i] = 0;
		}
	}

	for(i=0; i < NUM_SAVE_WEAPONS; i++)
	{
		g_pClientDE->DeleteSurface(m_hWeapons[i][0]);
		m_hWeapons[i][0] = 0;
		g_pClientDE->DeleteSurface(m_hWeapons[i][1]);
		m_hWeapons[i][1] = 0;
	}
	for(i=0; i < NUM_SAVE_ARMOR; i++)
	{
		for(int j=0; j < NUM_CHARACTERS; j++)
		{
			g_pClientDE->DeleteSurface(m_hArmor[i][j]);
			m_hArmor[i][j] = 0;
		}
		g_pClientDE->DeleteSurface(m_hArmor[i][NUM_CHARACTERS]);
		m_hArmor[i][NUM_CHARACTERS] = 0;
	}

	m_Games.Clear();
	m_List.Term();
	if(m_hPicture)
	{
		g_pClientDE->DeleteSurface(m_hPicture);
		m_hPicture = 0;
	}
}


void SaveGameMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	CheckPicture();
	for(int i=0; i < NUM_SAVEGAMEMENU_ITEMS; i++)
		m_pItems[i]->Draw(hDest);
	DrawGame(hDest);
	m_List.Draw(hDest);
}


void SaveGameMenu::Update()
{
	if(!m_bActive)
		return;

	int nOld = m_nButton;

	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i]->m_bCurrent != true)
		{
			m_pItems[i]->OnMouseMove((int)m_pCursor->m_fX, (int)m_pCursor->m_fY);
			if(m_pItems[i]->m_bHighlight == true)
			{
				m_pItems[m_nButton]->SetHighlight(false, false);
				m_nButton = i;
			}
		}
	}

	m_pItems[m_nButton]->SetHighlight(true, nOld != m_nButton);
}


bool SaveGameMenu::IsMouseOverItem()
{
	if(m_bActive)
	{
		int x = (int)m_pCursor->m_fX;
		int y = (int)m_pCursor->m_fY;

		for(int i=0; i < m_nItems; i++)
		{
			if(m_pItems[i]->IsInside(x, y) == true)
				return true;
		}
	}
	return false;
}


bool SaveGameMenu::OnEditBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
	{
		MenuEditBox *pBox = (MenuEditBox*)m_pItems[g_nEditBoxes[i]];
		if(pBox->m_bEditing == true && !pBox->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool SaveGameMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	if(OnEditBoxKey(nKey, bFirst) == true)
		return true;

	int nOld = m_List.GetSelected();
	m_List.OnKey(nKey);
	if(nOld != m_List.GetSelected())
		ReadGame(m_List.GetSelectedText(), true);

	if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
	{
		Term();
		m_pMenuMgr->SetMenu(m_pParent);
	}

	if(nKey >= 0)
	{
		for(int i=0; i < m_nItems; i++)
		{
			if(nKey == m_Keys[i])
			{
				m_nButton = i;
				nKey = VK_RETURN;
				break;
			}
		}
	}

	if(nKey == VK_TAB)
		m_bInList = m_bInList == true ? false : true;

	if(m_bInList == true)
	{
		if(nKey == VK_UP)
		{
			m_List.Up();
			ReadGameLater();
			SetName(m_List.GetSelectedText());
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_List.Down();
			ReadGameLater();
			SetName(m_List.GetSelectedText());
			return true;
		}
	}
	else
	{
		if(nKey == VK_UP)
		{
			m_pItems[m_nButton]->SetHighlight(false, false);
			m_nButton--;
			if(m_nButton < 0)
				m_nButton = NUM_SAVEGAMEMENU_ITEMS-1;
			m_pItems[m_nButton]->SetHighlight(true, true);
			ReadGameLater();
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_pItems[m_nButton]->SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= NUM_SAVEGAMEMENU_ITEMS)
				m_nButton = 0;
			m_pItems[m_nButton]->SetHighlight(true, true);
			ReadGameLater();
			return true;
		}
		else if(nKey == VK_LEFT)
		{
			m_List.Up();
			ReadGameLater();
			return true;
		}
		else if(nKey == VK_RIGHT)
		{
			m_List.Down();
			ReadGameLater();
			return true;
		}
	}

	if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
	{
		m_pItems[m_nButton]->OnClick(true);

		if(m_bInList == true && nKey == VK_RETURN && (m_nButton == SAVEGAMEMENU_NAME || m_nButton == SAVEGAMEMENU_BACK))
		{
			m_pItems[m_nButton]->SetHighlight(false, false);
			m_nButton = SAVEGAMEMENU_SAVE;
			m_pItems[m_nButton]->SetHighlight(true, true);
		}

		if(m_nButton == SAVEGAMEMENU_NAME)
		{
			for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
				((MenuEditBox*)m_pItems[g_nEditBoxes[i]])->StopEdit();
			((MenuEditBox*)m_pItems[m_nButton])->StartEdit();
		}

		if(m_nButton == SAVEGAMEMENU_BACK)
		{
			Term();
			m_pMenuMgr->SetMenu(m_pParent);
		}
		else if(m_nButton == SAVEGAMEMENU_SAVE)
			OnSave();
		else if(m_nButton == SAVEGAMEMENU_DELETE)
			OnDelete();
	}
	return true;
}


bool SaveGameMenu::OnSave()
{
	char sDrive[_MAX_DRIVE];
	char sPath[SAVEPATH_LEN];
	char sDir[_MAX_DIR];
	MenuEditBox *pEditBox = (MenuEditBox*)m_pItems[SAVEGAMEMENU_NAME];
	char *pName = pEditBox->m_Text;

	if(pName && pName[0])
	{
		if(stricmp(pName, "AutoSave") == 0)
		{
			m_pMenuMgr->ShowMessage("\nYou cannot save over\nthe AutoSave game.\n");
			return false;
		}

		// "\\" and "\" become "/".
		DDWORD i, j;
		for(i=0, j=0; i < MAX_WORLDNAME-1; i++, j++)
		{
			if(!pName[i])
				break;
			if(pName[i] == '\\')
			{
				m_Name[j] = '/';
				if(pEditBox->m_Text[i+1] == '\\')
					i++;
			}
			else
				m_Name[j] = pName[i];
		}
		if(i < MAX_WORLDNAME-1)
			m_Name[j] = 0;
		else
			m_Name[MAX_WORLDNAME-1] = 0;

		if(GetGameFolder(sPath, sizeof(sPath)) != 0)
		{
			m_pMenuMgr->ShowMessage(GetTableString(505));
			return false;
		}

		_splitpath(sPath, sDrive, sDir, NULL, NULL);
		sprintf(sPath, "%s%ssave\\%s\\%s\\gameinfo%s", sDrive, sDir, g_pSettings->m_Group0444[1].m_Text, m_Name, ".nmc");
		if(_access(sPath, 0) != -1)
		{
			m_pMenuMgr->ShowDialog(MENUDIALOG_REPLACEGAME);
			return true;
		}
		return SaveGame();
	}

	m_pMenuMgr->ShowMessage(GetTableString(537));
	return true;
}


bool SaveGameMenu::SaveGame()
{
	g_pSettings->SetText(SETTINGS_GAME, 13, m_Name);

	SaveFolder folder(g_pSettings->m_Group0444[1].m_Text);
	SendSaveGame(g_pSettings->m_Group0444[1].m_Text, g_pSettings->m_Group0444[13].m_Text, 1);
	return true;
}


void SaveGameMenu::OnDelete()
{
	int nGame = m_Games.m_nItems - m_List.GetSelected() - 1;
	m_pGame = m_Games.Get(nGame);
	if(m_pGame)
	{
		if(stricmp(m_pGame->m_Name, "AutoSave") == 0)
			m_pMenuMgr->ShowMessage(GetTableString(530));
		else
			m_pMenuMgr->ShowDialog(MENUDIALOG_DELETEGAME);
	}
}


void SaveGameMenu::DeleteGame()
{
	SaveFolder folder(g_pSettings->m_Group0444[1].m_Text);

	if(folder.DeleteGame(g_pSettings->m_Group0444[1].m_Text, m_pGame->m_Name) != 0)
		m_pMenuMgr->ShowMessage(GetTableString(531));
	else
	{
		m_pMenuMgr->ShowMessage(GetTableString(532));
		FillGames();
		ReadGame(m_List.GetSelectedText(), true);
	}
}


// The picture, the name of the level, the score, the health and the inventory of the game.
void SaveGameMenu::DrawGame(HSURFACE hDest)
{
	char sText[32];
	int x, y, nWidth, nHeight;
	int nTextWidth, nTextHeight;
	MenuFont *pFont = &m_pMenuMgr->m_Font;
	MenuFont *pBoldFont = &m_pMenuMgr->m_BoldFont;

	m_pMenuMgr->ScalePos(189, 137, &x, &y);
	m_pMenuMgr->ScalePos(242, 182, &nWidth, &nHeight);
	m_pMenuMgr->DrawFrame(hDest, 189, 137, 242, 182);

	if(m_hPicture)
	{
		DRect rcDest;
		rcDest.left = x + 1;
		rcDest.top = y + 1;
		rcDest.right = x + nWidth - 1;
		rcDest.bottom = y + nHeight - 1;
		g_pClientDE->ScaleSurfaceToSurface(hDest, m_hPicture, &rcDest, NULL);
	}
	else
	{
		DDWORD nNoneWidth, nNoneHeight;
		pFont->GetTextSize(GetTableString(283), (int*)&nNoneWidth, (int*)&nNoneHeight);
		int nNoneX = (242 - nNoneWidth) / 2 + 189;
		int nNoneY = (182 - nNoneHeight) / 2 + 137;
		pFont->DrawScaled(hDest, nNoneX, nNoneY, GetTableString(283));
	}

	DrawInventory(hDest);

	pBoldFont->GetTextSize(m_Title, &nTextWidth, &nTextHeight);
	pBoldFont->DrawAlignedScaled(hDest, (242 - nTextWidth) / 2 + 188, 322, m_Title, 0);

	pBoldFont->DrawScaled(hDest, 312, 348, GetTableString(223));
	m_pMenuMgr->DrawFrame(hDest, 312, 364, 116, 16);
	sprintf(sText, "%d", m_nScore);
	pFont->DrawScaled(hDest, 313, 365, sText);

	pBoldFont->DrawScaled(hDest, 188, 348, GetTableString(224));
	m_pMenuMgr->DrawFrame(hDest, 188, 364, 116, 16);
	sprintf(sText, "%.0f", m_fHealth);
	pFont->DrawScaled(hDest, 189, 365, sText);
}


void SaveGameMenu::DrawWeapon(HSURFACE hDest, int x, int y, int nWidth, int nHeight, HSURFACE *pPictures, int nItem)
{
	DRect rcDest;
	int nX, nY, nScaledWidth, nScaledHeight;

	m_pMenuMgr->ScalePos(x, y, &nX, &nY);
	m_pMenuMgr->ScalePos(nWidth, nHeight, &nScaledWidth, &nScaledHeight);
	rcDest.left = nX;
	rcDest.top = nY;
	rcDest.right = nX + nScaledWidth;
	rcDest.bottom = nY + nScaledHeight;

	if(!nItem)
		g_pClientDE->ScaleSurfaceToSurface(hDest, pPictures[1], &rcDest, NULL);
	else
		g_pClientDE->ScaleSurfaceToSurface(hDest, pPictures[0], &rcDest, NULL);
}


void SaveGameMenu::DrawArmor(HSURFACE hDest, int x, int y, int nWidth, int nHeight, HSURFACE *pPictures, int nItem)
{
	DRect rcDest;
	int nX, nY, nScaledWidth, nScaledHeight;

	m_pMenuMgr->ScalePos(x, y, &nX, &nY);
	m_pMenuMgr->ScalePos(nWidth, nHeight, &nScaledWidth, &nScaledHeight);
	rcDest.left = nX;
	rcDest.top = nY;
	rcDest.right = nX + nScaledWidth;
	rcDest.bottom = nY + nScaledHeight;

	int nCharacter = m_nCharacter;
	if(!nItem)
		g_pClientDE->ScaleSurfaceToSurface(hDest, pPictures[NUM_CHARACTERS], &rcDest, NULL);
	else
		g_pClientDE->ScaleSurfaceToSurface(hDest, pPictures[nCharacter], &rcDest, NULL);
}


void SaveGameMenu::DrawInventory(HSURFACE hDest)
{
	for(int i=0; i < NUM_SAVE_ARMOR; i++)
	{
		int nItem = m_bArmor[i] == true ? 44 : 0;
		int x = i*32 + 209;
		// The torso and the shoulder change places.
		if(i == 3)
			x += 32;
		else if(i == 4)
			x -= 32;
		DrawArmor(hDest, x, 396, 33, 33, m_hArmor[i], nItem);
	}

	// The first weapon and the last weapon are different for each character.
	int nWeapon = 0;
	if(m_nCharacter == 1)
		nWeapon = 1;
	else if(m_nCharacter == 2)
		nWeapon = 2;
	else if(m_nCharacter == 3)
		nWeapon = 3;
	DrawWeapon(hDest, 209, 436, 33, 33, m_hWeapons[nWeapon], m_nWeapons[0]);
	DrawWeapon(hDest, 242, 436, 33, 33, m_hWeapons[5], m_nWeapons[1]);
	DrawWeapon(hDest, 274, 436, 33, 33, m_hWeapons[4], m_nWeapons[2]);
	DrawWeapon(hDest, 306, 436, 33, 33, m_hWeapons[7], m_nWeapons[3]);
	DrawWeapon(hDest, 338, 436, 33, 33, m_hWeapons[6], m_nWeapons[4]);

	nWeapon = 8;
	if(m_nCharacter == 1)
		nWeapon = 9;
	else if(m_nCharacter == 2)
		nWeapon = 10;
	else if(m_nCharacter == 3)
		nWeapon = 11;
	DrawWeapon(hDest, 370, 436, 33, 33, m_hWeapons[nWeapon], m_nWeapons[5]);
}


void SaveGameMenu::Start()
{
	if(m_bActive)
	{
		m_nButton = SAVEGAMEMENU_SAVE;
		for(int i=0; i < m_nItems; i++)
			m_pItems[i]->Reset();
	}
}


void SaveGameMenu::ReadGame(char *pName, bool bPicture)
{
	SaveFile file;

	if(file.Load(pName, g_pSettings->m_Group0444[1].m_Text, 0, 4))
	{
		strncpy(m_World, file.m_Info.m_LastWorld, MAX_WORLDNAME-1);
		m_World[MAX_WORLDNAME-1] = 0;

		SaveWorldList *pWorlds = &file.m_Worlds;
		if(pWorlds)
		{
			SaveWorld *pWorld = pWorlds->Find(m_World);
			if(pWorld)
			{
				PlayerStats *pStats;
				if(stricmp(pName, "AutoSave") == 0)
					pStats = &pWorld->m_Stats1;
				else
					pStats = &pWorld->m_Stats0;

				m_nCharacter = pStats->GetCharacter();
				m_nScore = pStats->m_nEndScore;
				m_nArmor = pStats->m_nPlayerArmor;
				m_fHealth = pStats->m_fHealth;
				if(!g_pClientShell->GetWorldName(m_World, m_Title, MAX_WORLDNAME))
				{
					strncpy(m_Title, m_World, MAX_WORLDNAME-1);
					m_Title[MAX_WORLDNAME-1] = 0;
				}

				memset(m_nWeapons, 0, sizeof(m_nWeapons));
				for(SaveItem *pItem=pStats->m_Items.m_pFirst; pItem; pItem=pItem->m_pNext)
				{
					int nID = pItem->m_nID;
					if(nID == 3 || nID == 4 || nID == 5 || nID == 6)
						m_nWeapons[0] = nID;
					else if(nID == 7)
						m_nWeapons[1] = nID;
					else if(nID == 9)
						m_nWeapons[2] = nID;
					else if(nID == 8)
						m_nWeapons[3] = nID;
					else if(nID == 10)
						m_nWeapons[4] = nID;
					else if(nID == 14 || nID == 13 || nID == 12 || nID == 11)
						m_nWeapons[5] = nID;
				}

				for(int i=0; i < NUM_SAVE_ARMOR; i++)
				{
					if((pStats->m_nPlayerArmor >> 26) & (1 << i))
						m_bArmor[i] = true;
					else
						m_bArmor[i] = false;
				}

				if(bPicture == true)
				{
					if(m_hPicture)
					{
						g_pClientDE->DeleteSurface(m_hPicture);
						m_hPicture = 0;
					}
					char sPath[0x80];
					sprintf(sPath, "save\\%s\\%s\\%s.pcx", g_pSettings->m_Group0444[1].m_Text, pName, pName);
					m_hPicture = g_pClientDE->CreateSurfaceFromBitmap(sPath);
					if(!m_hPicture)
						m_hPicture = LoadLevelPicture(m_World);
					if(m_hPicture)
					{
						HDECOLOR hColor = g_pClientDE->SetupColor2(1.0f, 0.0f, 1.0f, DTRUE);
						g_pClientDE->OptimizeSurface(m_hPicture, hColor);
					}
				}
			}
		}
	}
}


// Retail does not free the list of the files.
bool SaveGameMenu::IsGame(char *pName)
{
	bool bGame = false;
	SaveFile file;
	char sFolder[SAVEPATH_LEN];
	char sExt[_MAX_EXT];

	sprintf(sFolder, "save\\%s\\%s", g_pSettings->m_Group0444[1].m_Text, pName);
#ifdef KISSSRC_MODERN
	FileEntry *pFiles = g_pClientDE->GetFileList(sFolder);
	for(FileEntry *pFile=pFiles; pFile; pFile=pFile->m_pNext)
#else
	for(FileEntry *pFile=g_pClientDE->GetFileList(sFolder); pFile; pFile=pFile->m_pNext)
#endif
	{
		if(pFile->m_Type == TYPE_FILE)
		{
			_splitpath(pFile->m_pFullFilename, NULL, NULL, NULL, sExt);
			if(stricmp(sExt, ".nmc") == 0)
				bGame = file.Load(pName, g_pSettings->m_Group0444[1].m_Text, 0, 4);
		}
	}
#ifdef KISSSRC_MODERN
	if(pFiles)
		g_pClientDE->FreeFileList(pFiles);
#endif
	return bGame;
}


// Retail does not free the list of the files.
void SaveGameMenu::FillGames()
{
	char sFolder[SAVEPATH_LEN];

	m_List.m_nRow = 0;
	m_List.m_nTop = 0;
	m_List.m_nHighlight = 0;
	m_Games.Clear();

	sprintf(sFolder, "save\\%s", g_pSettings->m_Group0444[1].m_Text);
	FileEntry *pFiles = g_pClientDE->GetFileList(sFolder);
	if(pFiles)
	{
		for(FileEntry *pFile=pFiles; pFile; pFile=pFile->m_pNext)
		{
			if(pFile->m_Type == TYPE_DIRECTORY && stricmp(pFile->m_pBaseFilename, "__LastSave") != 0)
			{
				if(IsGame(pFile->m_pBaseFilename) == true)
					m_Games.Add(0, pFile->m_pBaseFilename);
			}
		}
	}
#ifdef KISSSRC_MODERN
	if(pFiles)
		g_pClientDE->FreeFileList(pFiles);
#endif
	FillList();
}


void SaveGameMenu::FillList()
{
	char sName[_MAX_FNAME];

	m_List.Clear();
	for(SaveFolderNode *pNode=m_Games.m_pFirst; pNode; pNode=pNode->m_pNext)
	{
		_splitpath(pNode->m_Name, NULL, NULL, sName, NULL);
		m_List.AddItem(sName, LISTITEM_NONE, false, true);
	}
}


// 0x2002e340
static bool CopyOneFile(char *pFrom, char *pTo)
{
	char buffer[1024];

	FILE *pIn = fopen(pFrom, "rb");
	if(!pIn)
		return false;
	FILE *pOut = fopen(pTo, "wb");
	if(!pOut)
	{
		fclose(pIn);
		return false;
	}

	DDWORD nRead;
	while((nRead = fread(buffer, 1, sizeof(buffer), pIn)) != 0)
	{
		if(fwrite(buffer, 1, nRead, pOut) != nRead)
			break;
		if(feof(pIn) || nRead != sizeof(buffer))
		{
			fclose(pIn);
			fclose(pOut);
			return true;
		}
	}
	fclose(pIn);
	fclose(pOut);
	return false;
}


void SaveGameMenu::OnDialog(int nDialog, int nAnswer)
{
	switch(nDialog)
	{
		case MENUDIALOG_REPLACEGAME:
			if(nAnswer == 2)
				SaveGame();
			break;

		case MENUDIALOG_DELETEGAME:
			if(nAnswer == 2)
				DeleteGame();
			break;
	}
}


void SaveGameMenu::SetName(char *pName)
{
	((MenuEditBox*)m_pItems[SAVEGAMEMENU_NAME])->SetText(pName);
}


// The server saved the game.
void SaveGameMenu::OnMessage(int nMessage)
{
	if(nMessage == 0)
	{
		SaveFolder folder(g_pSettings->m_Group0444[1].m_Text);
		char sFolder[0x400];
		char sName[_MAX_FNAME];
		char sPath[0x400];

		folder.GetFolder(g_pSettings->m_Group0444[13].m_Text, sFolder, sizeof(sFolder)-1);
		_splitpath(g_pSettings->m_Group0444[13].m_Text, NULL, NULL, sName, NULL);
		_snprintf(sPath, sizeof(sPath)-1, "%s\\%s.pcx", sFolder, sName);
		CopyOneFile("savescreen.pcx", sPath);
		FillGames();
		ReadGame(m_List.GetSelectedText(), true);
	}
}


void SaveGameMenu::ReadGameLater()
{
	m_fReadTime = g_pClientDE->GetTime();
	m_bReadPicture = true;
	ReadGame(m_List.GetSelectedText(), false);
}


void SaveGameMenu::CheckPicture()
{
	if(m_bReadPicture == true && g_pClientDE->GetTime() - m_fReadTime > 0.2f)
	{
		ReadGame(m_List.GetSelectedText(), true);
		m_bReadPicture = false;
	}
}
