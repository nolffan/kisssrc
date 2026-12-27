// FlowingWater.cpp -- see FlowingWater.h
//
// cshell.dll 0x20052fa0 to 0x20055ad0.

#include <math.h>
#include "Rotation.h"
#include "FlowingWater.h"
#include "EffectObject.h"
#include "ObjectCreate.h"
#include "PolyStrip.h"
#include "Print.h"

#define WATER_DEFAULTSPRITE		"sprites\\beams\\water1.spr"

static FlowingWaterCreator	g_FlowingWater;
static SfxRegister			g_RegisterFlowingWater(SFX_WATERMESH, &g_FlowingWater);

static LinkList<WaterSprite>	s_Sprites;							// 0x2019e510


static inline WaterSprite* FindWaterSprite(char *pName)
{
	if(s_Sprites.m_pFirst)
	{
		for(LinkNode<WaterSprite> *pNode = s_Sprites.m_pFirst; pNode; pNode = pNode->m_pNext)
		{
			if(IsSameWaterName(pName, pNode->m_pItem) == true)
				return pNode->m_pItem;
		}
	}
	return 0;
}


char* GetWaterSprite(char *pName)
{
	WaterSprite *pSprite = FindWaterSprite(pName);
	if(pSprite)
		return pSprite->m_Sprite;
	AddWaterSprite(pName, WATER_DEFAULTSPRITE);
	return WATER_DEFAULTSPRITE;
}


void SetWaterSprite(char *pName, char *pSpriteName)
{
	WaterSprite *pSprite = FindWaterSprite(pName);
	if(pSprite)
		pSprite->m_Sprite.Set(pSpriteName);
	else
		AddWaterSprite(pName, pSpriteName);
}


void DeleteWaterSprites()
{
	while(s_Sprites.m_pFirst)
	{
		LinkNode<WaterSprite> *pNext = s_Sprites.m_pFirst->m_pNext;
		if(s_Sprites.m_pFirst->m_pItem)
		{
			delete s_Sprites.m_pFirst->m_pItem;
			s_Sprites.m_pFirst->m_pItem = 0;
		}
		delete s_Sprites.m_pFirst;
		s_Sprites.m_pFirst = pNext;
	}
	s_Sprites.m_nItems = 0;
}


bool IsSameWaterName(char *pName, WaterSprite *pSprite)
{
	if(!pName || !pSprite)
		return false;
	return stricmp(pName, pSprite->m_Name) == 0;
}


void AddWaterSprite(char *pName, char *pSpriteName)
{
	WaterSprite *pSprite = new WaterSprite;
	pSprite->m_Name.Set(pName);
	pSprite->m_Sprite.Set(pSpriteName);
	s_Sprites.Add(pSprite);
}


WaterPlace::WaterPlace()
{
	m_fSize = 0.0f;
}


WaterPoint::WaterPoint(char *pName, DVector *pPos, float *pSizes)
{
	m_Name.Set(pName);
	m_fX = pPos->x;
	m_fZ = pPos->z;
	m_fSizes[0] = pSizes[0];
	m_fSizes[1] = pSizes[1];
	m_fSizes[2] = pSizes[2];
	m_fSizes[3] = pSizes[3];
	m_pTarget = 0;
	m_fAngle = 0.0f;
	m_fSin = 0.0f;
	m_fCos = 1.0f;
	m_fSpeed = 0.0f;
	m_fHeight = 0.0f;
}


