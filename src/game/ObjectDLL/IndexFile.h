// IndexFile.h -- a text file with a list of names. A message gives the index of a name.
//
// object.lto 0x100dcba0 to 0x100dd060. The names are ours.

#ifndef __INDEXFILE_H__
#define __INDEXFILE_H__

#include <string.h>
#include "cpp_server_de.h"

#define MAX_INDEX_FIELDS	4

// Each line has a name and up to four fields. A ':' comes between them.
// '//' and ';' start a comment. The size is 0x10.
class IndexFile
{
	public:

					IndexFile(char *pFilename);
					~IndexFile();
		DRESULT		Load(char *pFilename, DDWORD dwUnused);

		// The index of the name, or -1. A '\\' in the name is a '/' in the file.
		char		Find(char *pName)
		{
			char name[256];
			int i;

			for(i=0; pName[i]; i++)
			{
				if(pName[i] == '\\')
					name[i] = '/';
				else
					name[i] = pName[i];
			}
			name[i] = 0;

			for(int n=0; n < m_nNames; n++)
			{
				if(stricmp(name, m_ppNames[n]) == 0)
					return n;
			}

			return -1;
		}

		// The same, for the files of a model.
		int			FindFile(char *pName)
		{
			char name[256];
			int i;

			if(!pName)
				return -1;

			for(i=0; pName[i]; i++)
			{
				if(pName[i] == '\\')
					name[i] = '/';
				else
					name[i] = pName[i];
			}
			name[i] = 0;

			for(i=0; i < m_nNames; i++)
			{
				if(stricmp(name, m_ppNames[i]) == 0)
					return i;
			}

			return -1;
		}

		// The same, for the names of the levels.
		int			FindName(char *pName)
		{
			char name[256];
			int i;

			if(!pName)
				return -1;

			for(i=0; *pName; i++, pName++)
			{
				if(*pName == '\\')
					name[i] = '/';
				else
					name[i] = *pName;
			}
			name[i] = 0;

			for(i=0; i < m_nNames; i++)
			{
				if(stricmp(name, m_ppNames[i]) == 0)
					return i;
			}

			return -1;
		}

		char*		GetName(int i)
		{
			if(i >= m_nNames)
				return 0;
			return m_ppNames[i];
		}

		char*		GetField(int i, int nField)
		{
			if(i >= m_nNames)
				return 0;
			if(nField >= m_nFields)
				return 0;
			if(!m_ppFields)
				return 0;
			return m_ppFields[i*m_nFields + nField];
		}

		char		**m_ppNames;		// +0x00
		char		**m_ppFields;		// +0x04: m_nFields for each name
		int			m_nNames;			// +0x08
		int			m_nFields;			// +0x0c
};

extern IndexFile	*g_pNodeIndices;	// 0x1016428c
extern IndexFile	*g_pModelIndices;	// 0x10164278
extern IndexFile	*g_pSkinIndices;	// 0x1016426c
extern IndexFile	*g_pMusicIndices;	// 0x10164290
extern IndexFile	*g_pMessageIndices;	// 0x10164284
extern IndexFile	*g_pSpriteIndices;	// 0x10164268
extern IndexFile	*g_pPamphletIndices;	// 0x10164270
extern IndexFile	*g_pGibIndices;		// 0x10164280
extern IndexFile	*g_pWorldOrder;		// 0x10164294
extern IndexFile	*g_pTextureIndices;	// 0x10164288
extern IndexFile	*g_pQuestNames;		// 0x10164274
extern IndexFile	*g_pMapMessages;	// 0x1016427c

#endif  // __INDEXFILE_H__
