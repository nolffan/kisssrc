// HudItems.cpp -- the simple items of the HUD.
//
// cshell.dll 0x200a0bc0 to 0x200a0f40, and 0x200a2e40 to 0x200a49b0. The
// names are ours.

#include <math.h>
#include <string.h>
#include "HudItems.h"
#include "ClientShell.h"
#include "Inventory.h"
#include "ItemTypes.h"
#include "LevelStats.h"
#include "PlayerDecls.h"
#include "Settings.h"
#include "Sound.h"
#include "WeaponMgr.h"

typedef char CheckHudHealth[sizeof(HudHealth) == 0xa4 ? 1 : -1];
typedef char CheckHudClue[sizeof(HudClue) == 0xbc ? 1 : -1];
typedef char CheckHudChaos[sizeof(HudChaos) == 0x200 ? 1 : -1];
typedef char CheckHudTimers[sizeof(HudTimers) == 0x12c ? 1 : -1];

#define COMMAND_HUD_HEALTH		0x46
#define COMMAND_HUD_AMMO		0x47
#define COMMAND_HUD_STATE		0x4c
#define COMMAND_HUD_WEAPONS		0x4d
#define COMMAND_HUD_ARMOR		0x4e
#define COMMAND_HUD_CLUE		0x4f
#define COMMAND_HUD_SCORE		0x50
#define COMMAND_HUD_TIME		0x51
#define COMMAND_HUD_STATS		0x52

#define STATE_PLAY				1			// CLIENTSTATE_PLAY
#define STATE_PAUSED			6			// CLIENTSTATE_PAUSED

#define ICON_SIZE				80
#define BEST_PLAYERS			4
#define BLINK_TIME				0.5f

// The order of the pictures in most of the lists.
enum
{
	SURFACE_HOTKEY,
	SURFACE_TITLEBAR,
	SURFACE_BACKDROP,
	SURFACE_DETAIL,
	SURFACE_4,
	SURFACE_5,
	SURFACE_6
};

static HudSurface s_HealthSurfaces[] =		// 0x20113598
{
	{"hud/health/health_hotkey.pcx", 0},
	{"hud/health/health_titlebar.pcx", 0},
	{"hud/health/health_backdrop.pcx", 0},
	{"hud/health/health_detail.pcx", 0},
	{0, 0}
};

static HudSurface s_AmmoSurfaces[] =		// 0x201135e8
{
	{"hud/ammo/ammo_hotkey.pcx", 0},
	{"hud/ammo/ammo_titlebar.pcx", 0},
	{"hud/ammo/ammo_backdrop.pcx", 0},
	{"hud/ammo/ammo_detail.pcx", 0},
	{0, 0}
};

static HudSurface s_ClueSurfaces[] =		// 0x201136c8
{
	{"hud/clue/clue_hotkey.pcx", 0},
	{"hud/clue/clue_titlebar.pcx", 0},
	{"hud/clue/clue_backdrop.pcx", 0},
	{"hud/clue/clue_detail.pcx", 0},
	{"hud/clue/exit.pcx", 0},
	{"hud/clue/grapple.pcx", 0},
	{"hud/clue/instantitem.pcx", 0},
	{"hud/clue/inventoryitem.pcx", 0},
	{"hud/clue/message.pcx", 0},
	{"hud/clue/numericpad.pcx", 0},
	{"hud/clue/obstruction.pcx", 0},
	{"hud/clue/operate.pcx", 0},
	{"hud/clue/miniammo.pcx", 0},
	{"hud/clue/minihealth.pcx", 0},
	{"hud/clue/minipower.pcx", 0},
	{"hud/clue/minidisk.pcx", 0},
	{"hud/clue/miniarmor.pcx", 0},
	{"hud/clue/miniinfo.pcx", 0},
	{"hud/clue/minikey.pcx", 0},
	{"hud/clue/minisword.pcx", 0},
	{0, 0}
};

static HudSurface s_ChaosSurfaces[] =		// 0x20113818
{
	{"hud/state/state_hotkey.pcx", 0},
	{"hud/state/state_titlebar.pcx", 0},
	{"hud/state/state_backdrop.pcx", 0},
	{"hud/state/state_detail.pcx", 0},
	{"hud/state/state_detail_bar.pcx", 0},
	{"hud/state/chaosheart_backdrop.pcx", 0},
	{"hud/state/chaosheart_line.pcx", 0},
	{"hud/state/invulnerability.pcx", 0},
	{"hud/state/rage.pcx", 0},
	{"hud/state/chaosheart.pcx", 0},
	{"hud/state/pure.pcx", 0},
	{"hud/state/hawkeyes.pcx", 0},
	{"hud/state/drowning.pcx", 0},
	{"hud/state/drown_blood.pcx", 0},
	{"hud/state/drown_damage.pcx", 0},
	{0, 0}
};

