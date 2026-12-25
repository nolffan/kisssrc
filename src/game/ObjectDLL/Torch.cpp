// Torch.cpp -- CTorch, a flame.
//
// object.lto 0x1004c810 to 0x1004d640.

#include <string.h>
#include "Torch.h"
#include "IndexFile.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"


BEGIN_CLASS(CTorch)
	ADD_REALPROP_FLAG(Scale, 1.0f, 0)
	ADD_STRINGPROP_FLAG(SpriteName, "sprites/particles/Flame1.spr", 0)
END_CLASS_DEFAULT_FLAGS(CTorch, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


// The code of the special effect: the flame.
#define SFX_TORCH				0x12			// name ours

static NamedList<CTorch>	s_List(64);		// 0x10154618


static void AddToList(CTorch *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CTorch *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CTorch* CTorch::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


// throw(): retail has no exception frame in the destructor.
static void RemoveFromList(CTorch *pItem) throw()
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x10154610


CTorch::CTorch(DBYTE nType) : CBaseClass(nType)
{
	m_Name[0] = 0;
	CopySpriteName(m_Sprite, "sprites/particles/Flame1.spr");
}


CTorch::~CTorch()
{
	RemoveFromList(this);
}


void CTorch::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);
	*pCreate->m_pFlags |= FLAG_FORCECLIENTUPDATE;

	if(nType == 1)
	{
		PropReader prop;
		char *pText;
		prop.GetFloat(&m_fScale, "Scale");
		prop.GetString(&pText, "SpriteName");
		if(pText && pText[0])
		{
			if(strlen(pText) > SPRITENAME_LEN)
				PrintAll("SpriteName in %s is > 64 characters in length.", pCreate->m_pName);
			else if(g_pSpriteIndices->FindName(pText) < 0)
				PrintAll("SpriteName in %s does not exist in SpriteIndices.txt.", pCreate->m_pName);
			else
				CopySpriteName(m_Sprite, pText);
		}

		prop.GetString(&pText, "Name");
		strncpy(m_Name, pText, sizeof(m_Name)-1);
		m_Name[sizeof(m_Name)-1] = 0;
	}
}


void CTorch::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	AddToList(this);

	ObjectMessage msg(this);
	msg.WriteByte(SFX_TORCH);
	int nSprite = g_pSpriteIndices->FindName(m_Sprite);
	if(nSprite < 0)
		nSprite = 0;
	msg.WriteByte(nSprite);
	msg.WriteFloat(m_fScale);
	msg.SetSFXMessage();

	SetUpdateOf(m_hObject, 0.0f);
	Start();
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CTorch::Start()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, 1);
}


void CTorch::Stop()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, 0);
}


char* CTorch::GetName()
{
	return m_Name;
}


void CTorch::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_Sprite);
	SaveFloat(hWrite, m_fScale);
}


void CTorch::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_Sprite, g_pServerDE->ReadFromMessageString(hRead));
	m_fScale = g_pServerDE->ReadFromMessageFloat(hRead);
}
