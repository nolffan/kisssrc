// ScriptCommands.h -- a script of commands that an object of the level has. Not complete.
//
// object.lto 0x100c4090 to 0x100c5550. The names are ours.

#ifndef __SCRIPTCOMMANDS_H__
#define __SCRIPTCOMMANDS_H__

#include "cpp_server_de.h"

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

		char		m_Name[64];
		bool		m_bCreated;						// +0x40
		void		*m_pCommands;					// +0x44
		int			m_nCommands;					// +0x48
};

// The scripts of the cinematics.
void*	LoadScript(char *pName);					// 0x100c50c0: gives the script, or 0
void	PlayScript(char *pName);					// 0x100c5340
void	StopScript(char *pName);					// 0x100c5430

#endif  // __SCRIPTCOMMANDS_H__
