// PolyGrid.cpp -- see PolyGrid.h
//
// cshell.dll 0x20059110 to 0x2005a180.

#include <math.h>
#include <string.h>
#include "PolyGrid.h"
#include "EffectObject.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "Settings.h"
#include "StrCopy.h"

// The opposite of ColorTo565 of the server.
void	ColorFrom565(D_WORD nColor, DVector *pColor);				// 0x200c3150

#define GRID_SINE			128.0f

#define GRID_DETAIL()		(*(float*)((char*)g_pSettings + 0xaa8))

static PolyGridCreator	g_PolyGrids;
static SfxRegister		g_RegisterPolyGrids(SFX_POLYGRID, &g_PolyGrids);

static char			s_Sines[NUM_PLASMASINES];					// 0x2019e584
static GridSines	s_GridSines;

static float s_fRingTimes[NUM_PLASMARINGS] = {0.0f, 1.0f, 4.0f, 3.0f};	// 0x2010dca8

struct RingCenter
{
	int			x;
	int			y;
};

static RingCenter s_RingCenters[NUM_PLASMARINGS] =				// 0x2010dcb8
{
	{6, 10},
	{13, 3},
	{17, 1},
	{31, 22}
};


GridSines::GridSines()
{
	for(DDWORD i=0; i < NUM_PLASMASINES; i++)
	{
		float fSine = (float)sin((float)i * 0.07391983f);
		s_Sines[i] = (char)(DDWORD)(fSine * GRID_SINE);
	}
}


void PolyGridCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	PolyGrid *pGrid = new PolyGrid(object);
	if(!pGrid->Read(hMessage))
	{
		delete pGrid;
		return;
	}
	if(!m_List.AddItem(pGrid))
		delete pGrid;
}


void PolyGridCreator::Update(float fTime)
{
	for(int i=0; i < m_List.m_nItems; i++)
		m_List.m_pItems[i]->Update(fTime);
}


void PolyGridCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=0; i < m_List.m_nItems; i++)
	{
		if(m_List.m_pItems[i]->GetHandle() == object.m_hObject)
		{
			m_List.DeleteItem(i);
			i--;
		}
	}
}


PolyGrid::PolyGrid(ObjectRef &object) : ObjectEffect(object)
{
	m_hGrid = 0;
	VEC_INIT(m_vMin);
	VEC_INIT(m_vMax);
	VEC_SET(m_vColor1, 255.0f, 255.0f, 255.0f);
	VEC_SET(m_vColor2, 255.0f, 255.0f, 255.0f);
	m_fXPan = 0.0f;
	m_fYPan = 0.0f;
	m_Sprite[0] = 0;
	m_bUnknown75 = 0;
	m_pDistances = 0;
	m_fRingTime = 0.0f;
	m_fXScaleMax = 25.0f;
	m_fYScaleMax = 25.0f;
	m_bXScaleUp = true;
	m_bYScaleUp = true;
	m_nPlasmaType = 1;
	m_bDetail = true;
	m_fXScaleMin = 15.0f;
	m_fYScaleMin = 15.0f;
	m_fXScaleDuration = 10.0f;
	m_fYScaleDuration = 10.0f;
	m_fAlpha = 0.7f;
	m_nPolies = 160;
	m_nRingRate[0] = 50;
	m_nRingRate[1] = 10;
	m_nRingRate[2] = 30;
	m_nRingRate[3] = 20;
}


PolyGrid::~PolyGrid()
{
	if(m_pDistances)
	{
		delete m_pDistances;
		m_pDistances = 0;
	}
	DeleteObjectHandle(m_hGrid);
}


