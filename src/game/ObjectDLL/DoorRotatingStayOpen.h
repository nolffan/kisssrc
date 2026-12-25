// DoorRotatingStayOpen.h -- CDoorRotatingStayOpen, a door that turns and stays open.
//
// object.lto 0x1002b6e0 to 0x1002c120. The names of the functions and of the members are ours.

#ifndef __DOORROTATINGSTAYOPEN_H__
#define __DOORROTATINGSTAYOPEN_H__

#include "Door.h"

// The size is 0x2dc.
class CDoorRotatingStayOpen : public CDoor
{
	public:

						CDoorRotatingStayOpen();			// 0x1002b9c0
		virtual			~CDoorRotatingStayOpen();			// 0x1002ba00

		static CDoorRotatingStayOpen*	Find(char *pName);		// 0x1002b8e0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1002ba80
		virtual void	InitialUpdate(int nType);							// 0x1002bb70
		virtual void	Update();											// 0x1002bcb0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1002bff0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002bf40
		virtual void	Unknown18(DDWORD p1);								// 0x1002be70: a player uses it

		virtual void	Close();								// 0x1002bf20
		virtual void	SetAngle(float fAngle);					// 0x1002bd70

		void			Open();									// 0x1002bf00

		float			m_fOpenTime;			// +0x2a8
		float			m_fOpenAngle;			// +0x2ac
		DVector			m_vPivot;				// +0x2b0
		float			m_fDist;				// +0x2bc
		float			m_fMoveTime;			// +0x2c0
		DVector			m_vDir;					// +0x2c4: from the pivot to the door
		DVector			m_vSide;				// +0x2d0: normal to m_vDir
};

#endif  // __DOORROTATINGSTAYOPEN_H__
