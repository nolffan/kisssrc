// CinematicEvent.h -- the events of a script: one class for each command.
//
// object.lto 0x100c3f70 to 0x100c4090 (CCinematicEvent), 0x100c43a0 to 0x100c4510
// (ScriptCommand), 0x100c5a60 to 0x100c5d40 (EventClass). The names of the events and of the
// commands are in the retail binary. The other names are ours.
//
// A script is a text file. Each line has a time, the name of a command, and the arguments of
// the command. The function of the command makes an event object from the arguments. A saved
// game has the class name of each event. The list of the EventClass objects gives the class.

#ifndef __CINEMATICEVENT_H__
#define __CINEMATICEVENT_H__

#include "cpp_server_de.h"
#include "StrCopy.h"

// The values of ScriptCommand's nType.
#define SCRIPTCMD_NORMAL	0
#define SCRIPTCMD_CAMERA	1		// The script uses the camera of the cinematics.
#define SCRIPTCMD_ENDING	2		// The argument is the script that plays after an abort.

// The size is 0x108.
class CCinematicEvent
{
	public:

						CCinematicEvent();						// 0x100c3f70
		virtual			~CCinematicEvent();						// 0x100c3fb0

		virtual char*	GetName()=0;
		virtual void	Start()=0;
		virtual void	Update(float fTime)		{}				// 0x100d3d40
		virtual bool	IsDone()				{return true;}	// 0x100b9e50
		virtual void	Save(HMESSAGEWRITE hWrite);				// 0x100c4000
		virtual void	Load(HMESSAGEREAD hRead);				// 0x100c4030

		void			SetContext(char *pText);				// 0x100c3fc0

		void			SetTime(float fTime)	{m_fTime = fTime;}

		float				m_fTime;		// +0x04: the time in the script
		FixedString<256>	m_Context;		// +0x08: the file and the line, for the messages
};

typedef CCinematicEvent*	(*ParseCommandFn)(char *pContext, int nArgs, char **ppArgs);
typedef CCinematicEvent*	(*CreateEventFn)();

// The size is 0x10c.
struct CommandNode
{
						CommandNode()			{m_nType = SCRIPTCMD_NORMAL;}

	FixedString<256>	m_Name;					// +0x00: in lower case
	ParseCommandFn		m_pfnParse;				// +0x100
	CommandNode			*m_pNext;				// +0x104
	int					m_nType;				// +0x108: SCRIPTCMD_
};

// Each static object puts a command in the list.
class ScriptCommand
{
	public:

						ScriptCommand(char *pName, ParseCommandFn pfnParse);			// 0x100c43a0
						ScriptCommand(char *pName, ParseCommandFn pfnParse, int nType);	// 0x100c4440
						~ScriptCommand();			// 0x100c44e0: deletes the full list
};

// Each static object puts a class in the sorted list.
class EventClass
{
	public:

						EventClass(char *pName, CreateEventFn pfnCreate);				// 0x100c5a60
						~EventClass();				// 0x100c5b80: deletes the full list

		char			*m_pName;				// +0x00
		CreateEventFn	m_pfnCreate;			// +0x04
};

// Makes an event from the name of its class, or gives NULL.
CCinematicEvent*	CreateCinematicEvent(char *pName);		// 0x100c5c60

// The static objects of an event. cmd is the name of the command.
#define DECLARE_EVENT(cls) \
	static CCinematicEvent* Parse##cls(char *pContext, int nArgs, char **ppArgs); \
	static CCinematicEvent* Create##cls();

#define REGISTER_COMMAND(cls, cmd) \
	static ScriptCommand s_Command##cls(cmd, Parse##cls);

#define REGISTER_COMMAND_TYPE(cls, cmd, type) \
	static ScriptCommand s_Command##cls(cmd, Parse##cls, type);

#define REGISTER_EVENT(cls) \
	static EventClass s_Class##cls(#cls, Create##cls); \
	static CCinematicEvent* Create##cls() {return new cls;}

#endif  // __CINEMATICEVENT_H__
