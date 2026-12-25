// DemoPlayerModel.h -- CDemoPlayerModel, a player that is made of 15 parts.
//
// object.lto 0x100d7d80 to 0x100d81d0. The names of the members are ours.

#ifndef __DEMOPLAYERMODEL_H__
#define __DEMOPLAYERMODEL_H__

#include "BaseClass.h"

#define NUM_DEMOPARTS	15

// The size is 0xdc.
class CDemoPlayerModel : public CBaseClass
{
	public:

						CDemoPlayerModel(DBYTE nType=OT_MODEL);			// 0x100d7e70
						~CDemoPlayerModel();							// 0x100d7ed0

		void			PreCreate(ObjectCreate *pCreate, int nType);	// 0x100d7f60
		void			InitialUpdate(int nType);						// 0x100d8000
		void			Update();										// 0x100d8130

		HOBJECT			m_hParts[NUM_DEMOPARTS];		// +0x54
		HATTACHMENT		m_hAttachments[NUM_DEMOPARTS];	// +0x90: the code does not make them
		DDWORD			m_Unknowncc;					// +0xcc
		DVector			m_vPos;							// +0xd0
};

#endif  // __DEMOPLAYERMODEL_H__
