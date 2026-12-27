// EventNightmareChild.cpp -- the event that starts CNightmareSpider.
//
// object.lto 0x100c1630 to 0x100c1910. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include <stdlib.h>
#include "CinematicEvent.h"
#include "NightmareSpider.h"
#include "Print.h"
#include "SaveLoad.h"


class CCinematicEventNightmareChild_Activate : public CCinematicEvent
{
	public:

						CCinematicEventNightmareChild_Activate()	{}
						CCinematicEventNightmareChild_Activate(float fWait, float fSproutWait);
						~CCinematicEventNightmareChild_Activate()	{}	// 0x100c1740

		virtual char*	GetName()	{return "CCinematicEventNightmareChild_Activate";}	// 0x100c1750
		virtual void	Start();				// 0x100c1790
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100c18c0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b2980

		float		m_fWait;		// +0x108
		float		m_fSproutWait;		// +0x10c
};

DECLARE_EVENT(CCinematicEventNightmareChild_Activate)
REGISTER_COMMAND(CCinematicEventNightmareChild_Activate, "nmc_activate")
REGISTER_EVENT(CCinematicEventNightmareChild_Activate)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventNightmareChild_Activate::CCinematicEventNightmareChild_Activate   [0x100c1760]
// ----------------------------------------------------------------------- //
CCinematicEventNightmareChild_Activate::CCinematicEventNightmareChild_Activate(float fWait, float fSproutWait)
{
	m_fWait = fWait;
	m_fSproutWait = fSproutWait;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventNightmareChild_Activate::Start   [0x100c1790]
// ----------------------------------------------------------------------- //
void CCinematicEventNightmareChild_Activate::Start()
{
	ObjectList *pList = g_pServerDE->FindNamedObjects("CNightmareSpider0");
	if(!pList)
		return;

	if(pList->m_pFirstLink && pList->m_nInList)
	{
		for(ObjectLink *pLink = pList->m_pFirstLink; pLink; pLink = pLink->m_pNext)
		{
			HOBJECT hObject = pLink->m_hObject;
			CNightmareSpider *pSpider = CNightmareSpider::FromHandle(hObject);
			if(pSpider)
				pSpider->Sprout(m_fWait, m_fSproutWait);
		}
		g_pServerDE->RelinquishList(pList);
		return;
	}

	g_pServerDE->RelinquishList(pList);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventNightmareChild_Activate   [0x100c1820]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventNightmareChild_Activate(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
		PrintAll("%s Wrong number of arguments to command \"nmc_activate\".", pContext);

	float fWait = (float)atof(ppArgs[0]);
	float fSproutWait = (float)atof(ppArgs[1]);

	return new CCinematicEventNightmareChild_Activate(fWait, fSproutWait);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventNightmareChild_Activate::Save   [0x100c18c0]
// ----------------------------------------------------------------------- //
void CCinematicEventNightmareChild_Activate::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	SaveFloat(hWrite, m_fWait);
	SaveFloat(hWrite, m_fSproutWait);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventNightmareChild_Activate::Load   [0x100b2980]
// ----------------------------------------------------------------------- //
void CCinematicEventNightmareChild_Activate::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_fWait = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSproutWait = g_pServerDE->ReadFromMessageFloat(hRead);
}
