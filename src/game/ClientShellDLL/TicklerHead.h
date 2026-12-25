// TicklerHead.h -- the electricity on the head of the tickler before a shot.
//
// cshell.dll 0x20043840 to 0x20044420. The names are ours.

#ifndef __TICKLERHEAD_H__
#define __TICKLERHEAD_H__

#include "SfxMgr.h"
#include "LineArray.h"

#define SFX_TICKLERHEAD		0x2d

#define MAX_TICKLERLINES	64

// A node of the head, and its place on the texture.
struct TicklerPoint
{
	char	*m_pNode;
	float	m_fU;
	float	m_fV;
	float	m_fAlpha;
	int		m_nIndex;
};

// A polygon between nodes.
struct TicklerPart
{
	TicklerPoint	*m_pPoints[4];
	int				m_nType;			// for m_Unknown_0x00 of the line
};

// The size is 0x120.
class TicklerHead : public ActiveItem
{
	public:

						TicklerHead()		{Init();}				// 0x20043d50
						~TicklerHead();								// 0x20043dc0

		virtual void	Init()				{m_hLines = 0; m_fTime = 0.0f; m_Lines.Clear();}	// 0x20043d90
		virtual void	Term()				{Clear();}				// 0x20043db0

		void			AddPart(HLOCALOBJ hObject, HLOCALOBJ hLines, TicklerPart *pPart);	// 0x20043dd0
		void			Setup(HLOCALOBJ hObject);					// 0x20043eb0
		void			Clear();									// 0x20044020
		bool			IsDone();									// 0x20044060
		void			UpdatePart(HDELINE hLine, TicklerPart *pPart, float fAlpha, float fTurn, float fTime);	// 0x20044080
		void			Update(float fTime);						// 0x200441a0

		HLOCALOBJ		m_hObject;					// +0x010
		HLOCALOBJ		m_hLines;					// +0x014
		LineArray<MAX_TICKLERLINES>	m_Lines;		// +0x018
		float			m_fTime;					// +0x11c
};

class TicklerHeadCreator : public SfxTimedObjectPoolCreator<TicklerHead>
{
	public:

						TicklerHeadCreator()	{m_pPool = new ActivePool<TicklerHead>(16);}	// 0x200438b0
						~TicklerHeadCreator()	{DeletePool();}		// 0x200439d0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20043a00
		// Update: 0x20043af0, OnObjectRemove: 0x20043bf0, Clear: 0x20043ce0
};

#endif  // __TICKLERHEAD_H__
