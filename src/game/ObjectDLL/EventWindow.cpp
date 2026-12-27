// EventWindow.cpp -- the events of a CWindow.
//
// object.lto 0x100c0da0 to 0x100c1630. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Print.h"
#include "Window.h"


class CCinematicEventWindowBreak : public CCinematicEvent
{
	public:

						CCinematicEventWindowBreak()	{}
						CCinematicEventWindowBreak(char *pName);
						~CCinematicEventWindowBreak();	// 0x100c0f20

		virtual char*	GetName()	{return "CCinematicEventWindowBreak";}	// 0x100c0ec0
		virtual void	Start();				// 0x100c0f30
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventWindowBreak)
REGISTER_COMMAND(CCinematicEventWindowBreak, "window_break")
REGISTER_EVENT(CCinematicEventWindowBreak)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowBreak::CCinematicEventWindowBreak   [0x100c0ed0]
// ----------------------------------------------------------------------- //
CCinematicEventWindowBreak::CCinematicEventWindowBreak(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowBreak::~CCinematicEventWindowBreak   [0x100c0f20]
// ----------------------------------------------------------------------- //
CCinematicEventWindowBreak::~CCinematicEventWindowBreak()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowBreak::Start   [0x100c0f30]
// ----------------------------------------------------------------------- //
void CCinematicEventWindowBreak::Start()
{
	CWindow *pWindow = CWindow::Find(m_Name);
	if(!pWindow)
	{
		PrintAll("%s Could not find window with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pWindow->Break();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWindowBreak   [0x100c0f70]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWindowBreak(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"window_break\"", pContext);
		return 0;
	}

	return new CCinematicEventWindowBreak(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowBreak::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventWindowBreak::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowBreak::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventWindowBreak::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventWindowReset : public CCinematicEventWindowBreak
{
	public:

						CCinematicEventWindowReset()	{}
						CCinematicEventWindowReset(char *pName);

		virtual char*	GetName()	{return "CCinematicEventWindowReset";}	// 0x100c1100
		virtual void	Start();				// 0x100c1130
};

DECLARE_EVENT(CCinematicEventWindowReset)
REGISTER_COMMAND(CCinematicEventWindowReset, "window_reset")
REGISTER_EVENT(CCinematicEventWindowReset)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowReset::CCinematicEventWindowReset   [0x100c1110]
// ----------------------------------------------------------------------- //
CCinematicEventWindowReset::CCinematicEventWindowReset(char *pName) : CCinematicEventWindowBreak(pName)
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowReset::Start   [0x100c1130]
// ----------------------------------------------------------------------- //
void CCinematicEventWindowReset::Start()
{
	CWindow *pWindow = CWindow::Find(m_Name);
	if(!pWindow)
	{
		PrintAll("%s Could not find window with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pWindow->Restore();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWindowReset   [0x100c1170]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWindowReset(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"window_reset\"", pContext);
		return 0;
	}

	return new CCinematicEventWindowReset(ppArgs[0]);
}


class CCinematicEventWindowHide : public CCinematicEventWindowBreak
{
	public:

						CCinematicEventWindowHide()	{}
						CCinematicEventWindowHide(char *pName);

		virtual char*	GetName()	{return "CCinematicEventWindowHide";}	// 0x100c1300
		virtual void	Start();				// 0x100c1330
};

DECLARE_EVENT(CCinematicEventWindowHide)
REGISTER_COMMAND(CCinematicEventWindowHide, "window_hide")
REGISTER_EVENT(CCinematicEventWindowHide)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowHide::CCinematicEventWindowHide   [0x100c1310]
// ----------------------------------------------------------------------- //
CCinematicEventWindowHide::CCinematicEventWindowHide(char *pName) : CCinematicEventWindowBreak(pName)
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowHide::Start   [0x100c1330]
// ----------------------------------------------------------------------- //
void CCinematicEventWindowHide::Start()
{
	CWindow *pWindow = CWindow::Find(m_Name);
	if(!pWindow)
	{
		PrintAll("%s Could not find window with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pWindow->Hide();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWindowHide   [0x100c1370]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWindowHide(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"window_hide\"", pContext);
		return 0;
	}

	return new CCinematicEventWindowHide(ppArgs[0]);
}


class CCinematicEventWindowShow : public CCinematicEventWindowBreak
{
	public:

						CCinematicEventWindowShow()	{}
						CCinematicEventWindowShow(char *pName);

		virtual char*	GetName()	{return "CCinematicEventWindowShow";}	// 0x100c1530
		virtual void	Start();				// 0x100c1560
};

DECLARE_EVENT(CCinematicEventWindowShow)
REGISTER_COMMAND(CCinematicEventWindowShow, "window_show")
REGISTER_EVENT(CCinematicEventWindowShow)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowShow::CCinematicEventWindowShow   [0x100c1540]
// ----------------------------------------------------------------------- //
CCinematicEventWindowShow::CCinematicEventWindowShow(char *pName) : CCinematicEventWindowBreak(pName)
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWindowShow::Start   [0x100c1560]
// ----------------------------------------------------------------------- //
void CCinematicEventWindowShow::Start()
{
	CWindow *pWindow = CWindow::Find(m_Name);
	if(!pWindow)
	{
		PrintAll("%s Could not find window with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pWindow->Show();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWindowShow   [0x100c15a0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWindowShow(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"window_show\"", pContext);
		return 0;
	}

	return new CCinematicEventWindowShow(ppArgs[0]);
}
