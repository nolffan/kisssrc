// portals.h -- the portals (portals.cpp): polygons that show another view of
// the world, for example a mirror.
//
// They are new in KISS. Surface +0x58 gives the portal of a polygon.

#ifndef __PORTALS_H__
#define __PORTALS_H__

	#include "r_types.h"
	#include "d3d_state.h"
	#include "common_draw.h"


	#define MAX_PORTALS		32
	#define MAX_PORTAL_VERTS	40

	// Surface::m_Unknown_0x58: the polygon is not a portal.
	#define PORTAL_NONE		0x7FFF
	// The polygon shows the view behind it (name ours).
	#define PORTAL_VIEW		0x7FFE

	// Portal::m_Flags (Surface +0x5a). The names are ours.
	#define PORTALFLAG_TEXTURE		0x0001	// The texture is drawn over the view.
	#define PORTALFLAG_ROTATE		0x0002	// The view turns.
	#define PORTALFLAG_ENVMAP		0x0004	// The texture is an environment map.
	#define PORTALFLAG_WARBLE		0x0008	// The polygons in the view warble.
	#define PORTALFLAG_STRETCH		0x0010	// The scale of the view changes.
	#define PORTALFLAG_UPSIDEDOWN	0x0040	// The view is turned by 180 degrees.
	#define PORTALFLAG_PANU			0x0100	// The texture moves.
	#define PORTALFLAG_PANV			0x0200
	#define PORTALFLAG_PULSE1		0x0400	// The alpha of the texture changes.
	#define PORTALFLAG_PULSE2		0x0800
	#define PORTALFLAG_SWING		0x1000	// The view turns at a random speed.


	// A visible portal (0xad0 bytes). The names are ours.
	struct Portal
	{
					Portal()
					{
						m_pPoly = NULL;
						m_pTransform = NULL;
						m_nVerts = 0;
						m_bDistSet = 0;
						m_bCenterSet = 0;
						m_SurfaceFlags = 0;
						m_Flags = 0;
					}

		void		CalcCenter()					// 0x10012fd0
		{
			DVector vPos;
			float fInv;
			int i;

			m_vCenter.x = m_vCenter.y = m_vCenter.z = 0.0f;
			for (i=0; i < m_pPoly->m_nVertices; i++)
			{
				vPos = m_pPoly->m_Vertices[i].m_Vertex->m_Vec;
				m_vCenter.x += vPos.x;
				m_vCenter.y += vPos.y;
				m_vCenter.z += vPos.z;
			}

			m_bCenterSet = 1;
			fInv = 1.0f / m_pPoly->m_nVertices;
			m_vCenter.x *= fInv;
			m_vCenter.y *= fInv;
			m_vCenter.z *= fInv;
		}

		void		GetCenter(DVector *pCenter)		// 0x100130a0
		{
			if (!m_bCenterSet)
				CalcCenter();

			pCenter->x = m_vCenter.x;
			pCenter->y = m_vCenter.y;
			pCenter->z = m_vCenter.z;
		}

		// The distance from the eye.
		float		GetDist()
		{
			DVector vDir;

			if (!m_bDistSet)
			{
				if (!m_bCenterSet)
					CalcCenter();

				vDir.x = g_ViewParams.m_Pos.x - m_vCenter.x;
				vDir.y = g_ViewParams.m_Pos.y - m_vCenter.y;
				vDir.z = g_ViewParams.m_Pos.z - m_vCenter.z;
				m_bDistSet = 1;
				m_fDist = VEC_MAG(vDir);
			}

			return(m_fDist);
		}

		// Draws the screen polygon in one color.
		void		DrawFlat(DWORD color)
		{
			int i;

			if (m_nVerts > 0)
			{
				for (i=0; i < m_nVerts; i++)
					m_FlatVerts[i].m_Diffuse = color;

				g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, m_FlatVerts, m_nVerts,
					D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
				g_nWorldPoliesDrawn++;
			}
		}

		void		Project();						// 0x10013210
		void		DrawZ();						// 0x10013540
		void		DrawTexture();					// 0x100135f0
		void		DrawEnvMap();					// 0x10013810

		WorldPoly	*m_pPoly;						// +0x000
		DMatrix		*m_pTransform;					// +0x004
		BOOL		m_bVisible;						// +0x008
		ClipVert	m_Verts[MAX_PORTAL_VERTS];		// +0x00c on the screen
		ClipVert	m_FlatVerts[MAX_PORTAL_VERTS];	// +0x50c the same, with a depth of 0
		int			m_nVerts;						// +0xa0c
		float		m_Depths[MAX_PORTAL_VERTS];		// +0xa10 the depths of m_Verts
		BOOL		m_bCenterSet;					// +0xab0
		DVector		m_vCenter;						// +0xab4
		BOOL		m_bDistSet;						// +0xac0
		float		m_fDist;						// +0xac4
		DWORD		m_SurfaceFlags;					// +0xac8
		WORD		m_Flags;						// +0xacc PORTALFLAG_ (Surface +0x5a)
	};
	typedef char __check_Portal[(sizeof(Portal) == 0xad0) ? 1 : -1];

	// The visible portals of a scene.
	class PortalMgr
	{
	public:

					PortalMgr();						// 0x100119a0
					~PortalMgr();						// 0x10011ad0

		void		Draw(SceneDesc *pDesc);				// 0x10011b10
		void		RestoreLitPolies();					// 0x10013be0

		// The blend that leaves the frame buffer as it is.
		void		SetStates()							// 0x100131a0
		{
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, FALSE);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ZERO);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
		}

		void		UnsetStates()						// 0x100131e0
		{
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
		}

		Portal		*m_Portals[MAX_PORTALS];	// +0x00
		int			m_nPortals;					// +0x80
		BOOL		m_bAddPortals;				// +0x84
		BOOL		m_bLitPoliesSaved;			// +0x88
		int			m_nMaxPortals;				// +0x8c

		// The animation of the portals.
		float		m_fPanU;					// +0x90
		float		m_fPanV;					// +0x94
		float		m_fPulse1;					// +0x98 an angle
		float		m_fPulse2;					// +0x9c an angle
		float		m_fStretchY;				// +0xa0 an angle
		BYTE		m_Alpha1;					// +0xa4
		BYTE		m_Alpha2;					// +0xa5
		float		m_fAngleA8;					// +0xa8 not used
		float		m_UnknownAC;				// +0xac = 1.0f, not used
		float		m_fSwingTime;				// +0xb0 the time to the next acceleration
		float		m_fSwingAccel;				// +0xb4
		float		m_fSwing;					// +0xb8 the angle
		float		m_fSwingSpeed;				// +0xbc
		float		m_fRotate;					// +0xc0 the angle
		float		m_fPulse1Sin;				// +0xc4
		float		m_fStretchYSin;				// +0xc8
		float		m_fPulse2Sin;				// +0xcc
		float		m_fAngleA8Cos;				// +0xd0 not used
	};

	extern PortalMgr	g_PortalMgr;			// 0x1011faf8

	// The renderer draws portals in this scene (d3d_draw.cpp).
	extern DWORD		g_bDrawPortals;			// 0x10167220

	// Set while the main view is drawn. No code calls it (name ours).
	extern void			(*g_pfnDrawMirrors)();	// 0x1016a188 (d3d_draw.cpp)

#endif  // __PORTALS_H__
