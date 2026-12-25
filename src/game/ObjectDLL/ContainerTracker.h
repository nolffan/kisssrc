// ContainerTracker.h -- the containers that a player is in.
//
// object.lto 0x100d6ca0 to 0x100d74f0. The names are ours.

#ifndef __CONTAINERTRACKER_H__
#define __CONTAINERTRACKER_H__

#include "CharMgr.h"

#define MAX_CONTAINERS	32

// The size is 0x34.
class ContainerTracker
{
	public:

						ContainerTracker();								// 0x100d6ca0
						~ContainerTracker();							// 0x100d6cd0

		void			Init(HOBJECT hObject);							// 0x100d6d90
		virtual void	Update(DDWORD dwUnused);						// 0x100d6e40
		void			GetContainers(CharList *pList);					// 0x100d6fc0
		void			Enter(HOBJECT hObject, HOBJECT hContainer);		// 0x100d7030
		void			Leave(HOBJECT hObject, HOBJECT hContainer);		// 0x100d7080
		void			EnterAll(HOBJECT hObject, CharList *pList);		// 0x100d70d0
		void			LeaveAll(HOBJECT hObject, CharList *pList);		// 0x100d7100
		void			PlayInSound(class CPlayerObj *pPlayer, char *pName, float fTime);	// 0x100d7130
		void			EnterVolume(HOBJECT hObject, HOBJECT hContainer);	// 0x100d7170
		void			PlayOutSound(class CPlayerObj *pPlayer, char *pName, float fTime);	// 0x100d7240
		void			LeaveVolume(HOBJECT hObject, HOBJECT hContainer);	// 0x100d7280

		void			Save(HMESSAGEWRITE hWrite);						// 0x100d7350
		void			Load(HMESSAGEREAD hRead);						// 0x100d73d0
		void			SaveList(HMESSAGEWRITE hWrite, CharList *pList);	// 0x100d7440
		void			LoadList(HMESSAGEREAD hRead, CharList *pList);		// 0x100d7480

		HOBJECT			m_hObject;			// +0x04
		DVector			m_vPos;				// +0x08
		CharList		m_Current;			// +0x14
		CharList		m_Left;				// +0x1c
		CharList		m_Entered;			// +0x24
		float			m_fNextIn;			// +0x2c
		float			m_fNextOut;			// +0x30
};

#endif  // __CONTAINERTRACKER_H__
