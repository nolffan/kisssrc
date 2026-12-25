// KeysMenu.cpp -- the menu of the keys.
//
// cshell.dll 0x2001ba90 to 0x2001ccb0. The names are ours.

#include <windows.h>
#include <stdio.h>
#include "KeysMenu.h"
#include "ActionNames.h"
#include "KeyBindings.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "Settings.h"
#include "StringTable.h"


KeysMenu::KeysMenu()
{
	m_nButton = 0;
	m_nItems = NUM_KEYSMENU_ITEMS;
	m_bWait = false;
}


KeysMenu::~KeysMenu()
{
	KeysMenu::Term();
}


void KeysMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_nFrames = pDisplay->m_nBuffers;
	m_pCursor = pMenuMgr->m_pCursor;
	m_pBindings = &pMenuMgr->m_KeyBindings;

	for(int i=0; i < NUM_KEYSMENU_ITEMS; i++)
		m_Items[i].Init(pClientDE, pMenuMgr, pDisplay);
	m_List.Init(pClientDE, pMenuMgr, pDisplay, 188, 154, 17, 28, true, true);
}


void KeysMenu::GetTriggerText(KeyAction *pAction, char *pText, int nLen)
{
	char sName[0x100];
	int nTriggers = 0;
	LinkedList<KeyTrigger>::Node *pNode = pAction->m_Triggers.m_pHead;

	memset(pText, 0, nLen);
	for(; pNode; pNode=pNode->m_pNext)
	{
		KeyTrigger *pTrigger = pNode->m_pItem;

		if(pTrigger->m_nDevice == DEVICETYPE_MOUSE)
		{
			if(stricmp(pTrigger->m_TriggerName, GetTableString(203)) == 0)
				strcpy(sName, GetTableString(206));
			else if(stricmp(pTrigger->m_TriggerName, GetTableString(204)) == 0)
				strcpy(sName, GetTableString(207));
			else if(stricmp(pTrigger->m_TriggerName, GetTableString(205)) == 0)
				strcpy(sName, GetTableString(208));
			else
				strcpy(sName, pTrigger->m_TriggerName);
		}
		else if(pTrigger->m_nDevice == DEVICETYPE_JOYSTICK)
			continue;
		else
			strcpy(sName, pTrigger->m_TriggerName);

		if((int)(strlen(pText) + strlen(sName) + 2) >= nLen)
			break;
		if(nTriggers > 0)
			strcat(pText, ", ");
		strcat(pText, sName);
		nTriggers++;
	}
}


// 0x2001bdd0
static bool IsActionInGroup(int nAction, int nGroup)
{
	int nFlags = g_nActionGroups[nAction];

	if(!(g_ActionGroups[nGroup].m_nFlag & nFlags) || (nFlags & ACTIONGROUP_HIDDEN))
		return false;
	if(!(int)g_pSettings->m_Group0444[16].GetFloat() && (nFlags & ACTIONGROUP_CHEAT))
		return false;
	return true;
}


void KeysMenu::FillList()
{
	m_List.Clear();

	for(int nGroup=0; nGroup < NUM_ACTION_GROUPS; nGroup++)
	{
		if(g_ActionGroups[nGroup].m_nCheats == 1 && !(int)g_pSettings->m_Group0444[16].GetFloat())
			continue;

		if(nGroup != 0)
			m_List.AddTitle("", nGroup);
		m_List.AddTitle(GetTableString(g_ActionGroups[nGroup].m_nText), nGroup);
		m_List.AddTitle("", nGroup);

		for(int i=0; i < NUM_ACTIONS; i++)
		{
			KeyAction *pAction = m_pBindings->FindAction(i);
			if(!pAction)
			{
				if(g_InputCommands[i][0] && IsActionInGroup(i, nGroup) == true)
					m_List.AddKey(i, GetTableString(202));
			}
			else if(pAction->m_nCode >= 0 && IsActionInGroup(pAction->m_nCode, nGroup))
			{
				char sText[MAX_LIST_TEXT];
				GetTriggerText(pAction, sText, sizeof(sText));
				m_List.AddKey(pAction->m_nCode, sText);
			}
		}
	}
}


void KeysMenu::ReadBindings()
{
	m_pBindings->Clear();
	m_pBindings->Load();
	FillList();
}


