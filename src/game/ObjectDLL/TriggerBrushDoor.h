// TriggerBrushDoor.h -- CTriggerBrushDoor, a volume that opens or closes a door.
//
// object.lto 0x1002f530 to 0x1002fae0. The names of the functions and of the members are ours.

#ifndef __TRIGGERBRUSHDOOR_H__
#define __TRIGGERBRUSHDOOR_H__

#include "TriggerBrush.h"
#include "StrCopy.h"


// The size is 0xe0.
class CTriggerBrushDoor : public CTriggerBrush
{
	public:

						CTriggerBrushDoor();              // 0x1002f780
		virtual			~CTriggerBrushDoor();       // 0x1002f7e0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1002f7f0
		virtual void	InitialUpdate(int nType);	// 0x1002e420: the same code as in CTriggerBrushCinematic
		virtual void	Update();	// 0x1002f8d0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1002fa10
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002f990
		virtual void	Enter(HOBJECT &hObject);	// 0x1002f8f0
		virtual void	Leave(HOBJECT &hObject);	// 0x1002f940

		void			FindDoor();					// 0x1002f8a0

		FixedString<128>	m_DoorName;		// +0x54
		DBYTE			m_bOpenOnEnter;				// +0xd4
		DBYTE			m_bOpenOnLeave;				// +0xd5
		DBYTE			m_bCloseOnEnter;			// +0xd6
		DBYTE			m_bCloseOnLeave;			// +0xd7
		HOBJECT			m_hDoor;					// +0xd8
		bool			m_bSearched;				// +0xdc
};

#endif  // __TRIGGERBRUSHDOOR_H__
