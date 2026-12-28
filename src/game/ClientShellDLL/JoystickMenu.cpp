// JoystickMenu.cpp -- the settings of the joystick, and the actions of its parts.
//
// cshell.dll 0x20019440 to 0x2001ba90. The names are ours.

#include <stdio.h>
#include <stdarg.h>
#include "JoystickMenu.h"
#include "ActionNames.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "MenuSlider.h"
#include "Settings.h"
#include "StringTable.h"

// The menu that is open: the functions of the controls use it. 0x20128574
static JoystickMenu	*g_pJoystickMenu = 0;

static int	g_nLists[] = {JOYMENU_YAXISLOW, JOYMENU_YAXISHIGH, JOYMENU_XAXISLOW, JOYMENU_XAXISHIGH, JOYMENU_BUTTON0, JOYMENU_BUTTON1, JOYMENU_BUTTON2, JOYMENU_BUTTON3, JOYMENU_SLIDER0, JOYMENU_SLIDER1, JOYMENU_POVUP, JOYMENU_POVDOWN, JOYMENU_POVLEFT, JOYMENU_POVRIGHT};
static int	g_nSliders[] = {JOYMENU_DEADZONE, JOYMENU_SENSITIVITY};


void RunCommand(char *pFormat, ...)
{
	static char sCommand[1024];		// 0x20128174

	va_list args;
	va_start(args, pFormat);
	_vsnprintf(sCommand, sizeof(sCommand)-1, pFormat, args);
	va_end(args);
	g_pCommonLT->RunConsoleString(sCommand);
}


// The action for the other direction. Nothing uses this function. 0x20019470
int GetOppositeAction(int nAction)
{
	if(nAction == 1)
		return 0;
	if(nAction == 0)
		return 1;
	if(nAction == 3)
		return 4;
	if(nAction == 4)
		return 3;
	if(nAction == 20)
		return 21;
	if(nAction == 21)
		return 20;
	if(nAction == 22)
		return 23;
	if(nAction == 23)
		return 22;
	if(nAction == 14)
		return 13;
	return nAction == 13 ? 14 : NUM_ACTIONS;
}


// The list for the other direction of an axis. 0x200194f0
static int GetOppositeItem(int nItem)
{
	if(nItem == JOYMENU_YAXISLOW)
		return JOYMENU_YAXISHIGH;
	if(nItem == JOYMENU_YAXISHIGH)
		return JOYMENU_YAXISLOW;
	if(nItem == JOYMENU_XAXISLOW)
		return JOYMENU_XAXISHIGH;
	return nItem == JOYMENU_XAXISHIGH ? JOYMENU_XAXISLOW : NUM_JOYMENU_ITEMS;
}


int FindAction(char *pName)
{
	for(int i=0; i < NUM_ACTIONS; i++)
	{
		if(stricmp(pName, g_InputCommands[i]) == 0)
			return i;
	}
	return NUM_ACTIONS;
}


// The axis that has the action for one of its directions. 0x20019570
static char* GetAxisName(int nAction)
{
	if(nAction == 0 || nAction == 1)
		return "AxisForwardBackward";
	if(nAction == 22 || nAction == 23)
		return "AxisPitch";
	if(nAction == 3 || nAction == 4)
		return "AxisLeftRight";
	if(nAction == 20 || nAction == 21)
		return "AxisYaw";
	return 0;
}


static inline void SetAxis(char *pTrigger, char *pAxis)
{
	RunCommand("rangebind \"##joystick\" \"%s\" 0.0 0.0 \"%s\"", pTrigger, pAxis);
	RunCommand("rangescale \"##joystick\" \"%s\" 1.0 %.2f %.2f 0.0", pTrigger, -1.0, 1.0);
}


