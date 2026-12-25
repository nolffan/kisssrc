// DoorRotating2WayVertical.h -- CDoorRotating2WayVertical, a door that opens away from the player.
//
// object.lto 0x10029be0 to 0x1002b290. The names of the functions and of the members are ours.

#ifndef __DOORROTATING2WAYVERTICAL_H__
#define __DOORROTATING2WAYVERTICAL_H__

#include "Door.h"

// The size is 0x320.
class CDoorRotating2WayVertical : public CDoor
{
	public:

						CDoorRotating2WayVertical();		// 0x10029fe0
		virtual			~CDoorRotating2WayVertical();		// 0x1002a040

		static CDoorRotating2WayVertical*	Find(char *pName);	// 0x10029f00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1002a0c0
		virtual void	InitialUpdate(int nType);							// 0x1002a280
		virtual void	Update();											// 0x1002a2f0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1002b060
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002aed0
		virtual void	Unknown18(DDWORD p1);								// 0x1002aaa0: a player uses it
		virtual void	EndClose();								// 0x1002ae90
		virtual void	SetClosed();							// 0x1002aeb0

		void			SetupPivots();							// 0x1002a760
		void			OpenFrom(DVector *pPos);				// 0x1002ab70
		void			Close();								// 0x1002abd0
		void			OpenAway(DVector *pPos);				// 0x1002ac30
		void			OpenPivot1();							// 0x1002add0
		void			OpenPivot2();							// 0x1002ae00
		bool			IsPlayerFar();							// 0x1002ae30

		DVector			m_vPos;					// +0x2a8
		DVector			m_vPivot1;				// +0x2b4
		DVector			m_vPivot2;				// +0x2c0
		float			m_fOpenTime;			// +0x2cc
		DVector			m_vDir1;				// +0x2d0: from the pivot to the door
		DVector			m_vSide1;				// +0x2dc: normal to m_vDir1
		float			m_fDist1;				// +0x2e8
		DVector			m_vDir2;				// +0x2ec
		DVector			m_vSide2;				// +0x2f8
		float			m_fDist2;				// +0x304
		float			m_fAngle1;				// +0x308
		float			m_fAngle2;				// +0x30c
		bool			m_bSide;				// +0x310
		float			m_fPlayerDistSqr;		// +0x314
		bool			m_bValid;				// +0x318
		bool			m_bUsePivot1;			// +0x319
		bool			m_bUsePivot2;			// +0x31a
		float			m_fMoveTime;			// +0x31c
};

#endif  // __DOORROTATING2WAYVERTICAL_H__
