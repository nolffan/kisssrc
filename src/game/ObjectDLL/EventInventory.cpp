// EventInventory.cpp -- the event that gives an item to the player, or takes it.
//
// object.lto 0x100b65e0 to 0x100b6960. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CharMgr.h"
#include "CinematicEvent.h"
#include "Inventory.h"
#include "ItemTypes.h"
#include "PlayerObj.h"
#include "Print.h"


class eventInventory_t : public CCinematicEvent
{
	public:

						eventInventory_t();
						~eventInventory_t();	// 0x100b6720

		virtual char*	GetName()	{return "eventInventory_t";}	// 0x100b66d0
		virtual void	Start();				// 0x100b6730
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b68b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b6900

		ItemType		*m_pItem;		// +0x108
		bool		m_bAdd;		// +0x10c
};

DECLARE_EVENT(eventInventory_t)
REGISTER_COMMAND(eventInventory_t, "inventory")
REGISTER_EVENT(eventInventory_t)


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInventory_t::eventInventory_t   [0x100b66e0]
// ----------------------------------------------------------------------- //
eventInventory_t::eventInventory_t()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInventory_t::~eventInventory_t   [0x100b6720]
// ----------------------------------------------------------------------- //
eventInventory_t::~eventInventory_t()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInventory_t::Start   [0x100b6730]
// ----------------------------------------------------------------------- //
void eventInventory_t::Start()
{
	HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer)
	{
		if(m_bAdd)
			pPlayer->GiveItem(m_pItem->m_nID, 1, true);
		else
			pPlayer->m_pInventory->Remove(m_pItem->m_nID, 1);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseeventInventory_t   [0x100b6790]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseeventInventory_t(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("Wrong number of params to \"inventory\".  Format: inventory  [ADD | REMOVE] <item_name>");
		return 0;
	}

	bool bAdd;
	if(stricmp(ppArgs[0], "add") == 0)
		bAdd = true;
	else if(stricmp(ppArgs[0], "remove") == 0)
		bAdd = false;
	else
	{
		PrintAll("Param 2 invalid. Must be ADD or REMOVE.  Format: inventory  [ADD | REMOVE] <item_name>");
		return 0;
	}

	ItemType *pItem = 0;
	int i;
	for(i=0; i < NUM_ITEMS; i++)
	{
		pItem = &g_ItemTypes[i];
		if(stricmp(pItem->m_pName, ppArgs[1]) == 0)
			break;
	}
	if(i == NUM_ITEMS || !pItem)
	{
		PrintAll("Param 3 invalid. Item name not found.  Format: inventory  [ADD | REMOVE] <item_name>");
		return 0;
	}
	if(pItem->m_Flags & ITEMFLAG_INSTANT)
	{
		PrintAll("Item \"%s\" is an INSTANT pickup item.");
		return 0;
	}

	eventInventory_t *pEvent = new eventInventory_t;
	pEvent->m_pItem = pItem;
	pEvent->m_bAdd = bAdd;
	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInventory_t::Save   [0x100b68b0]
// ----------------------------------------------------------------------- //
void eventInventory_t::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAdd);
	if(m_pItem)
		g_pServerDE->WriteToMessageByte(hWrite, m_pItem->m_nID);
	else
		g_pServerDE->WriteToMessageByte(hWrite, 0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInventory_t::Load   [0x100b6900]
// ----------------------------------------------------------------------- //
void eventInventory_t::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_bAdd = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_pItem = &g_ItemTypes[g_pServerDE->ReadFromMessageByte(hRead)];
}