// True if the option is an axis. 0x200195c0
static bool BindAxis(MenuOptionList *pList, int nItem, char *pTrigger)
{
	char *pText = pList->GetText();

	if(stricmp(pText, "AxisYaw") == 0)
	{
		SetAxis(pTrigger, "AxisYaw");
		return true;
	}
	if(stricmp(pText, "AxisPitch") == 0)
	{
		SetAxis(pTrigger, "AxisPitch");
		return true;
	}
	if(stricmp(pText, "AxisLeftRight") == 0)
	{
		SetAxis(pTrigger, "AxisLeftRight");
		return true;
	}
	if(stricmp(pText, "AxisForwardBackward") == 0)
	{
		SetAxis(pTrigger, "AxisForwardBackward");
		return true;
	}
	return false;
}




static inline char* GetActionName(int nAction)
{
	return nAction < NUM_ACTIONS ? g_InputCommands[nAction] : "";
}


// One direction of an axis or of a slider. RETAIL BUG: the name of the axis
// can come from the action of the other direction, but the command always gets
// the axis of this action. Then the name is a null pointer. 0x20019690
static void BindRange(MenuOptionList *pList, int nItem, char *pTrigger, bool bSwap)
{
	RunCommand("rangebind \"##joystick\" \"%s\"", pTrigger);

	if(stricmp(pList->GetText(), "None") == 0)
		return;
	if(BindAxis(pList, nItem, pTrigger) == true)
		return;

	int nAction = FindAction(pList->GetText());
	char *pLow = GetActionName(nAction);
	MenuOptionList *pOther = g_pJoystickMenu->GetList(GetOppositeItem(nItem));
	int nOther = FindAction(pOther->GetText());
	char *pHigh = GetActionName(nOther);

	float fLow = -g_pSettings->m_Group0[11].GetFloat();
	float fHigh = g_pSettings->m_Group0[11].GetFloat();

	char *pAxis = GetAxisName(nAction);
	if(!pAxis)
		pAxis = GetAxisName(nOther);

	if(bSwap == true)
	{
		char *pTemp = pHigh;
		pHigh = pLow;
		pLow = pTemp;
	}

	if(pAxis)
		RunCommand("rangebind \"##joystick\" \"%s\" 0.0 0.0 \"%s\" %.2f %.2f \"%s\" %.2f %.2f \"%s\"", pTrigger, GetAxisName(nAction), -1.0, fLow, pLow, fHigh, 1.0, pHigh);
	else
		RunCommand("rangebind \"##joystick\" \"%s\" %.2f %.2f \"%s\" %.2f %.2f \"%s\"", pTrigger, -1.0, fLow, pLow, fHigh, 1.0, pHigh);

	RunCommand("rangescale \"##joystick\" \"%s\" 1.0 %.2f %.2f 0.0", pTrigger, -1.0, 1.0);
}


// 0x20019880
static void BindButton(MenuOptionList *pList, int nItem, char *pTrigger)
{
	RunCommand("rangebind \"##joystick\" \"%s\"", pTrigger);

	if(stricmp(pList->GetText(), "None") == 0)
		return;

	RunCommand("rangebind \"##joystick\" \"%s\" 0.0 0.0 \"%s\"", pTrigger, g_InputCommands[FindAction(pList->GetText())]);
}


// Nothing uses this function. 0x20019910
void BindFullRange(MenuOptionList *pList, int nItem, char *pTrigger)
{
	RunCommand("rangebind \"##joystick\" \"%s\"", pTrigger);

	if(stricmp(pList->GetText(), "None") == 0)
		return;

	RunCommand("rangebind \"##joystick\" \"%s\" 0.0 0.0 \"%s\"", pTrigger, g_InputCommands[FindAction(pList->GetText())]);
	RunCommand("rangescale \"##joystick\" \"%s\" 1.0 -1.0 1.0 0.0", pTrigger);
}