void KeysMenu::Load()
{
	Term();
	Menu::Load();

	m_Items[KEYSMENU_BACK].Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_Items[KEYSMENU_BACK].SetLeft(543);
	m_Items[KEYSMENU_BACK].SetTop(431);
	m_Items[KEYSMENU_BACK].SetToolTip(GetTableString(38));

	for(int i=0; i < m_nItems-1; i++)
		m_Items[i].m_nX = (452 - m_Items[i].m_nWidth) / 2 + 188;
	m_nButton = 0;

	m_List.Load();
	ReadBindings();
	m_List.GoToTop();
	m_List.Down();
}


void KeysMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_KEYSMENU_ITEMS; i++)
		m_Items[i].Term();
	m_List.Term();
	m_pBindings->Clear();
}


void KeysMenu::Unbind()
{
	char sCommand[0x80];
	KeyItem *pItem = m_List.GetKey(m_List.GetSelected());
	int nAction = pItem->m_nAction;

	KeyTrigger *pTrigger = m_pBindings->GetFirstTrigger(nAction);
	while(pTrigger)
	{
		if(pTrigger->m_nDevice == DEVICETYPE_KEYBOARD)
			sprintf(sCommand, "rangebind \"Keyboard\" \"%s\" 0 0 \"\"", pTrigger->m_TriggerName);
		else if(pTrigger->m_nDevice == DEVICETYPE_MOUSE)
			sprintf(sCommand, "bind \"Mouse\" \"%s\" \"\"", pTrigger->m_TriggerName);
		else if(pTrigger->m_nDevice == DEVICETYPE_JOYSTICK || pTrigger->m_nDevice == DEVICETYPE_UNKNOWN)
			sprintf(sCommand, "rangebind \"%s\" \"%s\" 0 0 \"\"", pTrigger->m_DeviceName, pTrigger->m_TriggerName);
		g_pCommonLT->RunConsoleString(sCommand);
		pTrigger = m_pBindings->GetNextTrigger(nAction, pTrigger);
	}

	strcpy(pItem->m_Text, GetTableString(202));
	ReadBindings();
}


// An axis can start two actions, one for each direction.
void KeysMenu::BindRange(DeviceInput *pInput)
{
	char sCommand[0x100];
	GameAction *pActions[2];
	float fLow, fHigh;

	if(pInput->m_ControlType != CONTROLTYPE_XAXIS && pInput->m_ControlType != CONTROLTYPE_YAXIS &&
		pInput->m_ControlType != CONTROLTYPE_ZAXIS && pInput->m_ControlType != CONTROLTYPE_RXAXIS &&
		pInput->m_ControlType != CONTROLTYPE_RYAXIS && pInput->m_ControlType != CONTROLTYPE_RZAXIS)
		return;

	DeviceBinding *pBindings = m_pClientDE->GetDeviceBindings(pInput->m_DeviceType);
	int nActions = 0;
	for(DeviceBinding *pBinding=pBindings; pBinding; pBinding=pBinding->pNext)
	{
		if(stricmp(pBinding->strTriggerName, pInput->m_ControlName) == 0)
		{
			for(GameAction *pAction=pBinding->pActionHead; pAction && nActions < 2; pAction=pAction->pNext)
				pActions[nActions++] = pAction;
			break;
		}
	}

	if(pInput->m_InputValue < 0x8000)
	{
		fHigh = 21845.0f;
		fLow = 0.0f;
	}
	else
	{
		fHigh = 65535.0f;
		fLow = 43690.0f;
	}

	if(nActions < 2)
	{
		if(nActions > 0 && pActions[0]->nRangeHigh < 32767.5f && fHigh > 32767.5f)
		{
			sprintf(sCommand, "rangebind \"%s\" \"%s\" %f %f \"%s\" %f %f \"%s\"", pInput->m_DeviceName, pInput->m_ControlName,
				pActions[0]->nRangeLow, pActions[0]->nRangeHigh, pActions[0]->strActionName,
				fLow, fHigh, g_InputCommands[m_Key.m_nAction]);
		}
		else if(nActions > 0 && pActions[0]->nRangeHigh > 32767.5f && fHigh < 32767.5f)
		{
			sprintf(sCommand, "rangebind \"%s\" \"%s\" %f %f \"%s\" %f %f \"%s\"", pInput->m_DeviceName, pInput->m_ControlName,
				fLow, fHigh, g_InputCommands[m_Key.m_nAction],
				pActions[0]->nRangeLow, pActions[0]->nRangeHigh, pActions[0]->strActionName);
		}
		else
		{
			sprintf(sCommand, "rangebind \"%s\" \"%s\" %f %f \"%s\"", pInput->m_DeviceName, pInput->m_ControlName,
				fLow, fHigh, g_InputCommands[m_Key.m_nAction]);
		}
		g_pCommonLT->RunConsoleString(sCommand);
	}
	else
	{
		int nLow, nHigh;
		if(pActions[0]->nRangeHigh < pActions[1]->nRangeHigh)
		{
			nLow = 0;
			nHigh = 1;
		}
		else
		{
			nHigh = 0;
			nLow = 1;
		}

		if(fHigh < pActions[nHigh]->nRangeHigh)
		{
			sprintf(sCommand, "rangebind \"%s\" \"%s\" %f %f \"%s\" %f %f \"%s\"", pInput->m_DeviceName, pInput->m_ControlName,
				fLow, fHigh, g_InputCommands[m_Key.m_nAction],
				pActions[nHigh]->nRangeLow, pActions[nHigh]->nRangeHigh, pActions[nHigh]->strActionName);
		}
		else
		{
			sprintf(sCommand, "rangebind \"%s\" \"%s\" %f %f \"%s\" %f %f \"%s\"", pInput->m_DeviceName, pInput->m_ControlName,
				pActions[nLow]->nRangeLow, pActions[nLow]->nRangeHigh, pActions[nLow]->strActionName,
				fLow, fHigh, g_InputCommands[m_Key.m_nAction]);
		}
		g_pCommonLT->RunConsoleString(sCommand);
	}

	m_pClientDE->FreeDeviceBindings(pBindings);
}


