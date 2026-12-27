// KeyBindings.cpp -- the commands of the game, and the keys that start each command.
//
// cshell.dll 0x2000c870 to 0x2000d060. The names are ours.

#include <string.h>
#include "KeyBindings.h"


KeyBindings::KeyBindings()
{
}


KeyBindings::~KeyBindings()
{
	Clear();
}


void KeyBindings::SetClient(ClientDE *pClientDE)
{
	m_pClientDE = pClientDE;
}


KeyAction* KeyBindings::FindAction(int nCode)
{
	for(LinkedList<KeyAction>::Node *pNode=m_Actions.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		KeyAction *pAction = pNode->m_pItem;
		if(pAction->m_nCode == nCode)
			return pAction;
	}
	return 0;
}


void KeyBindings::AddActions(DeviceBinding *pBinding)
{
	for(GameAction *pGameAction=pBinding->pActionHead; pGameAction; pGameAction=pGameAction->pNext)
	{
		if(!FindAction(pGameAction->nActionCode))
		{
			KeyAction *pAction = new KeyAction;
			pAction->m_nCode = pGameAction->nActionCode;
			strcpy(pAction->m_Name, pGameAction->strActionName);
			pAction->m_fRangeLow = pGameAction->nRangeLow;
			pAction->m_fRangeHigh = pGameAction->nRangeHigh;
			m_Actions.Add(pAction);
		}
	}
}


void KeyBindings::AddAllActions(DeviceBinding *pBindings)
{
	for(; pBindings; pBindings=pBindings->pNext)
		AddActions(pBindings);
}


void KeyBindings::AddTrigger(KeyAction *pAction, DeviceBinding *pBinding, int nDevice)
{
	KeyTrigger *pTrigger = new KeyTrigger;
	pTrigger->m_nDevice = nDevice;
	strcpy(pTrigger->m_TriggerName, pBinding->strTriggerName);
	strcpy(pTrigger->m_DeviceName, pBinding->strDeviceName);
	pAction->m_Triggers.Add(pTrigger);
}


void KeyBindings::AddTriggers(DeviceBinding *pBinding, int nDevice)
{
	for(GameAction *pGameAction=pBinding->pActionHead; pGameAction; pGameAction=pGameAction->pNext)
	{
		KeyAction *pAction = FindAction(pGameAction->nActionCode);
		if(pAction)
			AddTrigger(pAction, pBinding, nDevice);
	}
}


void KeyBindings::AddAllTriggers(DeviceBinding *pBindings, int nDevice)
{
	for(; pBindings; pBindings=pBindings->pNext)
		AddTriggers(pBindings, nDevice);
}


void KeyBindings::Load()
{
	DeviceBinding *pBindings;

	Clear();

	pBindings = m_pClientDE->GetDeviceBindings(DEVICETYPE_KEYBOARD);
	AddAllActions(pBindings);
	AddAllTriggers(pBindings, DEVICETYPE_KEYBOARD);
	m_pClientDE->FreeDeviceBindings(pBindings);

	pBindings = m_pClientDE->GetDeviceBindings(DEVICETYPE_MOUSE);
	AddAllActions(pBindings);
	AddAllTriggers(pBindings, DEVICETYPE_MOUSE);
	m_pClientDE->FreeDeviceBindings(pBindings);

	pBindings = m_pClientDE->GetDeviceBindings(DEVICETYPE_JOYSTICK);
	AddAllActions(pBindings);
	AddAllTriggers(pBindings, DEVICETYPE_JOYSTICK);
	m_pClientDE->FreeDeviceBindings(pBindings);
}


void KeyBindings::DeleteTriggers(LinkedList<KeyTrigger> *pTriggers)
{
	for(LinkedList<KeyTrigger>::Node *pNode=pTriggers->m_pHead; pNode; pNode=pNode->m_pNext)
		delete pNode->m_pItem;
	pTriggers->Clear();
}


void KeyBindings::Clear()
{
	for(LinkedList<KeyAction>::Node *pNode=m_Actions.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		KeyAction *pAction = pNode->m_pItem;
		DeleteTriggers(&pAction->m_Triggers);
		delete pAction;
	}
	m_Actions.Clear();
}


KeyAction* KeyBindings::GetFirstAction()
{
	return m_Actions.GetFirst();
}


KeyAction* KeyBindings::GetNextAction(KeyAction *pAction)
{
	return m_Actions.GetNext(pAction);
}


int CompareActions(KeyAction *p1, KeyAction *p2)
{
	if(p1->m_nCode < p2->m_nCode)
		return -1;
	return p1->m_nCode > p2->m_nCode;
}


KeyTrigger* KeyBindings::GetFirstTrigger(int nCode)
{
	KeyAction key;
	key.m_nCode = nCode;

	LinkedList<KeyAction>::Node *pNode;
	for(pNode=m_Actions.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		if(CompareItems(&key, pNode->m_pItem) == 0)
			break;
	}
	if(!pNode)
		return 0;
	KeyAction *pAction = pNode->m_pItem;
	return pAction->m_Triggers.m_pHead->m_pItem;
}


KeyTrigger* KeyBindings::GetNextTrigger(int nCode, KeyTrigger *pTrigger)
{
	if(!pTrigger)
		return 0;

	KeyAction key;
	key.m_nCode = nCode;

	KeyAction *pAction = m_Actions.Find(&key);
	if(!pAction)
		return 0;
	return pAction->m_Triggers.GetNext(pTrigger);
}


int KeyBindings::GetNumTriggers(int nCode)
{
	KeyAction key;
	key.m_nCode = nCode;

	KeyAction *pAction = m_Actions.Find(&key);
	if(!pAction)
		return 0;
	return pAction->m_Triggers.GetCount();
}