static HudSurface s_WeaponSurfaces[] =		// 0x20113918
{
	{"hud/weapons/weapons_hotkey.pcx", 0},
	{"hud/weapons/weapons_titlebar.pcx", 0},
	{"hud/weapons/weapons_backdrop.pcx", 0},
	{"hud/weapons/weapons_detail.pcx", 0},
	{"hud/weapons/icon_beastclaws.pcx", 0},
	{"hud/weapons/icon_beastclaws_gray.pcx", 0},
	{"hud/weapons/icon_draco.pcx", 0},
	{"hud/weapons/icon_draco_gray.pcx", 0},
	{"hud/weapons/icon_galaxion.pcx", 0},
	{"hud/weapons/icon_galaxion_gray.pcx", 0},
	{"hud/weapons/icon_magmacannon.pcx", 0},
	{"hud/weapons/icon_magmacannon_gray.pcx", 0},
	{"hud/weapons/icon_punisher.pcx", 0},
	{"hud/weapons/icon_punisher_gray.pcx", 0},
	{"hud/weapons/icon_scourge.pcx", 0},
	{"hud/weapons/icon_scourge_gray.pcx", 0},
	{"hud/weapons/icon_spiritlance.pcx", 0},
	{"hud/weapons/icon_spiritlance_gray.pcx", 0},
	{"hud/weapons/icon_stargaze.pcx", 0},
	{"hud/weapons/icon_stargaze_gray.pcx", 0},
	{"hud/weapons/icon_thornblade.pcx", 0},
	{"hud/weapons/icon_thornblade_gray.pcx", 0},
	{"hud/weapons/icon_twister.pcx", 0},
	{"hud/weapons/icon_twister_gray.pcx", 0},
	{"hud/weapons/icon_windblade.pcx", 0},
	{"hud/weapons/icon_windblade_gray.pcx", 0},
	{"hud/weapons/icon_zerocannon.pcx", 0},
	{"hud/weapons/icon_zerocannon_gray.pcx", 0},
	{0, 0}
};

// The picture of each weapon. The gray picture is the next one.
static int s_WeaponPictures[] =				// 0x20113ae0
{
	0, 0, 0,
	4,			// ITEM_BEASTCLAWS
	12,			// ITEM_PUNISHER
	20,			// ITEM_THORNBLADE
	22,			// ITEM_TWISTER
	14,			// ITEM_SCOURGE
	10,			// ITEM_MAGMACANNON
	26,			// ITEM_ZEROCANNON
	24,			// ITEM_WINDBLADE
	6,			// ITEM_DRACO
	8,			// ITEM_GALAXION
	16,			// ITEM_SPIRITLANCE
	18,			// ITEM_STARGAZE
	0
};

static HudSurface s_ArmorSurfaces[] =		// 0x20113b20
{
	{"hud/armor/armor_hotkey.pcx", 0},
	{"hud/armor/armor_titlebar.pcx", 0},
	{"hud/armor/armor_backdrop.pcx", 0},
	{"hud/armor/armor_detail.pcx", 0},
	{"hud/armor/icon_gauntlets_gray.pcx", 0},
	{"hud/armor/icon_gauntlets_w.pcx", 0},
	{"hud/armor/icon_gauntlets_e.pcx", 0},
	{"hud/armor/icon_gauntlets_a.pcx", 0},
	{"hud/armor/icon_gauntlets_f.pcx", 0},
	{"hud/armor/icon_boots_gray.pcx", 0},
	{"hud/armor/icon_boots_w.pcx", 0},
	{"hud/armor/icon_boots_e.pcx", 0},
	{"hud/armor/icon_boots_a.pcx", 0},
	{"hud/armor/icon_boots_f.pcx", 0},
	{"hud/armor/icon_belt_gray.pcx", 0},
	{"hud/armor/icon_belt_w.pcx", 0},
	{"hud/armor/icon_belt_e.pcx", 0},
	{"hud/armor/icon_belt_a.pcx", 0},
	{"hud/armor/icon_belt_f.pcx", 0},
	{"hud/armor/icon_torso_gray.pcx", 0},
	{"hud/armor/icon_torso_w.pcx", 0},
	{"hud/armor/icon_torso_e.pcx", 0},
	{"hud/armor/icon_torso_a.pcx", 0},
	{"hud/armor/icon_torso_f.pcx", 0},
	{"hud/armor/icon_shoulder_gray.pcx", 0},
	{"hud/armor/icon_shoulder_w.pcx", 0},
	{"hud/armor/icon_shoulder_e.pcx", 0},
	{"hud/armor/icon_shoulder_a.pcx", 0},
	{"hud/armor/icon_shoulder_f.pcx", 0},
	{"hud/armor/icon_mask_gray.pcx", 0},
	{"hud/armor/icon_mask_w.pcx", 0},
	{"hud/armor/icon_mask_e.pcx", 0},
	{"hud/armor/icon_mask_a.pcx", 0},
	{"hud/armor/icon_mask_f.pcx", 0},
	{0, 0}
};

