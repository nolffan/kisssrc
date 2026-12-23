// portals.cpp -- the portals: polygons that show another view of the world.
//
// d3d.ren (KISS) 0x100119a0 .. (?). Only the manager's constructor and
// destructor are written; the draw (0x10011b10, 0x10013210, 0x10013be0) is
// not.


// Includes...

#include "common_stuff.h"
#include "common_draw.h"
#include "portals.h"


// Globals...

PortalMgr	g_PortalMgr;			// 0x1011faf8


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	PortalMgr::PortalMgr   [0x100119a0]
// ----------------------------------------------------------------------- //

PortalMgr::PortalMgr()
{
	int i;

	m_nPortals = 0;
	m_bAddPortals = TRUE;
	m_Unknown88 = 0;
	memset(m_Portals, 0, sizeof(m_Portals));
	m_nMaxPortals = 0;

	for (i=0; i < MAX_PORTALS; i++)
	{
		m_Portals[i] = new Portal;
		if (!m_Portals[i])
			break;

		m_nMaxPortals++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PortalMgr::~PortalMgr   [0x10011ad0]
// ----------------------------------------------------------------------- //

PortalMgr::~PortalMgr()
{
	int i;

	for (i=0; i < m_nMaxPortals; i++)
	{
		if (m_Portals[i])
			delete m_Portals[i];
	}
}
