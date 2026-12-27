// GenericTarget.h -- CGenericTarget, a position in the level that other objects aim at.
//
// object.lto 0x100db150 to 0x100db370. The names of the members are ours.

#ifndef __GENERICTARGET_H__
#define __GENERICTARGET_H__

#include "BaseClass.h"

// The size is 0x58.
class CGenericTarget : public CBaseClass
{
	public:

						CGenericTarget(DBYTE nType=0);					// 0x100db240
		virtual			~CGenericTarget();	// 0x100db280

		void			PreCreate(ObjectCreate *pCreate, int nType);	// 0x100db290
		void			InitialUpdate(int nType);						// 0x10094b50
		void			Update();										// 0x100db340

		bool			m_bRemove;				// +0x54
};

#endif  // __GENERICTARGET_H__
