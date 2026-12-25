// StarField.cpp -- the stars around the camera of the credits.
//
// cshell.dll 0x20001fd0 and 0x20005ff0 to 0x20006e40. The names are ours.

#include "StarField.h"
#include "ObjectCreate.h"

static DDWORD	g_nSeed = 1;				// 0x20109cb4
static int		g_nSameCells = 0;			// 0x2012813c: nothing reads it


void StarField::SetRadius(float fRadius)
{
	m_nCells = (int)floor((fRadius + fRadius) / m_nCellSize);
	if(m_nCells * 0.5f != (float)(m_nCells >> 1))
		m_nCells++;
	m_nHalfCells = m_nCells >> 1;
	m_fRadius = (float)(m_nHalfCells * m_nCellSize);
	m_fDiagonal = (float)sqrt(m_fRadius * m_fRadius + m_fRadius * m_fRadius);
	VEC_SET(m_vMinOffset, -m_fRadius, -m_fRadius, -m_fRadius);
	VEC_SET(m_vMaxOffset, m_fRadius, m_fRadius, m_fRadius);
}


bool StarArray::Alloc(int nStars)
{
	Delete();
	m_pStars = new Star[nStars];
	if(m_pStars)
	{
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
	m_nStars = 0;
	m_pFree = 0;
	return false;
}


HLOCALOBJ Star::Create(DVector *pPos)
{
	ObjectCreate create(OT_SPRITE);

	create.SetFilename("sprites/particles/blueflare.spr");
	create.m_pSkinName[0] = 0;
	*create.m_pFlags = FLAG_VISIBLE | 0x210;
	HLOCALOBJ hObject = CreateObject(&create);
	if(hObject)
		g_pClientDE->SetObjectPos(hObject, pPos);
	return hObject;
}


// 0x20006130
static void SetSeed(DDWORD nSeed)
{
	g_nSeed = nSeed;
}


// The usual numbers for this method are 48271, 44488 and 3399. 0x20006140
static DDWORD NextRandom()
{
	g_nSeed = (g_nSeed % 44695) * 48271 - (g_nSeed / 44695) * 11302;
	return g_nSeed;
}


// About -0.5 to 0, or 0.5 to 1. 0x20006190
static float RandomOffset()
{
	DDWORD n = NextRandom();
	if(n < 0x8098967f)
		return n * -2.31751465e-10f;
	return n * 2.31751465e-10f;
}


// 0x200061e0
static float RandomUnit()
{
	return (int)NextRandom() * 1.15875733e-10f + 0.5f;
}


// The same numbers give the same star each time.
static inline bool HasStar(float f1, float f2, float f3)
{
	SetSeed((DDWORD)f1);
	DDWORD n = NextRandom();
	SetSeed((DDWORD)f2 / 3);
	n += NextRandom();
	SetSeed((DDWORD)f3 / 7);
	n += NextRandom();
	SetSeed(n);
	return RandomUnit() < 0.9f;
}


inline void StarField::AddStar(DVector &vCell)
{
	DVector vPos;

	vPos.x = RandomOffset() * m_nCellSize + vCell.x;
	vPos.y = RandomOffset() * m_nCellSize + vCell.y;
	vPos.z = RandomOffset() * m_nCellSize + vCell.z;
	Star *pStar = m_pStars->Add();
	if(pStar)
	{
		g_pClientDE->SetObjectPos(pStar->m_hObject, &vPos);
		VEC_COPY(pStar->m_vCell, vCell);
	}
}


void StarField::Fill()
{
	DVector vCell, vMin, vMax, vStart, vPlace;

	GetCells(&m_vPos, &m_vMinOffset, &m_vMaxOffset, &vCell, &vMin, &vMax);
	float fRadius = (float)(m_nHalfCells * m_nCellSize);
	int nCells = m_nCells + 1;
	VEC_SET(vStart, vCell.x - fRadius, vCell.y - fRadius, vCell.z - fRadius);
	int nStars = 0;

	for(int x=0; x < nCells; x++)
	{
		vPlace.x = x * m_nCellSize + vStart.x;
		for(int y=0; y < nCells; y++)
		{
			vPlace.y = y * m_nCellSize + vStart.y;
			for(int z=0; z < nCells; z++)
			{
				vPlace.z = z * m_nCellSize + vStart.z;
				if(HasStar(vPlace.z, vPlace.x, vPlace.y))
				{
					nStars++;
					AddStar(vPlace);
				}
			}
		}
	}
}


void StarField::AddStars(DVector *pPos, DVector *pOldPos)
{
	DVector vCell, vMin, vMax, vOldCell, vOldMin, vOldMax, vStart, vPlace;

	GetCells(pPos, &m_vMinOffset, &m_vMaxOffset, &vCell, &vMin, &vMax);
	GetCells(pOldPos, &m_vMinOffset, &m_vMaxOffset, &vOldCell, &vOldMin, &vOldMax);
	float fRadius = (float)(m_nHalfCells * m_nCellSize);
	int nCells = m_nCells + 1;
	VEC_SET(vStart, vCell.x - fRadius, vCell.y - fRadius, vCell.z - fRadius);
	int nStars = 0;

	for(int y=0; y < nCells; y++)
	{
		vPlace.y = y * m_nCellSize + vStart.y;
		for(int z=0; z < nCells; z++)
		{
			vPlace.z = z * m_nCellSize + vStart.z;
			for(int x=0; x < nCells; x++)
			{
				vPlace.x = x * m_nCellSize + vStart.x;
				if(!IsInBox(vPlace, vOldMin, vOldMax) && HasStar(vPlace.x, vPlace.y, vPlace.z))
				{
					nStars++;
					AddStar(vPlace);
				}
			}
		}
	}
}


// If the camera stays in the same cell, the field does not move.
void StarField::Move(DVector *pPos)
{
	DVector vCell, vMin, vMax;

	if(!IsOutside(pPos, &m_vMinOffset, &m_vMaxOffset, &m_vPos, &m_vMinOffset, &m_vMaxOffset))
	{
		g_nSameCells++;
		return;
	}
	g_nSameCells = 0;

	GetCells(pPos, &m_vMinOffset, &m_vMaxOffset, &vCell, &vMin, &vMax);
	Star *pStar = m_pStars->m_pUsed;
	while(pStar)
	{
		DVector vStar;
		Star *pNext = pStar->m_pNext;

		g_pClientDE->GetObjectPos(pStar->m_hObject, &vStar);
		if(!IsInBox(vStar, vMin, vMax))
			m_pStars->Remove(pStar);
		pStar = pNext;
	}

	AddStars(pPos, &m_vPos);
	SetPos(pPos);
}


// Tests the corners of the first field. Retail uses vMin.x for the y of three corners,
// and tests vMax two times.
bool StarField::IsOutside(DVector *pPos1, DVector *pMin1, DVector *pMax1, DVector *pPos2, DVector *pMin2, DVector *pMax2)
{
	DVector vCell, vMin, vMax, vCell2, vMin2, vMax2, vCorner;

	GetCells(pPos1, pMin1, pMax1, &vCell, &vMin, &vMax);
	GetCells(pPos2, pMin2, pMax2, &vCell2, &vMin2, &vMax2);

	VEC_SET(vCorner, vMax.x, vMin.x, vMax.z);
	if(!IsInBox(vCorner, vMin2, vMax2))
		return true;
	VEC_SET(vCorner, vMax.x, vMin.x, vMin.z);
	if(!IsInBox(vCorner, vMin2, vMax2))
		return true;
	if(!IsInBox(vMin, vMin2, vMax2))
		return true;
	VEC_SET(vCorner, vMin.x, vMin.x, vMax.z);
	if(!IsInBox(vCorner, vMin2, vMax2))
		return true;
	VEC_SET(vCorner, vMax.x, vMax.y, vMax.z);
	if(!IsInBox(vCorner, vMin2, vMax2))
		return true;
	VEC_SET(vCorner, vMax.x, vMax.y, vMin.z);
	if(!IsInBox(vCorner, vMin2, vMax2))
		return true;
	if(!IsInBox(vMax, vMin2, vMax2))
		return true;
	VEC_SET(vCorner, vMin.x, vMax.y, vMax.z);
	return !IsInBox(vCorner, vMin2, vMax2);
}


void StarField::GetBox(DVector *pPos, DVector *pCenter, DVector *pMin, DVector *pMax)
{
	VEC_ADD(*pMax, m_vMaxOffset, *pPos);
	VEC_ADD(*pMin, m_vMinOffset, *pPos);
	VEC_COPY(*pCenter, *pPos);
}


void StarField::SetPos(DVector *pPos)
{
	GetBox(pPos, &m_vPos, &m_vMin, &m_vMax);
}


void StarField::GetCells(DVector *pPos, DVector *pMinOffset, DVector *pMaxOffset, DVector *pCell, DVector *pMin, DVector *pMax)
{
	pCell->x = (float)floor(pPos->x / m_nCellSize) * m_nCellSize;
	pCell->y = (float)floor(pPos->y / m_nCellSize) * m_nCellSize;
	pCell->z = (float)floor(pPos->z / m_nCellSize) * m_nCellSize;
	VEC_ADD(*pMin, *pMinOffset, *pCell);
	VEC_ADD(*pMax, *pMaxOffset, *pCell);
}


bool StarField::IsInside(DVector vPos)
{
	if(vPos.x < m_vMin.x || vPos.x > m_vMax.x || vPos.y < m_vMin.y || vPos.y > m_vMax.y ||
		vPos.z < m_vMin.z || vPos.z > m_vMax.z)
		return false;
	return true;
}


bool StarField::IsInBox(DVector vPos, DVector vMin, DVector vMax)
{
	if(vPos.x < vMin.x || vPos.x > vMax.x || vPos.y < vMin.y || vPos.y > vMax.y ||
		vPos.z < vMin.z || vPos.z > vMax.z)
		return false;
	return true;
}
