// IntermissionMenu.cpp -- the screen between two levels.
//
// cshell.dll 0x20036a90 to 0x2003a510. The names are ours.

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "SaveFile.h"
#include "IntermissionMenu.h"
#include "ClientShell.h"
#include "ConVar.h"
#include "DisplayMgr.h"
#include "MenuButton.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "MouseCamera.h"
#include "MusicMgr.h"
#include "ObjectCreate.h"
#include "OtherParts.h"
#include "RenderList.h"
#include "SceneLight.h"
#include "Settings.h"
#include "StatsPage.h"
#include "StrCopy.h"
#include "StringTable.h"

// What the map has for a stage.
struct StageText
{
	char	*m_pPicture;				// no function uses these three
	char	*m_pHighlightPicture;
	char	*m_pCurrentPicture;
	char	*m_pLocked;					// +0x0c: the texts of the button
	char	*m_pPlay;					// +0x10
	char	*m_pReplay;					// +0x14
	char	*m_pNightmare;				// +0x18: no function uses it
};

static StageText	s_WaterTexts[NUM_STAGES] =	// 0x2010c1c8
{
	{
		"interface/worldmap/r1m1_n",
		"interface/worldmap/r1m1_mo",
		"interface/worldmap/r1m1_mo",
		"You must complete your current realm to play the Back Streets stage.",
		"Play the Bad Streets stage.",
		"Replay the Back Streets stage.",
		0
	},
	{
		"interface/worldmap/r1m2_n",
		"interface/worldmap/r1m2_mo",
		"interface/worldmap/r1m2_mo",
		"You must complete the Back Streets to play the City Square stage.",
		"Play the City Square stage.",
		"Replay the City Square stage.",
		0
	},
	{
		"interface/worldmap/r1m3_n",
		"interface/worldmap/r1m3_mo",
		"interface/worldmap/r1m3_mo",
		"You must complete the the City Square to play the Cathedral stage.",
		"Play the Cathedral stage.",
		"Replay the Cathedral stage.",
		0
	},
	{
		"interface/worldmap/r1m4_n",
		"interface/worldmap/r1m4_mo",
		"interface/worldmap/r1m4_mo",
		"You must complete the Cathedral to play the FreakShow stage.",
		"Play the Freak Show stage.",
		"Replay the Freak Show stage.",
		0
	}
};

static StageText	s_EarthTexts[NUM_STAGES] =	// 0x2010c238
{
	{
		"interface/worldmap/r2m1_n",
		"interface/worldmap/r2m1_mo",
		"interface/worldmap/r2m1_mo",
		"You must complete your current realm to play the Back Streets stage.",
		"Play the Back Streets stage.",
		"Replay the Back Streets stage.",
		0
	},
	{
		"interface/worldmap/r2m2_n",
		"interface/worldmap/r2m2_mo",
		"interface/worldmap/r2m2_mo",
		"You must complete the Back Streets to play the City Square stage.",
		"Play the City Square stage.",
		"Replay the City Square stage.",
		0
	},
	{
		"interface/worldmap/r2m3_n",
		"interface/worldmap/r2m3_mo",
		"interface/worldmap/r2m3_mo",
		"You must complete the the City Square to play the Cathedral stage.",
		"Play the Cathedral stage.",
		"Replay the Cathedral stage.",
		0
	},
	{
		"interface/worldmap/r2m4_n",
		"interface/worldmap/r2m4_mo",
		"interface/worldmap/r2m4_mo",
		"You must complete the Cathedral to play the FreakShow stage.",
		"Play the Freak Show stage.",
		"Replay the Freak Show stage.",
		0
	}
};

static StageText	s_AirTexts[NUM_STAGES] =	// 0x2010c2a8
{
	{
		"interface/worldmap/r3m1_n",
		"interface/worldmap/r3m1_mo",
		"interface/worldmap/r3m1_mo",
		"You must complete your current realm to play the Waste Wharf stage.",
		"Play the Back Streets stage.",
		"Replay the Back Streets stage.",
		0
	},
	{
		"interface/worldmap/r3m2_n",
		"interface/worldmap/r3m2_mo",
		"interface/worldmap/r3m2_mo",
		"You must complete the Back Streets to play the City Square stage.",
		"Play the City Square stage.",
		"Replay the City Square stage.",
		0
	},
	{
		"interface/worldmap/r3m3_n",
		"interface/worldmap/r3m3_mo",
		"interface/worldmap/r3m3_mo",
		"You must complete the the City Square to play the Cathedral stage.",
		"Play the Cathedral stage.",
		"Replay the Cathedral stage.",
		0
	},
	{
		"interface/worldmap/r3m4_n",
		"interface/worldmap/r3m4_mo",
		"interface/worldmap/r3m4_mo",
		"You must complete the Cathedral to play the FreakShow stage.",
		"Play the Freak Show stage.",
		"Replay the Freak Show stage.",
		0
	}
};

static StageText	s_FireTexts[NUM_STAGES] =	// 0x2010c318
{
	{
		"interface/worldmap/r4m1_n",
		"interface/worldmap/r4m1_mo",
		"interface/worldmap/r4m1_mo",
		"You must complete your current realm to play the Back Streets stage.",
		"Play the Back Streets stage.",
		"Replay the Back Streets stage.",
		0
	},
	{
		"interface/worldmap/r4m2_n",
		"interface/worldmap/r4m2_mo",
		"interface/worldmap/r4m2_mo",
		"You must complete the Back Streets to play the City Square stage.",
		"Play the City Square stage.",
		"Replay the City Square stage.",
		0
	},
	{
		"interface/worldmap/r4m3_n",
		"interface/worldmap/r4m3_mo",
		"interface/worldmap/r4m3_mo",
		"You must complete the the City Square to play the Cathedral stage.",
		"Play the Cathedral stage.",
		"Replay the Cathedral stage.",
		0
	},
	{
		"interface/worldmap/r4m4_n",
		"interface/worldmap/r4m4_mo",
		"interface/worldmap/r4m4_mo",
		"You must complete the Cathedral to play the FreakShow stage.",
		"Play the Freak Show stage.",
		"Replay the Freak Show stage.",
		0
	}
};

