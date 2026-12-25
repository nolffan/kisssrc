// LightFlare.cpp -- LightFlare, a flare of a light.
//
// object.lto 0x10048d10 to 0x100491a0.

#include <string.h>
#include "LightFlare.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "Print.h"
#include "PropReader.h"
#include "SaveLoad.h"
#include "StrCopy.h"


BEGIN_CLASS(LightFlare)
	ADD_STRINGPROP_FLAG(SpriteName, "sprites/flares/RedFlare.spr", 0)
	ADD_REALPROP_FLAG(Scale, 1.0f, 0)
	ADD_COLORPROP_FLAG(Color, 1.0f, 1.0f, 1.0f, 0)
	ADD_BOOLPROP_FLAG(FadeInAndOut, 1, 0)
	ADD_BOOLPROP_FLAG(Blinking, 0, 0)
	ADD_REALPROP_FLAG(TimeOff, 2.0f, 0)
	ADD_REALPROP_FLAG(TimeOn, 2.0f, 0)
END_CLASS_DEFAULT_FLAGS(LightFlare, CBaseClass, NULL, NULL, 0)


// The codes of the special effects.
#define SFX_LIGHTFLARE			0x16			// name ours
#define SFX_LIGHTFLARE_BLINK	0x31			// name ours

#define MAX_FLARE_NAME			64

static DVector	s_vColor;				// 0x10153c98: PreCreate gives it to InitialUpdate


LightFlare::LightFlare(DBYTE nType) : CBaseClass(nType)
{
	m_fTimeOn = 2.0f;
	m_fTimeOff = 2.0f;
	m_bBlink = false;
}


LightFlare::~LightFlare()
{
}


void LightFlare::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1 || nType == 2)
	{
		float fScale = 1.0f;
		char sprite[PATHNAME_LEN];
		CopyPathName(sprite, "sprites/flares/redflare.spr");

		PropReader prop;
		char *pSprite;
		prop.GetFloat(&fScale, "Scale");
		prop.GetString(&pSprite, "SpriteName");
		if(pSprite && pSprite[0])
		{
			if(strlen(pSprite) > MAX_FLARE_NAME)
				PrintAll("SpriteName in %s is > 64 characters in length.", pCreate->m_pName);
			else
				CopyPathName(sprite, pSprite);
		}

		prop.GetVector(&s_vColor, "Color");
		VEC_MULSCALAR(s_vColor, s_vColor, 1.0f/255.0f);
		prop.GetByte((DBYTE*)&m_bFade, "FadeInAndOut");
		prop.GetByte((DBYTE*)&m_bBlink, "Blinking");
		prop.GetFloat(&m_fTimeOff, "TimeOff");
		prop.GetFloat(&m_fTimeOn, "TimeOn");

		pCreate->SetFilename(sprite);
		*pCreate->m_pScale = DVector(fScale, fScale, fScale);
		*pCreate->m_pFlags = FLAG_VISIBLE | 0x2 | FLAG_GLOWSPRITE | FLAG_SPRITE_NOZ;
	}
}


void LightFlare::InitialUpdate(int nType)
{
	g_pServerDE->SetObjectColor(m_hObject, s_vColor.x, s_vColor.y, s_vColor.z, 1.0f);

	if(m_bFade == true || m_bBlink == true)
	{
		if(!m_bBlink)
		{
			ObjectMessage msg(this);
			msg.WriteByte(SFX_LIGHTFLARE);
			msg.SetSFXMessage();
		}
		else
		{
			ObjectMessage msg(this);
			msg.WriteByte(SFX_LIGHTFLARE_BLINK);
			msg.WriteFloat(m_fTimeOn);
			msg.WriteFloat(m_fTimeOff);
			msg.SetSFXMessage();
		}
	}

	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void LightFlare::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFade);
}


void LightFlare::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_bFade = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
