// RenderList.h -- the objects that a camera of a menu shows. (The name is ours.)

#ifndef __RENDERLIST_H__
#define __RENDERLIST_H__

#include <string.h>
#include "ClientGlobals.h"

// The size is 0x0c.
class RenderList
{
	public:

		RenderList(int nMax)
		{
			m_nMax = nMax;
			m_pObjects = new HLOCALOBJ[m_nMax];
			m_nObjects = 0;
			memset(m_pObjects, 0, m_nMax * sizeof(HLOCALOBJ));
		}

		~RenderList()
		{
			if(m_pObjects)
			{
				delete[] m_pObjects;
				m_pObjects = 0;
			}
		}

		void			Clear()
		{
			m_nObjects = 0;
			memset(m_pObjects, 0, m_nMax * sizeof(HLOCALOBJ));
		}

		void			Add(HLOCALOBJ hObject)
		{
			if(m_nObjects < m_nMax)
			{
				m_pObjects[m_nObjects] = hObject;
				m_nObjects++;
			}
		}

		int				m_nMax;					// +0x00
		int				m_nObjects;				// +0x04
		HLOCALOBJ		*m_pObjects;			// +0x08
};

#endif  // __RENDERLIST_H__
