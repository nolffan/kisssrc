// NameList.h -- a list of file names. (The names are ours.)

#ifndef __NAMELIST_H__
#define __NAMELIST_H__

#include <string.h>

#define MAX_LISTED_NAME		127

// Copies a path. Each "\\" or "\\\\" becomes "/". dest must be an array. The
// index is in nChar and nDest.
#define COPY_PATH(dest, src) \
{ \
	unsigned int nChar = 0; \
	unsigned int nDest = 0; \
	for(; nChar < sizeof(dest)-1; nChar++, nDest++) \
	{ \
		if(!(src)[nChar]) \
			break; \
		if((src)[nChar] == '\\') \
		{ \
			(dest)[nDest] = '/'; \
			if((src)[nChar+1] == '\\') \
				nChar++; \
		} \
		else \
			(dest)[nDest] = (src)[nChar]; \
	} \
	if(nChar < sizeof(dest)-1) \
		(dest)[nDest] = 0; \
	else \
		(dest)[sizeof(dest)-1] = 0; \
}

// The size is 0x84.
struct ListedName
{
	char			m_Name[MAX_LISTED_NAME];	// +0x00
	ListedName		*m_pNext;				// +0x80
};

// The size is 8.
class NameList
{
	public:

						NameList()			{m_pFirst = 0; m_nNames = 0;}
						~NameList()			{Clear();}	// 0x20013ec0

		void			Clear()
		{
			ListedName *pName = m_pFirst;
			while(pName)
			{
				ListedName *pNext = pName->m_pNext;
				delete pName;
				pName = pNext;
				m_nNames--;
			}
			m_pFirst = 0;
		}

		// Alphabetical. The second argument has no effect.
		bool			AddSorted(char *pText, int nUnknown);	// 0x20015ba0

		bool			AddFirst(char *pText);			// 0x20015ee0
		// At the end of the list.
		bool			Add(char *pText);			// 0x20015f70

		char*			GetName(int nName)
		{
			ListedName *pName = m_pFirst;
			for(int i=0; i < m_nNames; i++)
			{
				if(i == nName)
					return pName->m_Name;
				pName = pName->m_pNext;
			}
			return 0;
		}

		// -1 if the list does not have the name.
		int				Find(char *pText)
		{
			if(!pText)
				return -1;

			ListedName *pName = m_pFirst;
			for(int i=0; i < m_nNames; i++)
			{
				if(stricmp(pText, pName->m_Name) == 0)
					return i;
				pName = pName->m_pNext;
			}
			return -1;
		}

		ListedName		*m_pFirst;				// +0x00
		int				m_nNames;				// +0x04
};

#endif  // __NAMELIST_H__