static StageText	s_NightmareTexts[NUM_STAGES] =	// 0x2010c388
{
	{
		"interface/worldmap/r5m1_n",
		"interface/worldmap/r5m1_mo",
		"interface/worldmap/r5m1_mo",
		"You must complete your current realm to play the Back Streets stage.",
		"Play the Back Streets stage.",
		"Replay the Back Streets stage.",
		"You must complete the Nightmare Realm before you can replay a Nightmare stage."
	},
	{
		"interface/worldmap/r5m2_n",
		"interface/worldmap/r5m2_mo",
		"interface/worldmap/r5m2_mo",
		"You must complete the Back Streets to play the City Square stage.",
		"Play the City Square stage.",
		"Replay the City Square stage.",
		"You must complete the Nightmare Realm before you can replay a Nightmare stage."
	},
	{
		"interface/worldmap/r5m3_n",
		"interface/worldmap/r5m3_mo",
		"interface/worldmap/r5m3_mo",
		"You must complete the the City Square to play the Cathedral stage.",
		"Play the Cathedral stage.",
		"Replay the Cathedral stage.",
		"You must complete the Nightmare Realm before you can replay a Nightmare stage."
	},
	{
		"interface/worldmap/r5m4_n",
		"interface/worldmap/r5m4_mo",
		"interface/worldmap/r5m4_mo",
		"You must complete the Cathedral to play the FreakShow stage.",
		"Play the Freak Show stage.",
		"Replay the Freak Show stage.",
		"You must complete the Nightmare Realm before you can replay a Nightmare stage."
	}
};

static StageText	*s_pStageTexts[NUM_REALMS] =	// 0x2010c3f8
{
	s_WaterTexts,
	s_EarthTexts,
	s_AirTexts,
	s_FireTexts,
	s_NightmareTexts
};

// The items that are option lists.
static int	s_nLists[] =	// 0x2010c40c
{
	INTERMISSION_DIFFICULTY
};

static DVector	s_vViewPos(0.0f, 0.0f, 0.0f);	// 0x201286e0

#define VIEW_ARMOR		0xffc00000	// the part of the flags that is the armor
#define NUM_OBJECTS		29
#define STAGE_NAME_WIDTH	112


// Values for a test. No function calls it. 0x20036aa0
void SetTestStats()
{
	CopyPath(g_LevelStats.m_LastWorld, "worlds/dev/nelno/ballbuster");
	CopyPath(g_LevelStats.m_NextWorld, "worlds/dev/nelno/hordetest");
	CopyPath(g_LevelStats.m_StartPoint, "");
	g_LevelStats.m_nCharacter = 0;
	g_LevelStats.m_nRealm = 0;
	g_LevelStats.m_nDifficulty = 0;
	g_LevelStats.m_nStartScore = 0;
	g_LevelStats.m_nEndScore = 10000;
	g_LevelStats.m_nMaxKills = 125;
	g_LevelStats.m_nPlayerKills = 88;
	g_LevelStats.m_nMaxSecrets = 3;
	g_LevelStats.m_nFoundSecrets = 2;
	g_LevelStats.m_nMaxItems = 50;
	g_LevelStats.m_nFoundItems = 22;
	g_LevelStats.m_nShotsFired = 800;
	g_LevelStats.m_nShotsHit = 200;
	g_LevelStats.m_nDeaths = 3;
	g_LevelStats.m_fDistance = 10000.0f;
	g_LevelStats.m_fStartTime = 156.0f;
	g_LevelStats.m_fEndTime = 43.2f;
}


// 0x20036c70
static void OnDifficulty(MenuOptionList *pList)
{
	g_pSettings->SetFloat(SETTINGS_GAME, 15, (float)pList->m_nValue);
}


IntermissionMenu::IntermissionMenu()
{
	int i;

	m_nButton = 0;
	m_nItems = NUM_INTERMISSION_ITEMS;
	for(i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
	for(i=0; i < NUM_REALMS; i++)
	{
		m_hCharacters[i] = 0;
		m_hRealms[i] = 0;
		m_hRealmGlows[i] = 0;
	}
	m_pView = 0;
	m_pCamera = 0;
	m_pLights = 0;
	m_pObjects = 0;
	m_nRedraws = 0;
	m_hQuestion = 0;
	m_hLoading = 0;
	m_bStartGame = false;
	m_pStatsPage = 0;
	m_bFogOff = false;
}


IntermissionMenu::~IntermissionMenu()
{
	IntermissionMenu::Term();
}


void IntermissionMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
	m_CharacterMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
}


void IntermissionMenu::LoadPictures()
{
	m_hCharacters[0] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_star.pcx");
	m_hCharacters[1] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_beast.pcx");
	m_hCharacters[2] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_celes.pcx");
	m_hCharacters[3] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_demon.pcx");
	m_hCharacters[4] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_child.pcx");
	m_hRealms[0] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_water.pcx");
	m_hRealms[1] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_earth.pcx");
	m_hRealms[2] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_air.pcx");
	m_hRealms[3] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_fire.pcx");
	m_hRealms[4] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_nmare.pcx");

	HDECOLOR hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DTRUE);
	m_hRealmGlows[0] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_water_glow.pcx");
	if(m_hRealmGlows[0])
		g_pClientDE->OptimizeSurface(m_hRealmGlows[0], hColor);
	m_hRealmGlows[1] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_earth_glow.pcx");
	if(m_hRealmGlows[1])
		g_pClientDE->OptimizeSurface(m_hRealmGlows[1], hColor);
	m_hRealmGlows[2] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_air_glow.pcx");
	if(m_hRealmGlows[2])
#ifdef KISSSRC_MODERN
		g_pClientDE->OptimizeSurface(m_hRealmGlows[2], hColor);
#else
		g_pClientDE->OptimizeSurface(m_hRealmGlows[3], hColor);	// The wrong picture. (Retail.)
#endif
	m_hRealmGlows[3] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_fire_glow.pcx");
	if(m_hRealmGlows[3])
		g_pClientDE->OptimizeSurface(m_hRealmGlows[3], hColor);
	m_hRealmGlows[4] = g_pClientDE->CreateSurfaceFromBitmap("interface/worldmap/int_nmare_glow.pcx");
	if(m_hRealmGlows[4])
		g_pClientDE->OptimizeSurface(m_hRealmGlows[4], hColor);
}


