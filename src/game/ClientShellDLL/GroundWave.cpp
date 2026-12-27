// GroundWave.cpp -- see GroundWave.h
//
// cshell.dll 0x20040340 to 0x20041790.

#include <math.h>
#include "GroundWave.h"
#include "MotionMath.h"
#include "ObjectCreate.h"

static GroundWaveCreator	g_GroundWaves;
static SfxRegister			g_RegisterGroundWaves(SFX_GROUNDWAVE, &g_GroundWaves);

static void DebugPrint(char *pFormat, ...);

// The first and the last column are the sides of the wave.
#define IS_SIDE(fColumn)	((fColumn) == 0.0f || (fColumn) == (float)WAVE_COLUMNS)


GroundWaveCreator::~GroundWaveCreator()
{
	DeletePool();
}


void GroundWaveCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos, vDir, vUp;
	g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPos);
	g_pClientDE->ReadFromMessageVector(hMessage, &vDir);
	g_pClientDE->ReadFromMessageVector(hMessage, &vUp);
	float fSpeed = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fAngle = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fUnused = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fLength = g_pClientDE->ReadFromMessageFloat(hMessage);
	float fWidth = g_pClientDE->ReadFromMessageFloat(hMessage);

	GroundWave *pWave = m_pPool->Alloc();
	if(pWave)
	{
		pWave->Setup(&vPos, &vDir, &vUp, fSpeed, fAngle, fUnused, fLength, fWidth);
		DebugPrint("Created GroundPound");
	}
}


GroundWave::~GroundWave()
{
	Clear();
}


void GroundWave::AddEdge(DVector *pPos, DVector *pDir, float fLength)
{
	if(!m_hEdges)
		return;

	DELine line;
	line.m_Flags = 0;
	VEC_COPY(line.m_Points[0].m_Pos, *pPos);
	line.m_Points[0].r = 1.0f;
	line.m_Points[0].g = 1.0f;
	line.m_Points[0].b = 1.0f;
	line.m_Points[0].a = 1.0f;
	DVector vLine;
	VEC_MULSCALAR(vLine, *pDir, fLength);
	VEC_ADD(line.m_Points[1].m_Pos, vLine, *pPos);
	line.m_Points[1].r = 1.0f;
	line.m_Points[1].g = 1.0f;
	line.m_Points[1].b = 1.0f;
	line.m_Points[1].a = 1.0f;

	HDELINE hLine = g_pClientDE->AddLine(m_hEdges, &line);
	m_Edges.Add(hLine);
}


// The place of a corner on the texture: the texture turns with the time.
static void SetWaveTexture(float fColumn, float fRow, DVector *pTexture, float fTime)	// 0x20040f60
{
	pTexture->y = fRow * (1.0f / WAVE_ROWS);
	if(pTexture->y > 1.0f)
		pTexture->y = 1.0f;
	pTexture->x = fColumn * (1.0f / WAVE_COLUMNS);
	if(pTexture->x > 1.0f)
		pTexture->x = 1.0f;

	float fAngle = (pTexture->y + pTexture->x + fTime) * MATH_CIRCLE;
	float fSin = (float)sin(fAngle);
	float fCos = (float)cos(fAngle);
	pTexture->x = fCos * 0.125f - fSin * 0.125f + pTexture->x;
	pTexture->y = (fCos + fSin) * 0.125f + pTexture->y;
}


static void SetWaveColor(float fColumn, float fRow, float fAlpha, float *pColor, float fLight)
{
	if(fRow == 0.0f && fColumn != 0.0f && fColumn != (float)WAVE_COLUMNS)
	{
		pColor[0] = 1.0f;
		pColor[1] = 1.0f;
		pColor[2] = 1.0f;
		pColor[3] = fAlpha;
		return;
	}

	if(fRow >= 4.0f)
		fAlpha = 1.0f - (fRow - 4.0f) * 0.25f;
	if(IS_SIDE(fColumn))
		fAlpha = 0.0f;
	pColor[0] = fLight;
	pColor[1] = fLight;
	pColor[2] = fLight;
	pColor[3] = fAlpha;
}


#define SET_WAVEPOINT(vPoint, vDir, fDist, fColumn, fRow, fSin)\
	VEC_MULSCALAR(vPoint, vDir, fDist);\
	VEC_ADD(vPoint, vPoint, m_vPos);\
	if((fRow) == 0.0f)\
		vPoint.y -= 7.0f;\
	else if(IS_SIDE(fColumn))\
		vPoint.y += (fSin) * 2.0f;\
	else\
		vPoint.y += (fSin) * 8.0f;