// The gray picture of each part. The pictures of the characters are after it.
static int s_ArmorPictures[NUM_ARMOR_PARTS] =	// 0x20113d50
{
	4, 9, 14, 24, 19, 29
};

static DDWORD s_ArmorFlags[NUM_ARMOR_PARTS] =	// 0x20113d68
{
	0x04000000, 0x08000000, 0x10000000, 0x40000000, 0x20000000, 0x80000000
};

static HudSurface s_ScoreSurfaces[] =		// 0x20113d80
{
	{"hud/score/score_hotkey.pcx", 0},
	{"hud/score/score_titlebar.pcx", 0},
	{"hud/score/score_backdrop.pcx", 0},
	{"hud/score/score_detail.pcx", 0},
	{0, 0}
};

static HudSurface s_TimeSurfaces[] =		// 0x20113dd0
{
	{"hud/time/time_hotkey.pcx", 0},
	{"hud/time/time_titlebar.pcx", 0},
	{"hud/time/time_backdrop.pcx", 0},
	{"hud/time/time_detail.pcx", 0},
	{0, 0}
};

static HudSurface s_StatsSurfaces[] =		// 0x20113e20
{
	{"hud/stats/stats_hotkey1.pcx", 0},
	{"hud/stats/stats_titlebar1.pcx", 0},
	{"hud/stats/stats_backdrop1.pcx", 0},
	{"hud/stats/stats_detail1.pcx", 0},
	{"hud/stats/stats_backdrop1dm.pcx", 0},
	{0, 0}
};

static HudSurface s_TimerSurfaces[] =		// 0x20113e80
{
	{"hud/stats/stats_hotkey1.pcx", 0},
	{"hud/stats/stats_titlebar1.pcx", 0},
	{"hud/stats/stats_backdrop2.pcx", 0},
	{"hud/stats/stats_detail1.pcx", 0},
	{0, 0}
};


HudHealth::HudHealth(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_HealthSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(m_nWidth / 2 + m_nWidth + 4, 480 - m_nHeight, HUDPOS_CENTER);
	m_bOn = (char)g_pSettings->m_Group2220[7].m_fValue != 0;
	m_nCommand = COMMAND_HUD_HEALTH;
}


void HudHealth::Update(float fTime)
{
	m_fHealth = m_pMgr->m_fHealth;
	if(IsVisible())
	{
		int x = 0, y = 0;
		GetPos(&x, &y);
		int nTop = m_pSurfaces[SURFACE_HOTKEY].m_nHeight;
		HudSurface *pSurface = DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_TITLEBAR);
		nTop += pSurface->m_nHeight;
		pSurface = DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_BACKDROP);
		nTop += pSurface->m_nHeight;
		DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_DETAIL);
		DrawNumber(0, x, y + 18, (int)m_fHealth, HUDDRAW_CENTER);
	}
}


HudAmmo::HudAmmo(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_AmmoSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos((318 - m_nWidth) * 2 + m_nWidth / 2, 480 - m_nHeight, HUDPOS_CENTER);
	m_bOn = (char)g_pSettings->m_Group2220[8].m_fValue != 0;
	m_nCommand = COMMAND_HUD_AMMO;
}


void HudAmmo::Update(float fTime)
{
	int nAmmo = 0;
	ClientWeapon *pWeapon = m_pShell->m_pWeaponMgr->m_pCurrent;
	if(pWeapon)
		nAmmo = pWeapon->GetAmmo();
	if(IsVisible())
	{
		int x = 0, y = 0;
		GetPos(&x, &y);
		int nTop = m_pSurfaces[SURFACE_HOTKEY].m_nHeight;
		HudSurface *pSurface = DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_TITLEBAR);
		nTop += pSurface->m_nHeight;
		pSurface = DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_BACKDROP);
		nTop += pSurface->m_nHeight;
		DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_DETAIL);
		DrawNumber(0, x, y + 18, nAmmo, HUDDRAW_CENTER);
	}
}


HudClue::HudClue(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_ClueSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(640 - m_nWidth / 2, 480 - m_nHeight, HUDPOS_CENTER);
	m_nClue = -1;
	m_nItem = -1;
	m_bOn = (char)g_pSettings->m_Group2220[4].m_fValue != 0;
	m_nCommand = COMMAND_HUD_CLUE;
}


void HudClue::Command(char *pCommand, void *pData)
{
	if(stricmp(pCommand, "set_clue") == 0)
	{
		char *pClue = (char*)pData;
		m_nClue = pClue[0];
		m_nItem = pClue[1];
		m_Timer.Start(1.0f);
	}
	else
		HudItem::Command(pCommand, pData);
}


