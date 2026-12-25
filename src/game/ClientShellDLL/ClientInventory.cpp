// ClientInventory.cpp -- the items of the player of this client.
//
// cshell.dll 0x200b8150 to 0x200b82a0. The names are ours.

#include "ClientInventory.h"
#include "ClientShell.h"
#include "ItemTypes.h"
#include "MsgIds.h"
#include "ShellParts.h"
#include "WeaponType.h"


ClientInventory::ClientInventory(CClientShell *pShell)
{
	m_pShell = pShell;
}


InventoryNode* ClientInventory::Add(int nID, int nCount)
{
	InventoryNode *pNode = Inventory::Add(nID, nCount);
	if(!pNode)
		return 0;

	WeaponMgr *pWeaponMgr = m_pShell->m_pWeaponMgr;
	if(nID >= ITEM_AMMO_START && nID <= ITEM_AMMO_END && pWeaponMgr && pWeaponMgr->m_pCurrent)
		pWeaponMgr->m_pCurrent->Unknown9();
	return pNode;
}


bool ClientInventory::Remove(int nID, int nCount)
{
	if(!Inventory::Remove(nID, nCount))
		return false;

	if(m_pShell && !m_pShell->m_pInventory->GetCount(nID))
		m_pShell->m_pHudMgr->m_pItems[HUD_INVENTORY]->Command("invitem_removed", (void*)nID);

	ClientWeapon *pWeapon = m_pShell->m_pWeaponMgr->m_pCurrent;
	if(pWeapon && pWeapon->m_pType->m_nID == nID)
		pWeapon->Select(nID, false);
	return true;
}


bool ClientInventory::Remove(int nID, int nCount, bool bSend)
{
	if(!Remove(nID, nCount))
		return false;

	if(bSend)
	{
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_INVENTORY_REMOVE_MULTI);
		g_pClientDE->WriteToMessageByte(hWrite, nID);
		g_pClientDE->WriteToMessageByte(hWrite, nCount);
		g_pClientDE->EndMessage(hWrite);
	}
	return true;
}