void GroundWave::AddPart(float fColumn, float fRow, float fFraction)
{
	DELine line;
	line.m_Flags = 1;

	float fDist = fFraction * m_fLength - fRow * m_fRowWidth;
	if(fDist < 0.0f)
		fDist = 0.0f;
	float fNextDist = fDist - m_fRowWidth;
	if(fNextDist < 0.0f)
		fNextDist = 0.0f;

	DVector *pDir = &m_vColumn[(int)fColumn];
	float fNextColumn = fColumn + 1.0f;
	DVector *pNextDir = &m_vColumn[(int)fNextColumn];
	float fNextRow = fRow + 1.0f;

	float fBase = m_fTime * (MATH_CIRCLE * 2.0f);
	float fSin = (float)sin(fRow * (MATH_PI / 4.0f) + fBase);
	float fNextSin = (float)sin(fNextRow * (MATH_PI / 4.0f) + fBase);

	SET_WAVEPOINT(line.m_Points[0].m_Pos, (*pDir), fDist, fColumn, fRow, fSin);
	SET_WAVEPOINT(line.m_Points[1].m_Pos, (*pNextDir), fDist, fNextColumn, fRow, fSin);
	SET_WAVEPOINT(line.m_Points[2].m_Pos, (*pDir), fNextDist, fColumn, fNextRow, fNextSin);
	SET_WAVEPOINT(line.m_Points[3].m_Pos, (*pNextDir), fNextDist, fNextColumn, fNextRow, fNextSin);

	SetWaveTexture(fColumn, fRow, &line.m_Points[0].m_TexCoord, m_fTime);
	SetWaveTexture(fNextColumn, fRow, &line.m_Points[1].m_TexCoord, m_fTime);
	SetWaveTexture(fColumn, fNextRow, &line.m_Points[2].m_TexCoord, m_fTime);
	SetWaveTexture(fNextColumn, fNextRow, &line.m_Points[3].m_TexCoord, m_fTime);

	float fLight = (fSin + 1.0f) * 0.33f + 0.34f;
	float fNextLight = (fNextSin + 1.0f) * 0.33f + 0.34f;
	SetWaveColor(fColumn, fRow, 1.0f, &line.m_Points[0].r, fLight);
	SetWaveColor(fNextColumn, fRow, 1.0f, &line.m_Points[1].r, fLight);
	SetWaveColor(fColumn, fNextRow, 1.0f, &line.m_Points[2].r, fNextLight);
	SetWaveColor(fNextColumn, fNextRow, 1.0f, &line.m_Points[3].r, fNextLight);

	HDELINE hLine = g_pClientDE->AddLine(m_hLines, &line);
	m_Lines.Add(hLine);
}


void GroundWave::Setup(DVector *pPos, DVector *pDir, DVector *pUp, float fSpeed, float fAngle, float fUnused, float fLength, float fWidth)
{
	int i;

	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | 2;
	create.SetSkinName("sprites/world/waterlava.spr");
	*create.m_pPos = *pPos;
	m_hLines = CreateObject(&create);

	VEC_MULSCALAR(m_vPos, *pUp, 8.0f);
	VEC_ADD(m_vPos, *pPos, m_vPos);
	VEC_COPY(m_vDir, *pDir);
	VEC_COPY(m_vUp, *pUp);
	m_fSpeed = fSpeed;
	m_fWidth = fWidth * 2.0f;
	m_fAngle = fAngle;
	m_fLength = fLength;
	m_fEndTime = fLength / fSpeed;
	m_fRowWidth = m_fWidth * (1.0f / WAVE_ROWS);

	float fStep = fAngle * (1.0f / WAVE_COLUMNS);
	VEC_COPY(m_vColumn[2], *pDir);
	DVector vFirst;
	RotateVector(pDir, pUp, &vFirst, fStep * 4.0f);
	VEC_COPY(m_vColumn[0], vFirst);
	float fTurn = -fStep;
	for(i=1; i <= WAVE_COLUMNS; i++)
	{
		RotateVector(&vFirst, pUp, &m_vColumn[i], fTurn);
		fTurn -= fStep;
	}

	for(int nRow=0; nRow < WAVE_ROWS; nRow++)
	{
		for(int nColumn=0; nColumn < WAVE_COLUMNS; nColumn++)
			AddPart((float)nColumn, (float)nRow, 0.0f);
	}

	if(m_hEdges)
	{
		for(i=0; i <= WAVE_COLUMNS; i++)
			AddEdge(pPos, &m_vColumn[i], 1.0f);
	}
}


void GroundWave::Clear()
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
	m_Lines.Clear();

	if(m_hEdges)
	{
		g_pClientDE->DeleteObject(m_hEdges);
		m_hEdges = 0;
	}
	m_Edges.Clear();
}


bool GroundWave::IsDone()
{
	if(m_fTime <= m_fEndTime && m_hLines && m_fSpeed * m_fTime <= m_fLength)
		return false;
	return true;
}


void GroundWave::MoveEdge(HDELINE hLine, DVector *pDir, float fLength, float fTime)
{
	DELine line;
	line.m_Flags = 0;
	g_pClientDE->GetLineInfo(hLine, &line);
	VEC_MULSCALAR(line.m_Points[1].m_Pos, *pDir, fLength);
	VEC_ADD(line.m_Points[1].m_Pos, line.m_Points[1].m_Pos, m_vPos);
	g_pClientDE->SetLineInfo(hLine, &line);
}


void GroundWave::Update(float fTime)
{
	int i;

	m_fTime += fTime;
	if(!m_hLines || IsDone() == true)
		return;

	for(i=0; i < m_Lines.m_nLines; i++)
		g_pClientDE->RemoveLine(m_hLines, m_Lines.Get(i));
	m_Lines.Clear();

	float fFraction = m_fTime / m_fEndTime;
	for(int nRow=0; nRow < WAVE_ROWS; nRow++)
	{
		for(int nColumn=0; nColumn < WAVE_COLUMNS; nColumn++)
			AddPart((float)nColumn, (float)nRow, fFraction);
	}

	if(m_hEdges)
	{
		for(i=0; i < m_Edges.m_nLines; i++)
			MoveEdge(m_Edges.Get(i), &m_vColumn[i], fFraction * m_fLength, fTime);
	}
}


// 0x20041790: the retail function does nothing.
static void DebugPrint(char *pFormat, ...)
{
}
