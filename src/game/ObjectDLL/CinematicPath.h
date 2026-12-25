// CinematicPath.h -- CCinematicPath, a path through cinematic points.
//
// object.lto 0x100c2e30 to 0x100c3430. The names of the functions and of the members are ours.

#ifndef __CINEMATICPATH_H__
#define __CINEMATICPATH_H__

#include "CinematicPoint.h"

// The size is 0x8c.
class CCinematicPath : public CBaseClass
{
	public:

						CCinematicPath();						// 0x100c2ff0
		virtual			~CCinematicPath();						// 0x100c3050

		static CCinematicPath*	Find(char *pName);				// 0x100c2f10

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x100c3100
		virtual void	InitialUpdate(int nType);							// 0x100c31c0
		virtual void	Update();											// 0x100c31f0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100c3310
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100c32c0

		void			ReadPoints();							// 0x100c3200: gets the points, one time
		int				GetNumPoints();							// 0x100c3230
		CCinematicPoint*	GetPoint(int i);					// 0x100c3240: or NULL
		void			GetPointPos(int i, DVector *pPos);		// 0x100c3270

		char*			GetName();								// 0x10042a70, as other classes

		FixedString<16>	m_Name;					// +0x54
		FixedString<16>	m_PointName;			// +0x64
		long			m_nStart;				// +0x74
		long			m_nEnd;					// +0x78
		CinematicPointList	m_Points;			// +0x7c
		bool			m_bPointsRead;			// +0x88
};

#endif  // __CINEMATICPATH_H__
