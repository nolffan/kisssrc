// Script.h -- a small script of commands that an object runs. Not complete.
//
// object.lto 0x100c4090 to 0x100c42e0. The names are ours.

#ifndef __SCRIPT_H__
#define __SCRIPT_H__

#include "cpp_server_de.h"

// The size is 0x4c.
class Script
{
	public:

					Script();						// 0x100c4090
					~Script();						// 0x100c40a0

		void		SetName(char *pName);			// 0x100c4130
		void		AddCommand(char *pCommand);		// 0x100c4170
		bool		HasCommands();					// 0x100c41c0
		bool		Compile();						// 0x100c41d0
		void		Run();							// 0x100c4230
		void		Save(HMESSAGEWRITE hWrite);		// 0x100c4260
		void		Load(HMESSAGEREAD hRead);		// 0x100c4290

		char		m_Name[64];			// +0x00
		bool		m_bCompiled;		// +0x40
		void		*m_pCommands;		// +0x44
		int			m_nCommands;		// +0x48
};

// The result is in a buffer of 256 bytes.
char*	FormatString256(char *pDest, char *pFormat, ...);	// 0x1002df30

#endif  // __SCRIPT_H__
