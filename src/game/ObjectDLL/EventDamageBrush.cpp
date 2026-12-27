// EventDamageBrush.cpp -- the events of a brush that damages.
//
// object.lto 0x100b4530 to 0x100b49f0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Print.h"
#include "TriggerBrushDamage.h"


class CCinematicEventDamageBrushEnable : public CCinematicEvent
{
	public:

						CCinematicEventDamageBrushEnable()	{}
						CCinematicEventDamageBrushEnable(char *pName);
						~CCinematicEventDamageBrushEnable();	// 0x100b46b0

		virtual char*	GetName()	{return "CCinematicEventDamageBrushEnable";}	// 0x100b4650
		virtual void	Start();				// 0x100b46c0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventDamageBrushEnable)
REGISTER_COMMAND(CCinematicEventDamageBrushEnable, "damage_brush_enable")
REGISTER_EVENT(CCinematicEventDamageBrushEnable)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushEnable::CCinematicEventDamageBrushEnable   [0x100b4660]
// ----------------------------------------------------------------------- //
CCinematicEventDamageBrushEnable::CCinematicEventDamageBrushEnable(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushEnable::~CCinematicEventDamageBrushEnable   [0x100b46b0]
// ----------------------------------------------------------------------- //
CCinematicEventDamageBrushEnable::~CCinematicEventDamageBrushEnable()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushEnable::Start   [0x100b46c0]
// ----------------------------------------------------------------------- //
void CCinematicEventDamageBrushEnable::Start()
{
	CTriggerBrushDamage *pBrush = CTriggerBrushDamage::Find(m_Name);
	if(!pBrush)
	{
		PrintAll("%s Could not find damage brush with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pBrush->Enable();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventDamageBrushEnable   [0x100b4700]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventDamageBrushEnable(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"damage_brush_enable\"", pContext);
		return 0;
	}

	return new CCinematicEventDamageBrushEnable(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushEnable::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventDamageBrushEnable::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushEnable::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventDamageBrushEnable::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventDamageBrushDisable : public CCinematicEvent
{
	public:

						CCinematicEventDamageBrushDisable()	{}
						CCinematicEventDamageBrushDisable(char *pName);
						~CCinematicEventDamageBrushDisable();	// 0x100b4910

		virtual char*	GetName()	{return "CCinematicEventDamageBrushDisable";}	// 0x100b48b0
		virtual void	Start();				// 0x100b4920
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventDamageBrushDisable)
REGISTER_COMMAND(CCinematicEventDamageBrushDisable, "damage_brush_disable")
REGISTER_EVENT(CCinematicEventDamageBrushDisable)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushDisable::CCinematicEventDamageBrushDisable   [0x100b48c0]
// ----------------------------------------------------------------------- //
CCinematicEventDamageBrushDisable::CCinematicEventDamageBrushDisable(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushDisable::~CCinematicEventDamageBrushDisable   [0x100b4910]
// ----------------------------------------------------------------------- //
CCinematicEventDamageBrushDisable::~CCinematicEventDamageBrushDisable()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushDisable::Start   [0x100b4920]
// ----------------------------------------------------------------------- //
void CCinematicEventDamageBrushDisable::Start()
{
	CTriggerBrushDamage *pBrush = CTriggerBrushDamage::Find(m_Name);
	if(!pBrush)
	{
		PrintAll("%s Could not find water damage brush with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pBrush->Disable();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventDamageBrushDisable   [0x100b4960]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventDamageBrushDisable(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"damage_brush_disable\"", pContext);
		return 0;
	}

	return new CCinematicEventDamageBrushDisable(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushDisable::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventDamageBrushDisable::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDamageBrushDisable::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventDamageBrushDisable::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
