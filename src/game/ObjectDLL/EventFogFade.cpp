// EventFogFade.cpp -- the event that changes the fog.
//
// object.lto 0x100b54f0 to 0x100b5e00. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Print.h"
#include "SaveLoad.h"
#include "TextUtil.h"
#include "MsgIds.h"


class CCinematicEventFogFade : public CCinematicEvent
{
	public:

						CCinematicEventFogFade()	{}
						CCinematicEventFogFade(float fFadeTime, bool bOn, float fNearZ, float fFarZ, float fRed, float fGreen, float fBlue, bool bSky, float fSkyNearZ, float fSkyFarZ);
						~CCinematicEventFogFade();	// 0x100b5690

		virtual char*	GetName()	{return "CCinematicEventFogFade";}	// 0x100b5600
		virtual void	Start();				// 0x100b56a0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b5c20
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b5d10

		float		m_fFadeTime;		// +0x108
		bool		m_bOn;		// +0x10c
		float		m_fNearZ;		// +0x110
		float		m_fFarZ;		// +0x114
		float		m_fRed;		// +0x118
		float		m_fGreen;		// +0x11c
		float		m_fBlue;		// +0x120
		bool		m_bSky;		// +0x124
		float		m_fSkyNearZ;		// +0x128
		float		m_fSkyFarZ;		// +0x12c
};