void WaterPoint::AddKey(int nKey, DVector *pPos, Rotation *pRot, float fSpeed)
{
	DVector vForward;

	if(FindKey(nKey))
	{
		ConsolePrintf("Duplicate flowing water gridpoint found.  Name \"%s\" (%d) at pos {%d, ,%d}", (char*)m_Name, nKey, (int)pPos->x, (int)pPos->z);
		return;
	}

	WaterKey *pKey = new WaterKey;
	pKey->m_nKey = nKey;
	pKey->m_fHeight = pPos->y;
	pKey->m_fSpeed = fSpeed;
	pRot->GetForward(&vForward);
	float fMagSqr = vForward.x*vForward.x + vForward.z*vForward.z;
	if(fMagSqr < 0.0001f)
	{
		VEC_SET(vForward, 0.0f, 0.0f, 1.0f);
	}
	else
	{
		float fScale = 1.0f / (float)sqrt(fMagSqr);
		vForward.y = 0.0f;
		vForward.x *= fScale;
		vForward.z *= fScale;
	}
	pKey->m_fAngle = (float)atan2(vForward.x, vForward.z);
	m_Keys.Insert(pKey, CompareWaterKeys);
	SetKey(0);
}


static inline bool IsSameName(char *pName1, char *pName2)
{
	return strncmp(pName1, pName2, WATERNAME_LEN) == 0;
}


bool IsWaterPointAt(WaterPlace *pPlace, WaterPoint *pPoint)
{
	if(!pPlace || !pPoint)
		return false;
	if(pPlace->m_fSize != 0.0f && pPlace->m_fSize != pPoint->m_fSizes[0] && pPlace->m_fSize != pPoint->m_fSizes[1]
		&& pPlace->m_fSize != pPoint->m_fSizes[2] && pPlace->m_fSize != pPoint->m_fSizes[3])
		return false;
	return pPlace->m_vPos.x == pPoint->m_fX && pPlace->m_vPos.z == pPoint->m_fZ && IsSameName(pPoint->m_Name, pPlace->m_Name);
}


WaterKey* WaterPoint::FindKey(int nKey)
{
	for(LinkNode<WaterKey> *pNode = m_Keys.m_pFirst; pNode; pNode = pNode->m_pNext)
	{
		int nResult = CompareWaterKey(nKey, pNode->m_pItem);
		if(nResult == 0)
			return pNode->m_pItem;
		if(nResult < 0)
			return 0;
	}
	return 0;
}


void WaterPoint::SetKey(int nKey)
{
	WaterKey *pKey = GetKey(nKey);
	if(pKey)
	{
		m_fAngle = pKey->m_fAngle;
		m_fSpeed = pKey->m_fSpeed;
		m_fHeight = pKey->m_fHeight;
		m_pTarget = 0;
		m_fSin = (float)sin(m_fAngle);
		m_fCos = (float)cos(m_fAngle);
	}
}


void WaterPoint::MoveToKey(int nKey)
{
	m_pTarget = GetKey(nKey);
}


static inline float MixFloat(float f1, float f2, float fFraction)
{
	return (f2 - f1) * fFraction + f1;
}


void WaterPoint::Update(float fFraction)
{
	if(m_pTarget)
	{
		m_fAngle = MixFloat(m_fAngle, m_pTarget->m_fAngle, fFraction);
		m_fHeight = MixFloat(m_fHeight, m_pTarget->m_fHeight, fFraction);
		m_fSpeed = MixFloat(m_fSpeed, m_pTarget->m_fSpeed, fFraction);
		m_fSin = (float)sin(m_fAngle);
		m_fCos = (float)cos(m_fAngle);
	}
}


WaterKey* WaterPoint::GetKey(int nKey)
{
	LinkNode<WaterKey> *pNode = m_Keys.m_pFirst;
	if(!pNode)
		return 0;

	WaterKey *pKey = pNode->m_pItem;
	for(pNode = pNode->m_pNext; pNode; pNode = pNode->m_pNext)
	{
		WaterKey *pNext = pNode->m_pItem;
		if(pNext->m_nKey == nKey)
			return pNext;
		if(pNext->m_nKey > nKey)
			return pKey;
		pKey = pNext;
	}
	return pKey;
}


int CompareWaterKeys(WaterKey *pKey1, WaterKey *pKey2)
{
	if(pKey1->m_nKey < pKey2->m_nKey)
		return -1;
	return pKey1->m_nKey != pKey2->m_nKey;
}


