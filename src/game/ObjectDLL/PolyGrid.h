// PolyGrid.h -- PolyGrid, a surface that moves: water, or a plasma.
//
// object.lto 0x100f7840 to 0x100f8890. The names of the functions are ours.

#ifndef __POLYGRID_H__
#define __POLYGRID_H__

#include "ClientSFX.h"

#define POLYGRID_NAME_LEN	0x7e

// The size is 0x134.
class PolyGrid : public ClientSFX
{
	public:

						PolyGrid();													// 0x100f7e80

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x100f81e0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x100f86f0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x100f8540
		virtual void	InitialUpdate(DVector *pMovement, int nType);				// 0x100f8480

		void			Setup(DVector *pMin, DVector *pMax, DVector *pTroughColor, DVector *pCrestColor,
							char *pSprite, float fXScaleMin, float fXScaleMax, float fYScaleMin, float fYScaleMax,
							float fXScaleDuration, float fYScaleDuration, float fXPan, float fYPan,
							float fAlpha, DDWORD nPolies);							// 0x100f7f80
		void			CacheFiles();												// 0x100f8520

		DVector		m_vMin;					// +0x54
		DVector		m_vMax;					// +0x60
		DVector		m_vColor1;				// +0x6c
		DVector		m_vColor2;				// +0x78
		float		m_fXScaleMin;			// +0x84
		float		m_fXScaleMax;			// +0x88
		float		m_fYScaleMin;			// +0x8c
		float		m_fYScaleMax;			// +0x90
		float		m_fXScaleDuration;		// +0x94
		float		m_fYScaleDuration;		// +0x98
		float		m_fXPan;				// +0x9c
		float		m_fYPan;				// +0xa0
		float		m_fAlpha;				// +0xa4
		DBYTE		m_nPlasmaType;			// +0xa8
		DBYTE		m_nRingRate[4];			// +0xa9
		DDWORD		m_nPolies;				// +0xb0
		char		m_Sprite[POLYGRID_NAME_LEN+1];	// +0xb4
		DBYTE		m_bFromLevel;			// +0x133: DEdit made the object
};

#endif  // __POLYGRID_H__
