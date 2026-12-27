// FlowingWater.h -- the surfaces of water that flow. Each point of the grid is an object of the level.
//
// cshell.dll 0x20052fa0 to 0x20055ad0. The names are ours.

#ifndef __FLOWINGWATER_H__
#define __FLOWINGWATER_H__

#include "SfxMgr.h"
#include "LinkList.h"
#include "StrCopy.h"

#define SFX_WATERMESH			0x49

#define NUM_GRIDSIZES			4		// a point can be in squares of different sizes
#define NUM_WATERLINES			5
#define WATERNAME_LEN			0x10

// What the server tells about a surface.
#define WATERMESH_SHOW			1
#define WATERMESH_HIDE			2
#define WATERMESH_KEYFRAME		3
#define WATERMESH_TEXT			4

// The sprites that the surfaces have.
struct WaterSprite
{
	FixedString<0x100>	m_Name;						// +0x000: of the surface
	FixedString<0x100>	m_Sprite;					// +0x100
};

char*	GetWaterSprite(char *pName);						// 0x200530d0
void	SetWaterSprite(char *pName, char *pSprite);			// 0x20053120
void	DeleteWaterSprites();								// 0x200531a0: no function calls it
bool	IsSameWaterName(char *pName, WaterSprite *pSprite);	// 0x20053200
void	AddWaterSprite(char *pName, char *pSprite);			// 0x20053230

// How the water flows at a point. The surface goes from one key to another.
struct WaterKey
{
	int				m_nKey;							// +0x00
	float			m_fAngle;						// +0x04
	float			m_fSpeed;						// +0x08
	float			m_fHeight;						// +0x0c
};

// What to look for. The size is 0x20.
struct WaterPlace
{
					WaterPlace();										// 0x200532e0

	FixedString<WATERNAME_LEN>	m_Name;				// +0x00
	DVector			m_vPos;							// +0x10
	float			m_fSize;						// +0x1c: 0 is any size
};

// The size is 0x48.
class WaterPoint
{
	public:

						WaterPoint(char *pName, DVector *pPos, float *pSizes);	// 0x200532f0
						~WaterPoint()	{}									// 0x20053370

		void			AddKey(int nKey, DVector *pPos, Rotation *pRot, float fSpeed);	// 0x20053410
		WaterKey*		FindKey(int nKey);							// 0x200535b0
		void			SetKey(int nKey);							// 0x200535f0
		void			MoveToKey(int nKey);						// 0x20053630
		void			Update(float fFraction);					// 0x20053650
		WaterKey*		GetKey(int nKey);							// 0x200536b0: or the key before it

		FixedString<WATERNAME_LEN>	m_Name;			// +0x00
		float			m_fX;						// +0x10
		float			m_fZ;						// +0x14
		float			m_fSizes[NUM_GRIDSIZES];	// +0x18
		OwnerLinkList<WaterKey>	m_Keys;				// +0x28
		float			m_fAngle;					// +0x30
		float			m_fSin;						// +0x34
		float			m_fCos;						// +0x38
		float			m_fSpeed;					// +0x3c
		float			m_fHeight;					// +0x40
		WaterKey		*m_pTarget;					// +0x44
};

bool	IsWaterPointAt(WaterPlace *pPlace, WaterPoint *pPoint);		// 0x20053510
int		CompareWaterKeys(WaterKey *pKey1, WaterKey *pKey2);			// 0x200536f0
int		CompareWaterKey(int nKey, WaterKey *pKey);					// 0x20053710

// A square between four points. The size is 0x38.
class WaterSquare
{
	public:

						WaterSquare(WaterPoint *pPoint0, WaterPoint *pPoint1, WaterPoint *pPoint2, WaterPoint *pPoint3, float fSize, char *pSprite);	// 0x20053730
						~WaterSquare();								// 0x20053b70

		void			SetSprite(char *pSprite);					// 0x20053bb0
		void			Update(float fTime);						// 0x20053c40
		void			Show();										// 0x20054a60
		void			Hide();										// 0x20054a80

		WaterPoint		*m_pPoints[4];				// +0x00
		float			m_fSize;					// +0x10
		float			m_fAngle;					// +0x14: of the texture
		float			m_fX;						// +0x18: of the texture
		float			m_fZ;						// +0x1c
		HLOCALOBJ		m_hObject;					// +0x20
		HDELINE			m_hLines[NUM_WATERLINES];	// +0x24: the center, and the four sides
};

// The size is 0x28.
class WaterSurface
{
	public:

						WaterSurface(char *pName);					// 0x20054aa0
						~WaterSurface();							// 0x20054b00

		// Adds a point, and the squares that are now complete.
		void			AddPoint(DVector *pPos, Rotation *pRot, float fSpeed, int nKey, float *pSizes, char *pSprite);	// 0x20054c10
		void			Update(float fTime);						// 0x20055230
		WaterPoint*		FindPoint(char *pName, float fX, float fZ);	// 0x20055300
		void			Show();										// 0x20055390
		void			Hide();										// 0x200553b0
		void			MoveToKey(int nKey, float fTime);			// 0x200553d0
		void			SetSprite(char *pSprite);					// 0x20055400

		WaterPoint*		FindPoint(WaterPlace *pPlace)
		{
			for(LinkNode<WaterPoint> *pNode = m_Points.m_pFirst; pNode; pNode = pNode->m_pNext)
			{
				if(IsWaterPointAt(pPlace, pNode->m_pItem) == true)
					return pNode->m_pItem;
			}
			return 0;
		}

		FixedString<WATERNAME_LEN>	m_Name;			// +0x00
		OwnerLinkList<WaterPoint>	m_Points;		// +0x10
		OwnerLinkList<WaterSquare>	m_Squares;		// +0x18
		bool			m_Unknown20;				// +0x20: true
		bool			m_bMoving;					// +0x21
		float			m_fTimeLeft;				// +0x24
};

int		CompareWaterName(char *pName, WaterSurface *pSurface);				// 0x200552c0
int		CompareWaterSurfaces(WaterSurface *pSurface1, WaterSurface *pSurface2);	// 0x200552e0

class FlowingWaterCreator : public SfxCreator
{
	public:

						FlowingWaterCreator()	{}					// 0x20055430

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20055450
		virtual void	OnMessage(DBYTE nId, HMESSAGEREAD hMessage);	// 0x20055710
		virtual void	Update(float fTime);						// 0x200558a0
		virtual void	OnObjectRemove(ObjectRef &object)	{}		// 0x200558d0
		virtual void	Clear()				{m_Surfaces.DeleteAll();}	// 0x200558e0

		void			SetSprite(char *pName, char *pSprite);		// 0x200556b0

		WaterSurface*	Find(char *pName)
		{
			for(LinkNode<WaterSurface> *pNode = m_Surfaces.m_pFirst; pNode; pNode = pNode->m_pNext)
			{
				int nResult = CompareWaterName(pName, pNode->m_pItem);
				if(nResult == 0)
					return pNode->m_pItem;
				if(nResult < 0)
					return 0;
			}
			return 0;
		}

		OwnerLinkList<WaterSurface>	m_Surfaces;		// +0x04
};

#endif  // __FLOWINGWATER_H__