int CompareWaterKey(int nKey, WaterKey *pKey)
{
	if(nKey < pKey->m_nKey)
		return -1;
	return nKey != pKey->m_nKey;
}


WaterSquare::WaterSquare(WaterPoint *pPoint0, WaterPoint *pPoint1, WaterPoint *pPoint2, WaterPoint *pPoint3, float fSize, char *pSprite)
{
	int i;
	DVector vPos0, vPos2, vCenter, vUV;

	m_hObject = 0;
	m_pPoints[0] = pPoint0;
	m_pPoints[1] = pPoint1;
	m_pPoints[2] = pPoint2;
	m_pPoints[3] = pPoint3;
	m_fSize = fSize;
	m_fAngle = 0.0f;
	m_fX = 0.0f;
	m_fZ = 0.0f;
	m_hObject = 0;
	for(i=0; i < NUM_WATERLINES; i++)
		m_hLines[i] = 0;

	VEC_SET(vPos0, pPoint0->m_fX, pPoint0->m_fHeight, pPoint0->m_fZ);
	VEC_SET(vPos2, pPoint2->m_fX, pPoint2->m_fHeight, pPoint2->m_fZ);
	VEC_ADD(vCenter, vPos2, vPos0);
	VEC_MULSCALAR(vCenter, vCenter, 0.5f);

	ObjectCreate create((DBYTE)OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE;
	VEC_COPY(*create.m_pPos, vCenter);
	m_hObject = CreateObject(&create);
	if(!m_hObject)
		return;

	StripQuad quad;
	quad.m_dwFlags = 1;
	VEC_INIT(vUV);
	for(i=0; i < 4; i++)
	{
		VEC_COPY(quad.m_Corners[i].m_vPos, vCenter);
		VEC_COPY(quad.m_Corners[i].m_vUV, vUV);
		quad.m_Corners[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	}
	m_hLines[0] = g_pClientDE->AddLine(m_hObject, (DELine*)&quad);
	g_pClientDE->SetLineSprite(m_hLines[0], pSprite);

	quad.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	quad.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, 0.1f);
	quad.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	quad.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, 0.1f);
	m_hLines[1] = g_pClientDE->AddLine(m_hObject, (DELine*)&quad);
	g_pClientDE->SetLineSprite(m_hLines[1], pSprite);
	m_hLines[2] = g_pClientDE->AddLine(m_hObject, (DELine*)&quad);
	g_pClientDE->SetLineSprite(m_hLines[2], pSprite);
	m_hLines[3] = g_pClientDE->AddLine(m_hObject, (DELine*)&quad);
	g_pClientDE->SetLineSprite(m_hLines[3], pSprite);
	m_hLines[4] = g_pClientDE->AddLine(m_hObject, (DELine*)&quad);
	g_pClientDE->SetLineSprite(m_hLines[4], pSprite);
}


WaterSquare::~WaterSquare()
{
	DeleteObjectHandle(m_hObject);
}


void WaterSquare::SetSprite(char *pSprite)
{
	if(m_hObject && m_hLines[0] && m_hLines[1] && m_hLines[2] && m_hLines[3] && m_hLines[4])
	{
		g_pClientDE->SetLineSprite(m_hLines[0], pSprite);
		g_pClientDE->SetLineSprite(m_hLines[1], pSprite);
		g_pClientDE->SetLineSprite(m_hLines[3], pSprite);
		g_pClientDE->SetLineSprite(m_hLines[2], pSprite);
		g_pClientDE->SetLineSprite(m_hLines[4], pSprite);
	}
}


#define WATER_TEXTURESIZE	128.0f

// The place of the texture for a point.
#define SET_WATER_UV(vUV, vPos) \
{ \
	fDX = vPos.x - m_fX; \
	fDZ = vPos.z - m_fZ; \
	vUV.x = (fDZ*fSin + fDX*fCos) * (1.0f/WATER_TEXTURESIZE); \
	vUV.y = (fDZ*fCos - fDX*fSin) * (1.0f/WATER_TEXTURESIZE); \
	vUV.z = 0.0f; \
}

