// LineMesh.cpp -- see LineMesh.h
//
// cshell.dll 0x20061650 to 0x200620e0.

#include "LineMesh.h"
#include "ObjectCreate.h"
#include "PolyStrip.h"

static LineMeshCreator	g_LineMeshes;
static SfxRegister		g_RegisterLineMeshes(SFX_LINEMESH, &g_LineMeshes);


LineMeshCreator::~LineMeshCreator()
{
	DeletePool();
}


void LineMeshCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DVector vPoints[MAX_LINEPOINTS];
	int i;

	DBYTE nFlags = g_pClientDE->ReadFromMessageByte(hMessage);
	if(nFlags & LINEMESH_REMOVE)
	{
		OnObjectRemove(object);
		return;
	}
	DBYTE nSprite = g_pClientDE->ReadFromMessageByte(hMessage);
	int nPoints = g_pClientDE->ReadFromMessageByte(hMessage);
	if(nFlags & LINEMESH_COMPRESSED)
	{
		for(i=0; i < nPoints; i++)
			g_pClientDE->ReadFromMessageCompPosition(hMessage, &vPoints[i]);
	}
	else
	{
		for(i=0; i < nPoints; i++)
			g_pClientDE->ReadFromMessageVector(hMessage, &vPoints[i]);
	}
	AddMesh(object.m_hObject, vPoints, nPoints, nSprite, nFlags);
}


void LineMeshCreator::AddMesh(HLOCALOBJ hObject, DVector *pPoints, int nPoints, DBYTE nSprite, DBYTE nFlags)
{
	LineMesh *pMesh = m_pPool->Alloc();
	if(pMesh)
		pMesh->Setup(hObject, pPoints, nPoints, nSprite, nFlags);
}


void LineMeshCreator::OnObjectRemove(ObjectRef &object)
{
	for(LineMesh *pMesh = m_pPool->m_pActive; pMesh; pMesh = (LineMesh*)pMesh->m_pNextActive)
	{
		if(pMesh->m_hObject == object.m_hObject)
		{
			m_pPool->Free(pMesh);
			return;
		}
	}
}


LineMesh::~LineMesh()
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
}


void LineMesh::Term()
{
	if(m_hLines)
	{
		g_pClientDE->DeleteObject(m_hLines);
		m_hLines = 0;
	}
}


#define LINEMESH_HEIGHT		8.0f

// RETAIL BUG: with LINEMESH_STRIP, the last line uses the point after the last one.
void LineMesh::Setup(HLOCALOBJ hObject, DVector *pPoints, int nPoints, DBYTE nSprite, DBYTE nFlags)
{
	StripQuad quad;
	DVector vUp;
	int i;

	m_hObject = hObject;
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_LINESYSTEM;
	VEC_COPY(*create.m_pPos, pPoints[0]);
	*create.m_pFlags = 3;
	char *pSprite = g_pSpriteIndices->GetName(nSprite);
	create.SetSkinName(pSprite ? pSprite : "sprites/credits/lightning.spr");
	if(nFlags & LINEMESH_FLAG10)
		*create.m_pFlags |= 0x10;
	m_hLines = CreateObject(&create);

	VEC_MULSCALAR(vUp, g_vUp, LINEMESH_HEIGHT);
	quad.m_dwFlags = 3;
	quad.m_Corners[0].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	VEC_SET(quad.m_Corners[0].m_vUV, 1.0f/32.0f, 31.0f/32.0f, 0.0f);
	quad.m_Corners[1].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	VEC_SET(quad.m_Corners[1].m_vUV, 31.0f/32.0f, 31.0f/32.0f, 0.0f);
	quad.m_Corners[2].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	VEC_SET(quad.m_Corners[2].m_vUV, 1.0f/32.0f, 1.0f/32.0f, 0.0f);
	quad.m_Corners[3].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	VEC_SET(quad.m_Corners[3].m_vUV, 31.0f/32.0f, 1.0f/32.0f, 0.0f);
	if(!m_hLines)
		return;

	if(nFlags & LINEMESH_STRIP)
	{
		for(i=0; i < nPoints; i++)
		{
			VEC_COPY(quad.m_Corners[0].m_vPos, pPoints[i]);
			VEC_COPY(quad.m_Corners[1].m_vPos, pPoints[i]);
			VEC_COPY(quad.m_Corners[2].m_vPos, pPoints[i+1]);
			VEC_COPY(quad.m_Corners[3].m_vPos, pPoints[i+1]);
			g_pClientDE->AddLine(m_hLines, (DELine*)&quad);
		}
	}
	else
	{
		for(i=0; i < nPoints; i++)
		{
			VEC_COPY(quad.m_Corners[0].m_vPos, pPoints[i]);
			VEC_COPY(quad.m_Corners[1].m_vPos, pPoints[i]);
			VEC_ADD(quad.m_Corners[1].m_vPos, quad.m_Corners[1].m_vPos, vUp);
			i++;
			VEC_COPY(quad.m_Corners[2].m_vPos, pPoints[i]);
			VEC_COPY(quad.m_Corners[3].m_vPos, pPoints[i]);
			VEC_ADD(quad.m_Corners[3].m_vPos, quad.m_Corners[3].m_vPos, vUp);
			g_pClientDE->AddLine(m_hLines, (DELine*)&quad);
		}
	}
}
