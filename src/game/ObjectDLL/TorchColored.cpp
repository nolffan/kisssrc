// TorchColored.cpp -- CTorchColored, a flame with two colors.
//
// object.lto 0x1004c680 to 0x1004d020.

#include <string.h>
#include "TorchColored.h"
#include "IndexFile.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "SaveLoad.h"


BEGIN_CLASS(CTorchColored)
	ADD_REALPROP_FLAG(Scale, 1.0f, 0)
	ADD_STRINGPROP_FLAG(SpriteName, "sprites/particles/TorchWhite.spr", 0)
	ADD_COLORPROP_FLAG(StartColor, 255.0f, 255.0f, 0.0f, 0)
	ADD_COLORPROP_FLAG(EndColor, 255.0f, 0.0f, 0.0f, 0)
END_CLASS_DEFAULT_FLAGS(CTorchColored, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


// The code of the special effect: the flame with colors.
#define SFX_TORCHCOLORED		0x13			// name ours

static NamedList<CTorchColored>	s_List(64);		// 0x10154628


static void AddToList(CTorchColored *pItem)
{
	s_List.Add(pItem);
}


CTorchColored::CTorchColored(DBYTE nType) : CBaseClass(nType)
{
	m_StartR = 0xff;
	m_StartG = 0xff;
	m_StartB = 0xff;
	m_Name[0] = 0;
	CopySpriteName(m_Sprite, "sprites/particles/TorchWhite.spr");
}


void CTorchColored::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		*pCreate->m_pFlags |= FLAG_FORCECLIENTUPDATE;

		PropReader prop;
		DVector vColor;
		char *pText;
		prop.GetFloat(&m_fScale, "Scale");
		prop.GetVector(&vColor, "StartColor");
		m_StartR = (DBYTE)vColor.x;
		m_StartG = (DBYTE)vColor.y;
		m_StartB = (DBYTE)vColor.z;
		prop.GetVector(&vColor, "EndColor");
		m_EndR = (DBYTE)vColor.x;
		m_EndG = (DBYTE)vColor.y;
		m_EndB = (DBYTE)vColor.z;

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


void CTorchColored::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	AddToList(this);

	ObjectMessage msg(this);
	msg.WriteByte(SFX_TORCHCOLORED);
	int nSprite = g_pSpriteIndices->FindName(m_Sprite);
	if(nSprite < 0)
		nSprite = 0;
	msg.WriteByte(nSprite);
	msg.WriteFloat(m_fScale);
	msg.WriteByte(m_StartR);
	msg.WriteByte(m_StartG);
	msg.WriteByte(m_StartB);
	msg.WriteByte(m_EndR);
	msg.WriteByte(m_EndG);
	msg.WriteByte(m_EndB);
	msg.SetSFXMessage();

	SetUpdateOf(m_hObject, 0.0f);
	Start();
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CTorchColored::Start()
{
	g_pServerDE->SetObjectUserFlags(m_hObject, 1);
}


void CTorchColored::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_Sprite);
	SaveFloat(hWrite, m_fScale);
	g_pServerDE->WriteToMessageByte(hWrite, m_StartR);
	g_pServerDE->WriteToMessageByte(hWrite, m_StartG);
	g_pServerDE->WriteToMessageByte(hWrite, m_StartB);
	g_pServerDE->WriteToMessageByte(hWrite, m_EndR);
	g_pServerDE->WriteToMessageByte(hWrite, m_EndG);
	g_pServerDE->WriteToMessageByte(hWrite, m_EndB);
}


void CTorchColored::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_Sprite, g_pServerDE->ReadFromMessageString(hRead));
	m_fScale = g_pServerDE->ReadFromMessageFloat(hRead);
	m_StartR = g_pServerDE->ReadFromMessageByte(hRead);
	m_StartG = g_pServerDE->ReadFromMessageByte(hRead);
	m_StartB = g_pServerDE->ReadFromMessageByte(hRead);
	m_EndR = g_pServerDE->ReadFromMessageByte(hRead);
	m_EndG = g_pServerDE->ReadFromMessageByte(hRead);
	m_EndB = g_pServerDE->ReadFromMessageByte(hRead);
}
