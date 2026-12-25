// FlowingWater.h -- CFlowingWater, a mesh with flowing water.
//
// object.lto 0x10039730 to 0x1003a2d0. The names of the functions and of the members are ours.

#ifndef __FLOWINGWATER_H__
#define __FLOWINGWATER_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x74.
class CFlowingWater : public CBaseClass
{
	public:

						CFlowingWater();						// 0x10039f60
		virtual			~CFlowingWater();						// 0x10039fb0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10039fc0
		virtual void	InitialUpdate(int nType);							// 0x1003a160

		float			m_fVelocity;			// +0x54: 0 to 1024
		FixedString<16>	m_MeshName;				// +0x58
		D_WORD			m_nGridSizes[4];		// +0x68
		long			m_nKeyframe;			// +0x70
};

#endif  // __FLOWINGWATER_H__