// The point-of-view switch gives an angle in 1/100 of a degree. One command
// sets the four directions. 0x200199b0
static void BindPov(MenuOptionList *pList, int nItem, char *pTrigger)
{
	char sPart[512];
	char sCommand[1024];

	RunCommand("rangebind \"##joystick\" \"%s\"", pTrigger);

	if(stricmp(pList->GetText(), "None") == 0)
		return;

	MenuOptionList *pUp = g_pJoystickMenu->GetList(JOYMENU_POVUP);
	MenuOptionList *pRight = g_pJoystickMenu->GetList(JOYMENU_POVRIGHT);
	MenuOptionList *pDown = g_pJoystickMenu->GetList(JOYMENU_POVDOWN);
	MenuOptionList *pLeft = g_pJoystickMenu->GetList(JOYMENU_POVLEFT);

	int nUp = FindAction(pUp->GetText());
	int nRight = FindAction(pRight->GetText());
	int nDown = FindAction(pDown->GetText());
	int nLeft = FindAction(pLeft->GetText());

	_snprintf(sCommand, sizeof(sCommand)-1, "rangebind \"##joystick\" \"%s\"", pTrigger);

	if(nUp < NUM_ACTIONS)
	{
		_snprintf(sPart, sizeof(sPart)-1, " %.2f %.2f \"%s\" %.2f %.2f \"%s\"", 35000.0, 36000.0, g_InputCommands[nUp], 0.0, 1000.0, g_InputCommands[nUp]);
		strcat(sCommand, sPart);
	}
	if(nRight < NUM_ACTIONS)
	{
		_snprintf(sPart, sizeof(sPart)-1, " %.2f %.2f \"%s\"", 8000.0, 10000.0, g_InputCommands[nRight]);
		strcat(sCommand, sPart);
	}
	if(nDown < NUM_ACTIONS)
	{
		_snprintf(sPart, sizeof(sPart)-1, " %.2f %.2f \"%s\"", 17000.0, 19000.0, g_InputCommands[nDown]);
		strcat(sCommand, sPart);
	}
	if(nLeft < NUM_ACTIONS)
	{
		_snprintf(sPart, sizeof(sPart)-1, " %.2f %.2f \"%s\"", 26000.0, 28000.0, g_InputCommands[nLeft]);
		strcat(sCommand, sPart);
	}

	RunCommand(sCommand);
}


static inline void RebindRange(int nItem, char *pTrigger, bool bSwap)
{
	MenuOptionList *pList = g_pJoystickMenu->GetList(nItem);
	BindRange(pList, nItem, pTrigger, bSwap);
}


// The new dead zone goes into the commands of each axis. 0x20019cf0
static void OnDeadZone(MenuSlider *pSlider)
{
	g_pSettings->SetFloat(SETTINGS_INPUT, 11, (pSlider->m_fValue / 100.0f) * 0.2f);
	RebindRange(JOYMENU_YAXISLOW, "##y-axis", false);
	RebindRange(JOYMENU_XAXISLOW, "##x-axis", false);
	RebindRange(JOYMENU_SLIDER0, "##Slider 0", false);
	RebindRange(JOYMENU_SLIDER0, "v-axis", false);
	RebindRange(JOYMENU_SLIDER1, "##Slider 1", false);
	RebindRange(JOYMENU_SLIDER1, "u-axis", false);
}


// 0x20019de0
static void OnSensitivity(MenuSlider *pSlider)
{
	g_pSettings->SetFloat(SETTINGS_INPUT, 12, pSlider->m_fValue * 3.0f);
}


// Nothing uses these two functions.
// 0x20019e10
void OnInvert(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_INPUT, 5, pCheckBox->m_bChecked);
}


// 0x20019e40
void OnLook(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_INPUT, 4, pCheckBox->m_bChecked);
}


// 0x20019e70
static void OnYAxisLow(MenuOptionList *pList)
{
	BindRange(pList, JOYMENU_YAXISLOW, "##y-axis", false);
}


// 0x20019e90
static void OnYAxisHigh(MenuOptionList *pList)
{
	BindRange(pList, JOYMENU_YAXISHIGH, "##y-axis", true);
}


