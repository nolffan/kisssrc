// modellight.cpp -- the models with dynamic lights (ModelInstance::m_Flags
// & FLAG_MODEL_LIT, 8): the lights of one model and its vertex loops.
//
// KISS: d3d.ren 0x10013cc0 .. 0x10015315. LithTech 1.0 does not have this
// code. The model gets up to four lights: one from the light grid of the
// world (it stands between the model and the eye), then the dynamic lights
// that touch the model. Each light moves into the space of each node, and
// the vertex loops add the lights for each vertex. The names are ours.
//
// Functions (retail address, size, name):
//   0x10013cc0   117  the initializer of g_ModelLights
//   0x10013d40    99  its destructors
//   0x10013db0    31  the initializer of g_vUnused1
//   0x10013dd0    31  the initializer of g_vUnused2
//   0x10013e00    85  ModelLight::Term
//   0x10013e60  1483  d3d_TransformLitVerts
//   0x10014430  1627  d3d_TransformLitVertsFlags
//   0x10014a90   753  d3d_FindModelLights
//   0x10014d90   544  d3d_SetupModelLights
//   0x10014fb0   870  d3d_TransformModelLights


// Includes...

#include "r_types.h"
#include "d3d_state.h"
#include "common_draw.h"
#include "common_stuff.h"
#include "geomroutines.h"
#include "drawmodel.h"


// Defines...

#define MAX_MODEL_LIGHTS		4
#define GRID_LIGHT_DIST			128.0f		// The light of the light grid: its distance to the model
#define GRID_LIGHT_RADIUS		512.0f		// and its radius.

#define MAX(a, b)	((a) > (b) ? (a) : (b))


// One light of the model, and its place in each node.
class ModelLight
{
public:
				ModelLight();
				~ModelLight()	{ Term(); }
	void		Term();						// 0x10013e00

	void		Init(LTObject *pObj)
	{
		VEC_COPY(m_vPos, pObj->m_Pos);
		m_vColor.x = (float)pObj->m_ColorR * (1.0f / 255.0f);
		m_vColor.y = (float)pObj->m_ColorG * (1.0f / 255.0f);
		m_vColor.z = (float)pObj->m_ColorB * (1.0f / 255.0f);
		m_pObj = pObj;
	}

	float		m_Radius;					// +0x00
	float		m_RadiusSqr;				// +0x04
	LTObject	*m_pObj;					// +0x08 NULL for the light of the light grid
	DVector		m_vPos;						// +0x0c
	DVector		m_vColor;					// +0x18 0 .. 1
	DVector		*m_pNodeDirs;				// +0x24 for each node: the direction to the light
	DVector		*m_pNodePos;				// +0x28 the position
	float		*m_pNodeRadiusSqr;			// +0x2c the radius (squared)
	float		*m_pNodeScaleSqr;			// +0x30 the scale of the distance (squared)
};

typedef char __check_ModelLight[(sizeof(ModelLight) == 0x34) ? 1 : -1];


// The lights of the model.
class ModelLightList
{
public:
				ModelLightList()	{ Clear(); }

	void		Clear()				{ m_nLights = 0; }

	// Gives the next free light, with the object and the radius of a light.
	ModelLight*	AddLight(LTObject *pObj)
	{
		m_Lights[m_nLights].m_pObj = pObj;
		m_Lights[m_nLights].m_Radius = ((DynamicLight*)pObj)->m_LightRadius * 2.0f;
		m_Lights[m_nLights].m_RadiusSqr = m_Lights[m_nLights].m_Radius * m_Lights[m_nLights].m_Radius;
		return(&m_Lights[m_nLights++]);
	}

	// The same, with a constant radius.
	ModelLight*	Add(LTObject *pObj, float fRadius)
	{
		m_Lights[m_nLights].m_pObj = pObj;
		m_Lights[m_nLights].m_Radius = fRadius;
		m_Lights[m_nLights].m_RadiusSqr = fRadius * fRadius;
		return(&m_Lights[m_nLights++]);
	}

