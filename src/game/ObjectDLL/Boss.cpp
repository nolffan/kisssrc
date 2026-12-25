// Boss.cpp -- CBossController, CBossCharacter and CBossEffect, the bases of the bosses of the levels.
//
// object.lto 0x10013010 to 0x100137c0. The names are ours, but for the names of the classes.

#include "Boss.h"
#include "BossCommon.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "SaveLoad.h"
#include "StrCopy.h"


BEGIN_CLASS(CBossController)
END_CLASS_DEFAULT_FLAGS(CBossController, CBaseClass, NULL, NULL, 0)

IMPLEMENT_GAMECLASS(CBossController)


CBossController::CBossController(DBYTE nType) : CBaseClass(nType)
{
	m_bUnknown54 = false;
}


CBossController::~CBossController()
{
}


void CBossController::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	pCreate->SetFilename("");
	pCreate->SetSkinName("");

	if(nType == 1)
	{
		PropReader props;
		FixedString<256> name;

		props.GetString256(name, "Name");
		name.ToLower();
		pCreate->SetName(name);
	}

	*pCreate->m_pFlags = FLAG_FORCECLIENTUPDATE | FLAG_BOXPHYSICS | FLAG_FULLPOSITIONRES;
}


void CBossController::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageByte(hWrite, m_bUnknown54);
}


void CBossController::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_bUnknown54 = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}


BEGIN_CLASS(CBossCharacter)
END_CLASS_DEFAULT_FLAGS(CBossCharacter, CBaseClass, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossCharacter)


CBossCharacter::CBossCharacter(DBYTE nType) : CBaseClass(nType)
{
	m_fHealth = 1.0f;
}


bool CBossCharacter::Unknown24()
{
	if(m_fHealth <= 0.0f)
		return false;
	return true;
}


void CBossCharacter::ClearHealth()
{
	m_fHealth = 0.0f;
}


CBossCharacter::~CBossCharacter()
{
	HideDamageBar(&m_hObject);
}


void CBossCharacter::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		*pCreate->m_pFlags |= FLAG_BOXPHYSICS | FLAG_SOLID | FLAG_FULLPOSITIONRES | 0x80 | FLAG_VISIBLE;
	}
}


void CBossCharacter::InitialUpdate(int nType)
{
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
}


void CBossCharacter::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	SaveFloat(hWrite, m_fHealth);
}


void CBossCharacter::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_fHealth = g_pServerDE->ReadFromMessageFloat(hRead);
}


BEGIN_CLASS(CBossEffect)
END_CLASS_DEFAULT_FLAGS(CBossEffect, CBaseClass, NULL, NULL, CF_HIDDEN)


CBossEffect::CBossEffect(DBYTE nType) : CBaseClass(OT_NORMAL)
{
}


CBossEffect::~CBossEffect()
{
}


void CBossEffect::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	pCreate->SetFilename("");
	pCreate->SetSkinName("");
	*pCreate->m_pFlags = FLAG_FORCECLIENTUPDATE | FLAG_BOXPHYSICS | FLAG_FULLPOSITIONRES;
}
