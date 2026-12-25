// TriggerBrush.h -- CTriggerBrush, a volume that sees when objects go in and out.
//
// object.lto 0x1002df60 to 0x1002e220. The names of the functions are ours.

#ifndef __TRIGGERBRUSH_H__
#define __TRIGGERBRUSH_H__

#include "BaseClass.h"

// The size is 0x54.
class CTriggerBrush : public CBaseClass
{
	public:

						CTriggerBrush();						// 0x1002e0d0
		virtual			~CTriggerBrush();						// 0x1002e110

		DECLARE_GAMECLASS(CTriggerBrush)						// 0x1002e050

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1002e120
		virtual void	InitialUpdate(int nType);				// 0x1002e1d0

		// An object goes into the volume, or goes out of it.
		virtual void	Enter(HOBJECT &hObject)		{}
		virtual void	Leave(HOBJECT &hObject)		{}

		bool			IsPlayer(HOBJECT &hObject);				// 0x1002e200
};

#endif  // __TRIGGERBRUSH_H__
