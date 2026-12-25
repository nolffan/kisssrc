// PickupTrigger.cpp -- CPickupTrigger, an item that runs a script.
//
// object.lto 0x100ca700 to 0x100cb200.

#include "PickupTrigger.h"
#include "FormatString.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "ScriptCommands.h"

// ----------------------------------------------------------------------- //
//	ROUTINE:	CustomItemType::Save   [0x100ca700]
// ----------------------------------------------------------------------- //

void CustomItemType::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageDWord(hWrite, m_nID);
	g_pServerDE->WriteToMessageString(hWrite, m_Unknown20);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_Model);
	g_pServerDE->WriteToMessageString(hWrite, m_Skin);
	g_pServerDE->WriteToMessageString(hWrite, m_Sound);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown18);
	g_pServerDE->WriteToMessageDWord(hWrite, m_Flags);
}


void CustomItemType::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_nID = g_pServerDE->ReadFromMessageDWord(hRead);
	m_Unknown20.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Model.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Skin.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Sound.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Unknown18 = g_pServerDE->ReadFromMessageByte(hRead);
	m_Flags = g_pServerDE->ReadFromMessageDWord(hRead);
}


BEGIN_CLASS(CPickupTrigger)
	ADD_STRINGPROP_FLAG(model, "models\\", 0)
	ADD_STRINGPROP_FLAG(skin, "skins\\", 0)
	ADD_STRINGPROP_FLAG(command1, "", 0)
	ADD_STRINGPROP_FLAG(command2, "", 0)
	ADD_STRINGPROP_FLAG(command3, "", 0)
	ADD_STRINGPROP_FLAG(command4, "", 0)
	ADD_BOOLPROP_FLAG(spin, 0, 0)
END_CLASS_DEFAULT_FLAGS(CPickupTrigger, pickupItem_t, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CPickupTrigger)		// 0x100cabb0


CPickupTrigger::CPickupTrigger()
{
	m_pScript = new ScriptCommands;
}


CPickupTrigger::~CPickupTrigger()
{
	if(m_pType)
	{
		delete m_pType;
		m_pType = 0;
	}

	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


static CustomItemType	g_CustomItem;			// 0x1015a658
static int				g_nPickupTriggers;		// 0x1015aca0


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPickupTrigger::PreCreate   [0x100cadd0]
//
//	NOTE:		The new type gets the pointers of g_CustomItem. Thus its
//				strings are the strings of the last item that was created.
// ----------------------------------------------------------------------- //

void CPickupTrigger::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pCustom = &g_CustomItem;
	m_pType = &g_CustomItem;

	if(nType == 3)
		return;

	g_CustomItem.m_Flags = ITEMFLAG_INSTANT;
	m_pType->m_nID = ITEM_PICKUPTRIGGER;

	PropReader prop;
	prop.GetString256(m_pCustom->m_Model, "model");
	prop.GetString256(m_pCustom->m_Skin, "skin");

	bool bSpin = false;
	prop.GetByte((DBYTE*)&bSpin, "spin");
	if(bSpin == true)
		m_pType->m_Flags |= ITEMFLAG_SFX5;

	pickupItem_t::PreCreate(pCreate, nType);

	if(*pCreate->m_pUnknown04 & 2)
	{
		m_pCustom = 0;
		m_pType = 0;
		return;
	}

	m_pType = new CustomItemType;
	*m_pType = g_CustomItem;
	m_pCustom = (CustomItemType*)m_pType;

	char scriptName[256];
	FormatString(scriptName, " (CPickupTrigger:%d:%s)", g_nPickupTriggers, pCreate->GetName());
	g_nPickupTriggers++;
	m_pScript->SetName(scriptName);

	char command[256];
	command[0] = 0;
	prop.GetString256(command, "command1");
	m_pScript->AddCommand(command);
	prop.GetString256(command, "command2");
	m_pScript->AddCommand(command);
	prop.GetString256(command, "command3");
	m_pScript->AddCommand(command);
	prop.GetString256(command, "command4");
	m_pScript->AddCommand(command);

	if(m_pScript->HasCommands() == true && !m_pScript->CreateScript())
	{
		PrintAll("Error creating script for pickup item %s", scriptName);
		g_pServerDE->RemoveObject(m_hObject);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	UsePickupTrigger   [0x100cb0a0]
// ----------------------------------------------------------------------- //

bool UsePickupTrigger(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)
{
	CPickupTrigger *pItem = CPickupTrigger::FromHandle(hItem.m_hObject);
	if(pItem && pItem->m_pScript)
		pItem->m_pScript->Play();

	return true;
}


void CPickupTrigger::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	pickupItem_t::SaveObject(hWrite, dwParam);
	m_pScript->Save(hWrite);
	m_pCustom->Save(hWrite, dwParam);
}


void CPickupTrigger::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	pickupItem_t::LoadObject(hRead, dwParam);
	m_pScript->Load(hRead);
	g_CustomItem.Load(hRead, dwParam);

	m_pType = new CustomItemType;
	*m_pType = g_CustomItem;
	m_pCustom = (CustomItemType*)m_pType;
}