void IntermissionMenu::FreePictures()
{
	for(int i=0; i < NUM_REALMS; i++)
	{
		if(m_hCharacters[i])
		{
			g_pClientDE->DeleteSurface(m_hCharacters[i]);
			m_hCharacters[i] = 0;
		}
		if(m_hRealms[i])
		{
			g_pClientDE->DeleteSurface(m_hRealms[i]);
			m_hRealms[i] = 0;
		}
		if(m_hRealmGlows[i])
		{
			g_pClientDE->DeleteSurface(m_hRealmGlows[i]);
			m_hRealmGlows[i] = 0;
		}
	}
}


void IntermissionMenu::Load()
{
	int i;

	Term();
	Menu::Load();
	ReadStages();
	m_pCursor->SetX(0.0f);
	m_pCursor->SetY(0.0f);
	m_pMenuMgr->HideCursor();

	m_pItems[INTERMISSION_STAGE+0] = new MenuButton;
	m_pItems[INTERMISSION_STAGE+1] = new MenuButton;
	m_pItems[INTERMISSION_STAGE+2] = new MenuButton;
	m_pItems[INTERMISSION_STAGE+3] = new MenuButton;
	m_pItems[INTERMISSION_START] = new MenuControl;
	m_pItems[INTERMISSION_LEFT] = new MenuControl;
	m_pItems[INTERMISSION_RIGHT] = new MenuControl;
	m_pItems[INTERMISSION_DIFFICULTY] = new MenuOptionList;

	for(i=0; i < NUM_INTERMISSION_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	PlaceStages(m_nRealm);

	m_pItems[INTERMISSION_START]->Load("menu/multi_st_n.pcx", "menu/multi_st_mo.pcx", 0);
	m_pItems[INTERMISSION_START]->SetLeft(456);
	m_pItems[INTERMISSION_START]->SetTop(409);
	m_pItems[INTERMISSION_START]->SetToolTip(GetTableString(369));
	m_pItems[INTERMISSION_START]->SetHighlightSound("sounds/menu/mouseover2.wav");

	m_pItems[INTERMISSION_LEFT]->Load("interface/worldmap/int_btnleft_n.pcx", "interface/worldmap/int_btnleft_mo.pcx", 0);
	m_pItems[INTERMISSION_LEFT]->SetLeft(162);
	m_pItems[INTERMISSION_LEFT]->SetTop(48);
	m_pItems[INTERMISSION_LEFT]->SetToolTip(GetTableString(370));
	m_pItems[INTERMISSION_LEFT]->SetHighlightSound("sounds/menu/mouseover2.wav");

	m_pItems[INTERMISSION_RIGHT]->Load("interface/worldmap/int_btnright_n.pcx", "interface/worldmap/int_btnright_mo.pcx", 0);
	m_pItems[INTERMISSION_RIGHT]->SetLeft(348);
	m_pItems[INTERMISSION_RIGHT]->SetTop(48);
	m_pItems[INTERMISSION_RIGHT]->SetToolTip(GetTableString(371));
	m_pItems[INTERMISSION_RIGHT]->SetHighlightSound("sounds/menu/mouseover2.wav");

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[INTERMISSION_DIFFICULTY];
		pItem->LoadList(GetTableString(372), "menu/optscroll_left", "menu/optscroll_right", 188, 18);
		pItem->AddOption(GetTableString(373));
		pItem->AddOption(GetTableString(374));
		pItem->AddOption(GetTableString(375));
		pItem->AddOption(GetTableString(376));
		pItem->AddOption(GetTableString(377));
		pItem->SetValue((int)g_pSettings->m_Group0444[15].GetFloat());
		pItem->m_nX = 398;
		pItem->m_nY = 302;
		pItem->SetToolTip(GetTableString(378));
		pItem->SetCallback(OnDifficulty);
	}

	LoadPictures();
	m_nButton = INTERMISSION_START;
	CreateScene(g_LevelStats.m_nCharacter, 108.0f, g_LevelStats.m_nArmor, 16, 24, 296, 392);
	m_pObjects = new RenderList(NUM_OBJECTS);

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename("models/effects/qmark.abc");
	create.SetSkinName("");
	create.SetEnvMapName("textures/metal1.dtx");
	*create.m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE | FLAG_ENVIRONMENTMAP;
	*create.m_pFlags2 = 0x40;
	m_hQuestion = CreateObject(&create);

	m_pStatsPage = new StatsPage;
	m_pStatsPage->Load(this);

	g_pMusicMgr->LoadSong("tallyscreen", 1);
	g_pMusicMgr->Play("tallyscreen");
	g_pMusicMgr->SetVolume(1);
	g_pMusicMgr->SetBoundary(0);

	m_fFog = GetVarFloat("FogEnable");
	m_fFarZ = GetVarFloat("FarZ");
	g_pCommonLT->RunConsoleString("FogEnable 0");
	g_pCommonLT->RunConsoleString("FarZ 10000");
	m_bFogOff = true;
}


void IntermissionMenu::Term()
{
	Menu::Term();

	if(m_pCamera)
	{
		delete m_pCamera;
		m_pCamera = 0;
	}
	FreeView();
	FreeLights();
	if(m_pObjects)
	{
		delete m_pObjects;
		m_pObjects = 0;
	}
	if(m_hQuestion)
	{
		g_pClientDE->DeleteObject(m_hQuestion);
		m_hQuestion = 0;
	}
	if(m_hLoading)
	{
		g_pClientDE->DeleteSurface(m_hLoading);
		m_hLoading = 0;
	}
	m_bStartGame = false;
	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i])
		{
			m_pItems[i]->Term();
			delete m_pItems[i];
			m_pItems[i] = 0;
		}
	}
	FreePictures();
	m_Table.Clear();
	if(m_pStatsPage)
	{
		delete m_pStatsPage;
		m_pStatsPage = 0;
	}
	Menu *pMenu = &m_CharacterMenu;
	pMenu->Term();

	if(m_bFogOff == true)
	{
		char sCommand[0x40];

		_snprintf(sCommand, sizeof(sCommand)-1, "FogEnable %.2f", m_fFog);
		g_pCommonLT->RunConsoleString(sCommand);
		_snprintf(sCommand, sizeof(sCommand)-1, "FarZ %.2f", m_fFarZ);
		g_pCommonLT->RunConsoleString(sCommand);
		m_bFogOff = false;
	}
}


