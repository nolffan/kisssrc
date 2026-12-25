// NightmareFetus.h -- CNightmareFetus, the fetus of the Nightmare Child.
//
// object.lto 0x1000c0a0 to 0x1000fa20. The names are ours, but for the names
// of the class and of the properties.

#ifndef __NIGHTMAREFETUS_H__
#define __NIGHTMAREFETUS_H__

#include <string.h>
#include "BaseNightmareChild.h"
#include "SafeRef.h"

// Counts the eyes by name of their class or group. The size is 0x88.
struct EyeCount
{
						EyeCount(char *pName)
	{
		m_Name[0] = 0;
		m_nCount = 0;
		m_pNext = 0;
		strncpy(m_Name, pName, sizeof(m_Name)-1);
		m_Name[sizeof(m_Name)-1] = 0;
	}

		char			m_Name[127];
		int				m_nCount;				// +0x80
		EyeCount		*m_pNext;				// +0x84
};

class EyeCountList
{
	public:

		EyeCount*		Add(char *pName);		// 0x1000b430: finds it, or makes it

		EyeCount*		Find(char *pName)
		{
			EyeCount *pCount = m_pFirst;
			while(pCount)
			{
				if(stricmp(pCount->m_Name, pName) == 0)
					break;
				pCount = pCount->m_pNext;
			}
			return pCount;
		}

		void			Remove(char *pName)
		{
			EyeCount *pCount = m_pFirst;
			EyeCount *pPrev = 0;
			while(pCount)
			{
				EyeCount *pNext = pCount->m_pNext;
				if(stricmp(pCount->m_Name, pName) == 0)
				{
					delete pCount;
					if(pPrev)
						pPrev->m_pNext = pNext;
					else
						m_pFirst = pNext;
					break;
				}
				pPrev = pCount;
				pCount = pNext;
			}
		}

		EyeCount		*m_pFirst;
};

// Not complete.
class CNightmareFetus : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CNightmareFetus)

		bool			IsPart(HOBJECT hObject);	// 0x1000ce70
		void			OnShotRemoved();			// 0x1000d370
		void			OnEyesDead();				// 0x1000ed50: the last eye of the last group is dead

		DBYTE			m_Unknown054[0x11c];
		EyeCountList	m_Eyes;						// +0x170
		HOBJECT			m_hHead;					// +0x174
		HATTACHMENT		m_hHeadAttachment;			// +0x178
};

#endif  // __NIGHTMAREFETUS_H__