// The last two commands also write over the result of BindRange.
void KeysMenu::Bind(DeviceInput *pInput)
{
	char sCommand[0x80];

	sprintf(sCommand, "enabledevice \"%s\"", pInput->m_DeviceName);
	g_pCommonLT->RunConsoleString(sCommand);

	if(pInput->m_ControlType == CONTROLTYPE_XAXIS || pInput->m_ControlType == CONTROLTYPE_YAXIS ||
		pInput->m_ControlType == CONTROLTYPE_ZAXIS || pInput->m_ControlType == CONTROLTYPE_RXAXIS ||
		pInput->m_ControlType == CONTROLTYPE_RYAXIS || pInput->m_ControlType == CONTROLTYPE_RZAXIS)
		BindRange(pInput);
	else if(pInput->m_DeviceType == DEVICETYPE_MOUSE)
	{
		sprintf(sCommand, "bind \"%s\" \"%s\" \"\"", pInput->m_DeviceName, pInput->m_ControlName);
		g_pCommonLT->RunConsoleString(sCommand);
		sprintf(sCommand, "bind \"%s\" \"%s\" \"%s\"", pInput->m_DeviceName, pInput->m_ControlName, g_InputCommands[m_Key.m_nAction]);
		g_pCommonLT->RunConsoleString(sCommand);
	}

	sprintf(sCommand, "rangebind \"%s\" \"%s\" 0 0 \"\"", pInput->m_DeviceName, pInput->m_ControlName);
	g_pCommonLT->RunConsoleString(sCommand);
	sprintf(sCommand, "rangebind \"%s\" \"%s\" 0 0 \"%s\"", pInput->m_DeviceName, pInput->m_ControlName, g_InputCommands[m_Key.m_nAction]);
	g_pCommonLT->RunConsoleString(sCommand);
}


