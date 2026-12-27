// EventEarthquake.cpp -- the event that shakes the screen of the players near an object.
//
// object.lto 0x100b49f0 to 0x100b4ec0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CharMgr.h"
#include "CinematicEvent.h"
#include "ObjectGroup.h"
#include "Print.h"
#include "SaveLoad.h"
#include "SpriteEffects.h"
#include "TextUtil.h"


class CCinematicEventEarthquake : public CCinematicEvent
{
	public:

						CCinematicEventEarthquake()	{}
						CCinematicEventEarthquake(char *pGroup, float fScale);
						~CCinematicEventEarthquake();	// 0x100b4bb0

		virtual char*	GetName()	{return "CCinematicEventEarthquake";}	// 0x100b4b10
		virtual void	Start();				// 0x100b4bc0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b4d70
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b4db0

		FixedString<32>		m_Group;		// +0x108: a group of objects, or "player"
		float		m_fScale;		// +0x128
};

DECLARE_EVENT(CCinematicEventEarthquake)
REGISTER_COMMAND(CCinematicEventEarthquake, "earthquake")
REGISTER_EVENT(CCinematicEventEarthquake)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEarthquake::CCinematicEventEarthquake   [0x100b4b20]
// ----------------------------------------------------------------------- //
CCinematicEventEarthquake::CCinematicEventEarthquake(char *pGroup, float fScale)
{
	if(fScale < 0.1f)
		fScale = 0.1f;
	else if(fScale > 5.0f)
		fScale = 5.0f;
	m_Group.Set(pGroup);
	m_fScale = fScale;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEarthquake::~CCinematicEventEarthquake   [0x100b4bb0]
// ----------------------------------------------------------------------- //
CCinematicEventEarthquake::~CCinematicEventEarthquake()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEarthquake::Start   [0x100b4bc0]
// ----------------------------------------------------------------------- //
void CCinematicEventEarthquake::Start()
{
	DVector vPos;
	if(stricmp(m_Group, "player") == 0)
		GetPlayerPos(&vPos);
	else
	{
		ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_Group);
		HOBJECT hObject = pGroup ? pGroup->GetFirst() : 0;
		if(!hObject)
		{
			PrintAll("%s Cant find object with group name \"%s\"", m_Context.m_Text, m_Group.m_Text);
			return;
		}
		g_pServerDE->GetObjectPos(hObject, &vPos);
	}
	AddPoundEffect(&vPos, m_fScale);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventEarthquake   [0x100b4c90]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventEarthquake(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Wrong number of arguments to command \"levelvar\"", pContext);
		return 0;
	}
	if(ppArgs[0][0] == 0)
	{
		PrintAll("%s Empty object name", pContext);
		return 0;
	}

	float fScale;
	if(!ParseFloat(ppArgs[1], &fScale))
	{
		PrintAll("%s Bad magnitude \"%s\"", pContext, ppArgs[1]);
		return 0;
	}

	return new CCinematicEventEarthquake(ppArgs[0], fScale);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEarthquake::Save   [0x100b4d70]
// ----------------------------------------------------------------------- //
void CCinematicEventEarthquake::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Group);
	SaveFloat(hWrite, m_fScale);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEarthquake::Load   [0x100b4db0]
// ----------------------------------------------------------------------- //
void CCinematicEventEarthquake::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Group.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fScale = g_pServerDE->ReadFromMessageFloat(hRead);
}
