// StarField.h -- the stars around the camera of the credits.
//
// cshell.dll 0x20001fd0, 0x20003810 to 0x20003ae0 and 0x20005ff0 to 0x20006e40.
// The names are ours. The space has cubes (cells) of the same size. The place of
// a cell gives a random number that is always the same: it tells if there is a
// star in the cell. The field has only the stars of the cells near the camera.

#ifndef __STARFIELD_H__
#define __STARFIELD_H__

#include <math.h>
#include "ClientGlobals.h"

#define MAX_STARS		0x200

// The size is 0x24.
class Star
{
	public:

						Star()								// 0x20003a30
						{
							m_bUsed = false;
							m_pNextFree = 0;
							m_pNext = 0;
							m_vCell.x = m_vCell.y = m_vCell.z = 0.0f;
							m_Unknown20 = 0;
							m_hObject = Create(&g_vZero);
						}
						~Star()								// 0x200038d0
						{
							if(m_hObject)
								g_pClientDE->DeleteObject(m_hObject);
						}

		virtual void	Show()								// 0x200038f0
						{
						}
		virtual void	Hide()								// 0x20003900
						{
						}

		HLOCALOBJ		Create(DVector *pPos);				// 0x20005ff0

		bool			m_bUsed;				// +0x04
		Star			*m_pNextFree;			// +0x08
		Star			*m_pNext;				// +0x0c: in the list of the stars in use
		HLOCALOBJ		m_hObject;				// +0x10
		DVector			m_vCell;				// +0x14
		int				m_Unknown20;
};

// The size is 0x18.
class StarPool
{
	public:

		StarPool(int nStars)
		{
			m_nStars = 0;
			m_pStars = 0;
			m_pFree = 0;
			m_nMax = nStars;
			m_nUsed = 0;
			Alloc(nStars);
			m_pUsed = 0;
		}

		~StarPool()											// 0x20003810
		{
			Star *pStar = m_pUsed;
			while(pStar)
			{
				Star *pNext = pStar->m_pNext;
				Free(pStar);
				pStar = pNext;
			}
			m_nUsed = 0;
			m_pUsed = 0;
			Delete();
		}

		void Delete()										// 0x20003910
		{
			if(m_pStars)
			{
				delete[] m_pStars;
				m_pStars = 0;
			}
			m_nStars = 0;
		}

		bool Alloc(int nStars)								// 0x20003950
		{
			Delete();
			m_pStars = new Star[nStars];
			if(!m_pStars)
			{
				m_nStars = 0;
				m_pFree = 0;
				return false;
			}

			m_nStars = nStars;
			m_pFree = 0;
			for(int i=0; i < m_nStars; i++)
			{
				Star *pStar = &m_pStars[i];
				if(pStar)
				{
					pStar->m_bUsed = false;
					pStar->m_pNextFree = m_pFree;
					m_pFree = pStar;
				}
			}
			return true;
		}

		// NULL if all the stars are in use.
		Star* Take()
		{
			if(m_nUsed > m_nMax)
				return 0;
			Star *pStar = m_pFree;
			if(!pStar)
				return 0;
			m_pFree = pStar->m_pNextFree;
			pStar->Show();
			if(pStar)
				pStar->m_bUsed = true;
			return pStar;
		}

		Star* Add()
		{
			Star *pStar = Take();
			if(pStar)
			{
				if(!m_pUsed)
				{
					m_pUsed = pStar;
					pStar->m_pNext = 0;
				}
				else
				{
					pStar->m_pNext = m_pUsed;
					m_pUsed = pStar;
				}
				m_nUsed++;
			}
			return pStar;
		}

		void Free(Star *pStar)
		{
			if(pStar - m_pStars < m_nStars)
			{
				pStar->Hide();
				if(pStar)
				{
					pStar->m_pNextFree = m_pFree;
					pStar->m_bUsed = false;
					m_pFree = pStar;
				}
			}
		}

		void Remove(Star *pStar)
		{
			Star *pPrev = 0;
			Star *pSearch = m_pUsed;

			if(!pStar || pStar < m_pStars || pStar - m_pStars >= m_nStars)
				return;
			while(pSearch)
			{
				if(pSearch == pStar)
				{
					if(!pPrev)
						m_pUsed = pSearch->m_pNext;
					else
						pPrev->m_pNext = pSearch->m_pNext;
					m_nUsed--;
					Free(pSearch);
					return;
				}
				pPrev = pSearch;
				pSearch = pSearch->m_pNext;
			}
		}

		int				m_nStars;				// +0x00
		Star			*m_pStars;				// +0x04
		Star			*m_pFree;				// +0x08
		Star			*m_pUsed;				// +0x0c
		int				m_nUsed;				// +0x10
		int				m_nMax;					// +0x14
};

// The size is 0x54.
class StarField
{
	public:

		StarField(float fRadius)
		{
			m_pStars = 0;
			m_pStars = new StarPool(MAX_STARS);
			m_nCellSize = 64;
			SetRadius(fRadius);
		}

		~StarField()
		{
			if(m_pStars)
			{
				delete m_pStars;
				m_pStars = 0;
			}
		}

		void			SetRadius(float fRadius);			// 0x20001fd0: about half of a side of the field
		void			Fill();								// 0x20006200: the stars of all the cells
		void			AddStars(DVector *pPos, DVector *pOldPos);	// 0x20006440: of the cells that were not near pOldPos
		void			Move(DVector *pPos);				// 0x200066f0
		bool			IsNear(DVector *pPos1, DVector *pMin1, DVector *pMax1, DVector *pPos2, DVector *pMin2, DVector *pMax2);	// 0x200068a0: one of the cells of the two fields is the same
		void			GetBox(DVector *pPos, DVector *pCenter, DVector *pMin, DVector *pMax);	// 0x20006c50
		void			SetPos(DVector *pPos);				// 0x20006cb0
		void			GetCells(DVector *pPos, DVector *pMinOffset, DVector *pMaxOffset, DVector *pCell, DVector *pMin, DVector *pMax);	// 0x20006cd0
		bool			IsInside(DVector vPos);				// 0x20006d70
		bool			IsInBox(DVector vPos, DVector vMin, DVector vMax);	// 0x20006dd0

		// Adds the star of a cell, if it has one.
		void			AddStar(DVector &vCell);

		float			m_fRadius;				// +0x00: half of a side
		float			m_fDiagonal;			// +0x04: from the center to the middle of an edge
		int				m_nHalfCells;			// +0x08
		int				m_nCells;				// +0x0c: of a side. Always even
		DVector			m_vMinOffset;			// +0x10
		DVector			m_vMaxOffset;			// +0x1c
		DVector			m_vMax;					// +0x28
		DVector			m_vMin;					// +0x34
		DVector			m_vPos;					// +0x40
		int				m_nCellSize;			// +0x4c
		StarPool		*m_pStars;				// +0x50
};

#endif  // __STARFIELD_H__