void HudClue::Update(float fTime)
{
	if(!IsVisible())
		return;

	int x = 0, y = 0;
	GetPos(&x, &y);
	int nTop = m_pSurfaces[SURFACE_HOTKEY].m_nHeight;
	if(m_Timer.IsDone(fTime))
		m_nClue = -1;

	nTop += DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_TITLEBAR)->m_nHeight;
	if(m_nClue == -1)
		nTop += DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_BACKDROP)->m_nHeight;
	else
	{
		HudSurface *pSurface = DrawSurface(x, nTop + y, HUDDRAW_CENTER, m_nClue + 4);
		if(m_nItem != -1)
			DrawSurface(x + 10, nTop + y + 1, HUDDRAW_CENTER, m_nItem + 12);
		nTop += pSurface->m_nHeight;
	}
	DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_DETAIL);
	m_nClue = -1;
}


HudChaos::HudChaos(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_ChaosSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(m_nWidth / 2, 480 - m_nHeight, HUDPOS_CENTER);
	m_bOn = (char)g_pSettings->m_Group2220[3].m_fValue != 0;
	m_nCommand = COMMAND_HUD_STATE;
	m_States[HUDSTATE_INVULNERABLE].Init(7, 0, 5);
	m_States[HUDSTATE_RAGE].Init(8, 1, 5);
	m_States[HUDSTATE_CHAOSHEART].Init(9, 2, 5);
	m_States[HUDSTATE_PURE].Init(10, 3, 5);
	m_States[HUDSTATE_HAWKEYES].Init(11, 4, 0);
	m_States[HUDSTATE_DROWNING].Init(12, 5, 10);
	m_States[HUDSTATE_DROWN_BLOOD].Init(13, 6, 10);
	m_States[HUDSTATE_DROWN_DAMAGE].Init(14, -1, 10);
}


void HudChaos::Command(char *pCommand, void *pData)
{
	if(stricmp(pCommand, "set") == 0)
		SetState((int)pData);
	else if(stricmp(pCommand, "clear") == 0)
		ClearState((int)pData);
	else
		HudItem::Command(pCommand, pData);
}


void HudChaos::Update(float fTime)
{
	int x = 0, y = 0;
	GetPos(&x, &y);
	int nDetail = 0;
	int nBack = 0;

	if(IsVisible())
	{
		int nTop = m_pSurfaces[SURFACE_HOTKEY].m_nHeight;
		nTop += DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_TITLEBAR)->m_nHeight;
		nBack = nTop;
		nTop += DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_BACKDROP)->m_nHeight;
		nDetail = nTop;
		DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_DETAIL);
	}

	// Find the state with the highest priority. Of two with the same
	// priority, take the one that ends first.
	float fMax = -1.0f;
	int nBest = -1;
	int nPriority = -1;
	for(int i=0; i < NUM_HUDSTATES; i++)
	{
		HudState *pState = &m_States[i];
		if(pState->m_nPriority < nPriority || !pState->m_bOn)
			continue;

		float fBlink = BLINK_TIME;
		if(pState->m_nTimer != -1)
		{
			HudTimers *pTimers = m_pMgr->GetTimers();
			if(pTimers)
			{
				float fDone = pTimers->GetFraction(pState->m_nTimer);
				if(pState->m_nPriority == nPriority && fDone != 1.0f)
				{
					if(fDone > fMax)
					{
						fMax = fDone;
						nBest = i;
						nPriority = pState->m_nPriority;
					}
				}
				else if(fDone != 1.0f)
				{
					fMax = fDone;
					nBest = i;
					nPriority = pState->m_nPriority;
				}
				else
				{
					ClearState(i);
					goto blink;
				}

				if(pState->m_nTimer == HUDTIMER_CHARGE)
					fBlink = BLINK_TIME;
				else
					fBlink = (1.0f - fDone * fDone * fDone) * BLINK_TIME;
			}
		}
		else
		{
			if(pState->m_nPriority == nPriority)
				continue;
			nBest = i;
			nPriority = pState->m_nPriority;
		}

blink:
		if(m_pShell->m_nState != STATE_PAUSED && pState->m_Timer.IsDone(fTime))
		{
			pState->m_Timer.Start(fBlink - pState->m_Timer.m_fOver);
			pState->m_bBright ^= 1;
			if(pState->m_bBright)
				pState->m_bBeat = true;
		}
	}

	if(nBest < 0)
		return;

	if(m_States[nBest].m_nTimer == HUDTIMER_CHARGE)
	{
		// The line of the heart goes from the right to the left each second.
		double fSeconds;
		float fPart = (float)modf(m_pMgr->GetTimers()->m_Timers[HUDTIMER_CHARGE].GetLeft(), &fSeconds);
		if(IsVisible())
		{
			DrawSurface(x, nBack + y, HUDDRAW_CENTER, SURFACE_5);
			int nLine = (int)(m_pSurfaces[SURFACE_5].m_nWidth * (1.0f - fPart));
			DRect rect;
			rect.left = 0;
			rect.top = 0;
			rect.right = m_pSurfaces[SURFACE_6].m_nWidth;
			rect.bottom = m_pSurfaces[SURFACE_6].m_nHeight;
			int nLeft = nLine - (int)m_pSurfaces[SURFACE_6].m_nWidth / 2;
			if(nLeft < 0)
				rect.left = -nLeft;
			if(nLine + m_pSurfaces[SURFACE_6].m_nWidth / 2 > m_pSurfaces[SURFACE_5].m_nWidth)
				rect.right += m_pSurfaces[SURFACE_5].m_nWidth - m_pSurfaces[SURFACE_6].m_nWidth / 2 - nLine;
			DrawSurface(x + nLine - m_pSurfaces[SURFACE_5].m_nWidth / 2, nBack + y, HUDDRAW_CENTER, SURFACE_6, &rect);
		}
		if(m_States[nBest].m_bBeat)
		{
			SoundInfo sound;
			sound.PlayLocalVolume("sounds/menu/chaosbeat.wav", 0, 100, 0);
		}
	}

	if(IsVisible())
	{
		if(m_States[nBest].m_bBright)
			DrawSurface(x, nBack + y, HUDDRAW_CENTER, m_States[nBest].m_nSurface);
		if(m_States[nBest].m_nTimer != -1)
		{
			// The bar shows the time that is left.
			DRect rect;
			rect.left = 0;
			rect.top = 0;
			rect.right = 1 - (int)((1.0f - fMax) * -33.0f);
			rect.bottom = m_pSurfaces[SURFACE_4].m_nHeight;
			if(rect.right > 0)
				DrawSurface(x, nDetail + y + 3, HUDDRAW_CENTER, SURFACE_4, &rect);
		}
	}
	m_States[nBest].m_bBeat = false;
}