bool PolyGrid::Read(HMESSAGEREAD hMessage)
{
	DVector vPos, vScale, vMin, vMax;
	DRotation rot;
	GridColor colors[2];

	g_pClientDE->ReadFromMessageVector(hMessage, &m_vMin);
	g_pClientDE->ReadFromMessageVector(hMessage, &m_vMax);
	ColorFrom565(g_pClientDE->ReadFromMessageWord(hMessage), &m_vColor1);
	ColorFrom565(g_pClientDE->ReadFromMessageWord(hMessage), &m_vColor2);
	m_fXScaleMin = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fXScaleMax = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fYScaleMin = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fYScaleMax = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fXScaleDuration = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fYScaleDuration = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fXPan = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fYPan = g_pClientDE->ReadFromMessageFloat(hMessage);
	m_fAlpha = g_pClientDE->ReadFromMessageFloat(hMessage);
	CopyName(m_Sprite, g_pClientDE->ReadFromMessageString(hMessage));
	m_nPolies = (D_WORD)g_pClientDE->ReadFromMessageWord(hMessage);
	m_nPlasmaType = g_pClientDE->ReadFromMessageByte(hMessage);
	m_nRingRate[0] = g_pClientDE->ReadFromMessageByte(hMessage);
	m_nRingRate[1] = g_pClientDE->ReadFromMessageByte(hMessage);
	m_nRingRate[2] = g_pClientDE->ReadFromMessageByte(hMessage);
	m_nRingRate[3] = g_pClientDE->ReadFromMessageByte(hMessage);

	colors[0].m_vColor = m_vColor1;
	colors[1].m_vColor = m_vColor2;
	colors[0].m_nIndex = 0;
	colors[1].m_nIndex = 256;

	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	g_pClientDE->GetObjectRotation(m_Object.m_hObject, &rot);
	ObjectCreate create((DBYTE)OT_POLYGRID);
	*create.m_pFlags = FLAG_VISIBLE;
	VEC_COPY(*create.m_pPos, vPos);
	*create.m_pRotation = rot;

	// The number of points on a side.
	DDWORD nSize = 2;
	if(m_nPolies > 4)
	{
		nSize = (DDWORD)(float)sqrt((float)(m_nPolies >> 1)) + 1;
		if(m_nPlasmaType == 1)
		{
			// The rings need a power of 2.
			if(nSize >= 2 && nSize < 4)
				nSize = 2;
			else if(nSize >= 4 && nSize <= 6)
				nSize = 4;
			else if(nSize > 6 && nSize <= 12)
				nSize = 8;
			else
				nSize = 16;
		}
	}
	if(m_bDetail)
	{
		if(GRID_DETAIL() == 0.0f)
			nSize = 4;
		else
			nSize >>= 1;
	}

	m_hGrid = CreateObject(&create);
	if(!m_hGrid)
		return false;
	if(!g_pClientDE->SetupPolyGrid(m_hGrid, nSize, nSize, DFALSE))
		return false;

	VEC_ADD(vMin, vPos, m_vMin);
	VEC_ADD(vMax, vPos, m_vMax);
	g_pClientDE->FitPolyGrid(m_hGrid, &vMin, &vMax, &vPos, &vScale);
	if(m_Sprite[0])
	{
		if(g_pClientDE->SetPolyGridTexture(m_hGrid, m_Sprite) != DE_OK)
		{
			ConsolePrintf("Bad polygrid texture name \"%s\"", m_Sprite);
			return false;
		}
		float fXPan = m_fXPan;
		float fYPan = m_fYPan;
		float fXScale = m_fXScaleMin;
		float fYScale = m_fYScaleMin;
		if(g_pClientDE->SetPolyGridTextureInfo(m_hGrid, fXPan, fYPan, fXScale, fYScale) != DE_OK)
		{
			ConsolePrintf("Error setting texture info on polygrid with texture \"%s\"", m_Sprite);
			return false;
		}
	}
	g_pClientDE->SetObjectPos(m_hGrid, &vPos);
	g_pClientDE->SetObjectScale(m_hGrid, &vScale);
	SetColors(colors, 2);
	SetupDistances();
	return true;
}


