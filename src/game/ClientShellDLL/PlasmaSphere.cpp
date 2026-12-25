// PlasmaSphere.cpp -- see PlasmaSphere.h
//
// cshell.dll 0x2007e900 to 0x2007fc70.

#include <math.h>
#include "PlasmaSphere.h"
#include "EffectObject.h"
#include "ObjectCreate.h"
#include "Random.h"
#include "TickCounter.h"
#include "TrigTable.h"

#define NUM_ICOSAHEDRON_POINTS		12
#define NUM_DODECAHEDRON_POINTS		20

// Two sides of a rectangle, and 1. The points have the distance 1 from the center.
#define ICO_SIDE	0.618034f

static DVector s_vIcosahedron[NUM_ICOSAHEDRON_POINTS] =				// 0x201103a8
{
	DVector(1.0f, 0.0f, ICO_SIDE),
	DVector(1.0f, 0.0f, -ICO_SIDE),
	DVector(-1.0f, 0.0f, ICO_SIDE),
	DVector(-1.0f, 0.0f, -ICO_SIDE),
	DVector(1.0f, 0.0f, ICO_SIDE),
	DVector(1.0f, 0.0f, -ICO_SIDE),
	DVector(-1.0f, 0.0f, ICO_SIDE),
	DVector(-1.0f, 0.0f, -ICO_SIDE)
};

#define DODE_A		((float)(1.0f / sqrt(3.0)))
#define DODE_B		((float)((sqrt(5.0) + 1.0f) / (sqrt(3.0) + sqrt(3.0))))
#define DODE_C		((float)((sqrt(5.0) - 1.0f) / (sqrt(3.0) + sqrt(3.0))))

static DVector s_vDodecahedron[NUM_DODECAHEDRON_POINTS] =			// 0x201bf858
{
	DVector(DODE_A, DODE_A, DODE_A),
	DVector(DODE_A, -DODE_A, DODE_A),
	DVector(DODE_A, DODE_A, -DODE_A),
	DVector(DODE_A, -DODE_A, -DODE_A),
	DVector(-DODE_A, DODE_A, DODE_A),
	DVector(-DODE_A, -DODE_A, DODE_A),
	DVector(-DODE_A, DODE_A, -DODE_A),
	DVector(-DODE_A, -DODE_A, -DODE_A),
	DVector(DODE_B, DODE_C, 0.0f),
	DVector(DODE_B, -DODE_C, 0.0f),
	DVector(-DODE_B, DODE_C, 0.0f),
	DVector(-DODE_B, -DODE_C, 0.0f),
	DVector(0.0f, DODE_B, DODE_C),
	DVector(0.0f, DODE_B, -DODE_C),
	DVector(0.0f, -DODE_B, DODE_C),
	DVector(0.0f, -DODE_B, -DODE_C),
	DVector(DODE_B, 0.0f, DODE_C),
	DVector(DODE_B, 0.0f, -DODE_C),
	DVector(-DODE_B, 0.0f, DODE_C),
	DVector(-DODE_B, 0.0f, -DODE_C)
};

static DVector s_vScale(1.0f, 1.0f, 1.0f);							// 0x201bf848


PlasmaSphere::PlasmaSphere()
{
	Reset();
}


PlasmaSphere::~PlasmaSphere()
{
	for(int i=0; i < m_nRays; i++)
		m_Rays[i].m_hLine = 0;
	if(m_hObject)
	{
		g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
	}
	m_nRays = 0;
}


void PlasmaSphere::Create(char *pSprite, DVector *pPos, int nRays, float fUnknown237c, float fLength, float fAlpha, int nUnknown)
{
	Clear();
	Reset();
	m_nRays = nRays;
	m_Unknown237c = fUnknown237c;
	m_fAge = 0.0f;
	m_fLength = fLength;
	m_fAlpha = fAlpha;
	VEC_COPY(m_vPos, *pPos);
	m_nRays = NUM_DODECAHEDRON_POINTS;
	SetDodecahedronDirs();

	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_LINESYSTEM;
	create.SetSkinName(pSprite);
	*create.m_pFlags = 0x13;
	*create.m_pPos = *pPos;
	m_hObject = CreateObject(&create);
	for(int i=0; i < m_nRays; i++)
		m_Rays[i].Create(m_hObject, &m_vPos, m_fLength, m_fAlpha);
}