void HudChaos::SetState(int nState)
{
	if(nState >= NUM_HUDSTATES)
		return;

	HudState *pState = &m_States[nState];
	pState->m_bOn = true;
	pState->m_Timer.Start(BLINK_TIME);
	pState->m_bBright = 1;
	pState->m_bBeat = true;
}


void HudChaos::ClearState(int nState)
{
	if(nState < NUM_HUDSTATES)
		m_States[nState].m_bOn = false;
}


void HudChaos::Reset()
{
	for(int i=0; i < NUM_HUDSTATES; i++)
		ClearState(i);
}


void HudChaos::Unknown5(int p1)
{
	if(p1 != 6)
	{
		for(int i=0; i < NUM_HUDSTATES; i++)
			ClearState(i);
	}
}


void HudChaos::Save(HMESSAGEWRITE hWrite)
{
	HudItem::Save(hWrite);
	for(int i=0; i < NUM_HUDSTATES; i++)
		m_States[i].Save(hWrite);
}


void HudChaos::Load(HMESSAGEREAD hRead)
{
	HudItem::Load(hRead);
	for(int i=0; i < NUM_HUDSTATES; i++)
		m_States[i].Load(hRead);
}


HudState::HudState()
{
	m_nTimer = -1;
}


void HudState::Init(int nSurface, int nTimer, int nPriority)
{
	m_nSurface = nSurface;
	m_bOn = false;
	m_nTimer = nTimer;
	m_nPriority = nPriority;
}


void HudState::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageByte(hWrite, m_nTimer);
	g_pClientDE->WriteToMessageByte(hWrite, m_nSurface);
	g_pClientDE->WriteToMessageByte(hWrite, m_bOn);
	g_pClientDE->WriteToMessageByte(hWrite, m_bBright);
	g_pClientDE->WriteToMessageByte(hWrite, m_bBeat);
	m_Timer.Save(hWrite);
}


// A timer of -1 comes back as 255.
void HudState::Load(HMESSAGEREAD hRead)
{
	m_nTimer = g_pClientDE->ReadFromMessageByte(hRead);
	m_nSurface = g_pClientDE->ReadFromMessageByte(hRead);
	m_bOn = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_bBright = (char)g_pClientDE->ReadFromMessageByte(hRead);
	m_bBeat = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_Timer.Load(hRead);
}


HudWeapons::HudWeapons(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_WeaponSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(204, 480 - m_nHeight, HUDPOS_CENTER);
	m_bOn = (char)g_pSettings->m_Group2220[1].m_fValue != 0;
	m_nCommand = COMMAND_HUD_WEAPONS;
}


