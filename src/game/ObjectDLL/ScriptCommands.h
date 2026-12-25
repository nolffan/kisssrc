// ScriptCommands.h -- a script of commands that an object of the level has. Not complete.
//
// object.lto 0x100c4090 to 0x100c5550. The names are ours.

#ifndef __SCRIPTCOMMANDS_H__
#define __SCRIPTCOMMANDS_H__

#include "cpp_server_de.h"
#include "StrCopy.h"

// The commands of a script that does not come from a file. The size of a line is 0x104.
struct CommandLine
{
						CommandLine()		{m_pNext = 0;}

	FixedString<256>	m_Text;					// +0x00
	CommandLine			*m_pNext;				// +0x100
};

class CommandLineList
{
	public:

						CommandLineList()	{m_pFirst = 0; m_nLines = 0;}
						~CommandLineList()	{Clear();}

		void			Clear()									// 0x100c42e0
						{
							while(m_pFirst)
							{
								CommandLine *pNext = m_pFirst->m_pNext;
								delete m_pFirst;
								m_pFirst = pNext;
							}
							m_nLines = 0;
						}
		CommandLine*	Add();									// 0x100c4320: at the end. m_nLines does not change

		CommandLine		*m_pFirst;				// +0x00
		int				m_nLines;				// +0x04
};

// The size is 0x4c.
class ScriptCommands
{
	public:

					ScriptCommands();				// 0x100c4090
					~ScriptCommands();				// 0x100c40a0

		void		SetName(char *pName);			// 0x100c4130
		void		AddCommand(char *pCommand);		// 0x100c4170
		bool		HasCommands();					// 0x100c41c0
		bool		CreateScript();					// 0x100c41d0
		void		Play();							// 0x100c4230
		void		Stop();							// 0x100c4240
		bool		IsCreated();					// 0x100c4250
		void		Save(HMESSAGEWRITE hWrite);		// 0x100c4260
		void		Load(HMESSAGEREAD hRead);		// 0x100c4290

		FixedString<64>	m_Name;					// +0x00
		bool		m_bCreated;						// +0x40
		CommandLineList	m_Commands;				// +0x44
};

// The scripts of the cinematics.
class CinematicScript;

CinematicScript*	LoadScript(char *pName);	// 0x100c50c0: gives the script, or 0
void	PlayScript(char *pName);					// 0x100c5340
void	StopScript(char *pName);					// 0x100c5430

#endif  // __SCRIPTCOMMANDS_H__
