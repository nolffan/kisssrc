// visibleset.h -- the visible set (tagnodes.cpp): the objects and the
// polygons of the world that the frame draws.
//
// KISS has it in place of the object queues of LithTech 1.0. The class
// names are from the later engines; the strings give the names of the sets.

#ifndef __VISIBLESET_H__
#define __VISIBLESET_H__

	#include "r_types.h"
	#include "common_stuff.h"


	struct VisibleSet;

	typedef void (*DrawObjectFn)(ViewParams *pParams, LTObject *pObject);


	// A list of objects.
	class BaseObjectSet
	{
	public:

					BaseObjectSet()
					{
						m_Link.m_pData = this;
						m_nObjects = 0;
						m_pObjects = NULL;
						m_pSetName = "";
						m_nMaxObjects = 0;
					}

		inline BOOL	Init(VisibleSet *pVisibleSet, char *pSetName);	// 0x10035950

		void		ClearSet()
		{
			m_nObjects = 0;
		}

		void		Add(LTObject *pObject)
		{
			if (m_nObjects < m_nMaxObjects)
			{
				m_pObjects[m_nObjects] = pObject;
				m_nObjects++;
			}
			else
			{
				AddDebugMessage(1, "Set '%s' overflowed", m_pSetName);
			}
		}

		void		Draw(ViewParams *pParams, DrawObjectFn fn);		// 0x10035980

		LTObject	**m_pObjects;		// +0x00
		DWORD		m_nObjects;			// +0x04
		DLink		m_Link;				// +0x08 in VisibleSet::m_Sets
		DWORD		m_nMaxObjects;		// +0x14
		char		*m_pSetName;		// +0x18
	};


	// A list with its own array. A console variable with the name of the
	// set can give the size.
	class AllocSet : public BaseObjectSet
	{
	public:

					AllocSet();										// 0x10035ce0
					~AllocSet()		{Term();}

		BOOL		Init(VisibleSet *pVisibleSet, char *pSetName, DWORD defaultMax);	// 0x100359e0
		void		Term()											// 0x10035a80
		{
			if (m_pObjects)
			{
				delete [] m_pObjects;
				m_pObjects = NULL;
			}

			m_nMaxObjects = 0;
			m_nObjects = 0;
		}

		LTObject	**m_pUnused1C;		// +0x1c not known
	};


	// A polygon that shows another view (a portal).
	struct PortalPoly
	{
		WorldPoly	*m_pPoly;			// +0x00
		DMatrix		*m_pTransform;		// +0x04
	};

	#define MAX_PORTAL_POLIES	32

	// VisibleSet::m_Flags.
	#define VSFLAG_REBUILD		1


	struct VisibleSet
	{
						VisibleSet();								// 0x10035aa0

		BOOL			Init();										// 0x10035d00
		void			Term();										// 0x100362a0
		void			ClearSet();									// 0x100362c0

		void			AddSkyPortalPoly(WorldPoly *pPoly)
		{
			if (m_nSkyPortalPolies >= m_SkyPortalPolies.GetSize())
			{
				if (m_SkyPortalPolies.Insert(m_SkyPortalPolies.GetSize(), pPoly))
					m_nSkyPortalPolies++;
			}
			else
			{
				m_SkyPortalPolies[m_nSkyPortalPolies] = pPoly;
				m_nSkyPortalPolies++;
			}
		}

		void			AddSolidPoly(WorldPoly *pPoly)
		{
			if (m_nSolidPolies >= m_SolidPolies.GetSize())
			{
				if (m_SolidPolies.Insert(m_SolidPolies.GetSize(), pPoly))
					m_nSolidPolies++;
			}
			else
			{
				m_SolidPolies[m_nSolidPolies] = pPoly;
				m_nSolidPolies++;
			}
		}

		void			AddPortalPoly(WorldPoly *pPoly, DMatrix *pTransform)
		{
			PortalPoly *pEntry;
			DWORD i;

			if (m_nPortalPolies >= MAX_PORTAL_POLIES)
				return;

			for (i=0; i < m_nPortalPolies; i++)
			{
				if (m_PortalPolies[i].m_pPoly == pPoly)
					return;
			}

			pEntry = &m_PortalPolies[m_nPortalPolies];
			pEntry->m_pPoly = pPoly;
			pEntry->m_pTransform = pTransform;
			m_nPortalPolies++;
		}

		DLink			m_Sets;							// +0x000 the list of the sets
		DWORD			m_Flags;						// +0x00c VSFLAG_

		Leaf			*m_pViewLeaf;					// +0x010 the leaf of the eye

		// The queues of the world polygons. The arrays only grow; the
		// counters are the counts of this frame.
		CMoArray<WorldPoly*>	m_SolidPolies;			// +0x014
		DWORD			m_nSolidPolies;					// +0x020
		CMoArray<WorldPoly*>	m_SkyPortalPolies;		// +0x024
		DWORD			m_nSkyPortalPolies;				// +0x030

		PortalPoly		m_PortalPolies[MAX_PORTAL_POLIES];	// +0x034
		DWORD			m_nPortalPolies;				// +0x134

		AllocSet		m_SolidModels;					// +0x138
		AllocSet		m_TranslucentModels;			// +0x158
		AllocSet		m_CloseModels;					// +0x178
		AllocSet		m_CloseTranslucentModels;		// +0x198

		AllocSet		m_TranslucentSprites;			// +0x1b8
		AllocSet		m_NoZSprites;					// +0x1d8
		AllocSet		m_SaturationSprites;			// +0x1f8
		AllocSet		m_CloseSprites;					// +0x218
		AllocSet		m_CloseSaturationSprites;		// +0x238
		AllocSet		m_CloseNoZSprites;				// +0x258
		AllocSet		m_NoZSaturationSprites;			// +0x278

		AllocSet		m_SolidWorldModels;				// +0x298
		AllocSet		m_TranslucentWorldModels;		// +0x2b8

		AllocSet		m_Lights;						// +0x2d8

		AllocSet		m_SolidPolyGrids;				// +0x2f8
		AllocSet		m_TranslucentPolyGrids;			// +0x318

		AllocSet		m_LineSystems;					// +0x338
		AllocSet		m_CloseLineSystems;				// +0x358
		AllocSet		m_SaturationLineSystems;		// +0x378
		AllocSet		m_CloseSaturationLineSystems;	// +0x398

		AllocSet		m_ParticleSystems;				// +0x3b8

		AllocSet		m_SolidCanvases;				// +0x3d8
		AllocSet		m_TranslucentCanvases;			// +0x3f8
		AllocSet		m_CloseCanvases;				// +0x418
		AllocSet		m_CloseTranslucentCanvases;		// +0x438
	};


	inline BOOL BaseObjectSet::Init(VisibleSet *pVisibleSet, char *pSetName)
	{
		dl_Insert(pVisibleSet->m_Sets.m_pPrev, &m_Link);
		m_pSetName = pSetName;
		return(TRUE);
	}

	typedef char __check_VisibleSet[(sizeof(VisibleSet) == 0x458) ? 1 : -1];

	VisibleSet*		d3d_GetVisibleSet();							// 0x100374b0

#endif  // __VISIBLESET_H__
