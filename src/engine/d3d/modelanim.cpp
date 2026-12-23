// modelanim.cpp -- the model animation: the node transforms and the vertex
// animation.
//
// KISS: d3d.ren 0x10034610 .. 0x100356d0. The node transforms are the
// functions of the engine (src/engine/shared/model.cpp,
// model_SetupNodeTransforms and model_GetNodeTransform; server
// 0x1001703d and 0x100173dc) with the rotation matrix of the renderer.
//
// Functions (retail address, size, name):
//   0x10016230   274  quat_Slerp (inline, one copy of the linker)
//   0x10034610  2120  d3d_TransformNode
//   0x10034e90    90  d3d_SetupModelTransforms
//   0x10034ef0  1313  d3d_GetNodeTransform
//   0x10035430   673  d3d_SetupNodeTransforms (the vertex animation)


// Includes...

#include "r_types.h"
#include "d3d_state.h"
#include "common_draw.h"
#include "geomroutines.h"

#include <math.h>


// Defines...

#define VEC_LERP(d, v1, v2, t) \
	{\
		(d).x = (v1).x + ((v2).x - (v1).x) * (t);\
		(d).y = (v1).y + ((v2).y - (v1).y) * (t);\
		(d).z = (v1).z + ((v2).z - (v1).z) * (t);\
	}


// Globals...

static DWORD	g_iTransformKey1;		// 0x101768e8 (names of model.cpp)
static DWORD	g_iTransformKey2;		// 0x101768ec
static float	g_TransformPercent;		// 0x10176904
static Model	*g_pTransformModel;		// 0x1017685c
static DWORD	g_bFlipRoot;			// 0x101768e0 0 after the root node

// A static rotation with a destructor (name ours): retail registers one
// empty destructor with atexit for each of the statics below.
struct SlerpQuat
{
				~SlerpQuat()	{}
	float		q[4];
};


// Functions...

// Mirrors the transform of the root node (Model::FlipRoot of the engine).
static inline void FlipRoot(DMatrix *pMat)
{
	pMat->m[2][0] = -pMat->m[2][0];
	pMat->m[2][1] = -pMat->m[2][1];
	pMat->m[2][2] = -pMat->m[2][2];
	pMat->m[2][3] = -pMat->m[2][3];
}


// Interpolates between two rotations (the SDK's quat_Slerp; the engine has
// the same inline function).
inline void quat_Slerp(DRotation *pDest, DRotation *pQ1, DRotation *pQ2, float t)
{
	DRotation rot1;
	float omega, cosom, sinom;
	float scale0, scale1;
	int i;

	cosom = pQ1->m_Spin*pQ2->m_Spin + pQ1->m_Vec.z*pQ2->m_Vec.z +
		pQ1->m_Vec.y*pQ2->m_Vec.y + pQ1->m_Vec.x*pQ2->m_Vec.x;

	// Use the shortest path.
	if (cosom < 0.0f)
	{
		cosom = -cosom;
		for (i=0; i < 4; i++)
			((float*)&rot1)[i] = -((float*)pQ2)[i];
	}
	else
	{
		rot1 = *pQ2;
	}

	if ((1.0 - cosom) > 0.00001f)
	{
		omega = (float)acos(cosom);
		sinom = (float)sin(omega);
		scale0 = (float)(sin((1.0 - t) * omega) / sinom);
		scale1 = (float)(sin(t * omega) / sinom);
	}
	else
	{
		// The rotations are almost the same: use a linear interpolation.
		scale0 = 1.0f - t;
		scale1 = t;
	}

	for (i=0; i < 4; i++)
		((float*)pDest)[i] = scale0*((float*)pQ1)[i] + scale1*((float*)&rot1)[i];
}

// The rotation between two key frames (name ours).
static inline void Slerp(float *q, NodeKeyFrame *pKey1, NodeKeyFrame *pKey2, float t)
{
	quat_Slerp((DRotation*)q, (DRotation*)pKey1->m_Quaternion, (DRotation*)pKey2->m_Quaternion, t);
}


