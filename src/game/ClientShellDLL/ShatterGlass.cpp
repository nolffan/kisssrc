// ShatterGlass.cpp -- see ShatterGlass.h
//
// cshell.dll 0x2005ab20 to 0x2005c080.

#include <math.h>
#include <string.h>
#include "Particle.h"
#include "ShatterGlass.h"
#include "FormatName.h"
#include "MapErrors.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "PolyStrip.h"
#include "Random.h"
#include "VecMath.h"
#include "VectorNorm.h"

#define SHARD_TURNTIME		0.25f		// the time to become flat
#define SHARD_TIME			10.0f		// the time on the floor

// A part of the way between two rotations. The function belongs to another file.
void	InterpolateRotation(DRotation *pOut, DRotation *pRot1, DRotation *pRot2, float fFraction);	// 0x20082950

static ShatterGlassCreator	g_ShatterGlass;
static SfxRegister			g_RegisterShatterGlass(SFX_SHATTER, &g_ShatterGlass);

static float	s_fShardSize = 64.0f;								// 0x2010ddcc


GlassShard::GlassShard()
{
	m_hObject = 0;
	m_fStopTime = 0.0f;
	m_Unknown5c = 0;
	RandomDirection(&m_vAxis);
	m_fTurnSpeed = RandomOffset(4.0f, -6.0f);
	m_pMotion = 0;
	m_bStopped = false;
}


GlassShard::~GlassShard()
{
	if(m_pMotion)
	{
		delete m_pMotion;
		m_pMotion = 0;
	}
	DeleteObjectHandle(m_hObject);
}


bool GlassShard::Setup(ShardPoint *pPoint1, ShardPoint *pPoint2, ShardPoint *pPoint3, char *pSprite, DVector *pCenter, Rotation *pRot, float fFloor)
{
	DVector vPos, vVel, vPos1, vPos2, vPos3;

	m_FlatRot = *pRot;
	m_fFloor = fFloor;
	VEC_ADD(vPos, pPoint2->m_vPos, pPoint1->m_vPos);
	VEC_ADD(vPos, vPos, pPoint3->m_vPos);
	VEC_MULSCALAR(vPos, vPos, 1.0f/3.0f);

	VEC_SUB(vVel, vPos, *pCenter);
	float fDist = NormalizeVector(vVel);
	float fSpeed = RandomOffset(20.0f, -80.0f) / (float)log10(fDist + 100.0f);
	if(fSpeed < 20.0f)
		fSpeed = 20.0f;
	else if(fSpeed > 100.0f)
		fSpeed = 100.0f;
	fSpeed *= 5.0f;
	VEC_MULSCALAR(vVel, vVel, fSpeed);
	m_pMotion = new BounceMotion(&vPos, &vVel, fFloor, 4);

	VEC_SUB(vPos1, pPoint1->m_vPos, vPos);
	VEC_SUB(vPos2, pPoint2->m_vPos, vPos);
	VEC_SUB(vPos3, pPoint3->m_vPos, vPos);

	ObjectCreate create((DBYTE)OT_LINESYSTEM);
	*create.m_pFlags = FLAG_VISIBLE;
	VEC_COPY(*create.m_pPos, vPos);
	m_hObject = CreateObject(&create);
	if(!m_hObject)
		return false;

	g_pClientDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, 1.0f);
	StripQuad quad;
	quad.m_dwFlags = 0x0d;
	VEC_COPY(quad.m_Corners[0].m_vPos, vPos1);
	VEC_COPY(quad.m_Corners[1].m_vPos, vPos2);
	VEC_COPY(quad.m_Corners[3].m_vPos, vPos3);
	VEC_SET(quad.m_Corners[0].m_vUV, pPoint1->m_fU, pPoint1->m_fV, 0.0f);
	VEC_SET(quad.m_Corners[1].m_vUV, pPoint2->m_fU, pPoint2->m_fV, 0.0f);
	VEC_SET(quad.m_Corners[3].m_vUV, pPoint3->m_fU, pPoint3->m_fV, 0.0f);
	quad.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	quad.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	quad.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_hLine = g_pClientDE->AddLine(m_hObject, (DELine*)&quad);
	g_pClientDE->SetLineSprite(m_hLine, pSprite);
	return true;
}


