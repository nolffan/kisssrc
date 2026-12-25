// Effect5b.h -- an effect that does nothing. It only has an object, and nothing sets it.
//
// cshell.dll 0x2004d7d0 to 0x2004d890. The names are ours.

#ifndef __EFFECT5B_H__
#define __EFFECT5B_H__

#include "SfxMgr.h"

#define SFX_5B				0x5b

class Effect5bCreator : public SfxCreator
{
	public:

						Effect5bCreator()	{m_hObject = 0;}		// 0x2004d820

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004d830
		virtual void	Update(float fTime);						// 0x2004d840
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2004d850
		virtual void	Clear();									// 0x2004d870

		void			UpdateObject(float fTime);					// 0x2004d880

		HLOCALOBJ		m_hObject;					// +0x04
};

#endif  // __EFFECT5B_H__
