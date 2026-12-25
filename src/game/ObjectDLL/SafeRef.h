// SafeRef.h -- a handle that follows an object when the object gets a new handle.
//
// object.lto 0x100f9320 to 0x100f9670. The names are ours.

#ifndef __SAFEREF_H__
#define __SAFEREF_H__

#include "BaseClass.h"

class SafeRef
{
	public:

						SafeRef()		{m_hObject = 0;}
						~SafeRef()		{Set((HOBJECT)0);}

						operator HOBJECT() const	{return m_hObject;}

		void			Clear()							// 0x10002100
		{
			if(m_hObject)
			{
				Unlink();
				m_hObject = 0;
				Link();
			}
		}

		void			Set(HOBJECT hObject)			// 0x10004380
		{
			if(hObject != m_hObject)
			{
				Unlink();
				m_hObject = hObject;
				Link();
			}
		}

		void			Set(CBaseClass *pObject);
		void			Link();
		void			Unlink();

		static void		Replace(HOBJECT hOld, HOBJECT hNew);	// 0x100f94e0

		HOBJECT			m_hObject;
};

void	ClearSafeRefs();

#endif  // __SAFEREF_H__
