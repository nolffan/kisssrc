// ObjectGroup.cpp -- the named groups of objects.
//
// object.lto 0x100dc650 to 0x100dcba0. The functions that save and load the
// groups (0x100dc650 to 0x100dcac8) are not written yet.

#include "ObjectGroup.h"
#include "GroupTrigger.h"

void ConsolePrintf(char *pFormat, ...);		// 0x100f8f70 (name ours)

ObjectGroupMgr	*g_pObjectGroupMgr;


bool ObjectGroup::CountTrigger()			// 0x100dc710
{
	if(!m_hTrigger)
		return false;

	HOBJECT hTrigger = m_hTrigger;
	CGroupTrigger *pTrigger = CGroupTrigger::FromHandle(hTrigger);
	if(!pTrigger)
		return false;

	pTrigger->m_nCount++;
	if(pTrigger->m_nCount >= pTrigger->m_nTriggerCount)
		pTrigger->Trigger();
	return true;
}


bool ObjectGroup::UncountTrigger()			// 0x100dc750
{
	if(!m_hTrigger)
		return false;

	HOBJECT hTrigger = m_hTrigger;
	CGroupTrigger *pTrigger = CGroupTrigger::FromHandle(hTrigger);
	if(!pTrigger)
		return false;

	pTrigger->m_nCount--;
	if(pTrigger->m_nCount < 0)
		pTrigger->m_nCount = 0;
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ObjectGroupMgr::AddGroup   [0x100dcad0]
// ----------------------------------------------------------------------- //

ObjectGroup* ObjectGroupMgr::AddGroup(char *pName)
{
	ObjectGroup *pGroup = new ObjectGroup;
	if(!pGroup)
		return 0;

	pGroup->SetName(pName);

	if(!AddItem(pGroup))
	{
		ConsolePrintf("Unable to add group %s. You have too many groups in this level!", pName);
		return 0;
	}

	return pGroup;
}
