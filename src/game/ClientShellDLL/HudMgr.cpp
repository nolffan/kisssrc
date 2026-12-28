// HudMgr.cpp -- the numbers and the pictures on the screen during the game.
//
// cshell.dll 0x2009f5b0 to 0x2009fef7. The names are ours.

#include <string.h>
#include "HudMgr.h"
#include "ClientShell.h"
#include "DisplayMgr.h"
#include "HudInfo.h"
#include "HudInventory.h"
#include "HudItems.h"
#include "Sound.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/space.h"
#endif

typedef char CheckHudMgr[sizeof(HudMgr) == 0x11c ? 1 : -1];

#define NUM_HUDLAYOUTS		6

#define ITEM_BIT(n)			(1 << (n))

// The items that the keys "more" and "less" show. The constructor adds the
// items of the entries before.
struct HudLayout
{
	DDWORD		m_nItems;			// +0x00: ITEM_BIT
	int			m_nCount;			// +0x04
};

static HudLayout s_Layouts[NUM_HUDLAYOUTS] =		// 0x20113530
{
	{0, 0},
	{ITEM_BIT(HUD_HEALTH) | ITEM_BIT(HUD_AMMO), 2},
	{ITEM_BIT(HUD_CLUE) | ITEM_BIT(HUD_CHAOS), 2},
	{ITEM_BIT(HUD_WEAPONS) | ITEM_BIT(HUD_ARMOR), 2},
	{ITEM_BIT(HUD_STATS) | ITEM_BIT(HUD_TIMERS), 2},
	{ITEM_BIT(HUD_INVENTORY), 1}
};

struct ShortKeyName
{
	char		*m_pName;			// +0x00: NULL ends the list
	char		*m_pShort;			// +0x04
};

static ShortKeyName s_ShortNames[] =				// 0x20113f60
{
	{"Button 0", "Btn 0"},
	{"Button 1", "Btn 1"},
	{"Left Alt", "Lf Alt"},
	{"Right Alt", "Rt Alt"},
	{"Numpad 1", "Num 1"},
	{"Numpad 2", "Num 2"},
	{"Numpad 3", "Num 3"},
	{"Numpad 4", "Num 4"},
	{"Numpad 5", "Num 5"},
	{"Numpad 6", "Num 6"},
	{"Numpad 7", "Num 7"},
	{"Numpad 8", "Num 8"},
	{"Numpad 9", "Num 9"},
	{"Numpad +", "Num +"},
	{"Numpad -", "Num -"},
	{"Numpad *", "Num *"},
	{"Numpad /", "Num /"},
	{"Up Arrow", "Num 1"},
	{"Left Arrow", "Num 1"},
	{"Down Arrow", "Num 1"},
	{"Right Arrow", "Num 1"},
	{"Backspace", "Bkspc"},
	{"Left Ctrl", "Lf Ctl"},
	{"Right Ctrl", "Rt Ctl"},
	{"Left Shift", "Lf Shf"},
	{"Right Shift", "Rt Shf"},
	{"CapsLock", "CapLck"},
	{0, 0}
};


HudMgr::HudMgr()
{
	for(int j=0; j < NUM_HUDITEMS; j++)
		m_pItems[j] = 0;

	// This adds the bits to the count, not the count.
	for(int i=1; i < NUM_HUDLAYOUTS; i++)
	{
		s_Layouts[i].m_nItems |= s_Layouts[i-1].m_nItems;
		s_Layouts[i].m_nCount += s_Layouts[i-1].m_nItems;
	}

	g_pCommonLT->SetConVar2("raven", "1", 0);
}


HudMgr::~HudMgr()
{
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		if(m_pItems[i])
		{
			delete m_pItems[i];
			m_pItems[i] = 0;
		}
	}
}