void GlassShard::Update(float fTime)
{
	DVector vPos;

	if(!m_hObject || !m_pMotion)
		return;

	m_pMotion->Update(fTime);
	if(!m_bStopped && m_pMotion->IsDone() == true)
	{
		m_bStopped = true;
		g_pClientDE->GetObjectPos(m_hObject, &vPos);
		if(vPos.y < m_fFloor)
		{
			vPos.y = m_fFloor;
			g_pClientDE->SetObjectPos(m_hObject, &vPos);
		}
		g_pClientDE->GetObjectRotation(m_hObject, &m_StopRot);
		m_fStopTime = 0.0f;
	}

	if(m_bStopped == true)
	{
		m_fStopTime += fTime;
		if(m_fStopTime >= SHARD_TURNTIME)
			g_pClientDE->SetObjectRotation(m_hObject, &m_FlatRot);
		else
		{
			Rotation rot;
			InterpolateRotation(&rot, &m_StopRot, &m_FlatRot, m_fStopTime * (1.0f/SHARD_TURNTIME));
			g_pClientDE->SetObjectRotation(m_hObject, &rot);
		}

		float fAlpha = 1.0f - m_fStopTime * (1.0f/SHARD_TIME);
		if(fAlpha < 0.0f)
			fAlpha = 0.0f;
		else if(fAlpha > 1.0f)
			fAlpha = 1.0f;
		StripQuad quad;
		quad.m_dwFlags = 0;
		g_pClientDE->GetLineInfo(m_hLine, (DELine*)&quad);
		quad.m_Corners[0].m_Color.m_Color[3] = fAlpha;
		quad.m_Corners[1].m_Color.m_Color[3] = fAlpha;
		quad.m_Corners[3].m_Color.m_Color[3] = fAlpha;
		g_pClientDE->SetLineInfo(m_hLine, (DELine*)&quad);
	}
	else
	{
		Rotation rot;
		g_pClientDE->GetObjectRotation(m_hObject, &rot);
		rot.RotateAroundAxis(&m_vAxis, fTime * m_fTurnSpeed);
		g_pClientDE->SetObjectRotation(m_hObject, &rot);
		m_pMotion->GetPos(&vPos, &rot);
		g_pClientDE->SetObjectPos(m_hObject, &vPos);
	}
}


bool GlassShard::IsDone()
{
	if(!m_hObject || !m_pMotion)
		return true;
	if(!m_bStopped)
		return false;
	return IsTimeUp() == true;
}


void ShatterGlassCreator::AddShard(GlassShard *pShard)
{
	if(m_pShards[m_nNext])
	{
		delete m_pShards[m_nNext];
		m_pShards[m_nNext] = 0;
	}
	m_pShards[m_nNext] = pShard;
	m_nNext++;
	if(m_nNext >= MAX_SHARDS)
		m_nNext = 0;
}


void ShatterGlassCreator::AddShard(ShardPoint *pPoint1, ShardPoint *pPoint2, ShardPoint *pPoint3, char *pSprite, DVector *pCenter, Rotation *pRot, float fFloor)
{
	GlassShard *pShard = new GlassShard;
	if(pShard->Setup(pPoint1, pPoint2, pPoint3, pSprite, pCenter, pRot, fFloor))
	{
		if(pShard->m_bStopped == true)
		{
			DVector vPos;
			g_pClientDE->GetObjectPos(pShard->m_hObject, &vPos);
			if(vPos.y < pShard->m_fFloor)
			{
				vPos.y = pShard->m_fFloor;
				g_pClientDE->SetObjectPos(pShard->m_hObject, &vPos);
				delete pShard;
				return;
			}
		}
		AddShard(pShard);
		return;
	}
	delete pShard;
}