void PolyGrid::Update(float fTime)
{
	DVector vPos;

	DDWORD nUserFlags = g_pClientDE->GetObjectUserFlags(m_Object.m_hObject);
	DDWORD nFlags = g_pClientDE->GetObjectFlags(m_hGrid);
	if(nUserFlags & 2)
		g_pClientDE->SetObjectFlags(m_hGrid, nFlags | FLAG_VISIBLE);
	else
		g_pClientDE->SetObjectFlags(m_hGrid, nFlags & ~FLAG_VISIBLE);

	if((nFlags & FLAG_WASDRAWN) || m_bUnknown75)
	{
		g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
		g_pClientDE->SetObjectPos(m_hGrid, &vPos);
		if(m_bDetail != true || GRID_DETAIL() != 0.0f)
		{
			switch(m_nPlasmaType)
			{
				case 1:
					UpdatePlasma(fTime);
					break;
				default:
					UpdateRing(fTime);
					break;
			}
			if(m_Sprite[0])
				UpdateTexture(fTime);
		}
	}
}


bool PolyGrid::IsDone()
{
	return false;
}


void PolyGrid::SetupDistances()
{
	char *pData;
	DDWORD nWidth, nHeight;
	PGColor *pColors;

	g_pClientDE->GetPolyGridInfo(m_hGrid, &pData, &nWidth, &nHeight, &pColors);
	if(m_pDistances)
	{
		delete m_pDistances;
		m_pDistances = 0;
	}
	m_pDistances = new char[nWidth * nHeight];
	DDWORD nHalfWidth = nWidth >> 1;
	DDWORD nHalfHeight = nHeight >> 1;
	float fMax = (float)(nHalfHeight*nHalfHeight + nHalfWidth*nHalfWidth);
	for(DDWORD y=0; y < nHeight; y++)
	{
		for(DDWORD x=0; x < nWidth; x++)
		{
			float fDist = (float)((x - nHalfWidth)*(x - nHalfWidth) + (y - nHalfHeight)*(y - nHalfHeight));
			m_pDistances[y*nHeight + x] = (char)(DDWORD)(fDist / fMax * 255.0f);
		}
	}
}


void PolyGrid::SetColors(GridColor *pColors, DDWORD nColors)
{
	char *pData;
	DDWORD nWidth, nHeight;
	PGColor *pTable;

	g_pClientDE->GetPolyGridInfo(m_hGrid, &pData, &nWidth, &nHeight, &pTable);
	for(DDWORD i=0; i < nColors-1; i++)
	{
		DDWORD nStart = pColors[i].m_nIndex;
		DDWORD nEnd = pColors[i+1].m_nIndex;
		for(DDWORD j=nStart; j < nEnd; j++)
		{
			float fFraction = (float)(j - nStart) / (float)(nEnd - nStart);
			pTable[j].x = (pColors[i+1].m_vColor.x - pColors[i].m_vColor.x) * fFraction + pColors[i].m_vColor.x;
			pTable[j].y = (pColors[i+1].m_vColor.y - pColors[i].m_vColor.y) * fFraction + pColors[i].m_vColor.y;
			pTable[j].z = (pColors[i+1].m_vColor.z - pColors[i].m_vColor.z) * fFraction + pColors[i].m_vColor.z;
			pTable[j].a = 255.0f;
		}
	}
}


void PolyGrid::UpdateRing(float fTime)
{
	char *pData;
	DDWORD nWidth, nHeight;
	PGColor *pColors;

	m_fRingTime += fTime * 50.0f;
	DBYTE nTime = (DBYTE)(DDWORD)m_fRingTime;
	g_pClientDE->GetPolyGridInfo(m_hGrid, &pData, &nWidth, &nHeight, &pColors);
	for(DDWORD y=0; y < nHeight; y++)
	{
		char *pDest = &pData[y * nWidth];
		char *pSrc = &m_pDistances[y * nWidth];
		for(DDWORD x=0; x < nWidth; x++)
			*pDest++ = s_Sines[(DBYTE)(*pSrc++ + nTime)];
	}
}


