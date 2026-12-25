// TriggerBrushCinematic.h -- CTriggerBrushCinematic, a volume that plays a script.
//
// object.lto 0x1002e220 to 0x1002e6a0. The names of the functions and of the members are ours.

#ifndef __TRIGGERBRUSHCINEMATIC_H__
#define __TRIGGERBRUSHCINEMATIC_H__

#include "TriggerBrush.h"
#include "StrCopy.h"


// The size is 0x158.
class CTriggerBrushCinematic : public CTriggerBrush
{
	public:

						CTriggerBrushCinematic();         // 0x1002e360
		virtual			~CTriggerBrushCinematic();  // 0x1002e3b0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1002e3c0
		virtual void	InitialUpdate(int nType);	// 0x1002e420
		virtual void	Update();	// 0x1002e460
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1002e530
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002e4e0
		virtual void	Enter(HOBJECT &hObject);	// 0x1002e4a0

		FixedString<256>	m_ScriptName;		// +0x54
		bool			m_bPlayed;					// +0x154
		bool			m_bLoaded;					// +0x155
};

#endif  // __TRIGGERBRUSHCINEMATIC_H__