void PlasmaSphere::Clear()
{
	for(int i=0; i < m_nRays; i++)
		m_Rays[i].m_hLine = 0;
	if(m_hObject)
	{
		g_pClientDE->DeleteObject(m_hObject);
		m_hObject = 0;
	}
	m_nRays = 0;
}


inline void PlasmaRay::Update(DVector *pPos, float fTime, float fScale)
{
	m_fPhase += (float)m_nSpeed * fTime;
	float fSize = (float)g_TrigTable.m_nSize;
	if(m_fPhase >= fSize)
		m_fPhase -= fSize;
	float fPulse = g_TrigTable.m_pSines[(int)m_fPhase] * m_fPulse;
	if(!m_bTurned)
		Place(pPos, fPulse + m_fLength, fScale);
	else
		PlaceTurned(pPos, fPulse + m_fLength);
	m_bTurned = false;
	g_pClientDE->SetLineInfo(m_hLine, (DELine*)&m_Quad);
}


void PlasmaSphere::Update(DVector *pPos, float fTime)
{
	int i;

	g_TickCounters.Start(g_nPlasmaSphereTicks);
	m_fAge += fTime;
	VEC_COPY(m_vPos, *pPos);
	if(m_bNewAlpha == true)
	{
		for(i=0; i < m_nRays; i++)
		{
			StripQuad *pQuad = m_Rays[i].GetQuad();
			pQuad->m_Corners[1].m_Color.m_Color[3] = pQuad->m_Corners[0].m_Color.m_Color[3] = m_fAlpha;
		}
		m_bNewAlpha = false;
	}
	PlasmaRay *pRay = m_Rays;
	for(i=0; i < m_nRays; i++, pRay++)
		pRay->Update(&m_vPos, fTime, m_fScale);
	g_TickCounters.Stop(g_nPlasmaSphereTicks);
}


void PlasmaSphere::Update(DVector *pPos, DRotation *pRot, float fTime)
{
	int i;
	float mat[4][4];
	DVector vScale;

	g_TickCounters.Start(g_nPlasmaSphereTicks);
	m_fAge += fTime;
	VEC_COPY(m_vPos, *pPos);
	if(m_bNewAlpha == true)
	{
		for(i=0; i < m_nRays; i++)
		{
			StripQuad *pQuad = m_Rays[i].GetQuad();
			pQuad->m_Corners[1].m_Color.m_Color[3] = pQuad->m_Corners[0].m_Color.m_Color[3] = m_fAlpha;
		}
		m_bNewAlpha = false;
	}

	VEC_SET(vScale, m_fScale, m_fScale, m_fScale);
	MakeMatrix(0, pRot, &vScale, &mat[0][0]);
	PlasmaRay *pRay = m_Rays;
	for(i=0; i < m_nRays; i++, pRay++)
	{
		pRay->m_vTurnedDir.x = mat[0][0]*pRay->m_vDir.x + mat[0][1]*pRay->m_vDir.y + mat[0][2]*pRay->m_vDir.z + mat[0][3];
		pRay->m_vTurnedDir.y = mat[1][0]*pRay->m_vDir.x + mat[1][1]*pRay->m_vDir.y + mat[1][2]*pRay->m_vDir.z + mat[1][3];
		pRay->m_vTurnedDir.z = mat[2][0]*pRay->m_vDir.x + mat[2][1]*pRay->m_vDir.y + mat[2][2]*pRay->m_vDir.z + mat[2][3];
		pRay->m_bTurned = true;
		pRay->Update(&m_vPos, fTime, m_fScale);
	}
	g_TickCounters.Stop(g_nPlasmaSphereTicks);
}