	ModelLight	m_Lights[MAX_MODEL_LIGHTS];		// +0x00
	int			m_nLights;						// +0xd0
};


// Globals...

static DMatrix		g_LightNodeMats[MAX_MODEL_LIGHT_NODES];		// 0x1011fc38
NodeDefInfo			g_ModelDefInfo[MAX_MODEL_LIGHT_NODES];		// 0x10120438

static ModelLightList	g_ModelLights;							// 0x101207b8

// No code reads these two.
static DVector		g_vUnused1(256.0f, 96.0f, 256.0f);			// 0x10120890
static DVector		g_vUnused2(0.6834f, 0.2563f, 0.6834f);	// 0x101208a0


// Functions...

ModelLight::ModelLight()
{
	m_pNodeDirs = NULL;
	m_pNodePos = NULL;
	m_pNodeRadiusSqr = NULL;
	m_pNodeScaleSqr = NULL;
	Term();

	m_pNodeDirs = (DVector*)dalloc(MAX_MODEL_LIGHT_NODES * sizeof(DVector));
	m_pNodePos = (DVector*)dalloc(MAX_MODEL_LIGHT_NODES * sizeof(DVector));
	m_pNodeRadiusSqr = (float*)dalloc(MAX_MODEL_LIGHT_NODES * sizeof(float));
	m_pNodeScaleSqr = (float*)dalloc(MAX_MODEL_LIGHT_NODES * sizeof(float));
}


void ModelLight::Term()
{
	if (m_pNodeDirs)
		dfree(m_pNodeDirs);
	m_pNodeDirs = NULL;

	if (m_pNodePos)
		dfree(m_pNodePos);
	m_pNodePos = NULL;

	if (m_pNodeRadiusSqr)
		dfree(m_pNodeRadiusSqr);
	m_pNodeRadiusSqr = NULL;

	if (m_pNodeScaleSqr)
		dfree(m_pNodeScaleSqr);
	m_pNodeScaleSqr = NULL;
}


// Makes the transform of an object. A rotation value out of range becomes
// 0 (w: 1). drawmodel.cpp and texstage.cpp have the same function.
static inline void SetupTransform(DVector *pPos, float *pRot, DVector *pScale, DMatrix *pMat)
{
	if(pRot[0] > 100000.0f || pRot[0] < -100000.0f)
		pRot[0] = 0.0f;

	if(pRot[1] > 100000.0f || pRot[1] < -100000.0f)
		pRot[1] = 0.0f;

	if(pRot[2] > 100000.0f || pRot[2] < -100000.0f)
		pRot[2] = 0.0f;

	if(pRot[3] > 100000.0f || pRot[3] < -100000.0f)
		pRot[3] = 1.0f;

	quat_ConvertToMatrix(pRot, pMat->m);

	pMat->m[0][0] *= pScale->x;
	pMat->m[1][0] *= pScale->x;
	pMat->m[2][0] *= pScale->x;

	pMat->m[0][1] *= pScale->y;
	pMat->m[1][1] *= pScale->y;
	pMat->m[2][1] *= pScale->y;

	pMat->m[0][2] *= pScale->z;
	pMat->m[1][2] *= pScale->z;
	pMat->m[2][2] *= pScale->z;

	pMat->m[0][3] = pPos->x;
	pMat->m[1][3] = pPos->y;
	pMat->m[2][3] = pPos->z;
}