// 0x20019eb0
static void OnXAxisLow(MenuOptionList *pList)
{
	BindRange(pList, JOYMENU_XAXISLOW, "##x-axis", false);
}


// 0x20019ed0
static void OnXAxisHigh(MenuOptionList *pList)
{
	BindRange(pList, JOYMENU_XAXISHIGH, "##x-axis", true);
}


// 0x20019ef0
static void OnButton0(MenuOptionList *pList)
{
	BindButton(pList, JOYMENU_BUTTON0, "##joybutton 0");
}


// 0x20019f10
static void OnButton1(MenuOptionList *pList)
{
	BindButton(pList, JOYMENU_BUTTON1, "##joybutton 1");
}


// 0x20019f30
static void OnButton2(MenuOptionList *pList)
{
	BindButton(pList, JOYMENU_BUTTON2, "##joybutton 2");
}


// 0x20019f50
static void OnButton3(MenuOptionList *pList)
{
	BindButton(pList, JOYMENU_BUTTON3, "##joybutton 3");
}


// 0x20019f70
static void OnSlider0(MenuOptionList *pList)
{
	BindRange(pList, JOYMENU_SLIDER0, "##Slider 0", true);
	BindRange(pList, JOYMENU_SLIDER0, "v-axis", true);
}


// 0x20019fa0
static void OnSlider1(MenuOptionList *pList)
{
	BindRange(pList, JOYMENU_SLIDER1, "##Slider 1", true);
	BindRange(pList, JOYMENU_SLIDER1, "u-axis", true);
}


// 0x20019fd0
static void OnPovUp(MenuOptionList *pList)
{
	BindPov(pList, JOYMENU_POVUP, "##pov 0");
}


// 0x20019ff0
static void OnPovDown(MenuOptionList *pList)
{
	BindPov(pList, JOYMENU_POVDOWN, "##pov 0");
}


// 0x2001a010
static void OnPovLeft(MenuOptionList *pList)
{
	BindPov(pList, JOYMENU_POVLEFT, "##pov 0");
}


// 0x2001a030
static void OnPovRight(MenuOptionList *pList)
{
	BindPov(pList, JOYMENU_POVRIGHT, "##pov 0");
}


void FillActionList(MenuOptionList *pList, OptionChangeFn pfnChange, int nFlags)
{
	pList->AddOption("None");

	if(nFlags & ACTION_AXIS)
	{
		pList->AddOption("AxisYaw");
		pList->AddOption("AxisPitch");
		pList->AddOption("AxisLeftRight");
		pList->AddOption("AxisForwardBackward");
	}

	for(int i=0; i < NUM_ACTIONS; i++)
	{
		if(g_nActionFlags[i] & nFlags)
			pList->AddOption(g_InputCommands[i]);
	}

	pList->m_pfnChange = pfnChange;
	pList->SetValue(0);
}


MenuOptionList* JoystickMenu::GetList(int nItem)
{
	if(nItem >= NUM_JOYMENU_ITEMS)
		return 0;
	return (MenuOptionList*)m_pItems[nItem];
}


JoystickMenu::JoystickMenu()
{
	m_nButton = 0;
	m_nItems = NUM_JOYMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


JoystickMenu::~JoystickMenu()
{
	JoystickMenu::Term();
}


void JoystickMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pFont = &pMenuMgr->m_Font;
	m_pBoldFont = &pMenuMgr->m_BoldFont;
	m_pCursor = pMenuMgr->m_pCursor;
	for(int i=0; i < sizeof(m_pItems) / sizeof(m_pItems[0]); i++)
		m_pItems[i] = 0;
}