DECLARE_EVENT(CCinematicEventFogFade)
REGISTER_COMMAND(CCinematicEventFogFade, "fog_fade")
REGISTER_EVENT(CCinematicEventFogFade)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventFogFade::CCinematicEventFogFade   [0x100b5610]
// ----------------------------------------------------------------------- //
CCinematicEventFogFade::CCinematicEventFogFade(float fFadeTime, bool bOn, float fNearZ, float fFarZ, float fRed, float fGreen, float fBlue, bool bSky, float fSkyNearZ, float fSkyFarZ)
{
	m_fFadeTime = fFadeTime;
	m_bOn = bOn;
	m_fNearZ = fNearZ;
	m_fFarZ = fFarZ;
	m_fRed = fRed;
	m_fGreen = fGreen;
	m_fBlue = fBlue;
	m_bSky = bSky;
	m_fSkyNearZ = fSkyNearZ;
	m_fSkyFarZ = fSkyFarZ;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventFogFade::~CCinematicEventFogFade   [0x100b5690]
// ----------------------------------------------------------------------- //
CCinematicEventFogFade::~CCinematicEventFogFade()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventFogFade::Start   [0x100b56a0]
// ----------------------------------------------------------------------- //
void CCinematicEventFogFade::Start()
{
	LMessage *pMsg = CreateMessage();

	pMsg->WriteFloat(m_fFadeTime);
	pMsg->WriteByte(m_bOn);
	if(m_bOn == true)
	{
		pMsg->WriteFloat(m_fNearZ);
		pMsg->WriteFloat(m_fFarZ);
		pMsg->WriteFloat(m_fRed);
		pMsg->WriteFloat(m_fGreen);
		pMsg->WriteFloat(m_fBlue);
		pMsg->WriteByte(m_bSky);
		if(m_bSky == true)
		{
			pMsg->WriteFloat(m_fSkyNearZ);
			pMsg->WriteFloat(m_fSkyFarZ);
		}
	}
	g_pServerDE->SendToClient(*pMsg, MID_FOG_FADE, 0, MESSAGE_GUARANTEED);
	pMsg->Release();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventFogFade   [0x100b5770]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventFogFade(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 2)
	{
		PrintAll("%s Wrong number of arguments to command \"fog_fade\"", pContext);
		return 0;
	}

	float fFadeTime;
	if(!ParseUnsignedFloat(ppArgs[0], &fFadeTime))
	{
		PrintAll("%s Command \"fog_fade\" Invalid fade time specified(%s)", pContext, ppArgs[0]);
		return 0;
	}

	if(stricmp(ppArgs[1], "off") == 0)
		return new CCinematicEventFogFade(fFadeTime, false, 0.0f, 4000.0f, 0.5f, 0.5f, 0.0f, true, 0.0f, 4000.0f);

	if(stricmp(ppArgs[1], "on") == 0)
	{
		if(nArgs < 8)
		{
			PrintAll("%s Wrong number of arguments to command \"fog_fade\"", pContext);
			return 0;
		}

		float fNearZ, fFarZ, fRed, fGreen, fBlue;
		if(!ParseFloat(ppArgs[2], &fNearZ))
		{
			PrintAll("%s Command \"fog_fade\" Invalid near z in 3rd parameter(%s)", pContext, ppArgs[2]);
			return 0;
		}
		if(!ParseUnsignedFloat(ppArgs[3], &fFarZ))
		{
			PrintAll("%s Command \"fog_fade\" Invalid far z in 4th parameter(%s)", pContext, ppArgs[3]);
			return 0;
		}
		if(fNearZ > fFarZ)
		{
			PrintAll("%s Invalid z values(%f)(%f)", pContext, fNearZ, fFarZ);
			return 0;
		}
		if(!ParseUnsignedFloat(ppArgs[4], &fRed))
		{
			PrintAll("%s Command \"fog_fade\" Invalid red parameter(%s)", pContext, ppArgs[4]);
			return 0;
		}
		if(!ParseUnsignedFloat(ppArgs[5], &fGreen))
		{
			PrintAll("%s Command \"fog_fade\" Invalid green parameter(%s)", pContext, ppArgs[5]);
			return 0;
		}
		if(!ParseUnsignedFloat(ppArgs[6], &fBlue))
		{
			PrintAll("%s Command \"fog_fade\" Invalid blue parameter(%s)", pContext, ppArgs[6]);
			return 0;
		}
		// Retail has this condition.
		if(fRed < 0.0f || fRed > 255.0f && fGreen < 0.0f || fGreen > 255.0f || fBlue < 0.0f || fBlue > 255.0f)
		{
			PrintAll("%s Invalid color specified, must be in range 0 to 255 (%f %f %f)", pContext, fRed, fGreen, fBlue);
			return 0;
		}

		if(stricmp(ppArgs[7], "off") == 0)
			return new CCinematicEventFogFade(fFadeTime, true, fNearZ, fFarZ, fRed, fGreen, fBlue, false, 0.0f, 4000.0f);

		if(stricmp(ppArgs[7], "on") == 0)
		{
			if(nArgs != 10)
			{
				PrintAll("%s Command \"fog_value\" should have 10 arguments, have %d instead", pContext, nArgs);
				return 0;
			}

			float fSkyNearZ, fSkyFarZ;
			if(!ParseFloat(ppArgs[8], &fSkyNearZ))
			{
				PrintAll("%s Command \"fog_fade\" Invalid near sky z in 9th parameter(%s)", pContext, ppArgs[8]);
				return 0;
			}
			if(!ParseUnsignedFloat(ppArgs[9], &fSkyFarZ))
			{
				PrintAll("%s Command \"fog_fade\" Invalid far sky z in 10th parameter(%s)", pContext, ppArgs[9]);
				return 0;
			}
			if(fSkyNearZ > fSkyFarZ)
			{
				PrintAll("%s Invalid sky z values(%f)(%f)", pContext, fSkyNearZ, fSkyFarZ);
				return 0;
			}

			return new CCinematicEventFogFade(fFadeTime, true, fNearZ, fFarZ, fRed, fGreen, fBlue, true, fSkyNearZ, fSkyFarZ);
		}

		PrintAll("%s Command \"fog_fade\" Invalid flag in 8th parameter(%s)", pContext, ppArgs[7]);
		return 0;
	}

	PrintAll("%s Command \"fog_fade\" Invalid flag in second parameter(%s)", pContext, ppArgs[1]);
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventFogFade::Save   [0x100b5c20]
// ----------------------------------------------------------------------- //
void CCinematicEventFogFade::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	SaveFloat(hWrite, m_fFadeTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
	SaveFloat(hWrite, m_fNearZ);
	SaveFloat(hWrite, m_fFarZ);
	SaveFloat(hWrite, m_fRed);
	SaveFloat(hWrite, m_fGreen);
	SaveFloat(hWrite, m_fBlue);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSky);
	SaveFloat(hWrite, m_fSkyNearZ);
	SaveFloat(hWrite, m_fSkyFarZ);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventFogFade::Load   [0x100b5d10]
// ----------------------------------------------------------------------- //
void CCinematicEventFogFade::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_fFadeTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_fNearZ = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fFarZ = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fRed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fGreen = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fBlue = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bSky = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_fSkyNearZ = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSkyFarZ = g_pServerDE->ReadFromMessageFloat(hRead);
}
