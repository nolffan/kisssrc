// TriggerBrush.cpp -- CTriggerBrush, a volume that sees when objects go in and out.
//
// object.lto 0x1002df60 to 0x1002e220.

#include "TriggerBrush.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"


BEGIN_CLASS(CTriggerBrush)
END_CLASS_DEFAULT_FLAGS(CTriggerBrush, CBaseClass, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CTriggerBrush)		// 0x1002e050


CTriggerBrush::CTriggerBrush() : CBaseClass(OT_CONTAINER)
{
}


CTriggerBrush::~CTriggerBrush()
{
}


void CTriggerBrush::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	strncpy(pCreate->m_pFilename, pCreate->m_pName, MAX_CS_FILENAME_LEN);
	pCreate->m_pFilename[MAX_CS_FILENAME_LEN] = 0;

	if(nType == 1 || nType == 2)
	{
		pCreate->m_pStruct->m_ObjectType = OT_CONTAINER;
		pCreate->SetSkinName("");
		*pCreate->m_pFlags |= FLAG_GOTHRUWORLD | FLAG_TOUCH_NOTIFY | FLAG_BOXPHYSICS;
	}
}


void CTriggerBrush::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


bool CTriggerBrush::IsPlayer(HOBJECT &hObject)
{
	return CPlayerObj::IsClass(hObject) != 0;
}
