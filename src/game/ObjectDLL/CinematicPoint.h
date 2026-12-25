// CinematicPoint.h -- CCinematicPoint, a point of a path.
//
// object.lto 0x100c3500 to 0x100c3b00. The names of the functions and of the members are ours.

#ifndef __CINEMATICPOINT_H__
#define __CINEMATICPOINT_H__

#include "BaseClass.h"
#include "ObjectGroup.h"
#include "Rotation.h"
#include "StrCopy.h"

// The size is 0x6c.
class CCinematicPoint : public CBaseClass
{
	public:

						CCinematicPoint(DBYTE nType=OT_NORMAL);	// 0x100c3570
		virtual			~CCinematicPoint();						// 0x100c35c0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x100c3610
		virtual void	InitialUpdate(int nType);							// 0x100c3680
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100c3aa0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100c3a70

		// The result stays correct for some calls only.
		DVector*		GetPos();								// 0x100c36b0
		DRotation*		GetRotation();							// 0x100c3730

		// -1, 0 or 1. The order is by name, and then by number.
		int				Compare(CCinematicPoint *pPoint);		// 0x100c37b0

		FixedString<16>	m_Name;					// +0x54
		long			m_nNumber;				// +0x64
		CCinematicPoint	*m_pNext;				// +0x68
};

// An array of points. A path has one. (The name is ours.)
class CinematicPointList : public OwnerPtrList<CCinematicPoint>
{
	public:

		void	RemoveAll()			{m_nItems = 0;}

		// Makes a new array without items.
		void SetSize(int nMax)
		{
			if(nMax < 1)
				nMax = 1;
			else if(nMax > 10000)
				nMax = 10000;

			m_nMax = nMax;
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
			SetMax(m_nMax);
		}
};

// The sorted list of all the points.
void				AddCinematicPoint(CCinematicPoint *pPoint);			// 0x100c3800
void				ClearCinematicPoints();								// 0x100c38a0
CCinematicPoint*	FindCinematicPoint(char *pName, int nNumber);		// 0x100c38b0
void				GetCinematicPoints(char *pName, int nStart, int nEnd, CinematicPointList *pList);	// 0x100c3900

#endif  // __CINEMATICPOINT_H__
