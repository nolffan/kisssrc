// LineArray.h -- the handles of the lines of an effect. (The names are ours.)

#ifndef __LINEARRAY_H__
#define __LINEARRAY_H__

#include <string.h>
#include "ClientGlobals.h"

template<int nMax>
class LineArray
{
	public:

				LineArray()			{Clear();}

		void	Clear()
		{
			m_nLines = 0;
			memset(m_hLines, 0, sizeof(m_hLines));
		}

		bool	Add(HDELINE hLine)
		{
			if(m_nLines >= nMax)
				return false;
			m_hLines[m_nLines] = hLine;
			m_nLines++;
			return true;
		}

		HDELINE	Get(int i)
		{
			if(i >= m_nLines)
				return 0;
			return m_hLines[i];
		}

		int		m_nLines;			// +0x00
		HDELINE	m_hLines[nMax];		// +0x04
};

#endif  // __LINEARRAY_H__