void MakeMatrix(DVector *pPos, DRotation *pRot, DVector *pScale, float *pMatrix)
{
	float *pQuat = (float*)pRot;
	if(pQuat[0] > 100000.0f || pQuat[0] < -100000.0f)
		pQuat[0] = 0.0f;
	if(pQuat[1] > 100000.0f || pQuat[1] < -100000.0f)
		pQuat[1] = 0.0f;
	if(pQuat[2] > 100000.0f || pQuat[2] < -100000.0f)
		pQuat[2] = 0.0f;
	if(pQuat[3] > 100000.0f || pQuat[3] < -100000.0f)
		pQuat[3] = 1.0f;

	float x = pQuat[0], y = pQuat[1], z = pQuat[2], w = pQuat[3];
	float s = 2.0f / (x*x + y*y + z*z + w*w);
	float xs = pQuat[0] * s;
	float ys = pQuat[1] * s;
	float zs = pQuat[2] * s;
	float wx = pQuat[3] * xs;
	float wy = pQuat[3] * ys;
	float wz = pQuat[3] * zs;
	float xx = pQuat[0] * xs;
	float xy = pQuat[0] * ys;
	float xz = pQuat[0] * zs;
	float yy = pQuat[1] * ys;
	float yz = pQuat[1] * zs;
	float zz = pQuat[2] * zs;

	pMatrix[0] = 1.0f - (yy + zz);
	pMatrix[1] = xy - wz;
	pMatrix[2] = xz + wy;
	pMatrix[4] = xy + wz;
	pMatrix[5] = 1.0f - (xx + zz);
	pMatrix[6] = yz - wx;
	pMatrix[8] = xz - wy;
	pMatrix[9] = yz + wx;
	pMatrix[10] = 1.0f - (xx + yy);
	pMatrix[3] = pMatrix[7] = pMatrix[11] = 0.0f;
	pMatrix[12] = pMatrix[13] = pMatrix[14] = 0.0f;
	pMatrix[15] = 1.0f;

	pMatrix[0] *= pScale->x;
	pMatrix[4] *= pScale->x;
	pMatrix[8] *= pScale->x;
	pMatrix[1] *= pScale->y;
	pMatrix[5] *= pScale->y;
	pMatrix[9] *= pScale->y;
	pMatrix[2] *= pScale->z;
	pMatrix[6] *= pScale->z;
	pMatrix[10] *= pScale->z;
	if(pPos)
	{
		pMatrix[3] = pPos->x;
		pMatrix[7] = pPos->y;
		pMatrix[11] = pPos->z;
	}
}


// Nothing calls it.
void PlasmaSphere::SetGridDirs(int nSteps)
{
	float fHalfStep = 1.0f / (float)(nSteps / 2);
	float fYawStep = fHalfStep * MATH_CIRCLE;
	float fPitchStep = fHalfStep * MATH_PI;
	int nRay = 0;
	for(int i=0; i <= nSteps; i++)
	{
		float fPitch = (float)i * fPitchStep - MATH_HALFPI;
		float fCos = (float)cos(fPitch);
		float fSin = (float)sin(fPitch);
		for(int j=0; j <= nSteps; j++)
		{
			float fAngle = (float)j * fYawStep;
			m_Rays[nRay].m_vDir.x = (float)sin(fAngle) * fCos;
			m_Rays[nRay].m_vDir.y = (float)sin(fAngle) * fCos;
			m_Rays[nRay].m_vDir.z = fSin;
			nRay++;
		}
	}
}


// Nothing calls it.
void PlasmaSphere::SetIcosahedronDirs()
{
	for(int i=0; i < NUM_ICOSAHEDRON_POINTS; i++)
	{
		DVector vDir;
		VEC_SUB(vDir, s_vIcosahedron[i], g_vZero);
		float fMag = 1.0f / VEC_MAG(vDir);
		VEC_MULSCALAR(vDir, vDir, fMag);
		VEC_COPY(m_Rays[i].m_vDir, vDir);
	}
}


void PlasmaSphere::SetDodecahedronDirs()
{
	for(int i=0; i < NUM_DODECAHEDRON_POINTS; i++)
	{
		DVector vDir;
		VEC_SUB(vDir, s_vDodecahedron[i], g_vZero);
		float fMag = 1.0f / VEC_MAG(vDir);
		VEC_MULSCALAR(vDir, vDir, fMag);
		VEC_COPY(m_Rays[i].m_vDir, vDir);
	}
}


// A horizontal vector at a right angle to the direction.
static inline void GetRaySide(DVector &vDir, DVector &vSide)
{
	if(vDir.y > 0.999f)
	{
		VEC_SET(vSide, 1.0f, 0.0f, 0.0f);
	}
	else
	{
		VEC_SET(vSide, vDir.z, 0.0f, -vDir.x);
	}
}