void HudWeapons::Update(float fTime)
{
	if(!IsVisible())
		return;

	int x = 0, y = 0;
	GetPos(&x, &y);
	int nTop = m_pSurfaces[SURFACE_HOTKEY].m_nHeight;
	HudSurface *pSurface = DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_TITLEBAR);
	nTop += pSurface->m_nHeight;

	int nCharacter = m_pShell->m_pWeaponMgr->GetCharacter();
	int nLeft = -ICON_SIZE;
	for(int i=0; i < NUM_CHARACTER_WEAPONS; i++)
	{
		int nItem = g_CharacterWeapons[nCharacter][i];
		if(nItem)
		{
			int nPicture = s_WeaponPictures[nItem];
			if(!m_pShell->m_pInventory->Find(nItem))
				nPicture++;
			pSurface = DrawSurface(x + nLeft, nTop + y, HUDDRAW_CENTER, nPicture);
		}
		nLeft += pSurface->m_nWidth;
	}

	int nWidth = pSurface->m_nWidth;
	nTop += pSurface->m_nHeight;
	DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_DETAIL);
	if(!m_pShell->m_pWeaponMgr)
		return;

	// The first and the last weapon do not use ammo.
	nLeft = nWidth - ICON_SIZE;
	for(i=1; i < NUM_CHARACTER_WEAPONS-1; i++)
	{
		int nItem = g_CharacterWeapons[nCharacter][i];
		if(nItem)
		{
			ClientWeapon *pWeapon = m_pShell->m_pWeaponMgr->Get(nItem);
			int nAmmo = 0;
			if(pWeapon)
				nAmmo = pWeapon->GetAmmo();
			DrawNumber(1, x + nLeft, nTop + y + 1, nAmmo, HUDDRAW_CENTER);
			nLeft += nWidth;
		}
	}
}


HudArmor::HudArmor(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_ArmorSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(432, 480 - m_nHeight, HUDPOS_CENTER);
	m_bOn = (char)g_pSettings->m_Group2220[2].m_fValue != 0;
	m_nCommand = COMMAND_HUD_ARMOR;
	m_nArmor = 0;
}


void HudArmor::Update(float fTime)
{
	if(!IsVisible())
		return;

	int x = 0, y = 0;
	GetPos(&x, &y);
	PlayerView *pView = g_NetClient.m_Views.Find(g_NetClient.m_nID);
	if(pView)
		m_nArmor = pView->m_dwFlags;

	int nTop = m_pSurfaces[SURFACE_HOTKEY].m_nHeight;
	HudSurface *pSurface = DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_TITLEBAR);
	nTop += pSurface->m_nHeight;

	int nCharacter = m_pShell->m_pWeaponMgr->GetCharacter();
	int nLeft = -ICON_SIZE;
	for(int i=0; i < NUM_ARMOR_PARTS; i++)
	{
		int nPicture = s_ArmorPictures[i];
		if(m_nArmor & s_ArmorFlags[i])
			nPicture += nCharacter + 1;
		pSurface = DrawSurface(x + nLeft, nTop + y, HUDDRAW_CENTER, nPicture);
		nLeft += pSurface->m_nWidth;
	}
	nTop += pSurface->m_nHeight;
	DrawSurface(x, nTop + y, HUDDRAW_CENTER, SURFACE_DETAIL);
}


HudScore::HudScore(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_ScoreSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(52, 0, HUDPOS_SCALEX);
	m_bOn = (char)g_pSettings->m_Group2220[5].m_fValue != 0;
	m_nCommand = COMMAND_HUD_SCORE;
}


void HudScore::Update(float fTime)
{
}


HudTime::HudTime(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_TimeSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(588, 0, HUDPOS_SCALEX);
	m_bOn = (char)g_pSettings->m_Group2220[6].m_fValue != 0;
	m_nCommand = COMMAND_HUD_TIME;
}


void HudTime::Command(char *pCommand, void *pData)
{
	if(stricmp(pCommand, "timer") == 0)
	{
		HudTimerData *pTimer = (HudTimerData*)pData;
		m_Timers[pTimer->m_nTimer].Start(pTimer->m_fDuration);
		m_Timers[pTimer->m_nTimer].SetMaxStep(9999.0f);
		m_Timers[pTimer->m_nTimer].Update(pTimer->m_fElapsed);
		m_Timers[pTimer->m_nTimer].SetMaxStep(0.1f);

		// The number of the timer is also the number of the state.
		int nTimer = pTimer->m_nTimer;
		if(nTimer >= 0 && nTimer <= 6)
		{
			HudChaos *pChaos = (HudChaos*)m_pMgr->m_pItems[HUD_CHAOS];
			if(pChaos)
				pChaos->SetState(nTimer);
		}
	}
	else
		HudItem::Command(pCommand, pData);
}


void HudTime::Update(float fTime)
{
}


// Gives 1 if the timer does not run.
float HudTime::GetFraction(int nTimer)
{
	if(nTimer >= NUM_HUDTIMERS)
		return 1.0f;
	return m_Timers[nTimer].IsActive() ? m_Timers[nTimer].GetFraction() : 1.0f;
}


