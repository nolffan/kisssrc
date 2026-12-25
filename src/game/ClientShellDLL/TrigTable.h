// TrigTable.h -- a table of sines.
//
// cshell.dll 0x200dc2f0 to 0x200dc4e0. The names are ours.

#ifndef __TRIGTABLE_H__
#define __TRIGTABLE_H__

#include "ClientGlobals.h"

#define NUM_SINES	1024

// The size is 0x1c.
class TrigTable
{
	public:

					TrigTable();			// 0x200dc300
					~TrigTable();			// 0x200dc3a0

		int			m_nSize;				// +0x00
		float		*m_pSines;				// +0x04
		int			m_nHalf;				// +0x08
		int			m_nQuarter;				// +0x0c
		int			m_nThreeQuarters;		// +0x10
		float		m_fDegrees;				// +0x14: items for each degree
		float		m_fRadians;				// +0x18
};

extern TrigTable	g_TrigTable;			// 0x201d30e8

float	SinDegrees(int nAngle);				// 0x200dc3c0
float	CosDegrees(int nAngle);				// 0x200dc3e0
float	SinDegrees(float fAngle);			// 0x200dc420
float	CosDegrees(float fAngle);			// 0x200dc440
float	SinRadians(float fAngle);			// 0x200dc480
float	CosRadians(float fAngle);			// 0x200dc4a0

#endif  // __TRIGTABLE_H__