char* IntermissionMenu::GetStageName(Stage *pStage)
{
	if(pStage->m_nRealm == 0)
		return g_pQuestNames->GetName(pStage->m_nStage);
	else if(pStage->m_nRealm == 1)
		return g_pQuestNames->GetName(pStage->m_nStage + m_Table.m_Realms[0].m_nItems);
	else if(pStage->m_nRealm == 2)
		return g_pQuestNames->GetName(pStage->m_nStage + m_Table.m_Realms[1].m_nItems + m_Table.m_Realms[0].m_nItems);
	else if(pStage->m_nRealm == 3)
		return g_pQuestNames->GetName(pStage->m_nStage + m_Table.m_Realms[2].m_nItems + m_Table.m_Realms[1].m_nItems + m_Table.m_Realms[0].m_nItems);
	else
		return g_pQuestNames->GetName(pStage->m_nStage + m_Table.m_Realms[3].m_nItems + m_Table.m_Realms[2].m_nItems + m_Table.m_Realms[1].m_nItems + m_Table.m_Realms[0].m_nItems);
}


void IntermissionMenu::DrawStageName(HSURFACE hDest, DDWORD x, DDWORD y, int nRealm, int nStage, bool bHighlight)
{
	Stage *pStage = m_Table.m_Realms[nRealm].Find(nStage);
	if(!pStage)
		return;
	if(!pStage->m_bDone)
	{
		if(nStage != m_nOpenStage || nRealm != m_nOpenRealm)
			return;
	}

	char *pName = GetStageName(pStage);
	MenuFont *pFont;
	if(!bHighlight)
		pFont = &m_pMenuMgr->m_Font;
	else
		pFont = &m_pMenuMgr->m_HighlightFont;
	if(!pFont)
		return;

	DDWORD nWidth, nHeight;
	pFont->GetTextSize(pName, (int*)&nWidth, (int*)&nHeight);
	if(nWidth > STAGE_NAME_WIDTH)
	{
		// Two lines.
		y += 1 - nHeight / 2;
		int i = strlen(pName) - 1;
		while(i > 0)
		{
			if(pName[i] == ' ')
				break;
			i--;
		}
		if(i > 0)
		{
			char sLine[64];
			char *pSecond = &pName[i+1];

			strncpy(sLine, pName, i);
			sLine[i] = 0;
			pFont->GetTextSize(sLine, (int*)&nWidth, (int*)&nHeight);
			pFont->DrawScaled(hDest, (STAGE_NAME_WIDTH - nWidth) / 2 + x, y, sLine);
			pFont->GetTextSize(pSecond, (int*)&nWidth, (int*)&nHeight);
			pFont->DrawScaled(hDest, (STAGE_NAME_WIDTH - nWidth) / 2 + x, y + nHeight + 2, pSecond);
		}
		else
			pFont->DrawScaled(hDest, x, y, pName);
	}
	else
		pFont->DrawScaled(hDest, (STAGE_NAME_WIDTH - nWidth) / 2 + x, y, pName);
}


void IntermissionMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	if(m_pStatsPage->m_bOpen == true)
	{
		m_pStatsPage->Draw(hDest);
		return;
	}
	if(m_CharacterMenu.m_bLoaded == true)
	{
		Menu *pMenu = &m_CharacterMenu;
		pMenu->Draw(hDest);
		return;
	}

	MenuFont *pFont = m_pMenuMgr->GetBoldFont();
	if(m_hLoading)
	{
		m_pCursor->m_bHidden = true;

		DRect rect;
		rect.top = 0;
		rect.left = 0;
		rect.right = m_pDisplay->m_nWidth;
		rect.bottom = m_pDisplay->m_nHeight;
		g_pClientDE->ScaleSurfaceToSurface(hDest, m_hLoading, &rect, 0);
		pFont->DrawRight(hDest, 624, 16, GetTableString(380));
	}

	if(m_bStartGame == true)
	{
		StartGame();
		return;
	}
	if(m_pDisplay->m_bClear == true)
		m_nRedraws = m_pDisplay->m_nBuffers;
}