#define SET_WATER_CORNER(nCorner, vPos, vUV) \
{ \
	quad.m_Corners[nCorner].m_vPos = vPos; \
	quad.m_Corners[nCorner].m_vUV = vUV; \
}

// Two points between the center and a corner: the texture is solid to the
// first, and goes away to the second.
#define SET_WATER_POINTS(vInner, vOuter, vPos) \
{ \
	VEC_SUB(vDiff, vPos, vCenter); \
	VEC_MULSCALAR(vInner, vDiff, 0.666f); \
	VEC_ADD(vInner, vInner, vCenter); \
	VEC_MULSCALAR(vOuter, vDiff, 1.333f); \
	VEC_ADD(vOuter, vOuter, vCenter); \
}

void WaterSquare::Update(float fTime)
{
	DVector vPos0, vPos1, vPos2, vPos3, vCenter, vDiff;
	DVector vInner0, vInner1, vInner2, vInner3;
	DVector vOuter0, vOuter1, vOuter2, vOuter3;
	DVector vInnerUV0, vInnerUV1, vInnerUV2, vInnerUV3;
	DVector vOuterUV0, vOuterUV1, vOuterUV2, vOuterUV3;
	float fDX, fDZ, fSin, fCos;

	WaterPoint *p0 = m_pPoints[0];
	WaterPoint *p1 = m_pPoints[1];
	WaterPoint *p2 = m_pPoints[2];
	WaterPoint *p3 = m_pPoints[3];
	VEC_SET(vPos0, p0->m_fX, p0->m_fHeight, p0->m_fZ);
	VEC_SET(vPos1, p1->m_fX, p1->m_fHeight, p1->m_fZ);
	VEC_SET(vPos2, p2->m_fX, p2->m_fHeight, p2->m_fZ);
	VEC_SET(vPos3, p3->m_fX, p3->m_fHeight, p3->m_fZ);
	vCenter.x = (vPos1.x + vPos0.x) * 0.5f;
	vCenter.z = (vPos3.z + vPos0.z) * 0.5f;
	vCenter.y = (vPos2.y + vPos3.y + vPos1.y + vPos0.y) * 0.25f;
	SET_WATER_POINTS(vInner0, vOuter0, vPos0);
	SET_WATER_POINTS(vInner1, vOuter1, vPos1);
	SET_WATER_POINTS(vInner2, vOuter2, vPos2);
	SET_WATER_POINTS(vInner3, vOuter3, vPos3);

	// The texture goes with the water, and turns if the sides do not have the same speed.
	m_fX += (p0->m_fSin*p0->m_fSpeed + p1->m_fSpeed*p1->m_fSin + p2->m_fSpeed*p2->m_fSin + p3->m_fSpeed*p3->m_fSin) * fTime;
	m_fZ += (p0->m_fSpeed*p0->m_fCos + p1->m_fSpeed*p1->m_fCos + p2->m_fSpeed*p2->m_fCos + p3->m_fSpeed*p3->m_fCos) * fTime;
	float fTurn = (((p0->m_fSin - p0->m_fCos) * p0->m_fSpeed
		+ (p1->m_fCos + p1->m_fSin) * p1->m_fSpeed
		+ (p2->m_fCos - p2->m_fSin) * p2->m_fSpeed
		+ (-p3->m_fSin - p3->m_fCos) * p3->m_fSpeed) / (m_fSize * -1.41421f)) * fTime;
	m_fAngle += fTurn;
	float fX = m_fX - vCenter.x;
	float fZ = m_fZ - vCenter.z;
	fCos = (float)cos(fTurn);
	fSin = (float)sin(fTurn);
	m_fX = fSin * -fZ + fCos * fX + vCenter.x;
	m_fZ = fX * fSin + fZ * fCos + vCenter.z;

	fCos = (float)cos(m_fAngle);
	fSin = (float)sin(m_fAngle);
	SET_WATER_UV(vOuterUV1, vOuter1);
	SET_WATER_UV(vOuterUV0, vOuter0);
	SET_WATER_UV(vInnerUV1, vInner1);
	SET_WATER_UV(vInnerUV0, vInner0);
	SET_WATER_UV(vInnerUV2, vInner2);
	SET_WATER_UV(vInnerUV3, vInner3);
	SET_WATER_UV(vOuterUV2, vOuter2);
	SET_WATER_UV(vOuterUV3, vOuter3);

	StripQuad quad;
	quad.m_dwFlags = 0;
	g_pClientDE->GetLineInfo(m_hLines[0], (DELine*)&quad);
	SET_WATER_CORNER(0, vInner2, vInnerUV2);
	SET_WATER_CORNER(1, vInner3, vInnerUV3);
	SET_WATER_CORNER(2, vInner1, vInnerUV1);
	SET_WATER_CORNER(3, vInner0, vInnerUV0);
	g_pClientDE->SetLineInfo(m_hLines[0], (DELine*)&quad);

	g_pClientDE->GetLineInfo(m_hLines[1], (DELine*)&quad);
	SET_WATER_CORNER(0, vInner0, vInnerUV0);
	SET_WATER_CORNER(1, vOuter0, vOuterUV0);
	SET_WATER_CORNER(2, vInner1, vInnerUV1);
	SET_WATER_CORNER(3, vOuter1, vOuterUV1);
	g_pClientDE->SetLineInfo(m_hLines[1], (DELine*)&quad);

	g_pClientDE->GetLineInfo(m_hLines[2], (DELine*)&quad);
	SET_WATER_CORNER(0, vInner1, vInnerUV1);
	SET_WATER_CORNER(1, vOuter1, vOuterUV1);
	SET_WATER_CORNER(2, vInner2, vInnerUV2);
	SET_WATER_CORNER(3, vOuter2, vOuterUV2);
	g_pClientDE->SetLineInfo(m_hLines[2], (DELine*)&quad);

	g_pClientDE->GetLineInfo(m_hLines[3], (DELine*)&quad);
	SET_WATER_CORNER(0, vInner2, vInnerUV2);
	SET_WATER_CORNER(1, vOuter2, vOuterUV2);
	SET_WATER_CORNER(2, vInner3, vInnerUV3);
	SET_WATER_CORNER(3, vOuter3, vOuterUV3);
	g_pClientDE->SetLineInfo(m_hLines[3], (DELine*)&quad);

	g_pClientDE->GetLineInfo(m_hLines[4], (DELine*)&quad);
	SET_WATER_CORNER(0, vInner3, vInnerUV3);
	SET_WATER_CORNER(1, vOuter3, vOuterUV3);
	SET_WATER_CORNER(2, vInner0, vInnerUV0);
	SET_WATER_CORNER(3, vOuter0, vOuterUV0);
	g_pClientDE->SetLineInfo(m_hLines[4], (DELine*)&quad);
}


