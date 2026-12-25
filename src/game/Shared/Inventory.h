// Inventory.h -- the items that a player has.
//
// object.lto 0x100dd060 to 0x100dd260. The names are ours.

#ifndef __INVENTORY_H__
#define __INVENTORY_H__

#include "GameEngine.h"

struct InventoryKey
{
					InventoryKey();		// 0x100dd060

	char			*m_pName;			// +0x00: always NULL (ItemType::m_Unknown04)
	int				m_nID;				// +0x04: an ItemID
};

// The size is 0x14.
struct InventoryNode : public InventoryKey
{
					InventoryNode();	// 0x100dd070, 0x200d41d0

	int				m_nCount;			// +0x08
	InventoryNode	*m_pNext;			// +0x0c
	InventoryNode	*m_pPrev;			// +0x10
};

class Inventory
{
	public:

						Inventory();						// 0x100dd090, 0x200d41f0
						~Inventory();						// 0x100dd0b0, 0x200d4210
		void			Init();								// 0x200d4220: only cshell.dll has it

		void			AddOne(int nID);					// 0x100dd0c0, 0x200d4250
		virtual InventoryNode*	Add(int nID, int nCount);	// 0x100dd0f0, 0x200d4280
		bool			RemoveOne(int nID);					// 0x100dd120, 0x200d42b0
		virtual bool	Remove(int nID, int nCount);		// 0x100dd130, 0x200d42c0

		void			Clear();							// 0x200d4300: only cshell.dll has it
		InventoryNode*	Find(int nID);						// 0x100dd170, 0x200d4330
		int				GetCount(int nID);					// 0x100dd190, 0x200d4350
		void			SetCount(int nID, int nCount);		// 0x200d4370: only cshell.dll has it
		InventoryNode*	AddNode(int nID);					// 0x100dd1b0, 0x200d43b0
		void			RemoveNode(InventoryNode *pNode);	// 0x100dd210, 0x200d4430
		void			RemoveAll(int nID);					// 0x200d4410: only cshell.dll has it

		InventoryNode	*m_pHead;			// +0x04
		InventoryNode	*m_pTail;			// +0x08
		int				m_nTypes;			// +0x0c
};

// The inventory of a player. The virtual functions send the change to the client.
class PlayerInventory : public Inventory
{
	public:

		void			SetPlayer(class CPlayerObj *pPlayer);	// 0x100dd450
		void			AddAndSend(int nID);				// 0x101024b0
		virtual InventoryNode* Add(int nID, int nCount);			// 0x10102500
		bool			RemoveAndSend(int nID);				// 0x10102570
		virtual bool	Remove(int nID, int nCount);		// 0x10102580
		bool			Remove(int nID, int nCount, bool bSend);	// 0x101025f0
		void			Clear(bool bSend);					// 0x10102620

		class CPlayerObj	*m_pPlayer;		// +0x10
};

#endif  // __INVENTORY_H__
