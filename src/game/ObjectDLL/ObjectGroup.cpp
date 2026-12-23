// ObjectGroup.cpp -- the named groups of objects.
//
// object.lto 0x100dc650 to 0x100dcba0. The functions that save and load the
// groups (0x100dc650 to 0x100dcac8) are not written yet.

#include "ObjectGroup.h"

void ConsolePrintf(char *pFormat, ...);		// 0x100f8f70 (name ours)

ObjectGroupMgr	*g_pObjectGroupMgr;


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
