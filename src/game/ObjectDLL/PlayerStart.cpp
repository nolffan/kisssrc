// PlayerStart.cpp -- a place where a player can start.
//
// object.lto 0x100f72f0 to 0x100f7840. The names of the class and of the
// properties are in the retail binary. The other names are ours.

#include <string.h>
#include "ObjectCreate.h"
#include "PlayerStart.h"
#include "Print.h"
#include "PropReader.h"

BEGIN_CLASS(PlayerStart)
	ADD_LONGINTPROP(GameType, 0)
	ADD_STRINGPROP(TriggerTarget, "")
	ADD_STRINGPROP(TriggerMessage, "")
	ADD_VECTORPROP_VAL(BoundingBox, 20.0f, 46.0f, 20.0f)
END_CLASS_DEFAULT_FLAGS(PlayerStart, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)

DDWORD	PlayerStart::s_nCount;		// 0x10168764


IMPLEMENT_CREATE(PlayerStart)
IMPLEMENT_FROMHANDLE(PlayerStart)


PlayerStart::PlayerStart()
{
	m_Name[0] = 0;
	m_TriggerTarget[0] = 0;
	m_TriggerMessage[0] = 0;
	m_nGameType = 0;
	m_vAngles.x = m_vAngles.y = m_vAngles.z = 0.0f;
	s_nCount++;
}


PlayerStart::~PlayerStart()
{
	s_nCount--;
}


void PlayerStart::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	pCreate->SetName("PlayerStart");
	pCreate->SetFilename("");
	pCreate->SetSkinName("");
	*pCreate->m_pFlags = 0;

	if(nType == 1)
	{
		PropReader props;
		char *pTarget;
		char *pMessage;
		long nGameType;

		props.GetLong(&nGameType, "GameType");
		m_nGameType = nGameType;
		props.GetVector(&m_vAngles, "Rotation");

		props.GetString(&pTarget, "TriggerTarget");
		if(pTarget)
		{
			if(strlen(pTarget) > STARTNAME_LEN)
				ConsolePrintf("TriggerTarget for %s is longer than %i characters.  Spawner removed.", pCreate->m_pName, STARTNAME_LEN);
			strncpy(m_TriggerTarget, pTarget, STARTNAME_LEN - 1);
			m_TriggerTarget[STARTNAME_LEN - 1] = 0;
		}

		props.GetString(&pMessage, "TriggerMessage");
		if(pMessage)
		{
			if(strlen(pMessage) > STARTNAME_LEN)
				ConsolePrintf("TriggerMessage for %s is longer than %i characters.  Spawner removed.", pCreate->m_pName, STARTNAME_LEN);
			strncpy(m_TriggerMessage, pMessage, STARTNAME_LEN - 1);
			m_TriggerMessage[STARTNAME_LEN - 1] = 0;
		}
	}
}


void PlayerStart::InitialUpdate(int nType)
{
	Init();
}


void PlayerStart::Init()
{
	if(m_hObject && s_nCount <= 1)
		g_pServerDE->GetServerFlags();
}