void HudMgr::Init(CClientShell *pShell)
{
#ifdef KISSSRC_MODERN
	MODERN_HUD

#endif
	m_pShell = pShell;
	m_bEnabled = true;
	m_bOn = true;
	m_pDisplay = pShell->m_pDisplay;
	g_HudFonts.SetDisplay(pShell->m_pDisplay);
	memset(m_pItems, 0, sizeof(m_pItems));

	m_pItems[HUD_HEALTH] = new HudHealth(HUD_HEALTH, this);
	m_pItems[HUD_AMMO] = new HudAmmo(HUD_AMMO, this);
	m_pItems[HUD_INVENTORY] = new HudInventory(HUD_INVENTORY, this);
	m_pItems[HUD_WEAPONS] = new HudWeapons(HUD_WEAPONS, this);
	m_pItems[HUD_ARMOR] = new HudArmor(HUD_ARMOR, this);
	m_pItems[HUD_CHAOS] = new HudChaos(HUD_CHAOS, this);
	m_pItems[HUD_CLUE] = new HudClue(HUD_CLUE, this);
	m_pItems[HUD_STATS] = new HudStats(HUD_STATS, this);
	m_pItems[HUD_TIMERS] = new HudTimers(HUD_TIMERS, this);
	m_pItems[HUD_INFO] = new HudInfo(HUD_INFO, this);

	m_nLayout = FindLayout();
}


void HudMgr::Update(float fTime)
{
#ifdef KISSSRC_MODERN
	MODERN_HUD

#endif
	if(!IsOn())
		return;

	HSURFACE hScreen = m_pDisplay->m_hScreen;
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		HudItem *pItem = m_pItems[i];
		if(!pItem)
			continue;

		pItem->m_hScreen = hScreen;
		pItem->Update(fTime);
		if(pItem->CanAutoHide())
		{
			if(pItem->m_HideTimer.IsDone(fTime))
				pItem->Command("toggle", 0);
		}
		if(pItem->m_nSlide)
			pItem->UpdateSlide(fTime);
	}
}


void HudMgr::Draw(float fTime)
{
#ifdef KISSSRC_MODERN
	MODERN_HUD

#endif
	if(!IsOn())
		return;

	HSURFACE hScreen = m_pDisplay->m_hScreen;
	int nWidth = m_pDisplay->m_nWidth;
	int nHeight = m_pDisplay->m_nHeight;
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		if(!m_pItems[i])
			continue;

		m_pItems[i]->m_hScreen = hScreen;
		m_pItems[i]->m_nScreenWidth = nWidth;
		m_pItems[i]->m_nScreenHeight = nHeight;
		if(m_pItems[i]->IsVisible() && m_pItems[i]->m_bEnabled)
			m_pItems[i]->Draw(fTime);
	}
}


// Gets the names of the keys that show the items.
void HudMgr::ReadKeys()
{
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		HudItem *pItem = m_pItems[i];
		if(!pItem)
			continue;

		char *pName = g_pClientDE->GetCommandObjectName(pItem->m_nCommand);
		if(pName)
		{
			for(ShortKeyName *pShort = s_ShortNames; pShort->m_pName; pShort++)
			{
				if(stricmp(pName, pShort->m_pName) == 0)
				{
					pName = pShort->m_pShort;
					break;
				}
			}
			strncpy(pItem->m_Key, pName, sizeof(pItem->m_Key) - 1);
		}
		else
			pItem->m_Key[0] = 0;
	}
}


void HudMgr::Enable(bool bEnable)
{
	m_bEnabled = bEnable;
}


void HudMgr::Command(int nItem, char *pCommand)
{
	Command(nItem, pCommand, 0);
}


void HudMgr::Command(int nItem, char *pCommand, void *pData)
{
#ifdef KISSSRC_MODERN
	MODERN_HUD

#endif
	if(!m_bEnabled)
		return;
	if(m_pItems[nItem])
		m_pItems[nItem]->Command(pCommand, pData);
}


bool HudMgr::IsOn()
{
	return m_bOn;
}


void HudMgr::SetOn(bool bOn)
{
	m_bOn = bOn;
}