// The rotation matrix between two key frames (name ours).
static inline void SlerpMat(float *q, NodeKeyFrame *pKey1, NodeKeyFrame *pKey2, float t, DMatrix *pMat)
{
	quat_Slerp((DRotation*)q, (DRotation*)pKey1->m_Quaternion, (DRotation*)pKey2->m_Quaternion, t);
	quat_ConvertToMatrix(q, pMat->m);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TransformNode   [0x10034610]
//
//	PURPOSE:	Makes the transform of a node and of its children. Returns
//				the next free matrix. pDefInfo can be NULL: it gets the
//				scale and the translation of each deformation node.
// ----------------------------------------------------------------------- //

// NEAR (0x10034610): 584 instructions, retail 583. The operands of the sums
// in the first MatMul have another order, and a register in the loop of the
// children is different. The calls that the compiler expands are the same.
static DMatrix* d3d_TransformNode(AnimNode *pNode1, AnimNode *pNode2, DMatrix *pParent, DMatrix *pNext, NodeDefInfo *pDefInfo)
{
	static NodeKeyFrame *pKey1, *pKey2;		// 0x10176860, 0x10176888
	static SlerpQuat unused1, unused2;		// retail has two more statics with a destructor
	static SlerpQuat quat;					// 0x101768d0
	static DMatrix tempMat;					// 0x10176890
	DMatrix mat;
	NodeDefInfo tempInfo, *pInfo;
	DMatrix *pMat;
	DWORD i;

	pKey1 = &pNode1->m_KeyFrames[g_iTransformKey1];
	pKey2 = &pNode2->m_KeyFrames[g_iTransformKey2];

	SlerpMat(quat.q, pKey1, pKey2, g_TransformPercent, &mat);

	mat.m[0][3] = pKey1->m_Translation.x + (pKey2->m_Translation.x - pKey1->m_Translation.x) * g_TransformPercent;
	mat.m[1][3] = pKey1->m_Translation.y + (pKey2->m_Translation.y - pKey1->m_Translation.y) * g_TransformPercent;
	mat.m[2][3] = pKey1->m_Translation.z + (pKey2->m_Translation.z - pKey1->m_Translation.z) * g_TransformPercent;

	if(g_bFlipRoot)
	{
		mat.m[2][0] = -mat.m[2][0];
		mat.m[2][1] = -mat.m[2][1];
		mat.m[2][2] = -mat.m[2][2];
		mat.m[2][3] = -mat.m[2][3];
		g_bFlipRoot = FALSE;
	}

	pMat = pNext;
	MatMul(pMat, pParent, &mat);

	pNext++;

	// The vertices of a deformation node are bytes: scale and
	// translate them first.
	pInfo = &tempInfo;
	if(pDefInfo)
		pInfo = pDefInfo;

	if(pNode1->m_pNode->m_Flags & MNODE_DEFORMATION)
	{
		VEC_LERP(pInfo->m_Scale, pNode1->m_DefScale, pNode2->m_DefScale, g_TransformPercent);
		VEC_LERP(pInfo->m_Translation, pNode1->m_DefTranslation, pNode2->m_DefTranslation, g_TransformPercent);
		pInfo->m_bDeformation = TRUE;
	}
	else
	{
		pInfo->m_bDeformation = FALSE;
	}

	if(pDefInfo)
		pDefInfo++;

	for(i=0; i < pNode1->m_pNode->m_nChildren; i++)
	{
		pNext = d3d_TransformNode(&pNode1->m_Children[i], &pNode2->m_Children[i], pMat, pNext, pDefInfo);
		if(pDefInfo)
			pDefInfo++;
	}

	if(pNode1->m_pNode->m_Flags & MNODE_DEFORMATION)
	{
		// KISS: the vertices have the scale only if the animations are
		// the same.
		if(pNode1 == pNode2)
		{
			MAT_SET(mat,
				pInfo->m_Scale.x, 0.0f, 0.0f, pInfo->m_Translation.x,
				0.0f, pInfo->m_Scale.y, 0.0f, pInfo->m_Translation.y,
				0.0f, 0.0f, pInfo->m_Scale.z, pInfo->m_Translation.z,
				0.0f, 0.0f, 0.0f, 1.0f);
		}
		else
		{
			Mat_Identity(&mat);
		}

		MAT_COPY(tempMat, *pMat);
		MatMul(pMat, &tempMat, &mat);
	}

	return pNext;
}

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupModelTransforms   [0x10034e90]
//
//	PURPOSE:	Makes the transforms of all the nodes of a model, between
//				key frame iFromKey of pFromAnim and key frame iToKey of
//				pToAnim.
// ----------------------------------------------------------------------- //

void d3d_SetupModelTransforms(Model *pModel, ModelAnim *pFromAnim, ModelAnim *pToAnim,
	DWORD iFromKey, DWORD iToKey, float fPercent, DMatrix *pMat, DMatrix *pNodes, NodeDefInfo *pDefInfo)
{
	g_iTransformKey1 = iFromKey;
	g_iTransformKey2 = iToKey;
	g_TransformPercent = fPercent;
	g_bFlipRoot = pModel->m_bFlipRoot;
	g_pTransformModel = pModel;

	d3d_TransformNode(&pFromAnim->m_RootNode, &pToAnim->m_RootNode, pMat, pNodes, pDefInfo);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetNodeTransform   [0x10034ef0]
//
//	PURPOSE:	Makes the transform of one node (name ours).
// ----------------------------------------------------------------------- //

// NEAR: 279 instructions as retail. At the end of the loop, retail loads
// g_iTransformKey2 before g_iTransformKey1 (server 0x100173dc has the same).
void d3d_GetNodeTransform(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
	DWORD iKey1, DWORD iKey2, float t, DWORD iNode, DMatrix *pMat, DMatrix *pOut)
{
	static NodeKeyFrame *pKey1, *pKey2;		// 0x10176858, 0x101768f0
	static SlerpQuat quat;					// 0x10176878
	AnimNode *pNode1, *pNode2;
	DMatrix mat, nodeMat, temp;

	g_iTransformKey1 = iKey1;
	g_iTransformKey2 = iKey2;
	g_TransformPercent = t;

	pNode1 = pAnim1->m_AnimNodes[iNode];
	pNode2 = pAnim2->m_AnimNodes[iNode];

	// The vertices of a deformation node are bytes.
	if(pNode1->m_pNode->m_Flags & MNODE_DEFORMATION)
	{
		MAT_SET(mat,
			pNode2->m_DefScale.x, 0.0f, 0.0f, pNode2->m_DefTranslation.x,
			0.0f, pNode2->m_DefScale.y, 0.0f, pNode2->m_DefTranslation.y,
			0.0f, 0.0f, pNode2->m_DefScale.z, pNode2->m_DefTranslation.z,
			0.0f, 0.0f, 0.0f, 1.0f);
	}
	else
	{
		Mat_Identity(&mat);
	}

	while(pNode1 && pNode2)
	{
		if((pNode1->m_pNode->m_Flags & MNODE_DEFORMATION) && pNode1 != pNode2)
		{
			pKey1 = pKey2 = &pNode1->m_KeyFrames[g_iTransformKey1];
		}
		else
		{
			pKey1 = &pNode1->m_KeyFrames[g_iTransformKey1];
			pKey2 = &pNode2->m_KeyFrames[g_iTransformKey2];
		}

		Slerp(quat.q, pKey1, pKey2, g_TransformPercent);
		quat_ConvertToMatrix(quat.q, nodeMat.m);

		nodeMat.m[0][3] = pKey1->m_Translation.x + (pKey2->m_Translation.x - pKey1->m_Translation.x) * g_TransformPercent;
		nodeMat.m[1][3] = pKey1->m_Translation.y + (pKey2->m_Translation.y - pKey1->m_Translation.y) * g_TransformPercent;
		nodeMat.m[2][3] = pKey1->m_Translation.z + (pKey2->m_Translation.z - pKey1->m_Translation.z) * g_TransformPercent;

		if(pModel->m_bFlipRoot && pNode1->m_pNode == &pModel->m_RootNode)
			{
			FlipRoot(&nodeMat);
		}

		MatMul(&temp, &nodeMat, &mat);
		MAT_COPY(mat, temp);

		pNode1 = pNode1->m_pParent;
		pNode2 = pNode2->m_pParent;
	}

	MatMul(pOut, pMat, &mat);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupNodeTransforms   [0x10035430]
//
//	PURPOSE:	The vertex animation: puts the positions of each vertex,
//				between frame iFromFrame of pFromAnim and frame iToFrame of
//				pToAnim, into the vertices of the model. If the animations
//				are the same, the positions stay packed (the node transform
//				has the scale). If not, KISS unpacks them here.
// ----------------------------------------------------------------------- //

void d3d_SetupNodeTransforms(Model *pModel, ModelAnim *pFromAnim, ModelAnim *pToAnim,
	DWORD iFromFrame, DWORD iToFrame, float fPercent)
{
	AnimNode *pFrom, *pTo;
	BYTE *pFromPos, *pToPos;
	WORD *pIndex;
	DWORD nVerts;
	DVector vFrom, vTo;
	long pos[3];
	long percent;
	DWORD i;
	ModelVert *pVert;

	for (i=0; i < pModel->m_nDefNodes; i++)
	{
		percent = (long)(fPercent * 16384.0f);

		pFrom = pFromAnim->m_DefAnimNodes[i];
		pTo = pToAnim->m_DefAnimNodes[i];

		nVerts = pFrom->m_pNode->m_nDefVertices;
		pFromPos = &pFrom->m_pDefVertexData[iFromFrame * pFrom->m_pNode->m_nDefVertices * 3];
		pToPos = &pTo->m_pDefVertexData[iToFrame * pTo->m_pNode->m_nDefVertices * 3];
		pIndex = pFrom->m_pNode->m_DefVertices;

		if (pFromAnim == pToAnim)
		{
			while (nVerts--)
			{
				pVert = &pModel->m_Verts[*pIndex++];

				pos[0] = (pFromPos[0] << 14) + (pToPos[0] - pFromPos[0]) * percent;
				pos[1] = (pFromPos[1] << 14) + (pToPos[1] - pFromPos[1]) * percent;
				pos[2] = (pFromPos[2] << 14) + (pToPos[2] - pFromPos[2]) * percent;

				pVert->m_Vec.x = (float)pos[0] * (1.0f / 16384.0f);
				pVert->m_Vec.y = (float)pos[1] * (1.0f / 16384.0f);
				pVert->m_Vec.z = (float)pos[2] * (1.0f / 16384.0f);

				pFromPos += 3;
				pToPos += 3;
			}
		}
		else
		{
			while (nVerts--)
			{
				pVert = &pModel->m_Verts[*pIndex++];

				vFrom.x = (float)pFromPos[0] * pFrom->m_DefScale.x + pFrom->m_DefTranslation.x;
				vFrom.y = (float)pFromPos[1] * pFrom->m_DefScale.y + pFrom->m_DefTranslation.y;
				vFrom.z = (float)pFromPos[2] * pFrom->m_DefScale.z + pFrom->m_DefTranslation.z;

				vTo.x = (float)pToPos[0] * pTo->m_DefScale.x + pTo->m_DefTranslation.x;
				vTo.y = (float)pToPos[1] * pTo->m_DefScale.y + pTo->m_DefTranslation.y;
				vTo.z = (float)pToPos[2] * pTo->m_DefScale.z + pTo->m_DefTranslation.z;

				pVert->m_Vec = vFrom + (vTo - vFrom) * fPercent;

				pFromPos += 3;
				pToPos += 3;
			}
		}
	}
}