void JoystickMenu::Load()
{
	Term();
	g_pJoystickMenu = this;
	Menu::Load();

	m_nButton = 0;

	m_pItems[JOYMENU_DEADZONE] = new MenuSlider;
	m_pItems[JOYMENU_SENSITIVITY] = new MenuSlider;
	m_pItems[JOYMENU_YAXISLOW] = new MenuOptionList;
	m_pItems[JOYMENU_YAXISHIGH] = new MenuOptionList;
	m_pItems[JOYMENU_XAXISLOW] = new MenuOptionList;
	m_pItems[JOYMENU_XAXISHIGH] = new MenuOptionList;
	m_pItems[JOYMENU_BUTTON0] = new MenuOptionList;
	m_pItems[JOYMENU_BUTTON1] = new MenuOptionList;
	m_pItems[JOYMENU_BUTTON2] = new MenuOptionList;
	m_pItems[JOYMENU_BUTTON3] = new MenuOptionList;
	m_pItems[JOYMENU_SLIDER0] = new MenuOptionList;
	m_pItems[JOYMENU_SLIDER1] = new MenuOptionList;
	m_pItems[JOYMENU_POVUP] = new MenuOptionList;
	m_pItems[JOYMENU_POVDOWN] = new MenuOptionList;
	m_pItems[JOYMENU_POVLEFT] = new MenuOptionList;
	m_pItems[JOYMENU_POVRIGHT] = new MenuOptionList;
	m_pItems[JOYMENU_BACK] = new MenuControl;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	m_pItems[JOYMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", "menu/back_s.pcx");
	m_pItems[JOYMENU_BACK]->SetLeft(543);
	m_pItems[JOYMENU_BACK]->SetTop(431);
	m_pItems[JOYMENU_BACK]->SetToolTip(GetTableString(38));

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[JOYMENU_DEADZONE];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(110);
		pItem->SetText(GetTableString(553));
		float fValue = g_pSettings->m_Group0[11].GetFloat() * 500.0f;
		if(fValue > 100.0f)
			fValue = 100.0f;
		pItem->SetValue(fValue);
		pItem->SetToolTip(GetTableString(554));
		pItem->m_pfnChange = OnDeadZone;
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[JOYMENU_SENSITIVITY];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(150);
		pItem->SetText(GetTableString(628));
		float fValue = g_pSettings->m_Group0[12].GetFloat() * 0.33333334f;
		if(fValue > 100.0f)
			fValue = 100.0f;
		pItem->SetValue(fValue);
		pItem->m_pfnChange = OnSensitivity;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_YAXISLOW];
		pItem->LoadList(GetTableString(559), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_AXIS);
		pItem->m_nX = 188;
		pItem->m_nY = 190;
		pItem->SetToolTip(GetTableString(560));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_YAXISHIGH];
		pItem->LoadList(GetTableString(561), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_AXIS);
		pItem->m_nX = 188;
		pItem->m_nY = 230;
		pItem->SetToolTip(GetTableString(562));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_XAXISLOW];
		pItem->LoadList(GetTableString(563), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_AXIS);
		pItem->m_nX = 188;
		pItem->m_nY = 270;
		pItem->SetToolTip(GetTableString(563));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_XAXISHIGH];
		pItem->LoadList(GetTableString(565), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_AXIS);
		pItem->m_nX = 188;
		pItem->m_nY = 310;
		pItem->SetToolTip(GetTableString(566));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_BUTTON0];
		pItem->LoadList(GetTableString(567), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_BUTTON);
		pItem->m_nX = 188;
		pItem->m_nY = 350;
		pItem->SetToolTip(GetTableString(568));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_BUTTON1];
		pItem->LoadList(GetTableString(569), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_BUTTON);
		pItem->m_nX = 188;
		pItem->m_nY = 390;
		pItem->SetToolTip(GetTableString(568));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_BUTTON2];
		pItem->LoadList(GetTableString(570), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_BUTTON);
		pItem->m_nX = 410;
		pItem->m_nY = 110;
		pItem->SetToolTip(GetTableString(568));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_BUTTON3];
		pItem->LoadList(GetTableString(571), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_BUTTON);
		pItem->m_nX = 410;
		pItem->m_nY = 150;
		pItem->SetToolTip(GetTableString(568));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_SLIDER0];
		pItem->LoadList(GetTableString(574), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_AXIS | ACTION_BUTTON | ACTION_SLIDER);
		pItem->m_nX = 410;
		pItem->m_nY = 190;
		pItem->SetToolTip(GetTableString(575));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_SLIDER1];
		pItem->LoadList(GetTableString(576), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_AXIS | ACTION_BUTTON | ACTION_SLIDER);
		pItem->m_nX = 410;
		pItem->m_nY = 230;
		pItem->SetToolTip(GetTableString(577));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_POVUP];
		pItem->LoadList(GetTableString(578), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_BUTTON);
		pItem->m_nX = 410;
		pItem->m_nY = 270;
		pItem->SetToolTip(GetTableString(579));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_POVDOWN];
		pItem->LoadList(GetTableString(580), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_BUTTON);
		pItem->m_nX = 410;
		pItem->m_nY = 310;
		pItem->SetToolTip(GetTableString(581));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_POVLEFT];
		pItem->LoadList(GetTableString(582), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_BUTTON);
		pItem->m_nX = 410;
		pItem->m_nY = 350;
		pItem->SetToolTip(GetTableString(583));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[JOYMENU_POVRIGHT];
		pItem->LoadList(GetTableString(584), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillActionList(pItem, 0, ACTION_BUTTON);
		pItem->m_nX = 410;
		pItem->m_nY = 390;
		pItem->SetToolTip(GetTableString(585));
	}

	ReadBindings();
}