// Retail expands the two calls in d3d_TransformLitVerts, thus __forceinline.
// Lights one vertex: the sum of the lights in the space of its node.
static __forceinline void d3d_LightModelVert(ModelVert *pVert, TLVertex *pTL)
{
	DVector vNormal, vPos, vColor, vAdd;
	ModelLight *pLight;
	float fAtten, fDot;
	DWORD iNode;
	int i;

	vNormal.x = (float)pVert->m_Normal[0] * (1.0f / 127.0f);
	vNormal.y = (float)pVert->m_Normal[1] * (1.0f / 127.0f);
	vNormal.z = (float)pVert->m_Normal[2] * (1.0f / 127.0f);
	VEC_COPY(vPos, pVert->m_Vec);
	iNode = pVert->m_iNode;
	vColor.x = vColor.y = vColor.z = 0.0f;

	for (i=0; i < g_ModelLights.m_nLights; i++)
	{
		pLight = &g_ModelLights.m_Lights[i];

		fAtten = 1.0f - VEC_DISTSQR(vPos, pLight->m_pNodePos[iNode]) * pLight->m_pNodeScaleSqr[iNode] / pLight->m_pNodeRadiusSqr[iNode];
		if (fAtten > 0.0)
		{
			fDot = VEC_DOT(vNormal, pLight->m_pNodeDirs[iNode]);
			if (fDot < 0.0f)
				fDot = 0.0f;

			fAtten *= fDot;
			VEC_MULSCALAR(vAdd, pLight->m_vColor, fAtten);
			VEC_ADD(vColor, vColor, vAdd);
		}
	}

	if (vColor.x > 1.0f)
		vColor.x = 1.0f;
	if (vColor.y > 1.0f)
		vColor.y = 1.0f;
	if (vColor.z > 1.0f)
		vColor.z = 1.0f;

	((BYTE*)&pTL->color)[2] = (BYTE)(vColor.x * 255.0f);
	((BYTE*)&pTL->color)[1] = (BYTE)(vColor.y * 255.0f);
	((BYTE*)&pTL->color)[0] = (BYTE)(vColor.z * 255.0f);
	((BYTE*)&pTL->color)[3] = g_ModelAlpha;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TransformLitVerts   [0x10013e60]
//
//	PURPOSE:	d3d_TransformModelVerts for a model with dynamic lights (or that
//				warbles). fnPost sets the texture coordinates.
//
//	NEAR:		registers and stack slots.
// ----------------------------------------------------------------------- //

void d3d_TransformLitVerts(PreFn fnPre, TransformFn fnTransform, PostFn fnPost)
{
	ModelVert *pVert, *pStart, *pEnd;
	TLVertex *pTL, *pDest;
	TLVertex **ppVert, **ppLODEnd, **ppList, **ppStop;
	WORD iStart;

	d3d_SetupNodeTransforms(g_100453dc, trk_FromAnim(g_100453d4), trk_ToAnim(g_100453d4),
		g_100453d4->m_Prev.m_iFrame, g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent);

	iStart = g_100453dc->m_VertexStartNum[g_100453d0];
	pEnd = &g_100453dc->m_Verts[g_100453dc->m_nNormalVerts];
	pStart = &g_100453dc->m_Verts[iStart];
	ppList = g_10045334;
	ppLODEnd = &g_10045334[g_100453dc->m_nNormalVerts];

	fnPre();

	// Transform the vertices of the LOD.
	ppVert = &g_10045334[iStart];
	pTL = g_10045354;
	for (pVert=pStart; pVert < pEnd; pVert++)
	{
		*ppVert++ = pTL;
		fnTransform(pVert, pTL, (ModelNodeXForm*)&g_100453dc->m_Transforms[pVert->m_iNode]);
		d3d_LightModelVert(pVert, pTL);
		fnPost(pVert, pTL);
		pTL++;
	}

	// The extra vertices start as their own vertices.
	pTL = &g_10045354[g_100453dc->m_nNormalVerts - iStart];
	ppStop = &ppLODEnd[g_100453d0];
	for (ppVert=ppLODEnd; ppVert < ppStop; ppVert++)
	{
		*ppVert = pTL;
		pTL++;
	}

	// Go back over them: transform the ones that are used, and give
	// each one to its two parents.
	pDest = &g_10045354[g_100453dc->m_nNormalVerts - iStart + g_100453d0] - 1;
	pTL = &g_10045354[g_100453dc->m_nNormalVerts - iStart + g_100453d0] - 1;
	ppVert = &ppLODEnd[g_100453d0 - 1];
	for (pVert=&pEnd[g_100453d0 - 1]; pVert >= pEnd; pVert--)
	{
		if (*ppVert == pTL)
		{
			fnTransform(pVert, pDest, (ModelNodeXForm*)&g_100453dc->m_Transforms[pVert->m_iNode]);
			d3d_LightModelVert(pVert, pTL);
			fnPost(pVert, pTL);
		}

		ppList[pVert->m_Replacements[0]] = *ppVert;
		ppList[pVert->m_Replacements[1]] = *ppVert;
		pTL--;
		ppVert--;
		pDest--;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TransformLitVertsFlags   [0x10014430]
//
//	PURPOSE:	The same for a model that has nodes with flags
//				(MODELFLAG_NODEFLAGS).
//
//	NEAR:		registers and stack slots.
// ----------------------------------------------------------------------- //

void d3d_TransformLitVertsFlags(PreFn fnPre, TransformFn fnTransform, PostFn fnPost)
{
	ModelVert *pVert, *pStart, *pEnd;
	TLVertex *pTL, *pDest;
	TLVertex **ppVert, **ppLODEnd, **ppList, **ppStop;
	WORD flags;
	WORD iStart;

	d3d_SetupNodeTransforms(g_100453dc, trk_FromAnim(g_100453d4), trk_ToAnim(g_100453d4),
		g_100453d4->m_Prev.m_iFrame, g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent);

	iStart = g_100453dc->m_VertexStartNum[g_100453d0];
	pEnd = &g_100453dc->m_Verts[g_100453dc->m_nNormalVerts];
	pStart = &g_100453dc->m_Verts[iStart];
	ppList = g_10045334;
	ppLODEnd = &g_10045334[g_100453dc->m_nNormalVerts];

	fnPre();

	// Transform the vertices of the LOD.
	ppVert = &g_10045334[iStart];
	pTL = g_10045354;
	for (pVert=pStart; pVert < pEnd; pVert++)
	{
		*ppVert++ = pTL;
		fnTransform(pVert, pTL, (ModelNodeXForm*)&g_100453dc->m_Transforms[pVert->m_iNode]);
		d3d_LightModelVert(pVert, pTL);

		// Retail: this is not the test that the first loop of
		// d3d_TransformModelVertsFlags has (0x18, and both scroll flags).
		flags = g_100453dc->m_FlatNodeList[pVert->m_iNode]->m_Flags;
		if (flags & MNODE_ENVMAPONLY)
		{
			if (flags & MNODE_REMOVABLE)
				d3d_EnvMapVertScrollUV(pVert, pTL);
			else if (flags & MNODE_SCROLLU)
				d3d_EnvMapVertScrollU(pVert, pTL);
			else if (flags & MNODE_SCROLLV)
				d3d_EnvMapVertScrollV(pVert, pTL);
			else
				d3d_EnvMapVert(pVert, pTL);
		}
		else
		{
			fnPost(pVert, pTL);
		}
		pTL++;
	}

	// The extra vertices start as their own vertices.
	pTL = &g_10045354[g_100453dc->m_nNormalVerts - iStart];
	ppStop = &ppLODEnd[g_100453d0];
	for (ppVert=ppLODEnd; ppVert < ppStop; ppVert++)
	{
		*ppVert = pTL;
		pTL++;
	}

	// Go back over them: transform the ones that are used, and give
	// each one to its two parents.
	pDest = &g_10045354[g_100453dc->m_nNormalVerts - iStart + g_100453d0] - 1;
	pTL = &g_10045354[g_100453dc->m_nNormalVerts - iStart + g_100453d0] - 1;
	ppVert = &ppLODEnd[g_100453d0 - 1];
	for (pVert=&pEnd[g_100453d0 - 1]; pVert >= pEnd; pVert--)
	{
		if (*ppVert == pTL)
		{
			fnTransform(pVert, pDest, (ModelNodeXForm*)&g_100453dc->m_Transforms[pVert->m_iNode]);
			d3d_LightModelVert(pVert, pTL);

			// Retail: this is not the test that the first loop of
			// d3d_TransformModelVertsFlags has (0x18, and both scroll flags).
			flags = g_100453dc->m_FlatNodeList[pVert->m_iNode]->m_Flags;
			if (flags & MNODE_ENVMAPONLY)
			{
				if (flags & MNODE_REMOVABLE)
					d3d_EnvMapVertScrollUV(pVert, pTL);
				else if (flags & MNODE_SCROLLU)
					d3d_EnvMapVertScrollU(pVert, pTL);
				else if (flags & MNODE_SCROLLV)
					d3d_EnvMapVertScrollV(pVert, pTL);
				else
					d3d_EnvMapVert(pVert, pTL);
			}
			else
			{
				fnPost(pVert, pTL);
			}
		}

		ppList[pVert->m_Replacements[0]] = *ppVert;
		ppList[pVert->m_Replacements[1]] = *ppVert;
		pTL--;
		ppVert--;
		pDest--;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindModelLights   [0x10014a90]
//
//	PURPOSE:	Finds the lights of a model. The matrix is not used.
//
//	NEAR:		the place of one subtraction.
// ----------------------------------------------------------------------- //

void d3d_FindModelLights(ModelInstance *pInstance, DMatrix *pMat)
{
	ModelLight *pLight;
	LTObject *pObj;
	DVector vDir;
	BYTE color[4];
	float fRadiusSqr, fDist;
	DWORD i;

	if (!g_CV_LightModels)
		return;

	g_ModelLights.Clear();

	if (g_pRenderWorld)
	{
		d3d_GetLightGridColor((LightTable*)&g_pRenderWorld->m_LightTable, &pInstance->m_Pos, color);

		pLight = g_ModelLights.Add(NULL, GRID_LIGHT_RADIUS);

		// Between the model and the eye.
		VEC_SUB(vDir, g_ViewParams.m_Pos, pInstance->m_Pos);
		VEC_NORM(vDir);
		VEC_MULSCALAR(pLight->m_vPos, vDir, GRID_LIGHT_DIST);
		VEC_ADD(pLight->m_vPos, pLight->m_vPos, pInstance->m_Pos);

		pLight->m_vColor.x = (float)color[2] * (1.0f / 255.0f);
		pLight->m_vColor.y = (float)color[1] * (1.0f / 255.0f);
		pLight->m_vColor.z = (float)color[0] * (1.0f / 255.0f);
		pLight->m_Radius = GRID_LIGHT_RADIUS;
		pLight->m_RadiusSqr = GRID_LIGHT_RADIUS * GRID_LIGHT_RADIUS;
	}

	fRadiusSqr = pInstance->m_Radius * pInstance->m_Radius;

	for (i=0; i < g_nDynamicLights; i++)
	{
		if (g_ModelLights.m_nLights >= MAX_MODEL_LIGHTS)
			break;

		pObj = g_DynamicLights[i];
		VEC_SUB(vDir, pObj->m_Pos, pInstance->m_Pos);
		fDist = VEC_MAG(vDir);
		if (fDist*fDist < ((DynamicLight*)pObj)->m_LightRadius*((DynamicLight*)pObj)->m_LightRadius - fRadiusSqr)
		{
			pLight = g_ModelLights.AddLight(pObj);
			if (pLight)
				pLight->Init(pObj);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupModelLights   [0x10014d90]
//
//	PURPOSE:	Finds the lights of the current model and moves them into the space
//				of each node.
// ----------------------------------------------------------------------- //

void d3d_TransformModelLights(DMatrix *pNormalRef);

void d3d_SetupModelLights(DMatrix *pMat)
{
	DMatrix mInst, mIdentity, mRef, mNormalRef;

	d3d_FindModelLights(g_100453d8, pMat);

	if (g_100453dc->m_bNormalRefValid == TRUE)
	{
		Mat_Identity(&mIdentity);
		d3d_GetNodeTransform(g_100453dc, trk_FromAnim(g_100453d4), trk_ToAnim(g_100453d4),
			g_100453d4->m_Prev.m_iFrame, g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent,
			g_100453dc->m_iNormalRefNode, &mIdentity, &mRef);
		MatMul(&mNormalRef, &mRef, &g_100453dc->m_NormalRefTransform);
	}

	SetupTransform(&DVector(0.0f, 0.0f, 0.0f), (float*)&g_100453d8->m_Rotation, &g_100453d8->m_Scale, &mInst);
	d3d_SetupModelTransforms(g_100453dc, trk_FromAnim(g_100453d4), trk_ToAnim(g_100453d4),
		g_100453d4->m_Prev.m_iFrame, g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent,
		&mInst, g_LightNodeMats, NULL);
	d3d_TransformModelLights(&mNormalRef);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TransformModelLights   [0x10014fb0]
//
//	PURPOSE:	Moves the lights into the space of each node. pNormalRef is the
//				rotation for the nodes with deformation.
// ----------------------------------------------------------------------- //

void d3d_TransformModelLights(DMatrix *pNormalRef)
{
	DVector vPos;
	DVector *pDir, *pPos;
	float *pRadiusSqr, *pScaleSqr;
	NodeDefInfo *pInfo;
	ModelLight *pLight;
	DMatrix *pMat;
	DMatrix mScale;
	float fMin, fInv, fMag;
	int i, j;

	for (i=0; i < g_ModelLights.m_nLights; i++)
	{
		pLight = &g_ModelLights.m_Lights[i];

		pDir = pLight->m_pNodeDirs;
		pPos = pLight->m_pNodePos;
		pRadiusSqr = pLight->m_pNodeRadiusSqr;
		pScaleSqr = pLight->m_pNodeScaleSqr;

		pMat = g_LightNodeMats;
		pInfo = g_ModelDefInfo;
		for (j=0; j < g_100453dc->m_nTransforms; j++)
		{
			if (j >= MAX_MODEL_LIGHT_NODES)
				break;

			VEC_SUB(vPos, pLight->m_vPos, g_100453d8->m_Pos);

			if (pInfo->m_bDeformation == TRUE)
			{
				MatVMul_InPlace_Transposed3x3(pMat, &vPos);

				if (g_100453dc->m_bNormalRefValid == TRUE)
					MatVMul_InPlace_3x3(pNormalRef, &vPos);

				// The vertices are packed: they do not have the scale.
				MAT_SET(mScale,
					1.0f / pInfo->m_Scale.x, 0.0f, 0.0f, 0.0f,
					0.0f, 1.0f / pInfo->m_Scale.y, 0.0f, 0.0f,
					0.0f, 0.0f, 1.0f / pInfo->m_Scale.z, 0.0f,
					0.0f, 0.0f, 0.0f, 1.0f);
				MatVMul_InPlace_3x3(&mScale, &vPos);

				// The scale of the shortest axis.
				fMin = pInfo->m_Scale.x;
				fInv = 1.0f / fMin;
				if (fInv < 1.0f / pInfo->m_Scale.y)
				{
					fMin = pInfo->m_Scale.y;
					fInv = 1.0f / fMin;
				}
				if (fInv < 1.0f / pInfo->m_Scale.z)
				{
					fMin = pInfo->m_Scale.z;
					fInv = 1.0f / fMin;
				}

				// RETAIL BUG: this changes the radius of the light, thus the
				// next node with deformation multiplies it again.
#ifdef KISSSRC_MODERN
				*pRadiusSqr = (pLight->m_Radius * fInv) * (pLight->m_Radius * fInv);
#else
				pLight->m_Radius *= fInv;
				*pRadiusSqr = pLight->m_Radius * pLight->m_Radius;
#endif
				*pScaleSqr = fMin * fMin;
			}
			else
			{
				MatVMul_InPlace_Transposed3x3(pMat, &vPos);
				*pRadiusSqr = pLight->m_RadiusSqr;
				*pScaleSqr = 1.0f;
			}

			VEC_COPY(*pPos, vPos);

			fMag = 1.0f / VEC_MAG(vPos);
			VEC_MULSCALAR(*pDir, vPos, fMag);

			pMat++;
			pRadiusSqr++;
			pDir++;
			pInfo++;
			pPos++;
			pScaleSqr++;
		}
	}
}