void HudMgr::ShowMore()
{
	if(m_nLayout == -1)
	{
		int nCount;
		m_nLayout = FindNearestLayout(&nCount);
		if(nCount != s_Layouts[m_nLayout].m_nCount)
			m_nLayout--;
	}

	if(m_nLayout < NUM_HUDLAYOUTS-1)
	{
		m_nLayout++;
		SoundInfo sound;
		sound.PlayLocalVolume("sounds/menu/hudchangeon.wav", 0, 100, 0);
	}
	SetLayout();
}


void HudMgr::ShowLess()
{
	if(m_nLayout == -1)
	{
		int nCount;
		m_nLayout = FindNearestLayout(&nCount);
	}

	if(m_nLayout > 0)
	{
		m_nLayout--;
		SoundInfo sound;
		sound.PlayLocalVolume("sounds/menu/hudchangeoff.wav", 0, 100, 0);
	}
	SetLayout();
}


// The layout that has the most items of those on the screen, or -1. pCount
// gets the number of these items.
int HudMgr::FindNearestLayout(int *pCount)
{
	DDWORD nItems = 0;
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		if(m_pItems[i] && m_pItems[i]->m_bOn)
			nItems |= ITEM_BIT(i);
	}

	int nMax = 0;
	int nLayout = -1;
	for(i=0; i < NUM_HUDLAYOUTS; i++)
	{
		DDWORD nSame = s_Layouts[i].m_nItems & nItems;
		DDWORD nBit = 1;
		if(nSame)
		{
			*pCount = 0;
			for(int j=0; j < NUM_HUDITEMS; j++)
			{
				if(nSame & nBit)
					(*pCount)++;
				nBit <<= 1;
			}
			if(*pCount > nMax)
			{
				nLayout = i;
				nMax = *pCount;
			}
		}
	}

	*pCount = nMax;
	return nLayout;
}


// The layout that has the same items as the screen, or -1.
int HudMgr::FindLayout()
{
	DDWORD nItems = 0;
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		if(m_pItems[i] && m_pItems[i]->m_bOn)
			nItems |= ITEM_BIT(i);
	}

	for(i=0; i < NUM_HUDLAYOUTS; i++)
	{
		if(s_Layouts[i].m_nItems == nItems)
			return i;
	}
	return -1;
}


void HudMgr::SetLayout()
{
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		if(!m_pItems[i])
			continue;

		char *pCommand = (i == HUD_INVENTORY) ? "autohide" : "toggle";
		if(s_Layouts[m_nLayout].m_nItems & ITEM_BIT(i))
		{
			if(!m_pItems[i]->m_bOn)
				m_pItems[i]->Command(pCommand, 0);
		}
		else
		{
			if(m_pItems[i]->m_bOn)
				m_pItems[i]->Command(pCommand, 0);
		}
	}
}


void HudMgr::Unknown9fd70(int p1)
{
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		if(m_pItems[i])
			m_pItems[i]->Unknown5(p1);
	}
}


// True if an item of the bottom of the screen is on.
bool HudMgr::IsVisible()
{
	return (m_pItems[HUD_HEALTH]->IsVisible() | m_pItems[HUD_AMMO]->IsVisible() |
		m_pItems[HUD_WEAPONS]->IsVisible() | m_pItems[HUD_ARMOR]->IsVisible() |
		m_pItems[HUD_CLUE]->IsVisible() | m_pItems[HUD_CHAOS]->IsVisible()) != 0;
}


void HudMgr::Save(HMESSAGEWRITE hWrite)
{
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		if(m_pItems[i])
			m_pItems[i]->Save(hWrite);
	}
}


void HudMgr::Load(HMESSAGEREAD hRead)
{
#ifdef KISSSRC_MODERN
	MODERN_HUD

#endif
	for(int i=0; i < NUM_HUDITEMS; i++)
	{
		if(m_pItems[i])
			m_pItems[i]->Load(hRead);
	}
}
