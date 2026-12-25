// ClientInventory.h -- the items of the player of this client.
//
// cshell.dll 0x200b8150 to 0x200b82a0. The names are ours.

#ifndef __CLIENTINVENTORY_H__
#define __CLIENTINVENTORY_H__

#include "ClientGlobals.h"
#include "Inventory.h"

// The size is 0x14.
class ClientInventory : public Inventory
{
	public:

						ClientInventory(CClientShell *pShell);		// 0x200b8150
		virtual InventoryNode*	Add(int nID, int nCount);			// 0x200b8170
		virtual bool	Remove(int nID, int nCount);				// 0x200b81c0
		bool			Remove(int nID, int nCount, bool bSend);	// 0x200b8230

		CClientShell	*m_pShell;				// +0x10
};

#endif  // __CLIENTINVENTORY_H__