void HudTime::Save(HMESSAGEWRITE hWrite)
{
	HudItem::Save(hWrite);
	for(int i=0; i < NUM_HUDTIMERS; i++)
		m_Timers[i].Save(hWrite);
}


void HudTime::Load(HMESSAGEREAD hRead)
{
	HudItem::Load(hRead);
	for(int i=0; i < NUM_HUDTIMERS; i++)
		m_Timers[i].Load(hRead);
}


HudStats::HudStats(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_StatsSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(0, m_nHeight / 2, HUDPOS_SCALEX);
	m_bOn = (char)g_pSettings->m_Group2220[9].m_fValue != 0;
	m_nCommand = COMMAND_HUD_STATS;
}


void HudStats::GetSize(int *pWidth, int *pHeight)
{
	int nPicture = SURFACE_BACKDROP;
	if(g_pClientShell->IsNetClient())
		nPicture = SURFACE_4;
	*pHeight = m_pSurfaces[nPicture].m_nHeight;
	*pWidth = m_pSurfaces[nPicture].m_nWidth;
}


void HudStats::Update(float fTime)
{
	if(!IsVisible())
		return;

	int x = 0, y = 0;
	GetPos(&x, &y);
	int nPicture = SURFACE_BACKDROP;
	if(g_pClientShell->IsNetClient())
		nPicture = SURFACE_4;
	DrawSurface(x, y, HUDDRAW_MIDDLE, nPicture);

	if(!g_pClientShell->IsNetClient())
	{
		DrawNumber(1, x + 60, y - 15, g_LevelStats.m_nSentPlayerKills, HUDDRAW_CENTER | HUDDRAW_MIDDLE);
		DrawNumber(1, x + 83, y - 15, g_LevelStats.m_nSentMaxKills, HUDDRAW_CENTER | HUDDRAW_MIDDLE);
		DrawNumber(1, x + 60, y - 6, g_LevelStats.m_nSentFoundItems, HUDDRAW_CENTER | HUDDRAW_MIDDLE);
		DrawNumber(1, x + 83, y - 6, g_LevelStats.m_nSentMaxItems, HUDDRAW_CENTER | HUDDRAW_MIDDLE);
		DrawNumber(1, x + 60, y + 3, g_LevelStats.m_nSentFoundSecrets, HUDDRAW_CENTER | HUDDRAW_MIDDLE);
		DrawNumber(1, x + 83, y + 3, g_LevelStats.m_nSentMaxSecrets, HUDDRAW_CENTER | HUDDRAW_MIDDLE);
		DrawNumber(1, x + 69, y + 12, g_LevelStats.m_nSentAccuracy, HUDDRAW_CENTER | HUDDRAW_MIDDLE);
	}
	else
	{
		PlayerView *pBest[BEST_PLAYERS] = {0, 0, 0, 0};
		for(PlayerViewItem *pItem = g_NetClient.m_Views.m_pFirst; pItem; pItem = pItem->m_pNext)
		{
			PlayerView *pView = &pItem->m_View;
			if(!pView)
				continue;

			for(int i=0; i < BEST_PLAYERS; i++)
			{
				if(!pBest[i] || pView->m_fScore > pBest[i]->m_fScore)
					break;
			}
			if(i == BEST_PLAYERS)
				continue;
			for(int j=BEST_PLAYERS-1; j > i; j--)
				pBest[j] = pBest[j-1];
			pBest[i] = pView;
		}

		int nTop = -15;
		for(PlayerView **ppView = pBest; nTop < 21; ppView++)
		{
			PlayerView *pView = *ppView;
			if(!pView)
				break;
			DrawNumber(1, x + 22, nTop + y, (int)pView->m_fScore, HUDDRAW_CENTER);
			DrawMax(1, x + 40, nTop + y, 100, pView->m_Name);
			nTop += 9;
		}
	}
}


HudTimers::HudTimers(int nID, HudMgr *pMgr) : HudItem(nID, pMgr)
{
	m_pSurfaces = s_TimerSurfaces;
	m_pFonts = g_HudFontList;
	LoadSurfaces();
	SetPos(640, m_nHeight / 2, HUDPOS_SCALEX);
	m_bOn = (char)g_pSettings->m_Group2220[9].m_fValue != 0;
	m_nCommand = COMMAND_HUD_STATS;
}


void HudTimers::GetSize(int *pWidth, int *pHeight)
{
	*pHeight = m_pSurfaces[SURFACE_BACKDROP].m_nHeight;
	*pWidth = m_pSurfaces[SURFACE_BACKDROP].m_nWidth;
}


void HudTimers::Update(float fTime)
{
	int x = 0, y = 0;
	GetPos(&x, &y);
	if(IsVisible())
		DrawSurface(x - m_nWidth, y, HUDDRAW_MIDDLE, SURFACE_BACKDROP);
	DrawTime(fTime);
	DrawScore(fTime);
}


