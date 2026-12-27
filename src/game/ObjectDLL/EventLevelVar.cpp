// EventLevelVar.cpp -- the events that change a variable of the level.
//
// object.lto 0x100b7590 to 0x100b7b90. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "LevelVars.h"
#include "Print.h"
#include "SaveLoad.h"
#include "TextUtil.h"


class CCinematicEventLevelVar : public CCinematicEvent
{
	public:

						CCinematicEventLevelVar()	{}
						CCinematicEventLevelVar(char *pName, float fValue);
						~CCinematicEventLevelVar();	// 0x100b7720

		virtual char*	GetName()	{return "CCinematicEventLevelVar";}	// 0x100b76b0
		virtual void	Start();				// 0x100b7730
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b7830
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b7870

		FixedString<256>		m_Name;		// +0x108
		float		m_fValue;		// +0x208
};

DECLARE_EVENT(CCinematicEventLevelVar)
REGISTER_COMMAND(CCinematicEventLevelVar, "levelvar")
REGISTER_EVENT(CCinematicEventLevelVar)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVar::CCinematicEventLevelVar   [0x100b76c0]
// ----------------------------------------------------------------------- //
CCinematicEventLevelVar::CCinematicEventLevelVar(char *pName, float fValue)
{
	m_Name.Set(pName);
	m_fValue = fValue;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVar::~CCinematicEventLevelVar   [0x100b7720]
// ----------------------------------------------------------------------- //
CCinematicEventLevelVar::~CCinematicEventLevelVar()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVar::Start   [0x100b7730]
// ----------------------------------------------------------------------- //
void CCinematicEventLevelVar::Start()
{
	SetLevelVar(m_Name, m_fValue);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventLevelVar   [0x100b7750]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventLevelVar(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Wrong number of arguments to command \"levelvar\"", pContext);
		return 0;
	}
	if(ppArgs[0][0] == 0)
	{
		PrintAll("%s Bad variable name \"%s\"", pContext, ppArgs[0]);
		return 0;
	}

	float fValue;
	if(!ParseFloat(ppArgs[1], &fValue))
	{
		PrintAll("%s Bad value parameter \"%s\"", pContext, ppArgs[1]);
		return 0;
	}

	return new CCinematicEventLevelVar(ppArgs[0], fValue);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVar::Save   [0x100b7830]
// ----------------------------------------------------------------------- //
void CCinematicEventLevelVar::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	SaveFloat(hWrite, m_fValue);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVar::Load   [0x100b7870]
// ----------------------------------------------------------------------- //
void CCinematicEventLevelVar::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fValue = g_pServerDE->ReadFromMessageFloat(hRead);
}


class CCinematicEventLevelVarAdd : public CCinematicEvent
{
	public:

						CCinematicEventLevelVarAdd()	{}
						CCinematicEventLevelVarAdd(char *pName, float fValue);
						~CCinematicEventLevelVarAdd();	// 0x100b7a70

		virtual char*	GetName()	{return "CCinematicEventLevelVarAdd";}	// 0x100b7a00
		virtual void	Start();				// 0x100b7a80
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b7830
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b7870

		FixedString<256>		m_Name;		// +0x108
		float		m_fValue;		// +0x208
};

DECLARE_EVENT(CCinematicEventLevelVarAdd)
REGISTER_COMMAND(CCinematicEventLevelVarAdd, "levelvar_add")
REGISTER_EVENT(CCinematicEventLevelVarAdd)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVarAdd::CCinematicEventLevelVarAdd   [0x100b7a10]
// ----------------------------------------------------------------------- //
CCinematicEventLevelVarAdd::CCinematicEventLevelVarAdd(char *pName, float fValue)
{
	m_Name.Set(pName);
	m_fValue = fValue;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVarAdd::~CCinematicEventLevelVarAdd   [0x100b7a70]
// ----------------------------------------------------------------------- //
CCinematicEventLevelVarAdd::~CCinematicEventLevelVarAdd()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVarAdd::Start   [0x100b7a80]
// ----------------------------------------------------------------------- //
void CCinematicEventLevelVarAdd::Start()
{
	AddLevelVar(m_Name, m_fValue);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventLevelVarAdd   [0x100b7aa0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventLevelVarAdd(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Wrong number of arguments to command \"levelvar_add\"", pContext);
		return 0;
	}
	if(ppArgs[0][0] == 0)
	{
		PrintAll("%s Bad variable name \"%s\"", pContext, ppArgs[0]);
		return 0;
	}

	float fValue;
	if(!ParseFloat(ppArgs[1], &fValue))
	{
		PrintAll("%s Bad increment parameter \"%s\"", pContext, ppArgs[1]);
		return 0;
	}

	return new CCinematicEventLevelVarAdd(ppArgs[0], fValue);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVarAdd::Save   [0x100b7830]
// ----------------------------------------------------------------------- //
void CCinematicEventLevelVarAdd::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	SaveFloat(hWrite, m_fValue);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLevelVarAdd::Load   [0x100b7870]
// ----------------------------------------------------------------------- //
void CCinematicEventLevelVarAdd::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fValue = g_pServerDE->ReadFromMessageFloat(hRead);
}