void JoystickMenu::Term()
{
	SetBindings();
	Menu::Term();

	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i])
		{
			m_pItems[i]->Term();
			if(m_pItems[i])
			{
				delete m_pItems[i];
				m_pItems[i] = 0;
			}
		}
	}
}


void JoystickMenu::SetBindings()
{
	if(m_pItems[JOYMENU_YAXISLOW])
		OnYAxisLow((MenuOptionList*)m_pItems[JOYMENU_YAXISLOW]);
	if(m_pItems[JOYMENU_YAXISHIGH])
		OnYAxisHigh((MenuOptionList*)m_pItems[JOYMENU_YAXISHIGH]);
	if(m_pItems[JOYMENU_XAXISLOW])
		OnXAxisLow((MenuOptionList*)m_pItems[JOYMENU_XAXISLOW]);
	if(m_pItems[JOYMENU_XAXISHIGH])
		OnXAxisHigh((MenuOptionList*)m_pItems[JOYMENU_XAXISHIGH]);
	if(m_pItems[JOYMENU_BUTTON0])
		OnButton0((MenuOptionList*)m_pItems[JOYMENU_BUTTON0]);
	if(m_pItems[JOYMENU_BUTTON1])
		OnButton1((MenuOptionList*)m_pItems[JOYMENU_BUTTON1]);
	if(m_pItems[JOYMENU_BUTTON2])
		OnButton2((MenuOptionList*)m_pItems[JOYMENU_BUTTON2]);
	if(m_pItems[JOYMENU_BUTTON3])
		OnButton3((MenuOptionList*)m_pItems[JOYMENU_BUTTON3]);
	if(m_pItems[JOYMENU_SLIDER0])
		OnSlider0((MenuOptionList*)m_pItems[JOYMENU_SLIDER0]);
	if(m_pItems[JOYMENU_SLIDER1])
		OnSlider1((MenuOptionList*)m_pItems[JOYMENU_SLIDER1]);
	if(m_pItems[JOYMENU_POVUP])
		OnPovUp((MenuOptionList*)m_pItems[JOYMENU_POVUP]);
	if(m_pItems[JOYMENU_POVDOWN])
		OnPovDown((MenuOptionList*)m_pItems[JOYMENU_POVDOWN]);
	if(m_pItems[JOYMENU_POVLEFT])
		OnPovLeft((MenuOptionList*)m_pItems[JOYMENU_POVLEFT]);
	if(m_pItems[JOYMENU_POVRIGHT])
		OnPovRight((MenuOptionList*)m_pItems[JOYMENU_POVRIGHT]);
}


void JoystickMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void JoystickMenu::Update()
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


bool JoystickMenu::IsMouseOverItem()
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


bool JoystickMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


void JoystickMenu::OnSliderKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nSliders) / sizeof(g_nSliders[0])); i++)
	{
		if(g_nSliders[i] == m_nButton)
			m_pItems[g_nSliders[i]]->OnKey(nKey, bFirst);
	}
}


bool JoystickMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		OnListKey(nKey, bFirst);
		OnSliderKey(nKey, bFirst);

		if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
		{
			m_pMenuMgr->SetMenu(m_pParent);
			Term();
		}

		if(nKey == VK_UP)
		{
			m_pItems[m_nButton]->SetHighlight(false, false);
			m_nButton--;
			if(m_nButton < 0)
				m_nButton = m_nItems-1;
			m_pItems[m_nButton]->SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_pItems[m_nButton]->SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= m_nItems)
				m_nButton = 0;
			m_pItems[m_nButton]->SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
		{
			m_pItems[m_nButton]->OnClick(true);
			if(m_nButton == JOYMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
	}
	return true;
}


void JoystickMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


// RETAIL BUG: if the binding has no action, pLast is 0.
bool JoystickMenu::SelectAxisAction(MenuOptionList *pList, DeviceBinding *pBindings, char *pName, bool bHigh)
{
	DeviceBinding *pBinding = pBindings;
	while(pBinding)
	{
		if(stricmp(pName, pBinding->strRealName) == 0 || stricmp(pName, pBinding->strTriggerName) == 0)
		{
			GameAction *pAction = pBinding->pActionHead;
			GameAction *pLast = 0;
			while(pAction)
			{
				if(!bHigh)
				{
					if(pAction->nRangeLow < 0.0f)
						break;
				}
				else if(bHigh == true)
				{
					if(pAction->nRangeHigh > 0.0f)
						break;
				}
				// The actions of an axis have small numbers.
				if(pAction->nActionCode <= -10000)
					pLast = pAction;
				pAction = pAction->pNext;
			}
			if(!pAction)
				pAction = pLast;
#ifdef KISSSRC_MODERN
			if(!pAction)
				return false;
#endif

			for(int i=0; i < pList->m_nOptions; i++)
				{
					if(stricmp(pList->m_Options.GetText(i), pAction->strActionName) == 0)
					{
						pList->SetValue(i);
						return true;
					}
				}
		}
		pBinding = pBinding->pNext;
	}
	return false;
}


bool JoystickMenu::SelectAction(MenuOptionList *pList, DeviceBinding *pBindings, char *pName)
{
	DeviceBinding *pBinding = pBindings;
	while(pBinding)
	{
		if(stricmp(pName, pBinding->strRealName) == 0 || stricmp(pName, pBinding->strTriggerName) == 0)
		{
			GameAction *pAction = pBinding->pActionHead;
			for(int i=0; i < pList->m_nOptions; i++)
				{
					if(stricmp(pList->m_Options.GetText(i), pAction->strActionName) == 0)
					{
						pList->SetValue(i);
						return true;
					}
				}
		}
		pBinding = pBinding->pNext;
	}
	return false;
}


bool JoystickMenu::SelectAction2(MenuOptionList *pList, DeviceBinding *pBindings, char *pName)
{
	DeviceBinding *pBinding = pBindings;
	while(pBinding)
	{
		if(stricmp(pName, pBinding->strRealName) == 0 || stricmp(pName, pBinding->strTriggerName) == 0)
		{
			GameAction *pAction = pBinding->pActionHead;
			for(int i=0; i < pList->m_nOptions; i++)
				{
					if(stricmp(pList->m_Options.GetText(i), pAction->strActionName) == 0)
					{
						pList->SetValue(i);
						return true;
					}
				}
		}
		pBinding = pBinding->pNext;
	}
	return false;
}