void PolyGrid::UpdatePlasma(float fTime)
{
	char *pData;
	DDWORD nWidth, nHeight;
	PGColor *pColors;
	DBYTE nTimes[NUM_PLASMARINGS];
	DBYTE nDists[NUM_PLASMARINGS];

	for(int i=0; i < NUM_PLASMARINGS; i++)
	{
		s_fRingTimes[i] += (float)(int)m_nRingRate[i] * fTime;
		nTimes[i] = (DBYTE)(DDWORD)s_fRingTimes[i];
	}
	g_pClientDE->GetPolyGridInfo(m_hGrid, &pData, &nWidth, &nHeight, &pColors);
	DDWORD nMaskY = nHeight - 1;
	DDWORD nMaskX = nWidth - 1;
	for(DDWORD y=0; y < nHeight; y++)
	{
		char *pDest = &pData[y * nWidth];
		char *pSrc = m_pDistances;
		DDWORD nRow0 = ((s_RingCenters[0].y + y) & nMaskY) * nWidth;
		DDWORD nRow1 = ((s_RingCenters[1].y + y) & nMaskY) * nWidth;
		DDWORD nRow2 = ((s_RingCenters[2].y + y) & nMaskY) * nWidth;
		DDWORD nRow3 = ((s_RingCenters[3].y + y) & nMaskY) * nWidth;
		DDWORD x = nWidth;
		while(x--)
		{
			nDists[0] = pSrc[nRow0 + ((s_RingCenters[0].x + x) & nMaskX)];
			nDists[1] = pSrc[nRow1 + ((s_RingCenters[1].x + x) & nMaskX)];
			nDists[2] = pSrc[nRow2 + ((s_RingCenters[2].x + x) & nMaskX)];
			nDists[3] = pSrc[nRow3 + ((s_RingCenters[3].x + x) & nMaskX)];
			*pDest++ = (char)((s_Sines[(DBYTE)(nTimes[0] + nDists[0])] + s_Sines[(DBYTE)(nTimes[1] + nDists[1])]
				+ s_Sines[(DBYTE)(nTimes[2] + nDists[2])] + s_Sines[(DBYTE)(nTimes[3] + nDists[3])]) >> 2);
		}
	}
}


void PolyGrid::UpdateTexture(float fTime)
{
	float fXPan, fYPan, fXScale, fYScale, fChange;

	if(!m_Sprite[0])
		return;

	g_pClientDE->GetPolyGridTextureInfo(m_hGrid, &fXPan, &fYPan, &fXScale, &fYScale);
	if(m_fXScaleDuration > 0.0f)
	{
		fChange = ((m_fXScaleMax - m_fXScaleMin) * fTime) / m_fXScaleDuration;
		if(m_bXScaleUp == true)
		{
			fXScale += fChange;
			if(fXScale > m_fXScaleMax)
			{
				fXScale = m_fXScaleMax;
				m_bXScaleUp = false;
			}
		}
		else
		{
			fXScale -= fChange;
			if(fXScale < m_fXScaleMin)
			{
				fXScale = m_fXScaleMin;
				m_bXScaleUp = true;
			}
		}
	}
	if(m_fYScaleDuration > 0.0f)
	{
		fChange = ((m_fYScaleMax - m_fYScaleMin) * fTime) / m_fYScaleDuration;
		if(m_bYScaleUp == true)
		{
			fYScale += fChange;
			if(fYScale > m_fYScaleMax)
			{
				fYScale = m_fYScaleMax;
				m_bYScaleUp = false;
			}
		}
		else
		{
			fYScale -= fChange;
			if(fYScale < m_fYScaleMin)
			{
				fYScale = m_fYScaleMin;
				m_bYScaleUp = true;
			}
		}
	}
	g_pClientDE->SetPolyGridTextureInfo(m_hGrid, fXPan, fYPan, fXScale, fYScale);
}