inline void ShardPoint::SetBetween(ShardPoint *pPoint1, ShardPoint *pPoint2, float fFraction)
{
	m_fU = (pPoint2->m_fU - pPoint1->m_fU) * fFraction + pPoint1->m_fU;
	m_fV = (pPoint2->m_fV - pPoint1->m_fV) * fFraction + pPoint1->m_fV;
	((MixVector*)&m_vPos)->SetBetween(&pPoint1->m_vPos, &pPoint2->m_vPos, fFraction);
}


void MixVector::SetBetween(DVector *pVec1, DVector *pVec2, float fFraction)
{
	x = (pVec2->x - pVec1->x) * fFraction + pVec1->x;
	y = (pVec2->y - pVec1->y) * fFraction + pVec1->y;
	z = (pVec2->z - pVec1->z) * fFraction + pVec1->z;
}


// Each time it divides the longest side.
void ShatterGlassCreator::Divide(ShardPoint *pPoint1, float fLength1, ShardPoint *pPoint2, float fLength2, ShardPoint *pPoint3, float fLength3,
	char *pSprite, DVector *pCenter, Rotation *pRot, float fFloor)
{
	ShardPoint point;
	DVector vSide;
	float fFraction, fNew;

	if(fLength1 < s_fShardSize && fLength2 < s_fShardSize && fLength3 < s_fShardSize)
	{
		AddShard(pPoint1, pPoint2, pPoint3, pSprite, pCenter, pRot, fFloor);
		return;
	}

	if(fLength1 >= fLength2 && fLength1 >= fLength3)
	{
		fFraction = RandomOffset(0.4f, -0.5f);
		point.SetBetween(pPoint1, pPoint2, fFraction);
		VEC_SUB(vSide, pPoint3->m_vPos, point.m_vPos);
		fNew = VectorLength(vSide);
		Divide(pPoint1, fFraction * fLength1, &point, fNew, pPoint3, fLength3, pSprite, pCenter, pRot, fFloor);
		Divide(pPoint3, fNew, &point, fLength1 - fFraction * fLength1, pPoint2, fLength2, pSprite, pCenter, pRot, fFloor);
	}
	else if(fLength2 >= fLength3)
	{
		fFraction = RandomOffset(0.4f, -0.5f);
		point.SetBetween(pPoint2, pPoint3, fFraction);
		VEC_SUB(vSide, pPoint1->m_vPos, point.m_vPos);
		fNew = VectorLength(vSide);
		Divide(pPoint1, fLength1, pPoint2, fFraction * fLength2, &point, fNew, pSprite, pCenter, pRot, fFloor);
		Divide(pPoint1, fNew, &point, fLength2 - fFraction * fLength2, pPoint3, fLength3, pSprite, pCenter, pRot, fFloor);
	}
	else
	{
		fFraction = RandomOffset(0.4f, -0.3f);
		point.SetBetween(pPoint3, pPoint1, fFraction);
		VEC_SUB(vSide, pPoint2->m_vPos, point.m_vPos);
		fNew = VectorLength(vSide);
		Divide(pPoint1, fLength1, pPoint2, fNew, &point, fLength3 - fFraction * fLength3, pSprite, pCenter, pRot, fFloor);
		Divide(&point, fNew, pPoint2, fLength2, pPoint3, fFraction * fLength3, pSprite, pCenter, pRot, fFloor);
	}
}


bool IsInvisibleTexture(char *pName)
{
	FixedString<0x100> name;
	name.Set(pName);
	name.ToLower();
	return strstr(name, "invisible.dtx") ? true : false;
}