void KeysMenu::CheckInput()
{
	DDWORD nInputs = MAX_KEY_INPUTS;

	m_pClientDE->TrackDevice(m_Inputs, &nInputs);
	if(nInputs <= 0)
		return;

	for(DDWORD i=0; i < nInputs; i++)
	{
		DeviceInput *pInput = &m_Inputs[i];

		if(pInput->m_InputValue == 0 || pInput->m_DeviceType == DEVICETYPE_JOYSTICK)
			continue;

		int nFlags = g_nActionFlags[m_Key.m_nAction];
		if((nFlags & ACTION_BUTTON) && (pInput->m_ControlType == CONTROLTYPE_KEY ||
			pInput->m_ControlType == CONTROLTYPE_BUTTON || pInput->m_ControlType == CONTROLTYPE_POV))
		{
			if(pInput->m_ControlType == CONTROLTYPE_POV)
				continue;
		}
		else if((nFlags & ACTION_AXIS) && (pInput->m_ControlType == CONTROLTYPE_XAXIS ||
			pInput->m_ControlType == CONTROLTYPE_YAXIS || pInput->m_ControlType == CONTROLTYPE_ZAXIS))
		{
			if(pInput->m_DeviceType == DEVICETYPE_MOUSE && (pInput->m_ControlType == CONTROLTYPE_XAXIS ||
				pInput->m_ControlType == CONTROLTYPE_YAXIS))
				continue;
			if(!(pInput->m_InputValue < 21845.0f || pInput->m_InputValue > 43690.0f))
				continue;
		}
		else if((nFlags & ACTION_SLIDER) && (pInput->m_ControlType == CONTROLTYPE_RXAXIS ||
			pInput->m_ControlType == CONTROLTYPE_RYAXIS || pInput->m_ControlType == CONTROLTYPE_RZAXIS))
		{
			if(!(pInput->m_InputValue < 21845.0f || pInput->m_InputValue > 43690.0f))
				continue;
		}
		else if(!((nFlags & 4) && pInput->m_ControlType == CONTROLTYPE_SLIDER))
			continue;

		m_bWait = false;
		m_pClientDE->EndDeviceTrack();
		Bind(&m_Inputs[i]);
		ReadBindings();
		m_pMenuMgr->SetIgnoreKeys(false);
		m_pMenuMgr->ShowCursor();
		return;
	}
}


void KeysMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	if(m_pDisplay->m_bClear == true)
		m_nFrames = m_pDisplay->m_nBuffers;

	if(m_nFrames > 0)
	{
		MenuFont *pFont = m_pMenuMgr->GetBoldFont();
		pFont->DrawScaled(hDest, 188, 136, GetTableString(215));
		pFont->DrawScaled(hDest, 402, 136, GetTableString(216));
		pFont->DrawScaled(hDest, 188, 412, GetTableString(217));
		pFont->DrawScaled(hDest, 188, 428, GetTableString(218));
		pFont->DrawScaled(hDest, 188, 444, GetTableString(219));
	}

	m_List.Draw(hDest);
	for(int i=0; i < NUM_KEYSMENU_ITEMS; i++)
		m_Items[i].Draw(hDest);
	m_nFrames--;

	if(m_bWait)
		CheckInput();
}


void KeysMenu::Update()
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


bool KeysMenu::IsMouseOverItem()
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


void KeysMenu::Start()
{
	if(m_bActive)
	{
		m_nButton = 0;
		for(int i=0; i < NUM_KEYSMENU_ITEMS; i++)
			m_Items[i].Reset();
	}
}


bool KeysMenu::StartInput()
{
	KeyItem *pItem = m_List.GetKey(m_List.GetSelected());
	if(pItem->m_bTitle == true)
		return false;

	if(m_pBindings->GetNumTriggers(pItem->m_nAction) >= 2)
	{
		Unbind();
		pItem = m_List.GetKey(m_List.GetSelected());
	}

	m_Key.m_nAction = pItem->m_nAction;
	strcpy(m_Key.m_Text, pItem->m_Text);
	strcpy(pItem->m_Text, "???");

	m_pClientDE->ClearInput();
	m_pMenuMgr->SetIgnoreKeys(true);
	m_pMenuMgr->HideCursor();
	m_pItem = pItem;
	m_bWait = true;
	m_pClientDE->StartDeviceTrack(DEVICETYPE_KEYBOARD | DEVICETYPE_MOUSE | DEVICETYPE_JOYSTICK, MAX_KEY_INPUTS);
	return false;
}


bool KeysMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive && m_bWait != true)
	{
		m_List.OnKey(nKey);

		if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
		{
			m_pMenuMgr->SetMenu(m_pParent);
			Term();
		}

		if(nKey == VK_DELETE)
		{
			Unbind();
			return true;
		}
		else if(nKey == VK_UP)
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
			if(IsMouseOverItem() && m_nButton == KEYSMENU_BACK)
				m_pMenuMgr->SetMenu(m_pParent);
		}
		else if(nKey == VK_RETURN || (nKey == KEY_MOUSE_FIRST && m_List.GetRowAtMouse() >= 0))
		{
			m_Items[m_nButton].OnClick(true);
			StartInput();
		}
	}
	return true;
}