void IntermissionMenu::ClearArea(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
{
	int nLeft, nScaledWidth, nTop, nScaledHeight;

	m_pMenuMgr->ScalePos(x, y, &nLeft, &nTop);
	m_pMenuMgr->ScalePos(nWidth, nHeight, &nScaledWidth, &nScaledHeight);

	DRect rect;
	rect.top = nTop;
	rect.bottom = nTop + nScaledHeight;
	rect.left = nLeft;
	rect.right = nLeft + nScaledWidth;
	HDECOLOR hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
	g_pClientDE->FillRect(hDest, &rect, hColor);
}


void IntermissionMenu::Update()
{
	if(!m_bActive)
		return;

	if(m_pStatsPage->m_bOpen == true)
	{
		m_pStatsPage->Update();
		return;
	}
	if(m_CharacterMenu.m_bLoaded == true)
	{
		Menu *pMenu = &m_CharacterMenu;
		pMenu->Update();
		return;
	}
	if(m_pCamera->m_bRotate == true || m_pCamera->m_bZoom == true)
		return;

	int nOld = m_nButton;

	for(int i=0; i < m_nItems; i++)
	{
		if(!m_pItems[i]->m_bCurrent && !m_pItems[i]->m_bDisabled)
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


bool IntermissionMenu::IsMouseOverItem()
{
	if(m_bActive)
	{
		int x = (int)m_pCursor->m_fX;
		int y = (int)m_pCursor->m_fY;

		for(int i=0; i < m_nItems; i++)
		{
			if(!m_pItems[i]->m_bDisabled && m_pItems[i]->IsInside(x, y) == true)
				return true;
		}
	}
	return false;
}


int IntermissionMenu::GetItemAtMouse()
{
	if(!m_bActive)
		return 0;

	int x = (int)m_pCursor->m_fX;
	int y = (int)m_pCursor->m_fY;

	for(int i=0; i < m_nItems; i++)
	{
		if(!m_pItems[i]->m_bDisabled && m_pItems[i]->IsInside(x, y) == true)
			return i;
	}
	return -1;
}


bool IntermissionMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	if(m_pStatsPage && m_pStatsPage->m_bOpen == true)
	{
		if(m_pStatsPage->OnKey(nKey, bFirst) == true)
		{
			if(m_nNextRealm == REALM_NIGHTMARE)
			{
				Menu *pMenu = &m_CharacterMenu;
				pMenu->Load();
			}
			else
			{
				m_nCharacter = m_nNextRealm;
				StartLoading();
			}
		}
	}
	else if(m_CharacterMenu.m_bLoaded == true)
	{
		Menu *pMenu = &m_CharacterMenu;
		if(pMenu->OnKey(nKey, bFirst) == true)
		{
			m_nCharacter = m_CharacterMenu.m_nCharacter;
			m_nNextStage = 0;
			m_nNextRealm = REALM_NIGHTMARE;
			StartLoading();
		}
	}
	return true;
}


void IntermissionMenu::StartLoading()
{
	Stage *pStage = m_Table.m_Realms[m_nNextRealm].Find(m_nNextStage);
	if(!pStage)
		return;

	m_hLoading = LoadLevelPicture((char*)pStage->m_Levels.GetStart());
	m_bStartGame = true;
}


void IntermissionMenu::StartGame()
{
	RestoreFog();

	Stage *pStage = m_Table.m_Realms[m_nNextRealm].Find(m_nNextStage);
	if(!pStage)
		return;

	char *pWorld = (char*)pStage->m_Levels.GetStart();
	int nStage = pStage->m_nStage;
	g_LevelStats.m_nDifficulty = (int)g_pSettings->m_Group0444[15].GetFloat();
	g_LevelStats.m_nRealm = m_nNextRealm;
	g_LevelStats.m_nCharacter = m_nCharacter;
	if(pWorld)
	{
		if(nStage == 0)
			g_pClientShell->StartGame(pWorld, 0, 3, 0, 0, 1);
		else
			g_pClientShell->StartGame(pWorld, 0, 4, 0, 0, 1);
	}
}


void IntermissionMenu::Start()
{
	if(m_bActive)
		m_nButton = INTERMISSION_START;
}


bool IntermissionMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(s_nLists) / sizeof(s_nLists[0])); i++)
	{
		if(s_nLists[i] == m_nButton && !m_pItems[s_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


void IntermissionMenu::ClearCurrent(int nStage)
{
	if(nStage < 0 || nStage > NUM_STAGES-1)
		return;
	for(int i=0; i < NUM_STAGES; i++)
		m_pItems[i]->SetCurrent(false);
}


bool IntermissionMenu::CreateBody(int nCharacter)
{
	ObjectCreate create;
	char *pModel, *pSkin;

	GetCharacterFiles(nCharacter, &pModel, &pSkin, g_pClientShell->IsNetClient());
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename(pModel);
	create.SetSkinName(pSkin);
	*create.m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE;
	*create.m_pFlags2 = 0x100;
	m_pView->m_hObject = CreateObject(&create);
	if(!m_pView->m_hObject)
		return false;

	g_pClientDE->SetObjectPos(m_pView->m_hObject, &s_vViewPos);
	HMODELANIM hAnim = g_pClientDE->GetAnimIndex(m_pView->m_hObject, "Stand");
	g_pClientDE->SetModelAnimation(m_pView->m_hObject, hAnim);
	g_pClientDE->SetModelLooping(m_pView->m_hObject, DTRUE);
	return true;
}


bool IntermissionMenu::CreateView(int nCharacter, DDWORD dwFlags)
{
	FreeView();

	m_pView = new PlayerView;
	if(!m_pView)
		return false;

	CreateBody(nCharacter);
	if(!m_pView->m_hObject)
	{
		FreeView();
		return false;
	}

	dwFlags = (dwFlags & 0xfc040000) | 0x40000;
	g_pClientDE->SetObjectUserFlags(m_pView->m_hObject, dwFlags);
	m_pView->m_nCharacter = nCharacter;
	m_pView->m_nID = g_NetClient.m_nID - 1;
	m_pView->m_fYaw = 0.0f;
	m_pView->m_fPitch = 0.0f;
	m_pView->m_fTorsoYaw = m_pView->m_fYaw;
	m_pView->SetFlags(dwFlags, 0, false);

	DDWORD dwObject = g_pClientDE->GetObjectFlags(m_pView->m_hTorso) & ~FLAG_ANIMTRANSITION;
	g_pClientDE->SetObjectFlags(m_pView->m_hTorso, dwObject);
	DDWORD dwObject2 = g_pClientDE->GetObjectFlags2(m_pView->m_hTorso) | 0x100;
	g_pClientDE->SetObjectFlags2(m_pView->m_hTorso, dwObject2);
	g_pClientDE->SetObjectClientFlags(m_pView->m_hTorso, 0);
	m_pView->m_nAnim = (D_WORD)g_pClientDE->GetAnimIndex(m_pView->m_hTorso, "Stand");
	g_pClientDE->SetModelAnimation(m_pView->m_hTorso, m_pView->m_nAnim);
	g_pClientDE->SetModelLooping(m_pView->m_hTorso, DTRUE);
	m_pView->m_dwUserFlags = dwFlags;
	return true;
}


void IntermissionMenu::FreeView()
{
	if(m_pView)
	{
		if(m_pView->m_hObject)
		{
			g_pClientDE->DeleteObject(m_pView->m_hObject);
			m_pView->m_hObject = 0;
		}
		m_pView->Term();
		if(m_pView)
		{
			delete m_pView;
			m_pView = 0;
		}
		m_pView = 0;
	}
}


void IntermissionMenu::DrawView(bool bHide)
{
	int i;

	m_pObjects->Clear();
	if(m_pLights && m_pCamera)
	{
		for(i=0; i < m_pLights->m_nLights; i++)
			m_pObjects->Add(m_pLights->Get(i)->m_hLight);

		if(m_pView && m_pView->m_hObject && !bHide)
		{
			m_pObjects->Add(m_pView->m_hObject);
			m_pObjects->Add(m_pView->m_hTorso);
			for(i=0; i < NUM_VIEW_PARTS; i++)
			{
				if(m_pView->m_hParts[i])
					m_pObjects->Add(m_pView->m_hParts[i]);
			}
			for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
			{
				if(m_pView->m_Attachments[i].m_hObject)
					m_pObjects->Add(m_pView->m_Attachments[i].m_hObject);
			}
		}
		else
			m_pObjects->Add(m_hQuestion);

		for(i=0; i < m_pLights->m_nLights; i++)
		{
			if(m_pLights->Get(i)->m_hSprite)
				m_pObjects->Add(m_pLights->Get(i)->m_hSprite);
		}

		RenderList *pList = m_pObjects;
		m_pCamera->Render(pList->m_pObjects, pList->m_nObjects);
	}
}


void IntermissionMenu::ReadStages()
{
	m_Table.Clear();
	ReadWorldOrder();
	ReadSaveFile();

	m_Table.m_nLastRealm = atoi(g_pWorldOrder->GetField(g_pWorldOrder->FindFile(g_LevelStats.m_LastWorld), 1));
	m_nRealm = m_nLastRealm;
	m_nStage = m_nLastStage;
	m_pStage = m_Table.m_Realms[m_nRealm].Find(m_nStage);
	if(!m_pStage)
		return;

	// The first stage that is not complete.
	m_nOpenRealm = m_nRealm;
	m_nOpenStage = m_pStage->m_nStage;
	if(m_Table.m_Realms[m_nRealm].IsDone())
	{
		if(m_nRealm != REALM_NIGHTMARE)
		{
			m_nOpenRealm = m_Table.GetOpenRealm();
			m_nOpenStage = 0;
		}
	}
	else if(m_pStage->m_nStage < NUM_STAGES-1)
		m_nOpenStage = m_pStage->m_nStage + 1;
	else
		m_nOpenStage = 0;

	m_nStage = m_nOpenStage;
	m_nRealm = m_nOpenRealm;
	m_pStage = m_Table.m_Realms[m_nRealm].Find(m_nStage);
	m_nNextStage = m_nStage;
	m_nNextRealm = m_nRealm;
}


void IntermissionMenu::ReadWorldOrder()
{
	for(int i=0; i < g_pWorldOrder->m_nNames; i++)
	{
		char *pWorld = g_pWorldOrder->GetName(i);
		char *pType = g_pWorldOrder->GetField(i, 0);
		bool bOptional = stricmp(pType, "OPT") == 0;
		bool bIntro = stricmp(pType, "INTRO") == 0;
		int nRealm = atoi(g_pWorldOrder->GetField(i, 1));
		int nStage = atoi(g_pWorldOrder->GetField(i, 2));
		bool bStart = atoi(g_pWorldOrder->GetField(i, 3)) != 0;

		Stage *pStage = m_Table.m_Realms[nRealm].Find(nStage);
		if(!pStage)
		{
			pStage = m_Table.m_Realms[nRealm].Add();
			if(!pStage)
				continue;
			pStage->Init(this, m_pMenuMgr, m_pDisplay);
			pStage->m_nStage = nStage;
			pStage->m_nRealm = nRealm;
		}
		else if(pStage->m_Levels.Find(pWorld))
			continue;

		StageLevel *pLevel = pStage->m_Levels.Add();
		if(!pLevel)
			continue;

		CopyPathName(pLevel->m_World, pWorld);
		pLevel->m_bStart = bStart;
		if(bIntro == true || bOptional == true)
			pLevel->m_bNeeded = false;
		else
			pLevel->m_bNeeded = true;
		if(bIntro == true)
			pLevel->m_bCounts = false;
		else
			pLevel->m_bCounts = true;
	}
}


void IntermissionMenu::ReadSaveFile()
{
	SaveFile file;

	if(!file.Load("__LastSave", g_pSettings->m_Group0444[1].m_Text, (int)g_LevelStats.m_LastWorld, 4))
	{
		m_pMenuMgr->ShowMessage(GetTableString(547));
		return;
	}

	int i;
	Stage *pStage;
	LevelStats *pTotal = &m_Table.m_Total;

	for(i=0; i < NUM_REALMS; i++)
	{
		for(pStage = m_Table.m_Realms[i].m_pFirst; pStage; pStage = pStage->m_pNext)
		{
			LevelStats *pStats = &pStage->m_Stats;
			pStats->Init();
		}
	}
	pTotal->Init();

	for(CSaveWorldItem *pWorld = file.m_Worlds.m_pFirst; pWorld; pWorld = pWorld->m_pNext)
	{
		pStage = m_Table.FindLevel(pWorld);
		if(!pStage)
			continue;

		StageLevel *pLevel = pStage->m_Levels.Find(pWorld->m_World);
		if(pLevel && pLevel->m_bCounts == true)
		{
			LevelStats *pStats;
			if(stricmp(g_LevelStats.m_LastWorld, pWorld->m_World) == 0)
				pStats = &g_LevelStats;
			else
				pStats = &pWorld->m_Stats2;

			pLevel->m_Stats = *pStats;
			pLevel->m_bPlayed = true;

			pStage->m_Stats.m_nMaxKills += pStats->m_nMaxKills;
			pStage->m_Stats.m_nPlayerKills += pStats->m_nPlayerKills;
			pStage->m_Stats.m_nMaxSecrets += pStats->m_nMaxSecrets;
			pStage->m_Stats.m_nFoundSecrets += pStats->m_nFoundSecrets;
			pStage->m_Stats.m_nMaxItems += pStats->m_nMaxItems;
			pStage->m_Stats.m_nFoundItems += pStats->m_nFoundItems;
			pStage->m_Stats.m_nShotsFired += pStats->m_nShotsFired;
			pStage->m_Stats.m_nShotsHit += pStats->m_nShotsHit;
			pStage->m_Stats.m_nDeaths += pStats->m_nDeaths;
			pStage->m_Stats.m_fDistance += pStats->m_fDistance;
			pStage->m_Stats.m_fEndTime += pStats->m_fEndTime;
			pStage->m_Stats.m_nArmor |= pStats->m_nArmor;
			if(pStage->m_Stats.m_fStartTime < pStats->m_fStartTime)
				pStage->m_Stats.m_fStartTime = pStats->m_fStartTime;

			DDWORD nScore = pStats->m_nEndScore - pStats->m_nStartScore;
			pStage->m_Stats.m_nEndScore += nScore;
			pTotal->m_nEndScore += nScore;
			pTotal->m_nShotsHit += pStats->m_nShotsHit;
			pTotal->m_nShotsFired += pStats->m_nShotsFired;
			pTotal->m_nMaxKills += pStats->m_nMaxKills;
			pTotal->m_nPlayerKills += pStats->m_nPlayerKills;
			pTotal->m_nMaxSecrets += pStats->m_nMaxSecrets;
			pTotal->m_nFoundSecrets += pStats->m_nFoundSecrets;
			pTotal->m_nMaxItems += pStats->m_nMaxItems;
			pTotal->m_nFoundItems += pStats->m_nFoundItems;
			pTotal->m_fDistance += pStats->m_fDistance;
			pTotal->m_fEndTime += pStats->m_fEndTime;
		}
		pStage->UpdateDone();
	}

	pStage = m_Table.FindLevel(g_LevelStats.m_LastWorld);
	if(pStage)
	{
		m_nLastStage = pStage->m_nStage;
		m_nLastRealm = m_Table.GetRealm(pStage);
	}

	m_Table.m_bAllDone = true;
	for(i=0; i < REALM_NIGHTMARE; i++)
	{
		if(!m_Table.m_Realms[i].IsDone())
		{
			m_Table.m_bAllDone = false;
			break;
		}
	}
}


void IntermissionMenu::PlaceStage(int nItem, int nRealm, int nStage, DDWORD x, DDWORD y)
{
	Stage *pStage = m_Table.m_Realms[nRealm].Find(nStage);
	if(!pStage)
		return;

	StageText *pText = &s_pStageTexts[nRealm][pStage->m_nStage];
	MenuButton *pButton = (MenuButton*)m_pItems[nItem];

	if(pStage->m_bDone != true && (m_nOpenRealm != nRealm || m_nOpenStage != nStage))
		pButton->m_bDisabled = true;

	if(!pButton->m_bDisabled)
	{
		if(pStage->m_bDone == true)
			pButton->LoadGlow("interface/worldmap/stage_n_c.pcx", "interface/worldmap/stage_mo_c.pcx", "interface/worldmap/stage_mo_c.pcx", "interface/worldmap/glow.pcx");
		else
			pButton->LoadGlow("interface/worldmap/stage_n.pcx", "interface/worldmap/stage_mo.pcx", "interface/worldmap/stage_mo.pcx", "interface/worldmap/glow.pcx");
	}
	else
		pButton->LoadGlow("interface/worldmap/r0m0d_n.pcx", 0, 0, 0);

	pButton->SetPos(x, y);
	if(pStage->m_bDone == true)
		pButton->SetToolTip(pText->m_pReplay);
	else if(pStage->m_nStage == m_nStage)
		pButton->SetToolTip(pText->m_pPlay);
	else
		pButton->SetToolTip(pText->m_pLocked);
	pButton->m_pHighlightSound = "sounds/menu/mouseover2.wav";
	pButton->m_nGlowState = CONTROL_CURRENT;
}


void IntermissionMenu::PlaceStages(int nRealm)
{
	PlaceStage(0, nRealm, 0, 5, 38);
	if(nRealm != REALM_NIGHTMARE)
	{
		PlaceStage(1, nRealm, 1, 5, 126);
		PlaceStage(2, nRealm, 2, 5, 214);
		PlaceStage(3, nRealm, 3, 5, 302);
		m_nStages = 4;
	}
	else
	{
		m_pItems[1]->m_bDisabled = true;
		m_pItems[2]->m_bDisabled = true;
		m_pItems[3]->m_bDisabled = true;
		m_nStages = 1;
	}
	m_pItems[m_nStage]->SetCurrent(true);
}


void IntermissionMenu::UpdateArmor()
{
	m_pView->RemoveAll();
	UpdateArmor(m_pStage);
}


void IntermissionMenu::UpdateArmor(Stage *pStage)
{
	m_pView->RemoveAll();

	int nRealm = pStage->m_nRealm;
	int nStage = pStage->m_nStage;
	if(pStage)
	{
		DDWORD dwFlags = GetArmor(nRealm, nStage) & VIEW_ARMOR;
		m_pView->SetFlags(dwFlags, 0, false);
		m_pView->m_dwUserFlags = dwFlags;
	}
	else
	{
		m_pView->SetFlags(0, 0, false);
		m_pView->m_dwUserFlags = 0;
	}
}


void IntermissionMenu::NextRealm()
{
	int nOld = m_nRealm;
	int nRealm = nOld + 1;

	if(nRealm > REALM_NIGHTMARE)
		nRealm = 0;
	while(!m_Table.m_Realms[nRealm].HasDoneStage() && nRealm != m_nOpenRealm)
	{
		nRealm++;
		if(!m_Table.m_bAllDone)
		{
			if(nRealm > REALM_NIGHTMARE-1)
				nRealm = 0;
		}
		else
		{
			if(nRealm > REALM_NIGHTMARE)
				nRealm = 0;
		}
	}
	if(nOld != nRealm)
		SelectRealm(nRealm);
}


void IntermissionMenu::PrevRealm()
{
	int nOld = m_nRealm;
	int nRealm = nOld - 1;

	if(nRealm < 0)
		nRealm = REALM_NIGHTMARE;
	while(!m_Table.m_Realms[nRealm].HasDoneStage() && nRealm != m_nOpenRealm)
	{
		nRealm--;
		if(!m_Table.m_bAllDone)
		{
			if(nRealm < 0)
				nRealm = REALM_NIGHTMARE-1;
		}
		else
		{
			if(nRealm < 0)
				nRealm = REALM_NIGHTMARE;
		}
	}
	if(nOld != nRealm)
		SelectRealm(nRealm);
}


void IntermissionMenu::SelectRealm(int nRealm)
{
	int i;

	for(i=0; i < NUM_STAGES; i++)
	{
		if(m_pItems[i])
		{
			delete m_pItems[i];
			m_pItems[i] = 0;
		}
	}
	m_nRealm = nRealm;
	m_Unknown31c = 0;

	m_pItems[INTERMISSION_STAGE+0] = new MenuButton;
	m_pItems[INTERMISSION_STAGE+1] = new MenuButton;
	m_pItems[INTERMISSION_STAGE+2] = new MenuButton;
	m_pItems[INTERMISSION_STAGE+3] = new MenuButton;
	for(i=0; i < NUM_STAGES; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);
	PlaceStages(m_nRealm);
	FreeView();

	if(nRealm == m_nOpenRealm)
	{
		m_nNextStage = m_nOpenStage;
		m_nNextRealm = m_nOpenRealm;
	}
	else if(m_Table.m_Realms[nRealm].Find(0)->m_bDone == true)
	{
		m_nNextStage = 0;
		m_nNextRealm = m_nRealm;
	}

	m_pStage = m_Table.m_Realms[m_nRealm].Find(m_nNextStage);
	if(m_pStage)
		m_pStage->Redraw();

	CreateView(nRealm, GetArmor(m_nRealm, m_nNextStage) & VIEW_ARMOR);
	m_pDisplay->RequestClear();
	m_pCursor->ForgetBackground();
}


void IntermissionMenu::CreateScene(int nCharacter, float fDist, DDWORD dwFlags, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
{
	if(CreateView(nCharacter, dwFlags) == true)
	{
		if(m_pCamera)
		{
			delete m_pCamera;
			m_pCamera = 0;
		}
		m_pCamera = new MouseCamera;
		if(m_pCamera && m_pCamera->InitObject(m_pView->m_hObject, x, y, nWidth, nHeight) == true)
		{
			m_pCamera->m_fYaw = MATH_PI;
			m_pCamera->SetDistance(fDist);

			FreeLights();
			m_pLights = new SceneLights;
			if(m_pLights)
			{
				m_pLights->Add(SCENELIGHT_GRAY, m_pCamera->m_hCamera, 0, 512.0f, false);
				m_pLights->Add(SCENELIGHT_RED, m_pView->m_hObject, "R_Hand", 0.0f, false);
				m_pLights->Add(SCENELIGHT_GREEN, m_pView->m_hObject, "R_Hand", 0.0f, false);
				m_pLights->Add(SCENELIGHT_BLUE, m_pView->m_hObject, "R_Hand", 0.0f, false);
			}
		}
		else
			FreeView();
	}
}


DDWORD IntermissionMenu::GetArmor(int nRealm, int nStage)
{
	StageList *pList = &m_Table.m_Realms[nRealm];
	Stage *pStage = pList->Find(nStage);
	if(!pStage)
		return 0;

	// The armor from the end of the stage before.
	if(nStage != 0 && pStage->m_bDone != true)
	{
		Stage *pPrev = pList->Find(nStage-1);
		if(pPrev && pPrev->m_bDone)
			return pPrev->m_Stats.m_nArmor;
	}
	return pStage->m_Stats.m_nArmor;
}


void Stage::Init(IntermissionMenu *pMenu, MenuMgr *pMenuMgr, DisplayMgr *pDisplay)
{
	m_pMenu = pMenu;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
}


void Stage::Draw(HSURFACE hDest, char *pTitle)
{
	char sText[64];
	int nWidth, nHeight;

	if(!m_pMenuMgr || !m_pDisplay || !m_pMenu)
		return;

	MenuFont *pHighlight = &m_pMenuMgr->m_HighlightFont;
	MenuFont *pBold = &m_pMenuMgr->m_BoldFont;
	MenuFont *pFont = &m_pMenuMgr->m_Font;

	if(m_pDisplay->m_bClear == true)
		m_nRedraws = m_pDisplay->m_nBuffers;
	if(m_nRedraws <= 0)
		return;

	m_pMenuMgr->FillRect(hDest, 398, 62, 227, 180, &g_vZero);
	pHighlight->GetTextSize(pTitle, &nWidth, &nHeight);
	pHighlight->DrawScaled(hDest, (DDWORD)(236 - nWidth) / 2 + 398, 62, pTitle);
	pBold->DrawScaled(hDest, 398, 82, GetTableString(297));
	pBold->DrawScaled(hDest, 398, 102, GetTableString(298));
	pBold->DrawScaled(hDest, 398, 122, GetTableString(299));
	pBold->DrawScaled(hDest, 398, 142, GetTableString(300));
	pBold->DrawScaled(hDest, 398, 162, GetTableString(302));
	pBold->DrawScaled(hDest, 398, 182, GetTableString(303));
	pBold->DrawScaled(hDest, 398, 202, GetTableString(304));

	if(m_nStage == m_pMenu->m_nOpenStage && m_nRealm == m_pMenu->m_nOpenRealm)
	{
		for(int y=82; y < 222; y+=20)
			pFont->DrawRight(hDest, 634, y, GetTableString(382));
	}
	else
	{
		sprintf(sText, "%i of %i", m_Stats.m_nPlayerKills, m_Stats.m_nMaxKills);
		pFont->DrawRight(hDest, 634, 82, sText);
		sprintf(sText, "%i of %i", m_Stats.m_nFoundItems, m_Stats.m_nMaxItems);
		pFont->DrawRight(hDest, 634, 102, sText);
		sprintf(sText, "%i of %i", m_Stats.m_nFoundSecrets, m_Stats.m_nMaxSecrets);
		pFont->DrawRight(hDest, 634, 122, sText);
		sprintf(sText, "%i%%", (int)((float)m_Stats.m_nShotsHit / m_Stats.m_nShotsFired * 100.0f));
		pFont->DrawRight(hDest, 634, 142, sText);
		float fDistance = m_Stats.m_fDistance * (1.0f/42.0f);
		sprintf(sText, "%.2f Km", fDistance * 0.001f);
		pFont->DrawRight(hDest, 634, 162, sText);

		float fTime = m_Stats.m_fEndTime;
		int nHours = (int)fTime / 3600;
		fTime -= nHours * 3600.0f;
		int nMinutes = (int)fTime / 60;
		int nSeconds = (int)(fTime - nMinutes * 60.0f);
		sprintf(sText, "%ih:%im:%is", nHours, nMinutes, nSeconds);
		pFont->DrawRight(hDest, 634, 182, sText);
		sprintf(sText, "%i", m_Stats.m_nEndScore);
		pFont->DrawRight(hDest, 634, 202, sText);
	}
	m_nRedraws--;
}
