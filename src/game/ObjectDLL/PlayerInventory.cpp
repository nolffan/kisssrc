// PlayerInventory.cpp -- the items of a player. The client gets a message for each change.
//
// object.lto 0x101024b0 to 0x10102670. The names are ours.

#include "PlayerObj.h"
#include "Inventory.h"
#include "MsgIds.h"


void PlayerInventory::AddAndSend(int nID)
{
	ServerDE *pServerDE = g_pServerDE;
	HCLIENT hClient = m_pPlayer->m_hClient;

	HMESSAGEWRITE hMessage = pServerDE->StartMessage(hClient, MID_INVENTORY_ADD);
	if(hMessage)
	{
		pServerDE->WriteToMessageByte(hMessage, (DBYTE)nID);
		pServerDE->EndMessage(hMessage);
	}

	Inventory::AddOne(nID);
}


InventoryNode* PlayerInventory::Add(int nID, int nCount)
{
	ServerDE *pServerDE = g_pServerDE;
	HCLIENT hClient = m_pPlayer->m_hClient;

	HMESSAGEWRITE hMessage = pServerDE->StartMessage(hClient, MID_INVENTORY_ADD_MULTI);
	if(hMessage)
	{
		pServerDE->WriteToMessageByte(hMessage, (DBYTE)nID);
		pServerDE->WriteToMessageWord(hMessage, (D_WORD)nCount);
		pServerDE->EndMessage(hMessage);
	}

	return Inventory::Add(nID, nCount);
}


bool PlayerInventory::RemoveAndSend(int nID)
{
	return RemoveOne(nID);
}


bool PlayerInventory::Remove(int nID, int nCount)
{
	ServerDE *pServerDE = g_pServerDE;
	CPlayerObj *pPlayer = m_pPlayer;

	if(Inventory::Remove(nID, nCount))
	{
		HCLIENT hClient = pPlayer->m_hClient;
		HMESSAGEWRITE hMessage = pServerDE->StartMessage(hClient, MID_INVENTORY_REMOVE_MULTI);
		if(hMessage)
		{
			pServerDE->WriteToMessageByte(hMessage, (DBYTE)nID);
			pServerDE->WriteToMessageWord(hMessage, (D_WORD)nCount);
			pServerDE->EndMessage(hMessage);
		}
		return true;
	}

	return false;
}


bool PlayerInventory::Remove(int nID, int nCount, bool bSend)
{
	if(bSend)
		return Remove(nID, nCount);
	return Inventory::Remove(nID, nCount);
}


void PlayerInventory::Clear(bool bSend)
{
	if(bSend)
	{
		while(m_pHead)
			Remove(m_pHead->m_nID, m_pHead->m_nCount);
	}
	else
	{
		while(m_pHead)
			Inventory::Remove(m_pHead->m_nID, m_pHead->m_nCount);
	}
}


void PlayerInventory::SetPlayer(CPlayerObj *pPlayer)
{
	m_pPlayer = pPlayer;
}
