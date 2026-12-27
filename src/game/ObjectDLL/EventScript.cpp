// EventScript.cpp -- the events of the scripts, and those that show text.
//
// object.lto 0x100b8070 to 0x100b98e0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include <stdlib.h>
#include <stdio.h>
#include "CinematicEvent.h"
#include "CinematicScript.h"
#include "IndexFile.h"
#include "Print.h"
#include "SaveLoad.h"
#include "ServerShell.h"


class CCinematicEventCPrint : public CCinematicEvent
{
	public:

						CCinematicEventCPrint()	{}
						CCinematicEventCPrint(char *pName);
						~CCinematicEventCPrint();	// 0x100b81f0

		virtual char*	GetName()	{return "CCinematicEventCPrint";}	// 0x100b8190
		virtual void	Start();				// 0x100b8200
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventCPrint)
REGISTER_COMMAND(CCinematicEventCPrint, "cprint")
REGISTER_EVENT(CCinematicEventCPrint)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCPrint::CCinematicEventCPrint   [0x100b81a0]
// ----------------------------------------------------------------------- //
CCinematicEventCPrint::CCinematicEventCPrint(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCPrint::~CCinematicEventCPrint   [0x100b81f0]
// ----------------------------------------------------------------------- //
CCinematicEventCPrint::~CCinematicEventCPrint()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCPrint::Start   [0x100b8200]
// ----------------------------------------------------------------------- //
void CCinematicEventCPrint::Start()
{
	ConsolePrintf("%s", m_Name.m_Text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCPrint   [0x100b8220]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCPrint(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
	{
		PrintAll("%s Too many arguments to command \"CPrint\"", pContext);
		return 0;
	}

	return new CCinematicEventCPrint(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCPrint::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventCPrint::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCPrint::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventCPrint::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventScriptLoad : public CCinematicEvent
{
	public:

						CCinematicEventScriptLoad()	{}
						CCinematicEventScriptLoad(char *pName);
						~CCinematicEventScriptLoad();	// 0x100b8430

		virtual char*	GetName()	{return "CCinematicEventScriptLoad";}	// 0x100b83d0
		virtual void	Start();				// 0x100b8440
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventScriptLoad)
REGISTER_COMMAND(CCinematicEventScriptLoad, "scriptload")
REGISTER_EVENT(CCinematicEventScriptLoad)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptLoad::CCinematicEventScriptLoad   [0x100b83e0]
// ----------------------------------------------------------------------- //
CCinematicEventScriptLoad::CCinematicEventScriptLoad(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptLoad::~CCinematicEventScriptLoad   [0x100b8430]
// ----------------------------------------------------------------------- //
CCinematicEventScriptLoad::~CCinematicEventScriptLoad()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptLoad::Start   [0x100b8440]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptLoad::Start()
{
	LoadScript(m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventScriptLoad   [0x100b8450]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventScriptLoad(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"scriptload\"", pContext);

	return new CCinematicEventScriptLoad(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptLoad::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptLoad::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptLoad::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptLoad::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventScriptPlay : public CCinematicEvent
{
	public:

						CCinematicEventScriptPlay()	{}
						CCinematicEventScriptPlay(char *pName);
						~CCinematicEventScriptPlay();	// 0x100b8660

		virtual char*	GetName()	{return "CCinematicEventScriptPlay";}	// 0x100b8600
		virtual void	Start();				// 0x100b8670
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventScriptPlay)
REGISTER_COMMAND(CCinematicEventScriptPlay, "scriptplay")
REGISTER_EVENT(CCinematicEventScriptPlay)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptPlay::CCinematicEventScriptPlay   [0x100b8610]
// ----------------------------------------------------------------------- //
CCinematicEventScriptPlay::CCinematicEventScriptPlay(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptPlay::~CCinematicEventScriptPlay   [0x100b8660]
// ----------------------------------------------------------------------- //
CCinematicEventScriptPlay::~CCinematicEventScriptPlay()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptPlay::Start   [0x100b8670]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptPlay::Start()
{
	PlayScript(m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventScriptPlay   [0x100b8680]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventScriptPlay(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"scriptplay\"", pContext);

	return new CCinematicEventScriptPlay(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptPlay::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptPlay::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptPlay::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptPlay::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventScriptAbort : public CCinematicEvent
{
	public:

						CCinematicEventScriptAbort()	{}
						CCinematicEventScriptAbort(char *pName);
						~CCinematicEventScriptAbort();	// 0x100b8890

		virtual char*	GetName()	{return "CCinematicEventScriptAbort";}	// 0x100b8830
		virtual void	Start();				// 0x100b88a0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventScriptAbort)
REGISTER_COMMAND(CCinematicEventScriptAbort, "scriptabort")
REGISTER_EVENT(CCinematicEventScriptAbort)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptAbort::CCinematicEventScriptAbort   [0x100b8840]
// ----------------------------------------------------------------------- //
CCinematicEventScriptAbort::CCinematicEventScriptAbort(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptAbort::~CCinematicEventScriptAbort   [0x100b8890]
// ----------------------------------------------------------------------- //
CCinematicEventScriptAbort::~CCinematicEventScriptAbort()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptAbort::Start   [0x100b88a0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptAbort::Start()
{
	StopScript(m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventScriptAbort   [0x100b88b0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventScriptAbort(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"scriptabort\"", pContext);

	return new CCinematicEventScriptAbort(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptAbort::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptAbort::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptAbort::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptAbort::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventCheatScript : public CCinematicEvent
{
	public:

						CCinematicEventCheatScript()	{}
						CCinematicEventCheatScript(char *pName);

		virtual char*	GetName()	{return "CCinematicEventCheatScript";}	// 0x100b8a80
		virtual void	Start();				// 0x100b8ad0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c1be0

		char		m_Name[127];		// +0x108
};

DECLARE_EVENT(CCinematicEventCheatScript)
REGISTER_COMMAND(CCinematicEventCheatScript, "cheatscript")
REGISTER_EVENT(CCinematicEventCheatScript)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCheatScript::CCinematicEventCheatScript   [0x100b8a90]
// ----------------------------------------------------------------------- //
CCinematicEventCheatScript::CCinematicEventCheatScript(char *pName)
{
	strncpy(m_Name, pName, 126);
	m_Name[126] = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCheatScript::Start   [0x100b8ad0]
// ----------------------------------------------------------------------- //
void CCinematicEventCheatScript::Start()
{
	if(g_pServerShell->m_GameInfo.m_nType != 0)
		return;

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("CheatScripts");
	if(hVar && g_pCommonLT->GetVarValueFloat(hVar) != 0.0f)
		PlayScript(m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCheatScript   [0x100b8b20]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCheatScript(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
		PrintAll("%s Wrong number of arguments to command \"cheatscript\".", pContext);

	return new CCinematicEventCheatScript(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCheatScript::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventCheatScript::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCheatScript::Load   [0x100c1be0]
// ----------------------------------------------------------------------- //
void CCinematicEventCheatScript::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventEndingScript : public CCinematicEvent
{
	public:

						CCinematicEventEndingScript()	{}
						CCinematicEventEndingScript(char *pName);

		virtual char*	GetName()	{return "CCinematicEventEndingScript";}	// 0x100b8ca0
		virtual void	Start();				// 0x100b8cf0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c1be0

		char		m_Name[256];		// +0x108
};

DECLARE_EVENT(CCinematicEventEndingScript)
REGISTER_COMMAND_TYPE(CCinematicEventEndingScript, "endingscript", SCRIPTCMD_ENDING)
REGISTER_EVENT(CCinematicEventEndingScript)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEndingScript::CCinematicEventEndingScript   [0x100b8cb0]
// ----------------------------------------------------------------------- //
CCinematicEventEndingScript::CCinematicEventEndingScript(char *pName)
{
	strncpy(m_Name, pName, 255);
	m_Name[255] = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEndingScript::Start   [0x100b8cf0]
// ----------------------------------------------------------------------- //
void CCinematicEventEndingScript::Start()
{
	if(stricmp(m_Name, "none") != 0)
		LoadScript(m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventEndingScript   [0x100b8d20]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventEndingScript(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
		PrintAll("%s Wrong number of arguments to command \"endingscript\".", pContext);

	return new CCinematicEventEndingScript(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEndingScript::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventEndingScript::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventEndingScript::Load   [0x100c1be0]
// ----------------------------------------------------------------------- //
void CCinematicEventEndingScript::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventPrintMessage : public CCinematicEvent
{
	public:

						CCinematicEventPrintMessage()	{}
						CCinematicEventPrintMessage(int nMessage, bool bColor, float fTime);

		virtual char*	GetName()	{return "CCinematicEventPrintMessage";}	// 0x100b8ea0
		virtual void	Start();				// 0x100b8ef0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b92a0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b92f0

		int		m_nMessage;		// +0x108
		bool		m_bColor;		// +0x10c
		float		m_fShowTime;		// +0x110
};

DECLARE_EVENT(CCinematicEventPrintMessage)
REGISTER_COMMAND(CCinematicEventPrintMessage, "print_message")
REGISTER_EVENT(CCinematicEventPrintMessage)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventPrintMessage::CCinematicEventPrintMessage   [0x100b8eb0]
// ----------------------------------------------------------------------- //
CCinematicEventPrintMessage::CCinematicEventPrintMessage(int nMessage, bool bColor, float fTime)
{
	m_nMessage = nMessage;
	m_fShowTime = fTime;
	m_bColor = bColor;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventPrintMessage::Start   [0x100b8ef0]
// ----------------------------------------------------------------------- //
void CCinematicEventPrintMessage::Start()
{
	if(m_bColor == true)
		PrintColor(0, 1, m_fShowTime, g_pMapMessages->GetName(m_nMessage));
	else
		PrintColor(0, 0, m_fShowTime, g_pMapMessages->GetName(m_nMessage));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventPrintMessage   [0x100b8f70]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventPrintMessage(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 3)
		PrintAll("%s Wrong number of arguments to command \"PrintMessage\".", pContext);

	bool bColor = atoi(ppArgs[0]) != 0;
	float fTime = (float)atof(ppArgs[1]);
	if(fTime <= 0.0f)
		fTime = 3.0f;
	int nMessage = atoi(ppArgs[2]);

	return new CCinematicEventPrintMessage(nMessage, bColor, fTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventPrintMessage::Save   [0x100b92a0]
// ----------------------------------------------------------------------- //
void CCinematicEventPrintMessage::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nMessage);
	g_pServerDE->WriteToMessageByte(hWrite, m_bColor);
	SaveFloat(hWrite, m_fShowTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventPrintMessage::Load   [0x100b92f0]
// ----------------------------------------------------------------------- //
void CCinematicEventPrintMessage::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_nMessage = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bColor = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_fShowTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


class CCinematicEventCenterPrint : public CCinematicEvent
{
	public:

						CCinematicEventCenterPrint()	{}
						CCinematicEventCenterPrint(int nMessage, bool bColor, float fTime);

		virtual char*	GetName()	{return "CCinematicEventCenterPrint";}	// 0x100b9140
		virtual void	Start();				// 0x100b9190
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b92a0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b92f0

		int		m_nMessage;		// +0x108
		bool		m_bColor;		// +0x10c
		float		m_fShowTime;		// +0x110
};

DECLARE_EVENT(CCinematicEventCenterPrint)
REGISTER_COMMAND(CCinematicEventCenterPrint, "center_print")
REGISTER_EVENT(CCinematicEventCenterPrint)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCenterPrint::CCinematicEventCenterPrint   [0x100b9150]
// ----------------------------------------------------------------------- //
CCinematicEventCenterPrint::CCinematicEventCenterPrint(int nMessage, bool bColor, float fTime)
{
	m_nMessage = nMessage;
	m_fShowTime = fTime;
	m_bColor = bColor;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCenterPrint::Start   [0x100b9190]
// ----------------------------------------------------------------------- //
void CCinematicEventCenterPrint::Start()
{
	PrintColor2(0, 0, m_fShowTime, g_pMapMessages->GetName(m_nMessage));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCenterPrint   [0x100b91d0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCenterPrint(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 3)
		PrintAll("%s Wrong number of arguments to command \"center_print\".", pContext);

	bool bColor = atoi(ppArgs[0]) != 0;
	float fTime = (float)atof(ppArgs[1]);
	if(fTime <= 0.0f)
		fTime = 3.0f;
	int nMessage = atoi(ppArgs[2]);

	return new CCinematicEventCenterPrint(nMessage, bColor, fTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCenterPrint::Save   [0x100b92a0]
// ----------------------------------------------------------------------- //
void CCinematicEventCenterPrint::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nMessage);
	g_pServerDE->WriteToMessageByte(hWrite, m_bColor);
	SaveFloat(hWrite, m_fShowTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCenterPrint::Load   [0x100b92f0]
// ----------------------------------------------------------------------- //
void CCinematicEventCenterPrint::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_nMessage = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bColor = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_fShowTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


class CCinematicEventSubTitle : public CCinematicEvent
{
	public:

						CCinematicEventSubTitle()	{}
						CCinematicEventSubTitle(char *pText, float fTime);

		virtual char*	GetName()	{return "CCinematicEventSubTitle";}	// 0x100b9440
		virtual void	Start();				// 0x100b9490
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b7830
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b9560

		char		m_Text[256];		// +0x108
		float		m_fShowTime;		// +0x208
};

DECLARE_EVENT(CCinematicEventSubTitle)
REGISTER_COMMAND(CCinematicEventSubTitle, "subtitle")
REGISTER_EVENT(CCinematicEventSubTitle)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSubTitle::CCinematicEventSubTitle   [0x100b9450]
// ----------------------------------------------------------------------- //
CCinematicEventSubTitle::CCinematicEventSubTitle(char *pText, float fTime)
{
	_snprintf(m_Text, 255, "%s", pText);
	m_fShowTime = fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSubTitle::Start   [0x100b9490]
// ----------------------------------------------------------------------- //
void CCinematicEventSubTitle::Start()
{
	PrintColor3(0, 1, m_fShowTime, m_Text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventSubTitle   [0x100b94b0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventSubTitle(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
		PrintAll("%s Wrong number of arguments to command \"SubTitle\".", pContext);

	float fTime = (float)atof(ppArgs[0]);
	if(fTime <= 0.0f)
		fTime = 3.0f;

	return new CCinematicEventSubTitle(ppArgs[1], fTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSubTitle::Save   [0x100b7830]
// ----------------------------------------------------------------------- //
void CCinematicEventSubTitle::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Text);
	SaveFloat(hWrite, m_fShowTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSubTitle::Load   [0x100b9560]
// ----------------------------------------------------------------------- //
void CCinematicEventSubTitle::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Text, g_pServerDE->ReadFromMessageString(hRead));
	m_fShowTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


class CCinematicEventCenterText : public CCinematicEvent
{
	public:

						CCinematicEventCenterText()	{}
						CCinematicEventCenterText(char *pText, bool bColor, float fTime);

		virtual char*	GetName()	{return "CCinematicEventCenterText";}	// 0x100b96c0
		virtual void	Start();				// 0x100b9720
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b9800
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b9850

		char		m_Text[256];		// +0x108
		bool		m_bColor;		// +0x208
		float		m_fShowTime;		// +0x20c
};

DECLARE_EVENT(CCinematicEventCenterText)
REGISTER_COMMAND(CCinematicEventCenterText, "center_text")
REGISTER_EVENT(CCinematicEventCenterText)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCenterText::CCinematicEventCenterText   [0x100b96d0]
// ----------------------------------------------------------------------- //
CCinematicEventCenterText::CCinematicEventCenterText(char *pText, bool bColor, float fTime)
{
	strncpy(m_Text, pText, 255);
	m_Text[255] = 0;
	m_fShowTime = fTime;
	m_bColor = bColor;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCenterText::Start   [0x100b9720]
// ----------------------------------------------------------------------- //
void CCinematicEventCenterText::Start()
{
	PrintColor2(0, 0, m_fShowTime, m_Text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventCenterText   [0x100b9740]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventCenterText(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 3)
		PrintAll("%s Wrong number of arguments to command \"center_text\".", pContext);

	bool bColor = atoi(ppArgs[0]) != 0;
	float fTime = (float)atof(ppArgs[1]);
	if(fTime <= 0.0f)
		fTime = 3.0f;

	return new CCinematicEventCenterText(ppArgs[2], bColor, fTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCenterText::Save   [0x100b9800]
// ----------------------------------------------------------------------- //
void CCinematicEventCenterText::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Text);
	g_pServerDE->WriteToMessageByte(hWrite, m_bColor);
	SaveFloat(hWrite, m_fShowTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventCenterText::Load   [0x100b9850]
// ----------------------------------------------------------------------- //
void CCinematicEventCenterText::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Text, g_pServerDE->ReadFromMessageString(hRead));
	m_bColor = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_fShowTime = g_pServerDE->ReadFromMessageFloat(hRead);
}