void ShatterGlassCreator::AddTriangle(PolyVertexInfo *pVertex1, PolyVertexInfo *pVertex2, PolyVertexInfo *pVertex3, DVector *pCenter, float fFloor)
{
	ShardPoint point1, point2, point3;
	DVector vSide, vForward;

	point1.m_vPos.Set(pVertex1->m_Pos);
	point1.m_fU = pVertex1->m_U;
	point1.m_fV = pVertex1->m_V;
	point2.m_vPos.Set(pVertex2->m_Pos);
	point2.m_fU = pVertex2->m_U;
	point2.m_fV = pVertex2->m_V;
	point3.m_vPos.Set(pVertex3->m_Pos);
	point3.m_fU = pVertex3->m_U;
	point3.m_fV = pVertex3->m_V;

	VEC_SUB(vSide, point2.m_vPos, point1.m_vPos);
	float fLength1 = VectorLength(vSide);
	VEC_SUB(vSide, point3.m_vPos, point2.m_vPos);
	float fLength2 = VectorLength(vSide);
	VEC_SUB(vSide, point1.m_vPos, point3.m_vPos);
	float fLength3 = VectorLength(vSide);

	// The '&' tells the engine that the sprite is a texture.
	FormatName sprite("&%s", pVertex1->m_pTextureName);
	VEC_SUB(vForward, pVertex1->m_Pos, pVertex2->m_Pos);
	Normalize(&vForward);
	Rotation rot;
	rot.Align(&vForward, &pVertex1->m_Normal);
	rot.m_Spin *= -1.0f;
	Divide(&point1, fLength1, &point2, fLength2, &point3, fLength3, sprite.m_Text, pCenter, &rot, fFloor);
}


void ShatterGlassCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vUnknown1, vUnknown2, vCenter;
	int nPolies, nVerts;
	PolyVertexInfo first, vertex1, vertex2;

	g_pClientDE->ReadFromMessageVector(hMessage, &vUnknown1);
	g_pClientDE->ReadFromMessageVector(hMessage, &vUnknown2);
	float fFloor = g_pClientDE->ReadFromMessageFloat(hMessage) + 2.0f;
	s_fShardSize = g_pClientDE->ReadFromMessageFloat(hMessage);
	g_pClientDE->ReadFromMessageVector(hMessage, &vCenter);
	if(!object.m_hObject)
	{
		AddMapError("Tried to break a window that is not in the PVS!");
		return;
	}
	if(!g_pClientDE->GetWorldModelNumPolies(object.m_hObject, (DDWORD*)&nPolies))
		return;

	for(int i=0; i < nPolies; i++)
	{
		if(!g_pClientDE->GetWorldModelNumVerts(object.m_hObject, i, (DDWORD*)&nVerts))
			continue;
		if(nVerts < 3)
			continue;
		if(!g_pClientDE->GetWorldModelVertex(object.m_hObject, i, 0, &first))
			continue;
		if(IsInvisibleTexture(first.m_pTextureName) == true)
			continue;

		// The two buffers change places for each triangle.
		int j = 2;
		while(j < nVerts)
		{
			if(!g_pClientDE->GetWorldModelVertex(object.m_hObject, i, j-1, &vertex1))
				break;
			if(!g_pClientDE->GetWorldModelVertex(object.m_hObject, i, j, &vertex2))
				break;
			AddTriangle(&first, &vertex1, &vertex2, &vCenter, fFloor);
			j++;
			if(j >= nVerts)
				break;
			if(!g_pClientDE->GetWorldModelVertex(object.m_hObject, i, j, &vertex1))
				break;
			AddTriangle(&first, &vertex2, &vertex1, &vCenter, fFloor);
			j++;
		}
	}
}


void ShatterGlassCreator::Update(float fTime)
{
	for(int i=0; i < MAX_SHARDS; i++)
	{
		if(m_pShards[i])
		{
			m_pShards[i]->Update(fTime);
			if(m_pShards[i]->IsDone() == true)
			{
				delete m_pShards[i];
				m_pShards[i] = 0;
			}
		}
	}
}


void ShatterGlassCreator::Clear()
{
	for(int i=0; i < MAX_SHARDS; i++)
	{
		if(m_pShards[i])
		{
			delete m_pShards[i];
			m_pShards[i] = 0;
		}
	}
}