bool JoystickMenu::SelectRangeAction(MenuOptionList *pList, DeviceBinding *pBindings, char *pName, float fLow, float fHigh)
{
	DeviceBinding *pBinding = pBindings;
	while(pBinding)
	{
		if(stricmp(pName, pBinding->strRealName) == 0 || stricmp(pName, pBinding->strTriggerName) == 0)
		{
			GameAction *pAction = pBinding->pActionHead;
			while(pAction)
			{
				if(pAction->nRangeLow >= fLow && pAction->nRangeHigh <= fHigh)
					break;
				pAction = pAction->pNext;
			}
			if(pAction)
			{
				for(int i=0; i < pList->m_nOptions; i++)
					{
						if(stricmp(pList->m_Options.GetText(i), pAction->strActionName) == 0)
						{
							pList->SetValue(i);
							return true;
						}
					}
			}
		}
		pBinding = pBinding->pNext;
	}
	return false;
}


void JoystickMenu::ReadBindings()
{
	DeviceBinding *pBindings = g_pClientDE->GetDeviceBindings(DEVICETYPE_JOYSTICK);

	SelectAxisAction((MenuOptionList*)m_pItems[JOYMENU_YAXISLOW], pBindings, "##y-axis", false);
	SelectAxisAction((MenuOptionList*)m_pItems[JOYMENU_YAXISHIGH], pBindings, "##y-axis", true);
	SelectAxisAction((MenuOptionList*)m_pItems[JOYMENU_XAXISLOW], pBindings, "##x-axis", false);
	SelectAxisAction((MenuOptionList*)m_pItems[JOYMENU_XAXISHIGH], pBindings, "##x-axis", true);
	SelectAction((MenuOptionList*)m_pItems[JOYMENU_BUTTON0], pBindings, "##joybutton 0");
	SelectAction((MenuOptionList*)m_pItems[JOYMENU_BUTTON1], pBindings, "##joybutton 1");
	SelectAction((MenuOptionList*)m_pItems[JOYMENU_BUTTON2], pBindings, "##joybutton 2");
	SelectAction((MenuOptionList*)m_pItems[JOYMENU_BUTTON3], pBindings, "##joybutton 3");
	SelectAxisAction((MenuOptionList*)m_pItems[JOYMENU_SLIDER0], pBindings, "##Slider 0", true);
	SelectAxisAction((MenuOptionList*)m_pItems[JOYMENU_SLIDER0], pBindings, "v-axis", true);
	SelectAxisAction((MenuOptionList*)m_pItems[JOYMENU_SLIDER1], pBindings, "##Slider 1", true);
	SelectAxisAction((MenuOptionList*)m_pItems[JOYMENU_SLIDER1], pBindings, "u-axis", true);
	SelectRangeAction((MenuOptionList*)m_pItems[JOYMENU_POVUP], pBindings, "##pov 0", 35000.0f, 36000.0f);
	SelectRangeAction((MenuOptionList*)m_pItems[JOYMENU_POVUP], pBindings, "##pov 0", 0.0f, 1000.0f);
	SelectRangeAction((MenuOptionList*)m_pItems[JOYMENU_POVRIGHT], pBindings, "##pov 0", 8000.0f, 10000.0f);
	SelectRangeAction((MenuOptionList*)m_pItems[JOYMENU_POVDOWN], pBindings, "##pov 0", 17000.0f, 19000.0f);
	SelectRangeAction((MenuOptionList*)m_pItems[JOYMENU_POVLEFT], pBindings, "##pov 0", 26000.0f, 28000.0f);

	g_pClientDE->FreeDeviceBindings(pBindings);
}


void JoystickMenu::Apply()
{
	Term();
}