void WaterSquare::Show()
{
	g_pClientDE->SetObjectFlags(m_hObject, FLAG_VISIBLE);
}


void WaterSquare::Hide()
{
	g_pClientDE->SetObjectFlags(m_hObject, 0);
}


WaterSurface::WaterSurface(char *pName)
{
	m_Name.Set(pName);
	m_Unknown20 = true;
	m_bMoving = false;
	m_fTimeLeft = 0.0f;
}


WaterSurface::~WaterSurface()
{
}


#define FIND_WATER_POINT(pPoint, fDX, fDZ) \
	place.m_vPos.x = pPos->x fDX; \
	place.m_vPos.y = pPos->y; \
	place.m_vPos.z = pPos->z fDZ; \
	pPoint = FindPoint(&place);

// Each square has four corners. Thus the new point can complete four squares.
void WaterSurface::AddPoint(DVector *pPos, Rotation *pRot, float fSpeed, int nKey, float *pSizes, char *pSprite)
{
	WaterPoint *pPoint = FindPoint(m_Name, pPos->x, pPos->z);
	if(pPoint)
	{
		pPoint->AddKey(nKey, pPos, pRot, fSpeed);
		return;
	}

	pPoint = new WaterPoint(m_Name, pPos, pSizes);
	m_Points.Add(pPoint);
	pPoint->AddKey(nKey, pPos, pRot, fSpeed);

	for(int i=0; i < NUM_GRIDSIZES; i++)
	{
		if(pSizes[i] == 0.0f)
			continue;

		WaterPoint *pPoint1, *pPoint2, *pPoint3, *pPoint4, *pPoint5, *pPoint6, *pPoint7, *pPoint8;
		WaterPlace place;
		place.m_fSize = pSizes[i];
		place.m_Name = m_Name;
		FIND_WATER_POINT(pPoint1, + pSizes[i], + pSizes[i]);
		FIND_WATER_POINT(pPoint2, , + pSizes[i]);
		FIND_WATER_POINT(pPoint3, - pSizes[i], + pSizes[i]);
		FIND_WATER_POINT(pPoint4, - pSizes[i], );
		FIND_WATER_POINT(pPoint5, - pSizes[i], - pSizes[i]);
		FIND_WATER_POINT(pPoint6, , - pSizes[i]);
		FIND_WATER_POINT(pPoint7, + pSizes[i], - pSizes[i]);
		FIND_WATER_POINT(pPoint8, + pSizes[i], );

		if(pPoint2 && pPoint1 && pPoint8)
			m_Squares.Add(new WaterSquare(pPoint1, pPoint2, pPoint, pPoint8, pSizes[i], pSprite));
		if(pPoint2 && pPoint3 && pPoint4)
			m_Squares.Add(new WaterSquare(pPoint2, pPoint3, pPoint4, pPoint, pSizes[i], pSprite));
		if(pPoint4 && pPoint5 && pPoint6)
			m_Squares.Add(new WaterSquare(pPoint, pPoint4, pPoint5, pPoint6, pSizes[i], pSprite));
		if(pPoint6 && pPoint7 && pPoint8)
			m_Squares.Add(new WaterSquare(pPoint8, pPoint, pPoint6, pPoint7, pSizes[i], pSprite));
	}
}