void PlasmaRay::Create(HLOCALOBJ hObject, DVector *pPos, float fLength, float fAlpha)
{
	StripQuad *pQuad = GetQuad();
	m_hLine = 0;
	m_fLength = fLength;
	float fWidth = fLength * (1.0f/32.0f);
	m_fHalfWidth = fWidth * 16.0f;
	m_fPhase = (float)RandomInt(0, g_TrigTable.m_nHalf);
	m_nSpeed = RandomInt(g_TrigTable.m_nHalf, g_TrigTable.m_nSize);
	m_fPulse = Random(0.0f, m_fLength * 0.25f);

	pQuad->m_dwFlags = 3;
	pQuad->m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	pQuad->m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, fAlpha);
	pQuad->m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, 0.0f);
	pQuad->m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, 0.0f);
	VEC_SET(pQuad->m_Corners[0].m_vUV, 1.0f/32.0f, 31.0f/32.0f, 0.0f);
	VEC_SET(pQuad->m_Corners[1].m_vUV, 31.0f/32.0f, 31.0f/32.0f, 0.0f);
	VEC_SET(pQuad->m_Corners[2].m_vUV, 1.0f/32.0f, 1.0f/32.0f, 0.0f);
	VEC_SET(pQuad->m_Corners[3].m_vUV, 31.0f/32.0f, 1.0f/32.0f, 0.0f);

	float fDist = m_fLength;
	DVector vSide, vEnd;
	GetRaySide(m_vDir, vSide);
	VEC_MULSCALAR(vSide, vSide, m_fHalfWidth);
	vSide.y = 0.0f;
	VEC_ADD(pQuad->m_Corners[0].m_vPos, vSide, *pPos);
	VEC_SUB(pQuad->m_Corners[1].m_vPos, *pPos, vSide);
	VEC_MULSCALAR(vEnd, m_vDir, fDist);
	VEC_ADD(vEnd, vEnd, *pPos);
	VEC_ADD(pQuad->m_Corners[2].m_vPos, vEnd, vSide);
	VEC_SUB(pQuad->m_Corners[3].m_vPos, vEnd, vSide);
	m_hLine = g_pClientDE->AddLine(hObject, (DELine*)pQuad);
}


void PlasmaRay::Place(DVector *pPos, float fLength, float fScale)
{
	StripQuad *pQuad = GetQuad();
	DVector vSide, vEnd;

	GetRaySide(m_vDir, vSide);
	float fHalfWidth = fScale * m_fHalfWidth;
	VEC_MULSCALAR(vSide, vSide, fHalfWidth);
	vSide.y = 0.0f;
	VEC_ADD(pQuad->m_Corners[0].m_vPos, vSide, *pPos);
	VEC_SUB(pQuad->m_Corners[1].m_vPos, *pPos, vSide);
	float fDist = fLength * fScale;
	VEC_MULSCALAR(vEnd, m_vDir, fDist);
	VEC_ADD(vEnd, vEnd, *pPos);
	VEC_ADD(pQuad->m_Corners[2].m_vPos, vEnd, vSide);
	VEC_SUB(pQuad->m_Corners[3].m_vPos, vEnd, vSide);
}


void PlasmaRay::PlaceTurned(DVector *pPos, float fLength)
{
	StripQuad *pQuad = GetQuad();
	DVector vSide, vEnd;

	GetRaySide(m_vTurnedDir, vSide);
	VEC_MULSCALAR(vSide, vSide, m_fHalfWidth);
	vSide.y = 0.0f;
	VEC_ADD(pQuad->m_Corners[0].m_vPos, vSide, *pPos);
	VEC_SUB(pQuad->m_Corners[1].m_vPos, *pPos, vSide);
	VEC_MULSCALAR(vEnd, m_vTurnedDir, fLength);
	VEC_ADD(vEnd, vEnd, *pPos);
	VEC_ADD(pQuad->m_Corners[2].m_vPos, vEnd, vSide);
	VEC_SUB(pQuad->m_Corners[3].m_vPos, vEnd, vSide);
}
