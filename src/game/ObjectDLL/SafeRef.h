// SafeRef.h -- a handle that follows an object when the object gets a new handle.
//
// object.lto 0x100f9320 to 0x100f9670. The names are ours.

#ifndef __SAFEREF_H__
#define __SAFEREF_H__

#include "BaseClass.h"

class SafeRef
{
	public:

		void			Set(CBaseClass *pObject);
		void			Link();
		void			Unlink();

		static void		Replace(HOBJECT hOld, HOBJECT hNew);

		HOBJECT			m_hObject;
};

void	ClearSafeRefs();

#endif  // __SAFEREF_H__