void WaterSurface::Update(float fTime)
{
	if(m_bMoving == true)
	{
		float fFraction = fTime / m_fTimeLeft;
		if(fFraction > 1.0f)
			fFraction = 1.0f;
		for(LinkNode<WaterPoint> *pNode = m_Points.m_pFirst; pNode; pNode = pNode->m_pNext)
			pNode->m_pItem->Update(fFraction);
	}
	for(LinkNode<WaterSquare> *pNode = m_Squares.m_pFirst; pNode; pNode = pNode->m_pNext)
		pNode->m_pItem->Update(fTime);
	if(m_bMoving == true)
	{
		m_fTimeLeft -= fTime;
		if(m_fTimeLeft <= 0.0f)
			m_bMoving = false;
	}
}


int CompareWaterName(char *pName, WaterSurface *pSurface)
{
	return stricmp(pName, pSurface->m_Name);
}


int CompareWaterSurfaces(WaterSurface *pSurface1, WaterSurface *pSurface2)
{
	return stricmp(pSurface1->m_Name, pSurface2->m_Name);
}


WaterPoint* WaterSurface::FindPoint(char *pName, float fX, float fZ)
{
	WaterPlace place;
	place.m_Name.Set(pName);
	VEC_SET(place.m_vPos, fX, 0.0f, fZ);
	return FindPoint(&place);
}


void WaterSurface::Show()
{
	for(LinkNode<WaterSquare> *pNode = m_Squares.m_pFirst; pNode; pNode = pNode->m_pNext)
		pNode->m_pItem->Show();
}


