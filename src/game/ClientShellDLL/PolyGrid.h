// PolyGrid.h -- a surface of the level that moves: water, or a plasma.
//
// cshell.dll 0x20059110 to 0x2005a180. The names are ours.

#ifndef __POLYGRID_H__
#define __POLYGRID_H__

#include "SfxMgr.h"

#define SFX_POLYGRID		1

#define NUM_PLASMARINGS		4
#define NUM_PLASMASINES		256

// A color of the table of a grid. This is a guess: the engine does not name it.
struct GridColor
{
	DDWORD			m_nIndex;
	DVector			m_vColor;
};

// The size is 0xf8.
class PolyGrid : public ObjectEffect
{
	public:

						PolyGrid(ObjectRef &object);				// 0x20059470
						// The deleting destructor is at 0x20059520.
		virtual			~PolyGrid();								// 0x20059540
		virtual void	Update(float fTime);						// 0x20059a90
		virtual bool	IsDone();									// 0x20059b70

		bool			Read(HMESSAGEREAD hMessage);				// 0x200595e0
		void			SetupDistances();							// 0x20059b80
		void			SetColors(GridColor *pColors, DDWORD nColors);	// 0x20059c80
		void			UpdateRing(float fTime);					// 0x20059d60
		void			UpdatePlasma(float fTime);					// 0x20059e10
		void			UpdateTexture(float fTime);					// 0x2005a000

		HLOCALOBJ		m_hGrid;					// +0x08
		char			*m_pDistances;				// +0x0c: of each point to the center
		float			m_fRingTime;				// +0x10
		bool			m_bXScaleUp;				// +0x14
		bool			m_bYScaleUp;				// +0x15
		DVector			m_vMin;						// +0x18
		DVector			m_vMax;						// +0x24
		DVector			m_vColor1;					// +0x30
		DVector			m_vColor2;					// +0x3c
		float			m_fXScaleMin;				// +0x48
		float			m_fXScaleMax;				// +0x4c
		float			m_fYScaleMin;				// +0x50
		float			m_fYScaleMax;				// +0x54
		float			m_fXScaleDuration;			// +0x58
		float			m_fYScaleDuration;			// +0x5c
		float			m_fXPan;					// +0x60
		float			m_fYPan;					// +0x64
		float			m_fAlpha;					// +0x68
		DDWORD			m_nPolies;					// +0x6c
		DBYTE			m_nPlasmaType;				// +0x70: 1 has four rings
		DBYTE			m_nRingRate[NUM_PLASMARINGS];	// +0x71
		DBYTE			m_bUnknown75;				// +0x75: it moves also when nobody sees it
		bool			m_bDetail;					// +0x76: the detail of the settings changes it
		char			m_Sprite[0x80];				// +0x77
};

// The table of sines for the grids.
class GridSines
{
	public:

						GridSines();								// 0x200591e0
};

class PolyGridCreator : public SfxCreator
{
	public:

						PolyGridCreator()	{m_List.Create(100);}	// 0x20059230
						// ~PolyGridCreator: 0x20059140

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200592c0
		virtual void	Update(float fTime);						// 0x20059390
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x200593c0
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x20059430

		OwnerPtrList<PolyGrid>	m_List;			// +0x04, ~: 0x2005a130
};

#endif  // __POLYGRID_H__
