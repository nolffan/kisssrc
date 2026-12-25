// CacheList.h -- a list of the files that the engine must load before the level starts.
//
// object.lto 0x100d6500 to 0x100d66d0. The names are ours.

#ifndef __CACHELIST_H__
#define __CACHELIST_H__

#include <string.h>
#include "cpp_server_de.h"

// The type is a FT_ code. The size is 0x84.
struct CacheNode
{
				CacheNode(char *pName, DBYTE nType)
	{
		int nLen = strlen(pName);
		for(int i=0; i <= nLen && i < 0x7e; i++)
		{
			if(pName[i] == '\\')
				m_Name[i] = '/';
			else
				m_Name[i] = pName[i];
		}
		m_Name[0x7e] = 0;
		m_nType = nType;
		m_pNext = 0;
	}

	char		m_Name[0x7f];
	DBYTE		m_nType;			// +0x7f
	CacheNode	*m_pNext;			// +0x80
};

class CacheHead
{
	public:

					CacheHead();
					~CacheHead()			{Clear();}
		void		Clear();

		CacheNode	*m_pFirst;
};

class CacheList : public CacheHead
{
	public:

		void		Start()				// 0x100d64e0
		{
			if(m_pFirst)
				Clear();
			m_bActive = true;
		}

		void		Add(DDWORD nType, char *pName);
		void		CacheAll();
		bool		Find(char *pName);

		bool		m_bActive;			// +0x04
};

extern CacheList	g_CacheList;		// 0x1015ba50

#endif  // __CACHELIST_H__