void WaterSurface::Hide()
{
	for(LinkNode<WaterSquare> *pNode = m_Squares.m_pFirst; pNode; pNode = pNode->m_pNext)
		pNode->m_pItem->Hide();
}


void WaterSurface::MoveToKey(int nKey, float fTime)
{
	for(LinkNode<WaterPoint> *pNode = m_Points.m_pFirst; pNode; pNode = pNode->m_pNext)
		pNode->m_pItem->MoveToKey(nKey);
	m_bMoving = true;
	m_fTimeLeft = fTime;
}


void WaterSurface::SetSprite(char *pSprite)
{
	for(LinkNode<WaterSquare> *pNode = m_Squares.m_pFirst; pNode; pNode = pNode->m_pNext)
		pNode->m_pItem->SetSprite(pSprite);
}


void FlowingWaterCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPos;
	FixedString<WATERNAME_LEN> name;
	float fSizes[NUM_GRIDSIZES];

	g_pClientDE->ReadFromMessageVector(hMessage, &vPos);
	Rotation rot;
	g_pClientDE->ReadFromMessageRotation(hMessage, &rot);
	float fSpeed = g_pClientDE->ReadFromMessageFloat(hMessage);
	name.Set(g_pClientDE->ReadFromMessageString(hMessage));
	int nKey = g_pClientDE->ReadFromMessageDWord(hMessage);
	fSizes[0] = (float)(D_WORD)g_pClientDE->ReadFromMessageWord(hMessage);
	fSizes[1] = (float)(D_WORD)g_pClientDE->ReadFromMessageWord(hMessage);
	fSizes[2] = (float)(D_WORD)g_pClientDE->ReadFromMessageWord(hMessage);
	fSizes[3] = (float)(D_WORD)g_pClientDE->ReadFromMessageWord(hMessage);

	WaterSurface *pSurface = Find(name);
	if(!pSurface)
	{
		pSurface = new WaterSurface(name);
		m_Surfaces.Insert(pSurface, CompareWaterSurfaces);
	}
	pSurface->AddPoint(&vPos, &rot, fSpeed, nKey, fSizes, GetWaterSprite(name));
}


void FlowingWaterCreator::SetSprite(char *pName, char *pSprite)
{
	if(m_Surfaces.m_pFirst)
	{
		WaterSurface *pSurface = Find(pName);
		if(pSurface)
			pSurface->SetSprite(pSprite);
	}
	SetWaterSprite(pName, pSprite);
}


void FlowingWaterCreator::OnMessage(DBYTE nId, HMESSAGEREAD hMessage)
{
	DBYTE nCommand = g_pClientDE->ReadFromMessageByte(hMessage);
	FixedString<WATERNAME_LEN> name;
	name.Set(g_pClientDE->ReadFromMessageString(hMessage));
	WaterSurface *pSurface = Find(name);
	if(!pSurface)
	{
		ConsolePrintf("Received update command for non-existant water surface \"%s\"", (char*)name);
		return;
	}

	switch(nCommand)
	{
		case WATERMESH_SHOW:
			pSurface->Show();
			break;
		case WATERMESH_HIDE:
			pSurface->Hide();
			break;
		case WATERMESH_KEYFRAME:
		{
			int nKey = g_pClientDE->ReadFromMessageDWord(hMessage);
			float fTime = g_pClientDE->ReadFromMessageFloat(hMessage);
			pSurface->MoveToKey(nKey, fTime);
			break;
		}
		case WATERMESH_TEXT:
		{
			FixedString<0x100> sprite;
			sprite.Set(g_pClientDE->ReadFromMessageString(hMessage));
			SetSprite(name, sprite);
			break;
		}
	}
}


void FlowingWaterCreator::Update(float fTime)
{
	for(LinkNode<WaterSurface> *pNode = m_Surfaces.m_pFirst; pNode; pNode = pNode->m_pNext)
		pNode->m_pItem->Update(fTime);
}
