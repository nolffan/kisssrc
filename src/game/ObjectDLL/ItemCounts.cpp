// ItemCounts.cpp -- the number of the items in the level, for each source.
//
// object.lto 0x100d81d0 to 0x100d82c0. The names are ours.

#include "PickupItem.h"

ItemCounts	g_ItemCounts;			// 0x1015bcc8


void ItemCounts::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageDWord(hWrite, m_nAll);
	g_pServerDE->WriteToMessageByte(hWrite, NUM_ITEMSOURCES);
	for(int i = 0; i < NUM_ITEMSOURCES; i++)
		g_pServerDE->WriteToMessageDWord(hWrite, m_nSource[i]);
}


void ItemCounts::Load(HMESSAGEREAD hRead)
{
	m_nAll = g_pServerDE->ReadFromMessageDWord(hRead);
	int nCount = g_pServerDE->ReadFromMessageByte(hRead);
	for(int i = 0; i < nCount; i++)
	{
		if(i < NUM_ITEMSOURCES)
			m_nSource[i] = g_pServerDE->ReadFromMessageDWord(hRead);
		else
			g_pServerDE->ReadFromMessageDWord(hRead);
	}
}
