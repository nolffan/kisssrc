// FirePillar.cpp -- see FirePillar.h
//
// cshell.dll 0x20074f90 to 0x20075950.

#include <math.h>
#include "FirePillar.h"
#include "ObjectCreate.h"


FirePillar::FirePillar()
{
	m_Lines.m_hObject = 0;
}


void FirePillar::Create()
{
	ObjectCreate create(OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY;
	m_Lines.m_hObject = CreateObject(&create);
}


FirePillar::~FirePillar()
{
	Remove();
}


void FirePillar::Remove()
{
	DeleteObjectRef(m_Lines);
}


void FirePillar::Update(float fTime)
{
}


bool FirePillar::IsDone()
{
	return false;
}


void FirePillar::SetSprite(char *pName)
{
	if(pName && pName[0])
	{
		strncpy(m_Sprite, pName, sizeof(m_Sprite)-1);
		m_Sprite[sizeof(m_Sprite)-1] = 0;
	}
	else
		m_Sprite[0] = 0;
}


#define CLAMP(fValue, fMin, fMax)\
	if(fValue < fMin)\
		fValue = fMin;\
	else if(fValue > fMax)\
		fValue = fMax;

inline float Clamp(float fValue, float fMin, float fMax)
{
	if(fValue < fMin)
		return fMin;
	if(fValue > fMax)
		return fMax;
	return fValue;
}


void FirePillar::SetTextureWidth(float fWidth)
{
	m_fTextureWidth = Clamp(fWidth, 0.01f, 1000.0f);
}


void FirePillar::SetAlpha(float fTop, float fBottom)
{
	CLAMP(fTop, 0.0f, 1.0f);
	CLAMP(fBottom, 0.0f, 1.0f);
	m_fTopAlpha = fTop;
	m_fBottomAlpha = fBottom;
}


void FirePillar::SetHeight(float fHeight)
{
	m_fHeight = Clamp(fHeight, 1.0f, 1000.0f);
}


void FirePillar::SetRadii(float fTop, float fBottom)
{
	CLAMP(fTop, 1.0f, 2000.0f);
	CLAMP(fBottom, 1.0f, 2000.0f);
	m_fTopRadius = fTop;
	m_fBottomRadius = fBottom;

	float fSize = fTop > fBottom ? fTop : fBottom;
	DVector vMax, vMin;
	VEC_SET(vMin, -fSize, -fSize, -fSize);
	VEC_SET(vMax, fSize, fSize, fSize);
	g_pPhysicsLT->SetObjectDims(m_Lines.m_hObject, &vMax, &vMin, 0);
}


void FirePillar::SetPosRotation(DVector *pPos, DRotation *pRot)
{
	g_pClientDE->SetObjectPos(m_Lines.m_hObject, pPos);
	g_pClientDE->SetObjectRotation(m_Lines.m_hObject, pRot);
}


void FirePillar::SetPos(DVector *pPos)
{
	g_pClientDE->SetObjectPos(m_Lines.m_hObject, pPos);
}


void FirePillar::Draw(DVector *pViewPos)
{
	HDELINE hLine = g_pClientDE->GetNextLine(m_Lines.m_hObject, 0);
	while(hLine)
	{
		HDELINE hNext = g_pClientDE->GetNextLine(m_Lines.m_hObject, hLine);
		g_pClientDE->RemoveLine(m_Lines.m_hObject, hLine);
		hLine = hNext;
	}

	DVector vPos, vView, vForward, vUp, vRight;
	Rotation rot;
	g_pClientDE->GetObjectPos(m_Lines.m_hObject, &vPos);
	VEC_SUB(vView, *pViewPos, vPos);
	g_pClientDE->GetObjectRotation(m_Lines.m_hObject, &rot);
	rot.GetVectors(&vForward, &vUp, &vRight);

	// The texture starts at the edge of the tube that the camera sees.
	float fStart = 0.0f;
	float fForward = VEC_DOT(vForward, vView);
	float fRight = VEC_DOT(vRight, vView);
	float fDist = (float)sqrt(fForward*fForward + fRight*fRight);
	if(fDist > m_fBottomRadius)
	{
		float fAngle = (float)atan2(fRight, fForward);
		fStart = (float)acos(m_fBottomRadius / fDist) + fAngle;
	}

	float fRepeat = m_fTextureWidth * (1.0f / MATH_CIRCLE);
	for(int i=0; i < NUM_PILLAR_SIDES; i++)
	{
		float fAngle1 = i * (MATH_CIRCLE / NUM_PILLAR_SIDES) + fStart;
		float fAngle2 = fAngle1 + MATH_CIRCLE / NUM_PILLAR_SIDES;
		float fSin1 = (float)sin(fAngle1);
		float fCos1 = (float)cos(fAngle1);
		float fSin2 = (float)sin(fAngle2);
		float fCos2 = (float)cos(fAngle2);

		static DVector vBottom1;		// 0x201bf398
		static DVector vBottom2;		// 0x201bf388
		static DVector vTop1;			// 0x201bf378
		static DVector vTop2;			// 0x201bf368
		VEC_SET(vBottom1, fCos1*m_fBottomRadius, 0.0f, fSin1*m_fBottomRadius);
		VEC_SET(vBottom2, fCos2*m_fBottomRadius, 0.0f, fSin2*m_fBottomRadius);
		VEC_SET(vTop1, fCos1*m_fTopRadius, m_fHeight, fSin1*m_fTopRadius);
		VEC_SET(vTop2, fCos2*m_fTopRadius, m_fHeight, fSin2*m_fTopRadius);

		DELine line;
		line.m_Unknown_0x00 = 9;
		line.m_Points[0].m_Pos = vBottom1;
		line.m_Points[0].r = 1.0f;
		line.m_Points[0].g = 1.0f;
		line.m_Points[0].b = 1.0f;
		line.m_Points[0].a = m_fBottomAlpha;
		line.m_Points[1].m_Pos = vBottom2;
		line.m_Points[1].r = 1.0f;
		line.m_Points[1].g = 1.0f;
		line.m_Points[1].b = 1.0f;
		line.m_Points[1].a = m_fBottomAlpha;
		line.m_Points[2].m_Pos = vTop1;
		line.m_Points[2].r = 1.0f;
		line.m_Points[2].g = 1.0f;
		line.m_Points[2].b = 1.0f;
		line.m_Points[2].a = m_fTopAlpha;
		line.m_Points[3].m_Pos = vTop2;
		line.m_Points[3].r = 1.0f;
		line.m_Points[3].g = 1.0f;
		line.m_Points[3].b = 1.0f;
		line.m_Points[3].a = m_fTopAlpha;
		VEC_SET(line.m_Points[0].m_Unknown_0x0c, fAngle1*fRepeat, 1.0f, 0.0f);
		VEC_SET(line.m_Points[1].m_Unknown_0x0c, fAngle2*fRepeat, 1.0f, 0.0f);
		VEC_SET(line.m_Points[2].m_Unknown_0x0c, fAngle1*fRepeat, 0.05f, 0.0f);
		VEC_SET(line.m_Points[3].m_Unknown_0x0c, fAngle2*fRepeat, 0.05f, 0.0f);
		HDELINE hSide = g_pClientDE->AddLine(m_Lines.m_hObject, &line);
		g_pClientDE->SetLineSprite(hSide, m_Sprite);
	}
}
