// DoorSliding.h -- CDoorSliding, a door that moves along a line.
//
// object.lto 0x1002c120 to 0x1002cf60. The names of the functions and of the members are ours.

#ifndef __DOORSLIDING_H__
#define __DOORSLIDING_H__

#include "Door.h"

// The size is 0x2dc.
class CDoorSliding : public CDoor
{
	public:

						CDoorSliding();						// 0x1002c500
		virtual			~CDoorSliding();					// 0x1002c590

		DECLARE_GAMECLASS(CDoorSliding)						// 0x1002c330

		static CDoorSliding*	Find(char *pName);			// 0x1002c420

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1002c610
		virtual void	InitialUpdate(int nType);							// 0x1002c6c0
		virtual void	Update();											// 0x1002c850
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1002cde0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002cd20
		virtual void	Unknown18(DDWORD p1);								// 0x1002c9f0: a player uses it
		virtual void	StartOpen();							// 0x1002caa0
		virtual void	EndOpen();								// 0x1002cb10
		virtual void	StartClose();							// 0x1002cb60
		virtual void	EndClose();								// 0x1002cbd0
		virtual void	Reverse();								// 0x1002cc20
		virtual void	SetClosed();							// 0x1002cc40
		virtual void	SetOpen();								// 0x1002cc90

		float			GetFraction(float fDuration, float fTime, DBOOL bAccelerative);	// 0x10035740, as CVolume
		void			Open();									// 0x1002cce0
		void			Close();								// 0x1002ccf0
		void			ForceOpen();							// 0x1002cd00
		void			ForceClosed();							// 0x1002cd10

		DVector			m_vOpenPos;				// +0x2a8
		DVector			m_vPos;					// +0x2b4
		float			m_fOpenTime;			// +0x2c0
		DVector			m_vMove;				// +0x2c4: from m_vPos to m_vOpenPos
		float			m_fMoveDist;			// +0x2d0
		float			m_fMoveTime;			// +0x2d4
		bool			m_bAccelerative;		// +0x2d8
		bool			m_bStayOpen;			// +0x2d9
};

#endif  // __DOORSLIDING_H__
