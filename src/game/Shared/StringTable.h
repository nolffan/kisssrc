// StringTable.h -- the texts of SRes.dll.
//
// object.lto 0x10101fb0 to 0x10102120. The names are ours.

#ifndef __STRINGTABLE_H__
#define __STRINGTABLE_H__

#define MAX_TABLE_STRINGS	32
#define MAX_TABLE_LENGTH	512

// The last 32 texts stay valid. The size is 0x400c.
class StringTable
{
	public:

				StringTable();
				~StringTable()			{Unload();}
		int		Load(char *pFilename);
		void	Unload();
		int		SetModule(void *hModule);	// 0x200dcdf0: only cshell.dll has it. Unload does not free it

		void	Next()
		{
			m_nNext++;
			if(m_nNext >= MAX_TABLE_STRINGS)
				m_nNext = 0;
		}

		void	*m_hModule;				// +0x0000
		char	m_Strings[MAX_TABLE_STRINGS][MAX_TABLE_LENGTH];
		int		m_nNext;				// +0x4004
		int		m_bLoaded;				// +0x4008
};

extern StringTable	g_StringTable;		// 0x1016ee90

void	LoadStringTable(char *pFilename);	// 0x10101fb0, 0x200dcc00
char*	FormatTableString(int nId, ...);	// 0x10101fc0, 0x200dcc20
void	FormatTableText(int nId, char *pBuffer, int nLen, ...);	// 0x200dccf0: only cshell.dll has it
int		SetStringTable(void *hModule);		// 0x200dcc10: only cshell.dll has it
int		LoadTableString(int nId, char *pBuffer, int nLen);	// 0x200dcd40: only cshell.dll has it
char*	GetTableString(int nId);			// 0x10102040, 0x200dcca0

#endif  // __STRINGTABLE_H__
