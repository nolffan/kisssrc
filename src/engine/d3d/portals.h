// portals.h -- the portals (portals.cpp): polygons that show another view of
// the world, for example a mirror.
//
// They are new in KISS. Surface +0x58 gives the portal of a polygon.

#ifndef __PORTALS_H__
#define __PORTALS_H__

	#include "r_types.h"


	#define MAX_PORTALS		32

	// Surface::m_Unknown_0x58: the polygon is not a portal.
	#define PORTAL_NONE		0x7FFF

	// A visible portal (0xad0 bytes).
	struct Portal
	{
					Portal()
					{
						m_pPoly = NULL;
						m_pTransform = NULL;
						m_UnknownA0C = 0;
						m_UnknownAC0 = 0;
						m_UnknownAB0 = 0;
						m_SurfaceFlags = 0;
						m_UnknownACC = 0;
					}

		WorldPoly	*m_pPoly;				// +0x000
		DMatrix		*m_pTransform;			// +0x004
		BYTE		m_Unknown008[0xa0c-0x8];	// not known
		DWORD		m_UnknownA0C;			// +0xa0c not known
		BYTE		m_UnknownA10[0xab0-0xa10];	// not known
		DWORD		m_UnknownAB0;			// +0xab0 not known
		BYTE		m_UnknownAB4[0xac0-0xab4];	// not known
		DWORD		m_UnknownAC0;			// +0xac0 not known
		DWORD		m_UnknownAC4;			// +0xac4 not known
		DWORD		m_SurfaceFlags;			// +0xac8
		WORD		m_UnknownACC;			// +0xacc Surface +0x5a
	};
	typedef char __check_Portal[(sizeof(Portal) == 0xad0) ? 1 : -1];

	// The visible portals of a scene.
	class PortalMgr
	{
	public:

					PortalMgr();						// 0x100119a0
					~PortalMgr();						// 0x10011ad0

		Portal		*m_Portals[MAX_PORTALS];	// +0x00
		int			m_nPortals;					// +0x80
		BOOL		m_bAddPortals;				// +0x84
		DWORD		m_Unknown88;				// +0x88 not known
		int			m_nMaxPortals;				// +0x8c
	};

	extern PortalMgr	g_PortalMgr;			// 0x1011faf8

	// The renderer draws portals in this scene (d3d_draw.cpp).
	extern DWORD		g_bDrawPortals;			// 0x10167220

#endif  // __PORTALS_H__