// When the thousands are 0 and there are millions, this leaves out the
// thousands and does not add zeros.
void HudTimers::DrawScore(float fTime)
{
	if(!IsVisible())
		return;

	int x = 0, y = 0;
	GetPos(&x, &y);
	int nScore = m_pShell->m_dwFragLimit;
	int nThousands = nScore / 1000;
	int nMillions = nThousands / 1000;
	int nOnes = nScore % 1000;
	nThousands %= 1000;
	int nLeft = x - m_nWidth + 44;
	int nTop = y + 3;

	if(nMillions)
	{
		DrawFormat(1, nLeft, nTop, ALIGN_CENTER, "%3d", nMillions);
		nLeft += 10;
		DrawFormat(1, nLeft - 1, nTop, ALIGN_CENTER, ",");
	}
	else
		nLeft += 10;
	nLeft += 10;

	if(nThousands)
	{
		DrawFormat(1, nLeft, nTop, ALIGN_CENTER, nMillions ? "%03d" : "%3d", nThousands);
		nLeft += 10;
		DrawFormat(1, nLeft - 1, nTop, ALIGN_CENTER, ",");
	}
	else
		nLeft += 10;
	nLeft += 10;

	DrawFormat(1, nLeft, nTop, ALIGN_CENTER, nThousands ? "%03d" : "%3d", nOnes);
}


void HudTimers::Command(char *pCommand, void *pData)
{
	if(stricmp(pCommand, "timer") == 0)
	{
		HudTimerData *pTimer = (HudTimerData*)pData;
		m_Timers[pTimer->m_nTimer].Start(pTimer->m_fDuration);
		m_Timers[pTimer->m_nTimer].SetMaxStep(9999.0f);
		m_Timers[pTimer->m_nTimer].Update(pTimer->m_fElapsed);
		m_Timers[pTimer->m_nTimer].SetMaxStep(0.1f);

		// The number of the timer is also the number of the state.
		int nTimer = pTimer->m_nTimer;
		if(nTimer >= 0 && nTimer <= 6)
		{
			HudChaos *pChaos = (HudChaos*)m_pMgr->m_pItems[HUD_CHAOS];
			if(pChaos)
				pChaos->SetState(nTimer);
		}
	}
	else
		HudItem::Command(pCommand, pData);
}


void HudTimers::DrawTime(float fTime)
{
	float fMax = -1.0f;
	for(int i=0; i < NUM_HUDTIMERS; i++)
	{
		if(m_pShell->m_nState == STATE_PLAY)
			m_Timers[i].Update(fTime);
		if(m_Timers[i].IsActive())
		{
			float fDone = m_Timers[i].GetFraction();
			if(fDone > fMax)
				fMax = fDone;
		}
	}

	if(!IsVisible())
		return;

	int x = 0, y = 0;
	GetPos(&x, &y);
	int nTime = (int)(m_pShell->m_fLevelTime * 1000.0f);
	nTime /= 10;
	int nSeconds = nTime / 100;
	int nMinutes = nSeconds / 60;
	int nLeft = x - m_nWidth + 49;
	int nTop = y - 6;

	DrawFormat(1, nLeft, nTop, ALIGN_CENTER, "%02d", nMinutes / 60);
	nLeft += 9;
	DrawFormat(1, nLeft, nTop, ALIGN_CENTER, ":");
	nLeft += 9;
	DrawFormat(1, nLeft, nTop, ALIGN_CENTER, "%02d", nMinutes % 60);
	nLeft += 9;
	DrawFormat(1, nLeft, nTop, ALIGN_CENTER, ":");
	nLeft += 9;
	DrawFormat(1, nLeft, nTop, ALIGN_CENTER, "%02d", nSeconds % 60);
}


// Gives 1 if the timer does not run.
float HudTimers::GetFraction(int nTimer)
{
	if(nTimer >= NUM_HUDTIMERS)
		return 1.0f;
	return m_Timers[nTimer].IsActive() ? m_Timers[nTimer].GetFraction() : 1.0f;
}


void HudTimers::Unknown5(int p1)
{
	if(p1 != 6)
	{
		for(int i=0; i < NUM_HUDTIMERS; i++)
			m_Timers[i].SetActive(false);
	}
}


void HudTimers::Save(HMESSAGEWRITE hWrite)
{
	HudItem::Save(hWrite);
	for(int i=0; i < NUM_HUDTIMERS; i++)
		m_Timers[i].Save(hWrite);
}


void HudTimers::Load(HMESSAGEREAD hRead)
{
	HudItem::Load(hRead);
	for(int i=0; i < NUM_HUDTIMERS; i++)
		m_Timers[i].Load(hRead);
}
