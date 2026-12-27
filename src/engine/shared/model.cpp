//------------------------------------------------------------------
//
//	FILE	  : model.cpp
//
//	PURPOSE	  : The models: the load of a model file ("MonolithExport
//              Model File v6": the chunks Header, Geometry, Nodes,
//              Animation, AnimDims and TriStrips), the node lists, the
//              transforms of the nodes at a time of an animation, and
//              the string list of a model.
//
//	NOTE	  : In both binaries. Client.exe 0x434270..0x436b45,
//              server.dll 0x1001365d..0x100151a5. SPLIT.md gave server
//              0x100135c3..0x1001365d to this file too: that is
//              lttimer.cpp. All the names are ours. Many functions are
//              the same as the model library of LithMayaExport (1999;
//              lithtools talon/src/LT2/tools/LithMayaExport/model_ops.cpp).
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "model.h"
#include "geomroutines.h"


// Internal functions (names ours).
void		model_SetupVertexUVs(Model *pModel);
BOOL	model_LoadFile(Model *pModel, DStream *pStream);
void		model_CalcTriUVs(Model *pModel, DDWORD iAnim, DDWORD iKey);
void		model_LoadGeometry(Model *pModel, DStream *pStream);
void		model_LoadNode(Model *pModel, ModelNode *pNode, DStream *pStream);
BOOL	model_LoadAnim(Model *pModel, ModelAnim *pAnim, DStream *pStream);
void		model_LoadAnimNode(Model *pModel, ModelAnim *pAnim, AnimNode *pNode,
					AnimNode *pParent, ModelNode *pModelNode, DStream *pStream);
BOOL	model_FindChunk(DStream *pStream, char *pName);
void		model_TermNode(ModelNode *pNode);
void		model_TermAnimNode(AnimNode *pNode);
void		model_SetupFlatNodeList(Model *pModel);
DDWORD	model_CountNodes(ModelNode *pNode, BOOL bDeformationOnly);
void		model_FillFlatNodeList(Model *pModel, ModelNode *pNode, DDWORD *pCurIndex);
void		model_SetupDefNodeList(Model *pModel);
void		model_FillDefNodeList(Model *pModel, ModelNode *pNode, DDWORD *pCurIndex);
void		model_SetupAnimNodeList(Model *pModel, ModelAnim *pAnim);
void		model_FillAnimNodeList(ModelAnim *pAnim, AnimNode *pNode, DDWORD *pCurIndex);
void		model_SetupAnimDefNodeList(Model *pModel, ModelAnim *pAnim);
void		model_FillAnimDefNodeList(ModelAnim *pAnim, AnimNode *pNode, DDWORD *pCurIndex);
void		model_SetupTransforms(Model *pModel);
DMatrix*	model_SetupNodeTransform(AnimNode *pNode1, AnimNode *pNode2, DMatrix *pParent, DMatrix *pMat, NodeDefInfo *pDefInfo);
void		model_ConvertRotations(ModelAnim *pAnim, AnimNode *pNode);
void		model_SetupNormalRef(Model *pModel);


// The functions that change a model. No code of the game calls them: they
// are for the tools that use the same library. Only client.exe has them. The
// names of the methods follow the model library of the later engine.
void*		dalloc_z(unsigned long size);		// de_memory.cpp
#define MODEL_MAXTOKENS		30		// PARSE_MAXTOKENS of the older engine
#define MODEL_ABS(x)		((x) > 0.0f ? (x) : -(x))

int			cp_Parse(char *pCommand, char **pNewCommandPos, char *argBuffer, char **argPointers, int *nArgs);

struct TransformMap;
void		model_ApplyMatrixToKeyframes(AnimNode *pNode, DMatrix mat, DDWORD iKey);
TransformMap*	model_FindTransformMapByNode(CMoArray<TransformMap> &tMap, ModelNode *pNode);
TransformMap*	model_FindTransformMapByOld(CMoArray<TransformMap> &tMap, DDWORD iOld);
void		model_SetNodePointers(ModelNode *pNode, AnimNode *pAnimNode);
BOOL	model_CreateAnimNodes(Model *pModel, ModelAnim *pAnim, ModelNode *pNode, AnimNode *pAnimNode, AnimNode *pParent);
void		model_GetDimsFromBounding(DVector *pMin, DVector *pMax, DVector *pDims);
D_WORD	model_LoadDims(DStream *pStream, DVector *pDims);
void		model_SetupDefVertices(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
					DDWORD iKey1, DDWORD iKey2, float t);
void		model_AddFrameBounds(Model *pModel, ModelAnim *pAnim, DDWORD iKey1, DDWORD iKey2,
					float t, DVector *pMin, DVector *pMax);
void		model_GetAnimBounds(Model *pModel, ModelAnim *pAnim, DVector *pMin, DVector *pMax);
void		model_RemoveNodeKeyFrame(Model *pModel, AnimNode *pNode, DDWORD iKey);
void		model_RemoveKeyFrame(Model *pModel, DDWORD iAnim, DDWORD iKey);
BOOL	model_CopyAnimNode(Model *pModel, ModelNode *pNode, ModelAnim *pAnim,
					AnimNode *pDest, AnimNode *pParent, AnimNode *pSrc);


// Globals....

DDWORD g_ModelGeometryMemory;	// Client 0x48bde0
DDWORD g_ModelAnimationMemory;	// Client 0x48bde4

// The state of model_SetupNodeTransforms and model_GetNodeTransform.
static DDWORD	g_iTransformKey1;		// Client 0x48be10
static DDWORD	g_iTransformKey2;		// Client 0x48be14
static float	g_TransformPercent;		// Client 0x48be20
static Model	*g_pTransformModel;		// KISS: server 0x10049be4
static DDWORD	g_bFlipRoot;			// KISS: server 0x10049c68, 0 after the root node

// The start value of Model::m_DrawIndexedDist (server 0x10045d60).
float g_DefaultDrawIndexedDist = 500.0f;


// The SDK's quat_Slerp (impl_common.cpp has the same inline function:
// server.dll calls the copy of impl_common.cpp, 0x1000f815).
// Interpolate between two rotations.
static void quat_Slerp(DRotation *pDest, DRotation *pQ1, DRotation *pQ2, float t)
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


// The rotation matrix of a quaternion (name ours). Client.exe expands
// it; server 0x10014c78 is its copy. It is the transpose of the one of
// impl_common.cpp (quat_ConvertToMatrix): the columns get the values
// that the rows get there.
inline void model_QuatToMatrix(float *pQuat, DMatrix *pMat)
{
	float s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;

	s = 2.0f / ((pQuat[0]*pQuat[0]) + (pQuat[1]*pQuat[1]) + (pQuat[2]*pQuat[2]) + (pQuat[3]*pQuat[3]));

	xs = pQuat[0] * s;
	ys = pQuat[1] * s;
	zs = pQuat[2] * s;

	wx = pQuat[3] * xs;
	wy = pQuat[3] * ys;
	wz = pQuat[3] * zs;

	xx = pQuat[0] * xs;
	xy = pQuat[0] * ys;
	xz = pQuat[0] * zs;

	yy = pQuat[1] * ys;
	yz = pQuat[1] * zs;

	zz = pQuat[2] * zs;

	pMat->m[0][0] = 1.0f - (yy + zz);
	pMat->m[1][0] = xy - wz;
	pMat->m[2][0] = xz + wy;

	pMat->m[0][1] = xy + wz;
	pMat->m[1][1] = 1.0f - (xx + zz);
	pMat->m[2][1] = yz - wx;

	pMat->m[0][2] = xz - wy;
	pMat->m[1][2] = yz + wx;
	pMat->m[2][2] = 1.0f - (xx + yy);

	pMat->m[0][3] = pMat->m[1][3] = pMat->m[2][3] = pMat->m[3][0] = pMat->m[3][1] = pMat->m[3][2] = 0.0f;
	pMat->m[3][3] = 1.0f;
}


// The rotation of a key frame as a matrix, and back (names ours). Client.exe
// expands these, but not the function that they call.
inline void model_GetRotation(float *pQuat, DMatrix *pMat)
{
	quat_ConvertToMatrix(pQuat, pMat->m);
}

inline void model_SetRotation(float *pQuat, DMatrix *pMat)
{
	quat_ConvertFromMatrix(pQuat, pMat->m);
}


// The inverse of a transform that has only a rotation and a translation
// (name ours). Server 0x10015b4c.
inline void model_InvertTransform(DMatrix *pSrc, DMatrix *pDest)
{
	DVector vTrans, vOut;

	vTrans.x = pSrc->m[0][3];
	vTrans.y = pSrc->m[1][3];
	vTrans.z = pSrc->m[2][3];

	pDest->m[0][0] = pSrc->m[0][0];
	pDest->m[0][1] = pSrc->m[1][0];
	pDest->m[0][2] = pSrc->m[2][0];
	pDest->m[1][0] = pSrc->m[0][1];
	pDest->m[1][1] = pSrc->m[1][1];
	pDest->m[1][2] = pSrc->m[2][1];
	pDest->m[2][0] = pSrc->m[0][2];
	pDest->m[2][1] = pSrc->m[1][2];
	pDest->m[2][2] = pSrc->m[2][2];

	MatVMul_3x3(&vOut, pDest, &vTrans);
	pDest->m[0][3] = -vOut.x;
	pDest->m[1][3] = -vOut.y;
	pDest->m[2][3] = -vOut.z;

	pDest->m[3][0] = pDest->m[3][1] = pDest->m[3][2] = 0.0f;
	pDest->m[3][3] = 1.0f;
}


// Deletes all the objects of an array of pointers, then the array
// (name ours). Server 0x10015cfa.
template<class T>
inline void DeleteArrayElements(T &theArray)
{
	DWORD i;

	for(i=0; i < theArray.GetSize(); i++)
	{
		delete theArray[i];
	}

	theArray.SetSize(0);
}


// ------------------------------------------------------------------ //
// KISS: the constructors, the destructors and the member functions.
// ------------------------------------------------------------------ //

AnimKeyFrame::AnimKeyFrame()
{
	m_Time = 0;
	m_vMin.Init();
	m_vMax.Init();
	m_pString = g_EmptyString;
	m_KeyType = 0;
	m_pCallback = NULL;
	m_Unknown_0x28 = 0;
}


// The client expands these two constructors.
inline AnimNode::AnimNode()
{
	m_pNode = NULL;
	m_pAnim = NULL;
	m_pDefVertexData = NULL;
	m_Unknown_0x0c = 0;
	m_DefScale.Init();
	m_DefTranslation.Init();
	m_KeyFrames = NULL;
	m_pParent = NULL;
	m_Children = NULL;
}


inline ModelNode::ModelNode()
{
	m_pName = g_EmptyString;
	m_vMin.Init();
	m_vMax.Init();
	m_DefVertices = NULL;
	m_nDefVertices = 0;
	m_NodeIndex = 0;
	m_FlatIndex = 0;
	m_iParent = (DDWORD)-1;
	m_Flags = 0;
	m_Children = NULL;
	m_nChildren = 0;
}


ModelAnim::ModelAnim()
{
	m_pName = g_EmptyString;
	m_AnimTime = 0;
	m_vDims.Init();
	m_DefAnimNodes = NULL;
	m_vMin.Init();
	m_vMax.Init();
	m_Radius = 0.0f;
	m_AnimNodes = NULL;
}


ModelAnim::~ModelAnim()
{
	Term();
}


void ModelAnim::Term()
{
	m_KeyFrames.SetSize(0);

	if(m_DefAnimNodes)
	{
		dfree(m_DefAnimNodes);
		m_DefAnimNodes = NULL;
	}

	if(m_AnimNodes)
	{
		dfree(m_AnimNodes);
		m_AnimNodes = NULL;
	}

	model_TermAnimNode(&m_RootNode);
}


Model::Model()
{
	m_Link.m_pData = this;
	m_pFilename = g_EmptyString;
	m_GeometryMemory = 0;
	m_AnimationMemory = 0;
	m_vMin.Init(2000.0f, 2000.0f, 2000.0f);
	m_vMax = -m_vMin;
	m_Radius = 0.0f;
	m_MipmapDistAdd = 0.0f;
	m_Flags = 0;
	m_FlatNodeList = NULL;
	m_nNodes = 0;
	m_DefNodes = NULL;
	m_nDefNodes = 0;
	m_nDWordNodes = 0;
	m_Verts = NULL;
	m_nVerts = 0;
	m_nNormalVerts = 0;
	m_Tris = NULL;
	m_nTris = 0;
	m_GenTriUVs = NULL;
	m_TriUVs = NULL;
	m_nLODs = 0;
	m_LODStartDist = 200.0f;
	m_LODIncrement = 7.0f;
	m_LODMaxDist = 200000.0f;
	m_DrawIndexedDist = g_DefaultDrawIndexedDist;
	m_VertexStartNum = NULL;
	m_Transforms = NULL;
	m_nTransforms = 0;
	m_CommandString = g_EmptyString;
	m_StringList = NULL;
	m_bFlipRoot = 1;
	m_TriStripDWords = NULL;
	m_nTriStripDWords = 0;
	m_TriStripWords = NULL;
	m_nTriStripWords = 0;
	m_TriStripTris = NULL;
	m_nTriStripTris = 0;
	m_iNormalRefNode = (DDWORD)-1;
	m_iNormalRefAnim = (DDWORD)-1;
	m_bNormalRefValid = FALSE;
}


Model::~Model()
{
	ModelString *pString, *pNext;

	m_ObjectRefs.Term();

	DeleteArrayElements(m_Anims);
	model_TermNode(&m_RootNode);

	pString = m_StringList;
	while(pString)
	{
		pNext = pString->m_pNext;
		dfree(pString);
		pString = pNext;
	}

	if(m_TriUVs)
		dfree(m_TriUVs);

	if(m_GenTriUVs)
		dfree(m_GenTriUVs);

	if(m_Verts)
		dfree(m_Verts);

	if(m_FlatNodeList)
		dfree(m_FlatNodeList);

	if(m_DefNodes)
		dfree(m_DefNodes);

	if(m_Tris)
		dfree(m_Tris);

	if(m_Transforms)
		dfree(m_Transforms);

	if(m_VertexStartNum)
		dfree(m_VertexStartNum);

	if(m_TriStripWords)
		dfree(m_TriStripWords);

	if(m_TriStripDWords)
		dfree(m_TriStripDWords);

	if(m_TriStripTris)
		dfree(m_TriStripTris);
}


ModelNode* Model::FindNode(char *pName, DDWORD *pIndex)
{
	DDWORD i;

	for(i=0; i < m_nTransforms; i++)
	{
		if(stricmp(m_FlatNodeList[i]->m_pName, pName) == 0)
		{
			if(pIndex)
				*pIndex = i;

			return m_FlatNodeList[i];
		}
	}

	return NULL;
}


// Client 0x1cdeef0.
ModelNode* Model::FindParent(ModelNode *pNode, ModelNode *pRoot, DDWORD *pIndex)
{
	DDWORD i;
	ModelNode *pTest;

	for(i=0; i < pRoot->m_nChildren; i++)
	{
		if(&pRoot->m_Children[i] == pNode)
		{
			if(pIndex)
				*pIndex = i;

			return pRoot;
		}

		pTest = FindParent(pNode, &pRoot->m_Children[i], pIndex);
		if(pTest)
			return pTest;
	}

	return NULL;
}


// Client 0x1cdef60. Moves the rotation of a node to its children.
void Model::UnrotateAnimNode(ModelAnim *pAnim, AnimNode *pAnimNode)
{
	DDWORD i;
	DMatrix mat;
	NodeKeyFrame *pKey;

	for(i=0; i < pAnim->m_KeyFrames.GetSize(); i++)
	{
		pKey = &pAnimNode->m_KeyFrames[i];
		model_GetRotation(pKey->m_Quaternion, &mat);
		model_ApplyMatrixToKeyframes(pAnimNode, mat, i);

		quat_Init(pKey->m_Quaternion);
	}
}


// Client 0x1cdf130. Applies a matrix to one key frame of a node, and to the
// same key frame of its children.
void model_ApplyMatrixToKeyframes(AnimNode *pNode, DMatrix mat, DDWORD iKey)
{
	DDWORD i;
	DMatrix mNode, mOut;
	DVector vPos, vRight, vUp, vForward;
	NodeKeyFrame *pKey;

	model_GetRotation(pNode->m_KeyFrames[iKey].m_Quaternion, &mNode);
	MatMul(&mOut, &mat, &mNode);
	model_SetRotation(pNode->m_KeyFrames[iKey].m_Quaternion, &mOut);

	for(i=0; i < pNode->m_pNode->m_nChildren; i++)
	{
		pKey = &pNode->m_Children[i].m_KeyFrames[iKey];

		model_GetRotation(pKey->m_Quaternion, &mNode);
		MatMul(&mOut, &mNode, &mat);
		model_SetRotation(pKey->m_Quaternion, &mOut);

		vPos.x = mNode.m[0][0] * pKey->m_Translation.x;
		vPos.y = mNode.m[1][0] * pKey->m_Translation.x;
		vPos.z = mNode.m[2][0] * pKey->m_Translation.x;
		vPos.x += mNode.m[0][1] * pKey->m_Translation.y;
		vPos.y += mNode.m[1][1] * pKey->m_Translation.y;
		vPos.z += mNode.m[2][1] * pKey->m_Translation.y;
		vPos.x += mNode.m[0][2] * pKey->m_Translation.z;
		vPos.y += mNode.m[1][2] * pKey->m_Translation.z;
		vPos.z += mNode.m[2][2] * pKey->m_Translation.z;
		mOut.GetBasisVectors(&vRight, &vUp, &vForward);
		pKey->m_Translation.x = VEC_DOT(vPos, vRight);
		pKey->m_Translation.y = VEC_DOT(vPos, vUp);
		pKey->m_Translation.z = VEC_DOT(vPos, vForward);
	}
}


// Client 0x1cdf300.
void Model::UnrotateNode(ModelNode *pNode)
{
	DDWORD i;

	for(i=0; i < m_Anims.GetSize(); i++)
	{
		UnrotateAnimNode(m_Anims[i], m_Anims[i]->m_AnimNodes[pNode->m_NodeIndex]);
	}
}


// Client 0x1cdf350. Moves the translation of a node to its children.
void Model::UntranslateAnimNode(ModelAnim *pAnim, AnimNode *pAnimNode)
{
	DDWORD i, j;
	DMatrix mat;
	DVector vTrans, vOut;
	NodeKeyFrame *pKey, *pChildKey;

	for(i=0; i < pAnim->m_KeyFrames.GetSize(); i++)
	{
		pKey = &pAnimNode->m_KeyFrames[i];
		vTrans = pKey->m_Translation;
		model_GetRotation(pKey->m_Quaternion, &mat);
		MatVMul(&vOut, &mat, &vTrans);
		pKey->m_Translation.Init();

		for(j=0; j < pAnimNode->m_pNode->m_nChildren; j++)
		{
			pChildKey = &pAnimNode->m_Children[j].m_KeyFrames[i];
			VEC_ADD(pChildKey->m_Translation, pChildKey->m_Translation, vOut);
		}
	}
}


// Client 0x1cdf470.
void Model::UntranslateNode(ModelNode *pNode)
{
	DDWORD i;

	for(i=0; i < m_Anims.GetSize(); i++)
	{
		UntranslateAnimNode(m_Anims[i], m_Anims[i]->m_AnimNodes[pNode->m_NodeIndex]);
	}
}


// A node before and after RemoveNode changes the indices.
struct TransformMap
{
					TransformMap() {}
					TransformMap(DDWORD id, DDWORD iTransform)
					{
						m_ID = id;
						m_OldTransform = m_NewTransform = iTransform;
					}

	DDWORD			m_ID;				// +0x00 ModelNode::m_ID
	DDWORD			m_OldTransform;		// +0x04
	DDWORD			m_NewTransform;		// +0x08
};


// Client 0x1cdf4c0. Removes a node, and gives its children to its parent. It
// must not be the root node and must not have triangles or animated vertices.
BOOL Model::RemoveNode(ModelNode *pNode)
{
	DDWORD i, j, nodeIndex;
	AnimNode *pAnimNode, *pParentAnimNode, *pNewAnimNodes;
	ModelNode *pParent, *pNewNodes;
	CMoArray<TransformMap> tMap;
	TransformMap *pMap;

	if(!pNode || pNode == &m_RootNode || (pNode->m_Flags & ~MNODE_REMOVABLE))
		return FALSE;

	pParent = FindParent(pNode, &m_RootNode, &nodeIndex);
	if(!pParent)
		return FALSE;

	UntranslateNode(pNode);
	UnrotateNode(pNode);

	// Keep the old indices of the nodes.
	for(i=0; i < m_nNodes; i++)
	{
		m_FlatNodeList[i]->m_ID = (DBYTE)i;
		tMap.Append(TransformMap(m_FlatNodeList[i]->m_ID, m_FlatNodeList[i]->m_NodeIndex));
	}

	// The nodes of the animations.
	for(i=0; i < m_Anims.GetSize(); i++)
	{
		pAnimNode = m_Anims[i]->m_AnimNodes[pNode->m_NodeIndex];
		pParentAnimNode = m_Anims[i]->m_AnimNodes[pParent->m_NodeIndex];

		for(j=0; j < pNode->m_nChildren; j++)
			pAnimNode->m_Children[j].m_pParent = pParentAnimNode;

		pNewAnimNodes = (AnimNode*)dalloc((pParent->m_nChildren + pNode->m_nChildren) * sizeof(AnimNode));
		memcpy(pNewAnimNodes, pParentAnimNode->m_Children, pParent->m_nChildren * sizeof(AnimNode));
		memcpy(&pNewAnimNodes[pParent->m_nChildren], pAnimNode->m_Children, pNode->m_nChildren * sizeof(AnimNode));
		dfree(pParentAnimNode->m_Children);
		pParentAnimNode->m_Children = pNewAnimNodes;

		memmove(&pNewAnimNodes[nodeIndex], &pNewAnimNodes[nodeIndex+1],
			(pParent->m_nChildren + pNode->m_nChildren - (nodeIndex+1)) * sizeof(AnimNode));
	}

	// The nodes of the model.
	pNewNodes = (ModelNode*)dalloc((pParent->m_nChildren + pNode->m_nChildren) * sizeof(ModelNode));
	memcpy(pNewNodes, pParent->m_Children, pParent->m_nChildren * sizeof(ModelNode));
	memcpy(&pNewNodes[pParent->m_nChildren], pNode->m_Children, pNode->m_nChildren * sizeof(ModelNode));
	dfree(pParent->m_Children);
	pParent->m_Children = pNewNodes;

	pNode = &pNewNodes[nodeIndex];
	pParent->m_nChildren += pNode->m_nChildren;
	dfree(pNode->m_Children);
	pNode->m_Children = NULL;
	model_TermNode(pNode);

	memmove(&pParent->m_Children[nodeIndex], &pParent->m_Children[nodeIndex+1],
		(pParent->m_nChildren - (nodeIndex+1)) * sizeof(ModelNode));
	pParent->m_nChildren--;

	for(i=0; i < m_Anims.GetSize(); i++)
		model_SetNodePointers(&m_RootNode, &m_Anims[i]->m_RootNode);

	model_SetupFlatNodeList(this);
	model_SetupDefNodeList(this);
	model_SetupTransforms(this);

	for(i=0; i < m_Anims.GetSize(); i++)
	{
		model_SetupAnimNodeList(this, m_Anims[i]);
		model_SetupAnimDefNodeList(this, m_Anims[i]);
	}

	// Change the indices of the vertices and the triangles.
	for(i=0; i < m_nNodes; i++)
	{
		pMap = model_FindTransformMapByNode(tMap, m_FlatNodeList[i]);
		if(pMap)
			pMap->m_NewTransform = m_FlatNodeList[i]->m_NodeIndex;
	}

	for(i=0; i < m_nVerts; i++)
	{
		pMap = model_FindTransformMapByOld(tMap, m_Verts[i].m_iNode);
		if(pMap)
			m_Verts[i].m_iNode = (DBYTE)pMap->m_NewTransform;
	}

	for(i=0; i < m_nTris; i++)
	{
		pMap = model_FindTransformMapByOld(tMap, m_Tris[i].m_iNode);
		if(pMap)
			m_Tris[i].m_iNode = (DBYTE)pMap->m_NewTransform;
	}

	return TRUE;
}


// Client 0x1cdf960.
TransformMap* model_FindTransformMapByNode(CMoArray<TransformMap> &tMap, ModelNode *pNode)
{
	DDWORD i;

	for(i=0; i < tMap.GetSize(); i++)
	{
		if(tMap[i].m_ID == pNode->m_ID)
			return &tMap[i];
	}

	return NULL;
}


// Client 0x1cdf9a0.
TransformMap* model_FindTransformMapByOld(CMoArray<TransformMap> &tMap, DDWORD iOld)
{
	DDWORD i;

	for(i=0; i < tMap.GetSize(); i++)
	{
		if(tMap[i].m_OldTransform == iOld)
			return &tMap[i];
	}

	return NULL;
}


// Client 0x1cdf9e0.
void model_SetNodePointers(ModelNode *pNode, AnimNode *pAnimNode)
{
	DDWORD i;

	pAnimNode->m_pNode = pNode;
	for(i=0; i < pNode->m_nChildren; i++)
		model_SetNodePointers(&pNode->m_Children[i], &pAnimNode->m_Children[i]);
}


// Client 0x1cdfa30.
BOOL Model::RemoveRemovableNodes()
{
	DDWORD i;
	ModelNode *pNode;

	for(i=0; i < m_nNodes; i++)
	{
		pNode = m_FlatNodeList[i];
		if(pNode != &m_RootNode && (pNode->m_Flags & MNODE_REMOVABLE))
		{
			if(!RemoveNode(pNode))
				return FALSE;

			// Start again.
			i = (DDWORD)-1;
		}
	}

	return TRUE;
}


// Client 0x1cdfa80. Adds an animation with one key frame that does not move
// the nodes.
BOOL Model::AddAnim(char *pName)
{
	AnimKeyFrame key;
	ModelAnim *pAnim;

	pAnim = new ModelAnim;
	m_Anims.Append(pAnim);
	pAnim->m_pName = model_AddString(this, pName);
	key.m_Time = 1;
	pAnim->m_KeyFrames.Append(key);
	pAnim->m_AnimTime = 1;

	if(!model_CreateAnimNodes(this, pAnim, &m_RootNode, &pAnim->m_RootNode, NULL))
		return FALSE;

	model_SetupAnimNodeList(this, pAnim);
	model_SetupAnimDefNodeList(this, pAnim);
	model_GetAnimBounds(this, pAnim, &pAnim->m_vMin, &pAnim->m_vMax);
	pAnim->m_vDims = (pAnim->m_vMax - pAnim->m_vMin) * 0.5f;
	return TRUE;
}


// Client 0x1cdfce0. For AddAnim: a node and the nodes below it.
BOOL model_CreateAnimNodes(Model *pModel, ModelAnim *pAnim, ModelNode *pNode, AnimNode *pAnimNode, AnimNode *pParent)
{
	DDWORD i;

	if(pNode->m_Flags & MNODE_DEFORMATION)
		return FALSE;

	pAnimNode->m_pDefVertexData = NULL;
	pAnimNode->m_pNode = pNode;
	pAnimNode->m_pAnim = pAnim;
	pAnimNode->m_pParent = pParent;

	pAnimNode->m_KeyFrames = (NodeKeyFrame*)dalloc(sizeof(NodeKeyFrame));
	pAnimNode->m_KeyFrames->m_Translation.Init();
	quat_Init(pAnimNode->m_KeyFrames->m_Quaternion);

	pAnimNode->m_Children = (AnimNode*)dalloc_z(pNode->m_nChildren * sizeof(AnimNode));
	for(i=0; i < pNode->m_nChildren; i++)
	{
		if(!model_CreateAnimNodes(pModel, pAnim, &pNode->m_Children[i], &pAnimNode->m_Children[i], pAnimNode))
			return FALSE;
	}

	return TRUE;
}


void Model::ConvertRotations()
{
	DDWORD i;

	for(i=0; i < m_Anims.GetSize(); i++)
	{
		model_ConvertRotations(m_Anims[i], &m_Anims[i]->m_RootNode);
	}
}


// Server 0x10015758. For ConvertRotations: a node and the nodes below
// it.
void model_ConvertRotations(ModelAnim *pAnim, AnimNode *pNode)
{
	DDWORD i;
	float *pQuat;
	DMatrix mat;

	for(i=0; i < pAnim->m_KeyFrames.GetSize(); i++)
	{
		pQuat = pNode->m_KeyFrames[i].m_Quaternion;
		model_QuatToMatrix(pQuat, &mat);
		quat_ConvertFromMatrix(pQuat, mat.m);
	}

	for(i=0; i < pNode->m_pNode->m_nChildren; i++)
	{
		model_ConvertRotations(pAnim, &pNode->m_Children[i]);
	}
}


ModelAnim* Model::FindAnim(char *pName, DDWORD *pIndex)
{
	ModelAnim *pAnim;
	DDWORD i;

	for(i=0; i < m_Anims.GetSize(); i++)
	{
		pAnim = m_Anims[i];
		if(stricmp(pAnim->m_pName, pName) == 0)
		{
			if(pIndex)
				*pIndex = i;

			return pAnim;
		}
	}

	return NULL;
}


// Server 0x1001592c. Calculates the transform of the NormalRef command.
void model_SetupNormalRef(Model *pModel)
{
	ModelAnim *pAnim;
	DMatrix mIdentity, mNode;

	pAnim = pModel->m_Anims[pModel->m_iNormalRefAnim];
	mIdentity.Identity();
	model_GetNodeTransform(pModel, pAnim, pAnim, 0, 0, 0.0f,
		pModel->m_iNormalRefNode, &mIdentity, &mNode);
	model_InvertTransform(&mNode, &pModel->m_NormalRefTransform);
	pModel->m_bNormalRefValid = TRUE;
}


// Reads the settings of the command string of the model.
void Model::ParseCommandString()
{
	ConParse parse;

	m_bNormalRefValid = FALSE;
	m_iNormalRefNode = (DDWORD)-1;
	m_iNormalRefAnim = (DDWORD)-1;

	if(!m_CommandString)
		return;

	parse.Init(m_CommandString);
	while(parse.Parse())
	{
		if(parse.m_nArgs == 2)
		{
			if(stricmp("LODSTARTDIST", parse.m_Args[0]) == 0)
				m_LODStartDist = (float)atof(parse.m_Args[1]);
			else if(stricmp("LODINCREMENT", parse.m_Args[0]) == 0)
				m_LODIncrement = (float)atof(parse.m_Args[1]);
			else if(stricmp("LODMAXDIST", parse.m_Args[0]) == 0)
				m_LODMaxDist = (float)atof(parse.m_Args[1]);
			else if(stricmp("MIPMAPDISTADD", parse.m_Args[0]) == 0)
				m_MipmapDistAdd = (float)atof(parse.m_Args[1]);
			else if(stricmp("DrawIndexedDist", parse.m_Args[0]) == 0)
				m_DrawIndexedDist = (float)atof(parse.m_Args[1]);
		}
		else if(parse.m_nArgs >= 3)
		{
			if(stricmp("NormalRef", parse.m_Args[0]) == 0)
			{
				m_bNormalRefValid = FALSE;
				m_iNormalRefNode = (DDWORD)-1;
				if(FindNode(parse.m_Args[1], &m_iNormalRefNode))
				{
					m_iNormalRefAnim = (DDWORD)-1;
					if(FindAnim(parse.m_Args[2], &m_iNormalRefAnim))
						model_SetupNormalRef(this);
				}
			}
		}
	}
}


void ModelNode::SetParents(DDWORD iParent)
{
	DDWORD i;

	m_iParent = iParent;
	for(i=0; i < m_nChildren; i++)
	{
		m_Children[i].SetParents(m_FlatIndex);
	}
}


// Client 0x1ce0530. The place between two key frames of a model is in the
// model. (Nothing calls these three. The names are ours.)
BOOL ModelFrameRef::IsValid()
{
	if(!m_pModel)
		return FALSE;
	if(m_iPrevAnim >= m_pModel->m_Anims.GetSize() || m_iCurAnim >= m_pModel->m_Anims.GetSize())
		return FALSE;
	if(m_iPrevFrame >= m_pModel->m_Anims[m_iPrevAnim]->m_KeyFrames.GetSize())
		return FALSE;
	if(m_iCurFrame >= m_pModel->m_Anims[m_iCurAnim]->m_KeyFrames.GetSize())
		return FALSE;
	return m_Percent >= 0.0f && m_Percent <= 1.0f;
}


// Client 0x1ce05a0.
ModelAnim* ModelFrameRef::GetPrevAnim()
{
	return m_pModel->m_Anims[m_iPrevAnim];
}


// Client 0x1ce05b0.
ModelAnim* ModelFrameRef::GetCurAnim()
{
	return m_pModel->m_Anims[m_iCurAnim];
}


// Client 0x1ce0a10. The half size of a box around the origin.
void model_GetDimsFromBounding(DVector *pMin, DVector *pMax, DVector *pDims)
{
	DVector vMin;

	pDims->x = MODEL_ABS(pMax->x);
	pDims->y = MODEL_ABS(pMax->y);
	pDims->z = MODEL_ABS(pMax->z);
	vMin.x = MODEL_ABS(pMin->x);
	vMin.y = MODEL_ABS(pMin->y);
	vMin.z = MODEL_ABS(pMin->z);

	if(pDims->x < vMin.x)
		pDims->x = vMin.x;
	if(pDims->y < vMin.y)
		pDims->y = vMin.y;
	if(pDims->z < vMin.z)
		pDims->z = vMin.z;
}


// ------------------------------------------------------------------ //
// Functions.
// ------------------------------------------------------------------ //

// Client 0x434270, server 0x1001365d. Copies the texture coordinates
// of the triangles to their vertices. A LOD vertex gets the ones of
// the vertex that it replaces.
void model_SetupVertexUVs(Model *pModel)
{
	DDWORD i, j;
	UVPair *pUV;
	D_WORD *pIndex;

	pUV = (UVPair*)pModel->m_TriUVs;
	for(i=0; i < pModel->m_nTris; i++)
	{
		pIndex = pModel->m_Tris[i].m_Indices;
		for(j=0; j < 3; j++)
		{
			pModel->m_Verts[*pIndex].m_u = pUV->u;
			pModel->m_Verts[*pIndex].m_v = pUV->v;
			pUV++;
			pIndex++;
		}
	}

	for(i=pModel->m_nNormalVerts; i < pModel->m_nVerts; i++)
	{
		pModel->m_Verts[i].m_u = pModel->m_Verts[pModel->m_Verts[i].m_Replacements[0]].m_u;
		pModel->m_Verts[i].m_v = pModel->m_Verts[pModel->m_Verts[i].m_Replacements[0]].m_v;
	}
}


// Client 0x434370, server 0x1001371c. Loads a model from a stream.
Model* model_Load(DStream *pStream)
{
	Model *pModel;

	pModel = model_Create();
	if(!model_LoadFile(pModel, pStream))
	{
		model_Delete(pModel);
		return NULL;
	}

	if(pStream->ErrorStatus() != DE_OK)
	{
		model_Delete(pModel);
		return NULL;
	}

	g_ModelGeometryMemory += pModel->m_GeometryMemory;
	g_ModelAnimationMemory += pModel->m_AnimationMemory;
	return pModel;
}


// Client 0x4343e0, server 0x10013763.
// VEC_MAG (not (float)sqrt(VEC_MAGSQR)) gives the late radius store.
// NEAR: three scale-1 lea instructions have base and index swapped (the
// m_Anims[i].m_vDims and m_Verts[i] addresses) in both images. Tried:
// (p + i)->, i[p], an int index.
BOOL model_LoadFile(Model *pModel, DStream *pStream)
{
	char fileType[128];
	char commandString[512];
	DDWORD i, nAnims, bConvert;
	ModelAnim *pAnim;
	D_WORD triIndex;

	if(!model_FindChunk(pStream, "Header"))
		return FALSE;

	pStream->ReadString(fileType, sizeof(fileType));
	if(strcmp(fileType, "MonolithExport Model File v6") != 0)
		return FALSE;

	pStream->ReadString(commandString, sizeof(commandString));
	pModel->m_CommandString = model_AddString(pModel, commandString);
	pModel->ParseCommandString();

	// The geometry.
	if(!model_FindChunk(pStream, "Geometry"))
		return FALSE;

	pStream->Read(&pModel->m_vMin, sizeof(DVector));
	pStream->Read(&pModel->m_vMax, sizeof(DVector));
	model_LoadGeometry(pModel, pStream);

	// The nodes.
	if(!model_FindChunk(pStream, "Nodes"))
		return FALSE;

	model_LoadNode(pModel, &pModel->m_RootNode, pStream);
	model_SetupFlatNodeList(pModel);
	model_SetupDefNodeList(pModel);
	model_SetupTransforms(pModel);

	// The animations.
	if(!model_FindChunk(pStream, "Animation"))
		return FALSE;

	pStream->Read(&nAnims, 4);
	if(!pModel->m_Anims.SetSizeInit2(nAnims, NULL))
		return FALSE;

	pModel->m_AnimationMemory += nAnims * sizeof(ModelAnim);

	for(i=0; i < pModel->m_Anims.GetSize(); i++)
	{
		pAnim = new ModelAnim;
		pModel->m_Anims[i] = pAnim;
		if(!pAnim)
			return FALSE;

		if(!model_LoadAnim(pModel, pAnim, pStream))
			return FALSE;

		model_SetupAnimNodeList(pModel, pAnim);
		model_SetupAnimDefNodeList(pModel, pAnim);
	}

	pModel->m_GenTriUVs = (ModelTriUVs*)dalloc(pModel->m_nTris * sizeof(ModelTriUVs));
	pModel->m_GeometryMemory += pModel->m_nTris * sizeof(ModelTriUVs);
	model_CalcTriUVs(pModel, 0, 0);

	// The box and the radius of all the animations.
	VEC_SET(pModel->m_vMin, 200.0f, 200.0f, 200.0f);
	VEC_SET(pModel->m_vMax, -200.0f, -200.0f, -200.0f);
	for(i=0; i < pModel->m_Anims.GetSize(); i++)
	{
		pAnim = pModel->m_Anims[i];
		VEC_MIN(pModel->m_vMin, pModel->m_vMin, pAnim->m_vMin);
		VEC_MAX(pModel->m_vMax, pModel->m_vMax, pAnim->m_vMax);
	}

	if(VEC_MAGSQR(pModel->m_vMin) > VEC_MAGSQR(pModel->m_vMax))
		pModel->m_Radius = VEC_MAG(pModel->m_vMin);
	else
		pModel->m_Radius = VEC_MAG(pModel->m_vMax);

	// The dimensions of the animations.
	if(model_FindChunk(pStream, "AnimDims"))
	{
		for(i=0; i < pModel->m_Anims.GetSize(); i++)
		{
			pStream->Read(&pModel->m_Anims[i]->m_vDims, sizeof(DVector));
		}
	}

	// The triangle strips.
	if(model_FindChunk(pStream, "TriStrips"))
	{
		pStream->Read(&pModel->m_nTriStripWords, 4);
		pModel->m_TriStripWords = (D_WORD*)dalloc(pModel->m_nTriStripWords * sizeof(D_WORD));
		pStream->Read(pModel->m_TriStripWords, pModel->m_nTriStripWords * sizeof(D_WORD));

		pStream->Read(&pModel->m_nTriStripDWords, 4);
		pModel->m_TriStripDWords = (DDWORD*)dalloc(pModel->m_nTriStripDWords * sizeof(DDWORD));
		pStream->Read(pModel->m_TriStripDWords, pModel->m_nTriStripDWords * sizeof(DDWORD));

		pStream->Read(&pModel->m_nTriStripTris, 4);
		pModel->m_TriStripTris = (ModelTri**)dalloc(pModel->m_nTriStripTris * sizeof(ModelTri*));
		for(i=0; i < pModel->m_nTriStripTris; i++)
		{
			pStream->Read(&triIndex, 2);
			pModel->m_TriStripTris[i] = &pModel->m_Tris[triIndex];
		}

		for(i=0; i < pModel->m_nNormalVerts; i++)
		{
			pStream->Read(&pModel->m_Verts[i].m_u, 4);
			pStream->Read(&pModel->m_Verts[i].m_v, 4);
		}
	}

	// KISS: new. The rotations of an older file need a conversion.
	if(model_FindChunk(pStream, "TransformInfo"))
	{
		pStream->Read(&pModel->m_bFlipRoot, 4);
		pStream->Read(&bConvert, 4);
		if(bConvert)
			pModel->ConvertRotations();
	}
	else
	{
		pModel->m_bFlipRoot = 1;
		pModel->ConvertRotations();
	}

	// Again: the NormalRef command needs the nodes and the animations.
	pModel->ParseCommandString();

	pModel->m_Flags &= ~MODELFLAG_NODEFLAGS;
	for(i=0; i < pModel->m_nNodes; i++)
	{
		if(pModel->m_FlatNodeList[i]->m_Flags & 0x78)
		{
			pModel->m_Flags |= MODELFLAG_NODEFLAGS;
			break;
		}
	}

	model_SetupVertexUVs(pModel);
	return TRUE;
}


// Client 0x4348d0, server 0x10013ba2. Makes texture coordinates for
// the triangles from their position in one key frame: the front
// triangles (as seen down the Z axis) go to the left half of the
// texture, the back triangles to the right half.
// The full VEC_CROSS gives the shipped x87 code: the compiler keeps the
// four x and y edge values on the FPU stack and pops them after the
// z part (fstp st(0)). DVector pts[3] gives the order of the inline
// MatVMul products. Client: identical.
// NEAR (server): pTri is in a stack slot and the index pointers of the
// inner loops are in ebx; the shipped code has the opposite (register
// allocation). Tried: the order of the declarations.
void model_CalcTriUVs(Model *pModel, DDWORD iAnim, DDWORD iKey)
{
	ModelAnim *pAnim;
	AnimKeyFrame *pFrame;
	ModelTri *pTri, *pEnd;
	ModelVert *pVert;
	UVPair *pUV;
	DVector pts[3];
	BOOL bFront;
	DVector e1, e2, normal;
	float u, v;
	DDWORD i;

	pAnim = pModel->m_Anims[iAnim];
	pFrame = &pAnim->m_KeyFrames[iKey];
	model_SetupNodeTransforms(pModel, pAnim, pAnim, iKey, iKey, 0.0f, pModel->m_Transforms, NULL);

	pUV = (UVPair*)pModel->m_GenTriUVs;
	pEnd = &pModel->m_Tris[pModel->m_nTris];
	for(pTri=pModel->m_Tris; pTri < pEnd; pTri++)
	{
		for(i=0; i < 3; i++)
		{
			pVert = &pModel->m_Verts[pTri->m_Indices[i]];
			MatVMul(&pts[i], &pModel->m_Transforms[pVert->m_iNode], &pVert->m_Vec);
		}

		VEC_SUB(e1, pts[2], pts[0]);
		VEC_SUB(e2, pts[1], pts[0]);
		VEC_CROSS(normal, e1, e2);

		if(normal.z > 0.0f)
			bFront = TRUE;
		else
			bFront = FALSE;

		for(i=0; i < 3; i++)
		{
			v = (pts[i].y - pFrame->m_vMin.y) / (pFrame->m_vMax.y - pFrame->m_vMin.y);
			u = (pts[i].x - pFrame->m_vMin.x) / (pFrame->m_vMax.x - pFrame->m_vMin.x) * 0.5f;
			if(!bFront)
				u += 0.5f;

			pUV->u = (float)(DBYTE)(u * 255.0f);
			pUV->v = (float)(DBYTE)(v * 255.0f);
			pUV++;
		}
	}
}


// Client 0x434ad0, server 0x10013d26. The Geometry chunk.
// The count of the last loop is a local (the shipped code loads it one
// time and counts down), and pTri is set before pUV.
// NEAR (Client): two vtable loads in the first inner loop use eax and
// edx the other way around (register allocation).
// NEAR (server): the v clamp: the shipped code loads pUV->v and
// compares it with the constant kept on the FPU stack (fld; fcomp
// st(1)); ours compares the constant with memory (fcom). DCLAMP, two if
// statements, if / else if and the reverse operand order do not give
// the shipped code. Also tried (srv-near-5): an inline clamp helper
// that returns the value (?: or a return in each arm; for u and v or
// for v only: worse in both); a helper that clamps through a pointer
// (no change); the reverse operand order for v only or u only; the
// tests inverted (>=, <=) for v (no change). Retail also loads the v
// pointer before it stores u.
void model_LoadGeometry(Model *pModel, DStream *pStream)
{
	DDWORD i, j, size, nTris;
	ModelTri *pTri;
	UVPair *pUV;
	ModelVert *pVert;

	pStream->Read(&pModel->m_nLODs, 4);
	size = (pModel->m_nLODs + 1) * sizeof(D_WORD);
	pModel->m_VertexStartNum = (D_WORD*)dalloc(size);
	pModel->m_GeometryMemory += size;
	pStream->Read(pModel->m_VertexStartNum, size);

	// The triangles.
	pStream->Read(&pModel->m_nTris, 4);
	pModel->m_Tris = (ModelTri*)dalloc(pModel->m_nTris * sizeof(ModelTri));
	pModel->m_GeometryMemory += pModel->m_nTris * sizeof(ModelTri);
	// RETAIL BUG: m_GeometryMemory does not include the size of
	// m_TriUVs. The memory statistics of the model are too small.
	pModel->m_TriUVs = (ModelTriUVs*)dalloc(pModel->m_nTris * sizeof(ModelTriUVs));

	pTri = pModel->m_Tris;
	pUV = (UVPair*)pModel->m_TriUVs;
	for(i=0; i < pModel->m_nTris; i++)
	{
		for(j=0; j < 3; j++)
		{
			pStream->Read(&pUV->u, 4);
			pStream->Read(&pUV->v, 4);

			pUV->u = (pUV->u < 0.0001f) ? 0.0001f : ((pUV->u > 0.9999f) ? 0.9999f : pUV->u);
			pUV->v = (pUV->v < 0.0001f) ? 0.0001f : ((pUV->v > 0.9999f) ? 0.9999f : pUV->v);
			pUV++;
		}

		pStream->Read(&pTri->m_Indices[0], 2);
		pStream->Read(&pTri->m_Indices[1], 2);
		pStream->Read(&pTri->m_Indices[2], 2);
		pStream->Read(&pTri->m_Normal[0], 1);
		pStream->Read(&pTri->m_Normal[1], 1);
		pStream->Read(&pTri->m_Normal[2], 1);
		pTri++;
	}

	// The vertices.
	pStream->Read(&pModel->m_nVerts, 4);
	pStream->Read(&pModel->m_nNormalVerts, 4);
	pModel->m_Verts = (ModelVert*)dalloc(pModel->m_nVerts * sizeof(ModelVert));
	pModel->m_GeometryMemory += pModel->m_nVerts * sizeof(ModelVert);

	pVert = pModel->m_Verts;
	for(i=0; i < pModel->m_nVerts; i++)
	{
		pStream->Read(&pVert->m_Vec, sizeof(DVector));
		pStream->Read(&pVert->m_Normal[0], 1);
		pStream->Read(&pVert->m_Normal[1], 1);
		pStream->Read(&pVert->m_Normal[2], 1);
		pStream->Read(&pVert->m_iNode, 1);
		pStream->Read(&pVert->m_Replacements[0], 2);
		pStream->Read(&pVert->m_Replacements[1], 2);
		pVert++;
	}

	// Each triangle is in the node of its first vertex.
	nTris = pModel->m_nTris;
	pTri = pModel->m_Tris;
	for(i=0; i < nTris; i++)
	{
		pTri->m_iNode = pModel->m_Verts[pTri->m_Indices[0]].m_iNode;
		pTri++;
	}
}


// Client 0x434dc0, server 0x10013fb2. A node and its children (the
// Nodes chunk).
void model_LoadNode(Model *pModel, ModelNode *pNode, DStream *pStream)
{
	char name[500];
	DDWORD i, size;

	pStream->Read(&pNode->m_vMin, sizeof(DVector));
	pStream->Read(&pNode->m_vMax, sizeof(DVector));
	pStream->ReadString(name, sizeof(name));
	pNode->m_pName = model_AddString(pModel, name);

	pStream->Read(&pNode->m_NodeIndex, 2);
	pStream->Read(&pNode->m_Flags, 1);

	// RETAIL BUG: m_GeometryMemory does not include the size of
	// m_DefVertices. The memory statistics of the model are too small.
	pStream->Read(&pNode->m_nDefVertices, 4);
	pNode->m_DefVertices = (D_WORD*)dalloc(pNode->m_nDefVertices * sizeof(D_WORD));
	pStream->Read(pNode->m_DefVertices, pNode->m_nDefVertices * sizeof(D_WORD));

	pStream->Read(&pNode->m_nChildren, 4);
	size = pNode->m_nChildren * sizeof(ModelNode);
	pNode->m_Children = (ModelNode*)dalloc(size);
	pModel->m_GeometryMemory += size;
	memset(pNode->m_Children, 0, size);

	for(i=0; i < pNode->m_nChildren; i++)
	{
		model_LoadNode(pModel, &pNode->m_Children[i], pStream);
	}
}


// Client 0x434ef0, server 0x100140a0. An animation (the Animation
// chunk).
// VEC_MAG gives the late radius store, as in model_LoadFile.
BOOL model_LoadAnim(Model *pModel, ModelAnim *pAnim, DStream *pStream)
{
	char str[512];
	DDWORD i, nKeyFrames;
	AnimKeyFrame *pFrame;

	pStream->ReadString(str, sizeof(str));
	pAnim->m_pName = model_AddString(pModel, str);
	pStream->Read(&pAnim->m_AnimTime, 4);
	pStream->Read(&pAnim->m_vMin, sizeof(DVector));
	pStream->Read(&pAnim->m_vMax, sizeof(DVector));

	if(VEC_MAGSQR(pAnim->m_vMin) > VEC_MAGSQR(pAnim->m_vMax))
		pAnim->m_Radius = VEC_MAG(pAnim->m_vMin);
	else
		pAnim->m_Radius = VEC_MAG(pAnim->m_vMax);

	// The key frames.
	pStream->Read(&nKeyFrames, 4);
	pModel->m_AnimationMemory += nKeyFrames * sizeof(AnimKeyFrame);
	if(!pAnim->m_KeyFrames.SetSize(nKeyFrames))
		return FALSE;

	for(i=0; i < nKeyFrames; i++)
	{
		pFrame = &pAnim->m_KeyFrames[i];

		pStream->Read(&pFrame->m_Time, 4);
		pStream->Read(&pFrame->m_vMin, sizeof(DVector));
		pStream->Read(&pFrame->m_vMax, sizeof(DVector));
		pStream->ReadString(str, sizeof(str));
		pFrame->m_pString = model_AddString(pModel, str);
		pFrame->m_KeyType = 0;
	}

	// The dimensions of the first key frame (the AnimDims chunk can
	// change them).
	if(pAnim->m_KeyFrames.GetSize() != 0)
	{
		pFrame = &pAnim->m_KeyFrames[0];
		pAnim->m_vDims.x = DMAX(-pFrame->m_vMin.x, pFrame->m_vMax.x);
		pAnim->m_vDims.y = DMAX(-pFrame->m_vMin.y, pFrame->m_vMax.y);
		pAnim->m_vDims.z = DMAX(-pFrame->m_vMin.z, pFrame->m_vMax.z);
	}

	model_LoadAnimNode(pModel, pAnim, &pAnim->m_RootNode, NULL, &pModel->m_RootNode, pStream);
	return TRUE;
}


// Client 0x4350f0, server 0x1001425f. The track of a node and its
// children.
void model_LoadAnimNode(Model *pModel, ModelAnim *pAnim, AnimNode *pNode,
	AnimNode *pParent, ModelNode *pModelNode, DStream *pStream)
{
	DDWORD i, size;

	pNode->m_pAnim = pAnim;
	pNode->m_pNode = pModelNode;
	pNode->m_pParent = pParent;

	pNode->m_KeyFrames = (NodeKeyFrame*)dalloc(pAnim->m_KeyFrames.GetSize() * sizeof(NodeKeyFrame));
	for(i=0; i < pAnim->m_KeyFrames.GetSize(); i++)
	{
		pStream->Read(&pNode->m_KeyFrames[i], sizeof(NodeKeyFrame));
	}

	size = pNode->m_pNode->m_nDefVertices * pNode->m_pAnim->m_KeyFrames.GetSize() * 3;
	pNode->m_pDefVertexData = (DBYTE*)dalloc(size);
	pStream->Read(pNode->m_pDefVertexData, size);
	pStream->Read(&pNode->m_DefScale, sizeof(DVector));
	pStream->Read(&pNode->m_DefTranslation, sizeof(DVector));

	pModel->m_AnimationMemory += sizeof(AnimNode);
	pModel->m_AnimationMemory += pAnim->m_KeyFrames.GetSize() * sizeof(NodeKeyFrame) + size;

	if(pModelNode->m_nChildren)
	{
		pNode->m_Children = (AnimNode*)dalloc(pModelNode->m_nChildren * sizeof(AnimNode));
		memset(pNode->m_Children, 0, pModelNode->m_nChildren * sizeof(AnimNode));

		for(i=0; i < pModelNode->m_nChildren; i++)
		{
			model_LoadAnimNode(pModel, pAnim, &pNode->m_Children[i], pNode,
				&pModelNode->m_Children[i], pStream);
		}
	}
}


// Client 0x435270, server 0x1001438a. Goes to the data of a chunk.
// A chunk is its name, then the position of the next chunk (-1 after
// the last one).
BOOL model_FindChunk(DStream *pStream, char *pName)
{
	char chunkName[256];
	DDWORD nextChunk;

	pStream->SeekTo(0);
	while(1)
	{
		pStream->ReadString(chunkName, sizeof(chunkName));
		pStream->Read(&nextChunk, 4);

		if(strcmp(pName, chunkName) == 0)
			return TRUE;

		if(nextChunk == (DDWORD)-1)
			break;

		pStream->SeekTo(nextChunk);
	}

	return FALSE;
}


// Client 0x1ce1cb0. Reads the half size of a model file, and does not load the
// model. Without the chunk, it is the size of the first animation.
D_WORD model_LoadDims(DStream *pStream, DVector *pDims)
{
	DDWORD nCount;
	DVector vMin, vMax;
	char name[500];

	if(!pStream || !pDims)
		return FALSE;

	if(model_FindChunk(pStream, "Dimensions"))
	{
		pStream->Read(&pDims->x, 4);
		pStream->Read(&pDims->y, 4);
		pStream->Read(&pDims->z, 4);
		return TRUE;
	}

	if(model_FindChunk(pStream, "Animation"))
	{
		pStream->Read(&nCount, sizeof(nCount));
		if(nCount)
		{
			pStream->ReadString(name, sizeof(name));
			pStream->Read(&nCount, sizeof(nCount));
			pStream->Read(&vMin, sizeof(vMin));
			pStream->Read(&vMin, sizeof(vMin));
			pStream->Read(&nCount, sizeof(nCount));
			if(nCount)
			{
				pStream->Read(&nCount, sizeof(nCount));
				pStream->Read(&vMin, sizeof(vMin));
				pStream->Read(&vMax, sizeof(vMax));
				model_GetDimsFromBounding(&vMin, &vMax, pDims);
				return TRUE;
			}
		}
	}

	return FALSE;
}


// Server 0x10016bd4.
Model* model_Create()
{
	return new Model;
}


// Server 0x10016bee.
void model_Delete(Model *pModel)
{
	if(pModel)
	{
		g_ModelGeometryMemory -= pModel->m_GeometryMemory;
		g_ModelAnimationMemory -= pModel->m_AnimationMemory;
		delete pModel;
	}
}


// Client 0x435530, server 0x100145bf.
void model_TermNode(ModelNode *pNode)
{
	DDWORD i;

	if(pNode->m_DefVertices)
	{
		dfree(pNode->m_DefVertices);
		pNode->m_DefVertices = NULL;
	}

	pNode->m_nDefVertices = 0;

	if(pNode->m_Children)
	{
		for(i=0; i < pNode->m_nChildren; i++)
			model_TermNode(&pNode->m_Children[i]);

		dfree(pNode->m_Children);
	}
}


// Client 0x435590, server 0x1001460a.
void model_TermAnimNode(AnimNode *pNode)
{
	DDWORD i;

	if(pNode->m_KeyFrames)
	{
		dfree(pNode->m_KeyFrames);
		pNode->m_KeyFrames = NULL;
	}

	if(pNode->m_pDefVertexData)
	{
		dfree(pNode->m_pDefVertexData);
		pNode->m_pDefVertexData = NULL;
	}

	if(pNode->m_Children)
	{
		for(i=0; i < pNode->m_pNode->m_nChildren; i++)
			model_TermAnimNode(&pNode->m_Children[i]);

		dfree(pNode->m_Children);
		pNode->m_Children = NULL;
	}
}


// Client 0x435610, server 0x1001466e.
void model_SetupFlatNodeList(Model *pModel)
{
	DDWORD size, curIndex;

	if(pModel->m_FlatNodeList)
	{
		dfree(pModel->m_FlatNodeList);
		pModel->m_FlatNodeList = NULL;
	}

	pModel->m_nNodes = model_CountNodes(&pModel->m_RootNode, FALSE);
	size = pModel->m_nNodes * sizeof(ModelNode*);
	pModel->m_FlatNodeList = (ModelNode**)dalloc(size);
	pModel->m_GeometryMemory += size;

	curIndex = 0;
	model_FillFlatNodeList(pModel, &pModel->m_RootNode, &curIndex);

	pModel->m_nDWordNodes = pModel->m_nNodes / 4;
	if(pModel->m_nNodes % 4)
		pModel->m_nDWordNodes++;

	pModel->m_RootNode.SetParents((DDWORD)-1);
}


// Client 0x4356a0, server 0x100146e6.
DDWORD model_CountNodes(ModelNode *pNode, BOOL bDeformationOnly)
{
	DDWORD i, count;

	count = 1;
	if(bDeformationOnly && !(pNode->m_Flags & MNODE_DEFORMATION))
		count = 0;

	for(i=0; i < pNode->m_nChildren; i++)
		count += model_CountNodes(&pNode->m_Children[i], bDeformationOnly);

	return count;
}


// Client 0x435700, server 0x10014732.
void model_FillFlatNodeList(Model *pModel, ModelNode *pNode, DDWORD *pCurIndex)
{
	DDWORD i;

	pNode->m_NodeIndex = (D_WORD)*pCurIndex;
	pNode->m_FlatIndex = (D_WORD)*pCurIndex;
	pModel->m_FlatNodeList[*pCurIndex] = pNode;
	++(*pCurIndex);

	for(i=0; i < pNode->m_nChildren; i++)
		model_FillFlatNodeList(pModel, &pNode->m_Children[i], pCurIndex);
}


// Client 0x435760, server 0x10014781.
void model_SetupDefNodeList(Model *pModel)
{
	DDWORD size, curIndex;

	if(pModel->m_DefNodes)
	{
		dfree(pModel->m_DefNodes);
		pModel->m_DefNodes = NULL;
	}

	// The list has room for all the nodes, not only the ones with
	// MNODE_DEFORMATION.
	pModel->m_nDefNodes = model_CountNodes(&pModel->m_RootNode, TRUE);
	size = pModel->m_nNodes * sizeof(ModelNode*);
	pModel->m_DefNodes = (ModelNode**)dalloc(size);
	pModel->m_GeometryMemory += size;

	curIndex = 0;
	model_FillDefNodeList(pModel, &pModel->m_RootNode, &curIndex);
}


// Client 0x4357d0, server 0x100147e2.
void model_FillDefNodeList(Model *pModel, ModelNode *pNode, DDWORD *pCurIndex)
{
	DDWORD i;

	if(pNode->m_Flags & MNODE_DEFORMATION)
	{
		pModel->m_DefNodes[*pCurIndex] = pNode;
		++(*pCurIndex);
	}

	for(i=0; i < pNode->m_nChildren; i++)
		model_FillDefNodeList(pModel, &pNode->m_Children[i], pCurIndex);
}


// Client 0x435830, server 0x10014830.
void model_SetupAnimNodeList(Model *pModel, ModelAnim *pAnim)
{
	DDWORD size, curIndex;

	if(pAnim->m_AnimNodes)
	{
		dfree(pAnim->m_AnimNodes);
		pAnim->m_AnimNodes = NULL;
	}

	size = pModel->m_nNodes * sizeof(AnimNode*);
	pAnim->m_AnimNodes = (AnimNode**)dalloc(size);
	pModel->m_AnimationMemory += size;

	curIndex = 0;
	model_FillAnimNodeList(pAnim, &pAnim->m_RootNode, &curIndex);
}


// Client 0x435890, server 0x1001487d.
void model_FillAnimNodeList(ModelAnim *pAnim, AnimNode *pNode, DDWORD *pCurIndex)
{
	DDWORD i;

	pAnim->m_AnimNodes[*pCurIndex] = pNode;
	++(*pCurIndex);

	for(i=0; i < pNode->m_pNode->m_nChildren; i++)
		model_FillAnimNodeList(pAnim, &pNode->m_Children[i], pCurIndex);
}


// Client 0x4358f0, server 0x100148c6.
void model_SetupAnimDefNodeList(Model *pModel, ModelAnim *pAnim)
{
	DDWORD size, curIndex;

	if(pAnim->m_DefAnimNodes)
	{
		dfree(pAnim->m_DefAnimNodes);
		pAnim->m_DefAnimNodes = NULL;
	}

	size = pModel->m_nDefNodes * sizeof(AnimNode*);
	pAnim->m_DefAnimNodes = (AnimNode**)dalloc(size);
	pModel->m_AnimationMemory += size;

	curIndex = 0;
	model_FillAnimDefNodeList(pAnim, &pAnim->m_RootNode, &curIndex);
}


// Client 0x435950, server 0x10014913.
void model_FillAnimDefNodeList(ModelAnim *pAnim, AnimNode *pNode, DDWORD *pCurIndex)
{
	DDWORD i;

	if(pNode->m_pNode->m_Flags & MNODE_DEFORMATION)
	{
		pAnim->m_DefAnimNodes[*pCurIndex] = pNode;
		++(*pCurIndex);
	}

	for(i=0; i < pNode->m_pNode->m_nChildren; i++)
		model_FillAnimDefNodeList(pAnim, &pNode->m_Children[i], pCurIndex);
}


// Client 0x4359b0, server 0x10014964.
void model_SetupTransforms(Model *pModel)
{
	DDWORD size;

	if(pModel->m_Transforms)
	{
		dfree(pModel->m_Transforms);
		pModel->m_Transforms = NULL;
	}

	pModel->m_nTransforms = pModel->m_nNodes;
	size = pModel->m_nNodes * sizeof(DMatrix);
	pModel->m_Transforms = (DMatrix*)dalloc(size);
	pModel->m_AnimationMemory += size;
}


// Client 0x435a00, server 0x100149a6. Sets pMats (one for each node)
// to the transforms of the nodes at a time between two key frames.
void model_SetupNodeTransforms(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
	DDWORD iKey1, DDWORD iKey2, float t, DMatrix *pMats, NodeDefInfo *pDefInfo)
{
	DMatrix identity;

	Mat_Identity(&identity);

	g_iTransformKey1 = iKey1;
	g_iTransformKey2 = iKey2;
	g_TransformPercent = t;
	g_bFlipRoot = pModel->m_bFlipRoot;
	g_pTransformModel = pModel;

	model_SetupNodeTransform(&pAnim1->m_RootNode, &pAnim2->m_RootNode, &identity, pMats, pDefInfo);
}


// KISS server 0x100173b2. Changes the sign of the Z row. The client
// expands it.
inline void Model::FlipRoot(DMatrix *pMat)
{
	pMat->m[2][0] = -pMat->m[2][0];
	pMat->m[2][1] = -pMat->m[2][1];
	pMat->m[2][2] = -pMat->m[2][2];
	pMat->m[2][3] = -pMat->m[2][3];
}


// Client 0x435ad0, server 0x100149ec. Sets pMat to the transform of
// the node (the one of its parent, pParent, times its own) and the
// next ones to the ones of its children. Returns the matrix after
// the last child's.
// The parameter is the next free matrix; pMat keeps the matrix of this
// node. Then server.dll keeps the next matrix in the parameter slot
// (add [ebp+0x14],0x40), as retail: identical.
// NEAR (Client): Client.exe expands the first MatMul (the inline
// budget). Ours calls it: one more assigned dead local in this
// function is sufficient to expand it, thus the original source was
// a little larger. With the expansion, two differences stay: the
// operand order of one fmul in quat_Slerp, and the sums of the
// expanded MatMul (retail adds the products of columns 1 and 2 first,
// then column 0; ours adds column 2 and 0 first).
DMatrix* model_SetupNodeTransform(AnimNode *pNode1, AnimNode *pNode2, DMatrix *pParent, DMatrix *pNext, NodeDefInfo *pDefInfo)
{
	static NodeKeyFrame *pKey1, *pKey2;		// Client 0x48be18, 0x48bdfc
	static float quat[4];					// Client 0x48be34
	static DMatrix tempMat;					// Client 0x48be48
	DMatrix mat;
	NodeDefInfo tempInfo, *pInfo;
	DMatrix *pMat;
	DDWORD i;

	pKey1 = &pNode1->m_KeyFrames[g_iTransformKey1];
	pKey2 = &pNode2->m_KeyFrames[g_iTransformKey2];

	quat_Slerp((DRotation*)quat, (DRotation*)pKey1->m_Quaternion, (DRotation*)pKey2->m_Quaternion, g_TransformPercent);
	model_QuatToMatrix(quat, &mat);

	mat.m[0][3] = pKey1->m_Translation.x + (pKey2->m_Translation.x - pKey1->m_Translation.x) * g_TransformPercent;
	mat.m[1][3] = pKey1->m_Translation.y + (pKey2->m_Translation.y - pKey1->m_Translation.y) * g_TransformPercent;
	mat.m[2][3] = pKey1->m_Translation.z + (pKey2->m_Translation.z - pKey1->m_Translation.z) * g_TransformPercent;

	if(g_bFlipRoot)
	{
		g_bFlipRoot = FALSE;
		g_pTransformModel->FlipRoot(&mat);
	}

	pMat = pNext;
	MatMul(pMat, pParent, &mat);

	pNext++;

	// The vertices of a deformation node are bytes: scale and
	// translate them first.
	pInfo = pDefInfo ? pDefInfo : &tempInfo;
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
		pNext = model_SetupNodeTransform(&pNode1->m_Children[i], &pNode2->m_Children[i], pMat, pNext, pDefInfo);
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


// KISS client 0x1ce2cd0 (name ours; no caller). As
// model_SetupNodeTransforms, but the caller gives the start matrix.
void model_SetupNodeTransformsFrom(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
	DDWORD iKey1, DDWORD iKey2, float percent, DMatrix *pStart, DMatrix *pMats, NodeDefInfo *pDefInfo)
{
	g_iTransformKey1 = iKey1;
	g_iTransformKey2 = iKey2;
	g_TransformPercent = percent;
	g_bFlipRoot = pModel->m_bFlipRoot;
	g_pTransformModel = pModel;

	model_SetupNodeTransform(&pAnim1->m_RootNode, &pAnim2->m_RootNode, pStart, pMats, pDefInfo);
}


// KISS: the static has a destructor (server 0x100173e5). Name ours.
struct SlerpQuat
{
				~SlerpQuat()	{}
	float		q[4];
};


// Client 0x4362e0, server 0x10014d8f. The transform of one node at a
// time between two key frames: pMat is the transform of the model,
// pOut gets the transform of the node.
// NEAR: at the end of the loop, the shipped code loads
// g_iTransformKey2 before g_iTransformKey1 (two instructions). Tried:
// pKey2 before pKey1 in the else block, pKey2 = pKey1 in the if block
// (both worse).
void model_GetNodeTransform(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
	DDWORD iKey1, DDWORD iKey2, float t, DDWORD iNode, DMatrix *pMat, DMatrix *pOut)
{
	static NodeKeyFrame *pKey1, *pKey2;		// Client 0x48bdf8, 0x48be0c
	static SlerpQuat quat;					// Client 0x48bde8, KISS server 0x10049c00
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

		quat_Slerp((DRotation*)quat.q, (DRotation*)pKey1->m_Quaternion, (DRotation*)pKey2->m_Quaternion, g_TransformPercent);
		model_QuatToMatrix(quat.q, &nodeMat);

		nodeMat.m[0][3] = pKey1->m_Translation.x + (pKey2->m_Translation.x - pKey1->m_Translation.x) * g_TransformPercent;
		nodeMat.m[1][3] = pKey1->m_Translation.y + (pKey2->m_Translation.y - pKey1->m_Translation.y) * g_TransformPercent;
		nodeMat.m[2][3] = pKey1->m_Translation.z + (pKey2->m_Translation.z - pKey1->m_Translation.z) * g_TransformPercent;

		if(pModel->m_bFlipRoot && pNode1->m_pNode == &pModel->m_RootNode)
			pModel->FlipRoot(&nodeMat);

		MatMul(&temp, &nodeMat, &mat);
		MAT_COPY(mat, temp);

		pNode1 = pNode1->m_pParent;
		pNode2 = pNode2->m_pParent;
	}

	MatMul(pOut, pMat, &mat);
}


// KISS server 0x1001768b.
ModelAnim* model_FindAnim(Model *pModel, char *pName, DDWORD *pIndex)
{
	DDWORD i;

	for(i=0; i < pModel->m_Anims.GetSize(); i++)
	{
		if(stricmp(pModel->m_Anims[i]->m_pName, pName) == 0)
		{
			if(pIndex)
				*pIndex = i;

			return pModel->m_Anims[i];
		}
	}

	return NULL;
}


// KISS server 0x100176d8 (name ours).
char* model_GetAnimName(Model *pModel, DDWORD iAnim)
{
	if (pModel->m_Anims.GetSize() <= iAnim)
		return DNULL;

	return pModel->m_Anims[iAnim]->m_pName;
}


// Client 0x1ce3a50. Gives all of the key frames of the root node one position.
void model_SetAnimTrans(Model *pModel, ModelAnim *pAnim, DVector *pNewTrans)
{
	DDWORD i;

	for(i=0; i < pAnim->m_KeyFrames.GetSize(); i++)
	{
		VEC_COPY(pAnim->m_RootNode.m_KeyFrames[i].m_Translation, *pNewTrans);
	}

	model_GetAnimBounds(pModel, pAnim, &pAnim->m_vMin, &pAnim->m_vMax);
	VEC_MIN(pModel->m_vMin, pModel->m_vMin, pAnim->m_vMin);
	VEC_MAX(pModel->m_vMax, pModel->m_vMax, pAnim->m_vMax);
}


// Client 0x1ce3b50.
void model_OffsetAnimTrans(Model *pModel, ModelAnim *pAnim, DVector *pOffset)
{
	DDWORD i;

	for(i=0; i < pAnim->m_KeyFrames.GetSize(); i++)
	{
		VEC_ADD(pAnim->m_RootNode.m_KeyFrames[i].m_Translation, pAnim->m_RootNode.m_KeyFrames[i].m_Translation, *pOffset);
	}

	model_GetAnimBounds(pModel, pAnim, &pAnim->m_vMin, &pAnim->m_vMax);
	VEC_MIN(pModel->m_vMin, pModel->m_vMin, pAnim->m_vMin);
	VEC_MAX(pModel->m_vMax, pModel->m_vMax, pAnim->m_vMax);
}


// Client 0x1ce3c60. Turns the root node. pRot has the pitch, the yaw and the
// roll.
void model_RotateAnim(Model *pModel, ModelAnim *pAnim, DVector *pRot)
{
	DDWORD i;
	DMatrix mRot, mKey, mOut, mTemp;
	IC_Euler euler;
	float *pQuat;

	euler.m_Pitch = pRot->x;
	euler.m_Yaw = pRot->y;
	euler.m_Roll = pRot->z;
	euler.ToMatrix(&mRot);

	for(i=0; i < pAnim->m_KeyFrames.GetSize(); i++)
	{
		pQuat = pAnim->m_RootNode.m_KeyFrames[i].m_Quaternion;
		model_GetRotation(pQuat, &mKey);
		mRot.Mul(&mKey, &mTemp);
		mOut = mTemp;
		quat_ConvertFromMatrix(pQuat, mOut.m);
	}

	model_GetAnimBounds(pModel, pAnim, &pAnim->m_vMin, &pAnim->m_vMax);
}


// Client 0x1ce3f70. For model_RemoveKeyFrame: a node and the nodes below it.
void model_RemoveNodeKeyFrame(Model *pModel, AnimNode *pNode, DDWORD iKey)
{
	DDWORD i, nVerts;

	if(pNode->m_pDefVertexData)
	{
		nVerts = pNode->m_pNode->m_nDefVertices;
		memmove(&pNode->m_pDefVertexData[iKey * nVerts * 3],
			&pNode->m_pDefVertexData[(iKey+1) * nVerts * 3],
			(pNode->m_pAnim->m_KeyFrames.GetSize() - iKey - 1) * nVerts * 3);
	}

	memmove(&pNode->m_KeyFrames[iKey], &pNode->m_KeyFrames[iKey+1],
		(pNode->m_pAnim->m_KeyFrames.GetSize() - (iKey+1)) * sizeof(NodeKeyFrame));

	for(i=0; i < pNode->m_pNode->m_nChildren; i++)
		model_RemoveNodeKeyFrame(pModel, &pNode->m_Children[i], iKey);
}


// Client 0x1ce4030.
void model_RemoveKeyFrame(Model *pModel, DDWORD iAnim, DDWORD iKey)
{
	ModelAnim *pAnim;

	if(iAnim < pModel->m_Anims.GetSize())
	{
		pAnim = pModel->m_Anims[iAnim];
		if(iKey < pAnim->m_KeyFrames.GetSize())
		{
			model_RemoveNodeKeyFrame(pModel, &pAnim->m_RootNode, iKey);
			pAnim->m_KeyFrames.Remove(iKey);
		}
	}
}


// Client 0x1ce4140.
ModelNode* model_AllocNodes(DDWORD nNodes)
{
	ModelNode *pNodes;
	int i;

	pNodes = (ModelNode*)dalloc(nNodes * sizeof(ModelNode));
	memset(pNodes, 0, nNodes * sizeof(ModelNode));

	for(i=0; i < (int)nNodes; i++)
		pNodes[i].m_pName = g_EmptyString;

	return pNodes;
}


// Client 0x1ce4190. An older copy of Model::ParseCommandString.
void model_ParseCommandString(Model *pModel)
{
	char argBuffer[MODEL_MAXTOKENS*PARSE_MAXTOKENSIZE];
	char *args[MODEL_MAXTOKENS];
	char *pCommand;
	int nArgs;
	BOOL bMore;

	if(!pModel || !pModel->m_CommandString)
		return;

	pCommand = pModel->m_CommandString;
	do
	{
		bMore = cp_Parse(pCommand, &pCommand, argBuffer, args, &nArgs);
		if(nArgs == 2)
		{
			if(stricmp("LODSTARTDIST", args[0]) == 0)
				pModel->m_LODStartDist = (float)atof(args[1]);
			else if(stricmp("LODINCREMENT", args[0]) == 0)
				pModel->m_LODIncrement = (float)atof(args[1]);
			else if(stricmp("LODMAXDIST", args[0]) == 0)
				pModel->m_LODMaxDist = (float)atof(args[1]);
			else if(stricmp("MIPMAPDISTADD", args[0]) == 0)
				pModel->m_MipmapDistAdd = (float)atof(args[1]);
			else if(stricmp("DrawIndexedDist", args[0]) == 0)
				pModel->m_DrawIndexedDist = (float)atof(args[1]);
		}
	} while(bMore);
}


// Client 0x1ce42e0. Copies the texture coordinates of a model that has the
// same triangles.
D_WORD model_CopyTriUVs(Model *pDest, Model *pSrc)
{
	DDWORD i, nUVs;

	if(pDest->m_nTris != pSrc->m_nTris)
		return FALSE;

	nUVs = pSrc->m_nTris * 3;
	for(i=0; i < nUVs; i++)
	{
		((UVPair*)pDest->m_TriUVs)[i] = ((UVPair*)pSrc->m_TriUVs)[i];
	}

	return TRUE;
}


// Client 0x1ce4340.
BOOL model_IsSamePos(DVector *pPos1, DVector *pPos2)
{
	return fabs(pPos1->x - pPos2->x) < 0.001f &&
		fabs(pPos1->y - pPos2->y) < 0.001f &&
		fabs(pPos1->z - pPos2->z) < 0.001f;
}


// Client 0x1ce4390. The triangle with the three positions. pFirst gets the
// corner that has the first one.
ModelTri* model_FindTri(Model *pModel, DVector *pVerts, DVector *pPos1, DVector *pPos2, DVector *pPos3, int *pFirst)
{
	DDWORD i;
	int j;
	ModelTri *pTri;

	for(i=0; i < pModel->m_nTris; i++)
	{
		pTri = &pModel->m_Tris[i];
		for(j=0; j < 3; j++)
		{
			if(model_IsSamePos(&pVerts[pTri->m_Indices[j % 3]], pPos1) &&
				model_IsSamePos(&pVerts[pTri->m_Indices[(j+1) % 3]], pPos2) &&
				model_IsSamePos(&pVerts[pTri->m_Indices[(j+2) % 3]], pPos3))
			{
				*pFirst = j;
				return pTri;
			}
		}
	}

	return NULL;
}


// Client 0x1ce4490. Copies the texture coordinates of the triangles that are
// at the same place in the two models. Returns how many.
DDWORD model_MatchTriUVs(Model *pDest, Model *pSrc, ModelAnim *pDestAnim, ModelAnim *pSrcAnim)
{
	DDWORD i, iSrc, nMatches;
	DVector *pDestVerts, *pSrcVerts;
	ModelTri *pTri;
	int iFirst;

	model_SetupNodeTransforms(pDest, pDestAnim, pDestAnim, 0, 0, 0.0f, pDest->m_Transforms, NULL);
	model_SetupNodeTransforms(pSrc, pSrcAnim, pSrcAnim, 0, 0, 0.0f, pSrc->m_Transforms, NULL);

	nMatches = 0;
	pDestVerts = (DVector*)dalloc(pDest->m_nNormalVerts * sizeof(DVector));
	if(pDestVerts)
	{
		for(i=0; i < pDest->m_nNormalVerts; i++)
		{
			MatVMul_H(&pDestVerts[i], &pDest->m_Transforms[pDest->m_Verts[i].m_iNode], &pDest->m_Verts[i].m_Vec);
		}

		pSrcVerts = (DVector*)dalloc(pSrc->m_nNormalVerts * sizeof(DVector));
		if(pSrcVerts)
		{
			for(i=0; i < pSrc->m_nNormalVerts; i++)
			{
				MatVMul_H(&pSrcVerts[i], &pSrc->m_Transforms[pSrc->m_Verts[i].m_iNode], &pSrc->m_Verts[i].m_Vec);
			}

			for(i=0; i < pDest->m_nTris; i++)
			{
				pTri = &pDest->m_Tris[i];
				pTri = model_FindTri(pSrc, pSrcVerts, &pDestVerts[pTri->m_Indices[0]],
					&pDestVerts[pTri->m_Indices[1]], &pDestVerts[pTri->m_Indices[2]], &iFirst);
				if(pTri)
				{
					iSrc = pTri - pSrc->m_Tris;
					pDest->m_TriUVs[i].m_UVs[0] = pSrc->m_TriUVs[iSrc].m_UVs[iFirst % 3];
					pDest->m_TriUVs[i].m_UVs[1] = pSrc->m_TriUVs[iSrc].m_UVs[(iFirst+1) % 3];
					pDest->m_TriUVs[i].m_UVs[2] = pSrc->m_TriUVs[iSrc].m_UVs[(iFirst+2) % 3];
					nMatches++;
				}
			}

			dfree(pSrcVerts);
		}

		dfree(pDestVerts);
	}

	return nMatches;
}


// Client 0x1ce4810. Removes the key frames that are less than fTime seconds
// after the one in front of them. The last one stays.
void model_RemoveCloseKeyFrames(Model *pModel, DDWORD iAnim, float fTime)
{
	DDWORD i, dwTime, dwLast;
	ModelAnim *pAnim;

	dwTime = (DDWORD)(fTime * 1000.0f);
	if(dwTime == 0)
		return;

	pAnim = pModel->m_Anims[iAnim];
	if(pAnim->m_KeyFrames.GetSize() == 0)
		return;

	dwLast = pAnim->m_KeyFrames[0].m_Time;
	for(i=1; i < pAnim->m_KeyFrames.GetSize()-1; i++)
	{
		if(pAnim->m_KeyFrames[i].m_Time < dwLast + dwTime)
		{
			model_RemoveKeyFrame(pModel, iAnim, i);
			i--;
		}
		else
		{
			dwLast = pAnim->m_KeyFrames[i].m_Time;
		}
	}
}


// Client 0x1ce48b0.
void model_RemoveLODVertices(Model *pModel)
{
	ModelVert *pNewVerts;

	if(pModel->m_nVerts != pModel->m_nNormalVerts)
	{
		pNewVerts = (ModelVert*)dalloc(pModel->m_nNormalVerts * sizeof(ModelVert));
		memcpy(pNewVerts, pModel->m_Verts, pModel->m_nNormalVerts * sizeof(ModelVert));
		dfree(pModel->m_Verts);
		pModel->m_Verts = pNewVerts;
		pModel->m_nVerts = pModel->m_nNormalVerts;
	}

	pModel->m_nLODs = 0;
}


// Client 0x1ce4940. Copies an animation of a different model that has the same
// nodes.
BOOL model_CopyAnim(Model *pModel, ModelAnim *pDest, ModelAnim *pSrc)
{
	DDWORD i;

	pDest->Term();

	pDest->m_pName = model_AddString(pModel, pSrc->m_pName);
	pDest->m_AnimTime = pSrc->m_AnimTime;

	pDest->m_KeyFrames.SetSize(pSrc->m_KeyFrames.GetSize());
	for(i=0; i < pSrc->m_KeyFrames.GetSize(); i++)
	{
		pDest->m_KeyFrames[i] = pSrc->m_KeyFrames[i];
		pDest->m_KeyFrames[i].m_pString = model_AddString(pModel, pSrc->m_KeyFrames[i].m_pString);
	}

	VEC_COPY(pDest->m_vMin, pSrc->m_vMin);
	VEC_COPY(pDest->m_vMax, pSrc->m_vMax);
	VEC_COPY(pDest->m_vDims, pSrc->m_vDims);

	if(model_CopyAnimNode(pModel, &pModel->m_RootNode, pDest, &pDest->m_RootNode, NULL, &pSrc->m_RootNode))
	{
		model_SetupAnimNodeList(pModel, pDest);
		model_SetupAnimDefNodeList(pModel, pDest);
		return TRUE;
	}

	return FALSE;
}


// Client 0x1ce4a80. For model_CopyAnim: a node and the nodes below it.
BOOL model_CopyAnimNode(Model *pModel, ModelNode *pNode, ModelAnim *pAnim,
	AnimNode *pDest, AnimNode *pParent, AnimNode *pSrc)
{
	DDWORD i, size;

	*pDest = *pSrc;
	pDest->m_pNode = pNode;
	pDest->m_pAnim = pAnim;
	pDest->m_pParent = pParent;

	size = pNode->m_nDefVertices * pAnim->m_KeyFrames.GetSize() * 3;
	pDest->m_pDefVertexData = (DBYTE*)dalloc(size);
	memcpy(pDest->m_pDefVertexData, pSrc->m_pDefVertexData, size);

	size = pAnim->m_KeyFrames.GetSize() * sizeof(NodeKeyFrame);
	pDest->m_KeyFrames = (NodeKeyFrame*)dalloc(size);
	memcpy(pDest->m_KeyFrames, pSrc->m_KeyFrames, size);

	pDest->m_Children = (AnimNode*)dalloc_z(pSrc->m_pNode->m_nChildren * sizeof(AnimNode));
	for(i=0; i < pSrc->m_pNode->m_nChildren; i++)
	{
		if(!model_CopyAnimNode(pModel, &pNode->m_Children[i], pAnim, &pDest->m_Children[i], pDest, &pSrc->m_Children[i]))
			return FALSE;
	}

	return TRUE;
}


// Client 0x1ce4b90.
void model_SetAnimPointers(ModelAnim *pAnim, AnimNode *pNode)
{
	DDWORD i;

	pNode->m_pAnim = pAnim;
	for(i=0; i < pNode->m_pNode->m_nChildren; i++)
		model_SetAnimPointers(pAnim, &pNode->m_Children[i]);
}


// Client 0x1ce4bd0. Removes the first (most detailed) levels of detail. Each
// level replaces two vertices by one and has two triangles less.
// POSSIBLE RETAIL BUG: nothing frees pNewIndex.
void model_RemoveLODs(Model *pModel, DDWORD nLODs)
{
	DDWORD i, j, nTris, nNewVerts, iNew, iLODVert;
	DDWORD *pReplace, *pNewIndex;
	DBYTE *pUsed;
	ModelTri *pTri;
	ModelVert *pVert;
	D_WORD *pIndex;

	if(nLODs > pModel->m_nLODs)
		nLODs = pModel->m_nLODs;
	if(nLODs == 0)
		return;

	// The vertex that each vertex becomes.
	pReplace = (DDWORD*)dalloc(pModel->m_nVerts * sizeof(DDWORD));
	for(i=0; i < pModel->m_nVerts; i++)
		pReplace[i] = i;

	iLODVert = pModel->m_nNormalVerts + nLODs - 1;
	pVert = &pModel->m_Verts[iLODVert];
	i = nLODs;
	do
	{
		pReplace[pVert->m_Replacements[0]] = iLODVert;
		pReplace[pVert->m_Replacements[1]] = iLODVert;
		iLODVert--;
		pVert--;
		i--;
	} while(i);

	nTris = pModel->m_nTris;
	pTri = pModel->m_Tris;
	while(nTris--)
	{
		for(j=0; j < 3; j++)
			pTri->m_Indices[j] = (D_WORD)pReplace[pTri->m_Indices[j]];
		pTri++;
	}

	// The vertices that the other triangles and levels use.
	pUsed = (DBYTE*)dalloc_z(pModel->m_nVerts/8 + 1);
	pTri = &pModel->m_Tris[nLODs*2];
	nTris = pModel->m_nTris - nLODs*2;
	while(nTris--)
	{
		for(j=0; j < 3; j++)
			pUsed[pTri->m_Indices[j] >> 3] |= 1 << (pTri->m_Indices[j] & 7);
		pTri++;
	}
	for(i=pModel->m_nNormalVerts + nLODs; i < pModel->m_nVerts; i++)
		pUsed[i >> 3] |= 1 << (i & 7);

	// Remove the others.
	pNewIndex = (DDWORD*)dalloc(pModel->m_nVerts * sizeof(DDWORD));
	nNewVerts = 0;
	iNew = 0;
	for(i=0; i < pModel->m_nVerts; i++)
	{
		if(pUsed[i >> 3] & (1 << (i & 7)))
		{
			iNew = nNewVerts;
			pModel->m_Verts[nNewVerts] = pModel->m_Verts[i];
			nNewVerts++;
		}
		pNewIndex[i] = iNew;
	}
	pModel->m_nVerts = nNewVerts;

	pModel->m_nTris -= nLODs*2;
	memmove(pModel->m_Tris, &pModel->m_Tris[nLODs*2], pModel->m_nTris * sizeof(ModelTri));
	if(pModel->m_TriUVs)
		memmove(pModel->m_TriUVs, &pModel->m_TriUVs[nLODs*2], pModel->m_nTris * sizeof(ModelTriUVs));
	if(pModel->m_GenTriUVs)
		memmove(pModel->m_GenTriUVs, &pModel->m_GenTriUVs[nLODs*2], pModel->m_nTris * sizeof(ModelTriUVs));

	// POSSIBLE RETAIL BUG: the size is not in bytes, so half of the table moves.
	memmove(pModel->m_VertexStartNum, &pModel->m_VertexStartNum[nLODs], pModel->m_nLODs - nLODs);
	for(i=0; i < pModel->m_nLODs - nLODs; i++)
		pModel->m_VertexStartNum[i] = (D_WORD)pNewIndex[pModel->m_VertexStartNum[i]];

	pModel->m_nLODs -= nLODs;
	pModel->m_nNormalVerts = pModel->m_nVerts - pModel->m_nLODs;
	for(i=pModel->m_nNormalVerts; i < pModel->m_nVerts; i++)
	{
		pModel->m_Verts[i].m_Replacements[0] = (D_WORD)pNewIndex[pReplace[pModel->m_Verts[i].m_Replacements[0]]];
		pModel->m_Verts[i].m_Replacements[1] = (D_WORD)pNewIndex[pReplace[pModel->m_Verts[i].m_Replacements[1]]];
	}

	nTris = pModel->m_nTris;
	pTri = pModel->m_Tris;
	while(nTris--)
	{
		for(j=0; j < 3; j++)
			pTri->m_Indices[j] = (D_WORD)pNewIndex[pTri->m_Indices[j]];
		pTri++;
	}

	dfree(pUsed);
	dfree(pReplace);
}


// Client 0x1ce3390. Moves the animated vertices to a time between two key
// frames.
void model_SetupDefVertices(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
	DDWORD iKey1, DDWORD iKey2, float t)
{
	DDWORD i, nVerts;
	int fixedT, x, y, z;
	AnimNode *pNode1, *pNode2;
	ModelNode *pModelNode;
	DBYTE *pData1, *pData2;
	D_WORD *pIndex;
	ModelVert *pVert;
	DVector v1, v2, vDelta;

	for(i=0; i < pModel->m_nDefNodes; i++)
	{
		fixedT = (int)(t * 16384.0f);

		pNode1 = pAnim1->m_DefAnimNodes[i];
		pNode2 = pAnim2->m_DefAnimNodes[i];
		pModelNode = pNode1->m_pNode;

		nVerts = pModelNode->m_nDefVertices;
		pData1 = &pNode1->m_pDefVertexData[iKey1 * nVerts * 3];
		pData2 = &pNode2->m_pDefVertexData[iKey2 * pNode2->m_pNode->m_nDefVertices * 3];
		pIndex = pModelNode->m_DefVertices;

		if(pAnim1 == pAnim2)
		{
			while(nVerts--)
			{
				pVert = &pModel->m_Verts[*pIndex];

				x = (int)(pData2[0] - pData1[0]) * fixedT + ((int)pData1[0] << 14);
				pVert->m_Vec.x = (float)x * (1.0f / 16384.0f);
				y = (int)(pData2[1] - pData1[1]) * fixedT + ((int)pData1[1] << 14);
				pVert->m_Vec.y = (float)y * (1.0f / 16384.0f);
				z = (int)(pData2[2] - pData1[2]) * fixedT + ((int)pData1[2] << 14);
				pVert->m_Vec.z = (float)z * (1.0f / 16384.0f);

				pIndex++;
				pData1 += 3;
				pData2 += 3;
			}
		}
		else
		{
			// The two animations can have different scales.
			while(nVerts--)
			{
				pVert = &pModel->m_Verts[*pIndex];

				v1.x = pData1[0] * pNode1->m_DefScale.x + pNode1->m_DefTranslation.x;
				v1.y = pData1[1] * pNode1->m_DefScale.y + pNode1->m_DefTranslation.y;
				v1.z = pData1[2] * pNode1->m_DefScale.z + pNode1->m_DefTranslation.z;
				v2.x = pData2[0] * pNode2->m_DefScale.x + pNode2->m_DefTranslation.x;
				v2.y = pData2[1] * pNode2->m_DefScale.y + pNode2->m_DefTranslation.y;
				v2.z = pData2[2] * pNode2->m_DefScale.z + pNode2->m_DefTranslation.z;
				pVert->m_Vec = v1 + (v2 - v1) * t;

				pIndex++;
				pData1 += 3;
				pData2 += 3;
			}
		}
	}
}


// Client 0x1ce3640. Adds the vertices at a time to a box.
void model_AddFrameBounds(Model *pModel, ModelAnim *pAnim, DDWORD iKey1, DDWORD iKey2,
	float t, DVector *pMin, DVector *pMax)
{
	DDWORD i;
	ModelVert *pVert;
	DVector vPos;

	model_SetupNodeTransforms(pModel, pAnim, pAnim, iKey1, iKey2, t, pModel->m_Transforms, NULL);
	model_SetupDefVertices(pModel, pAnim, pAnim, iKey1, iKey2, t);

	pVert = pModel->m_Verts;
	for(i=0; i < pModel->m_nVerts; i++)
	{
		MatVMul(&vPos, &pModel->m_Transforms[pVert->m_iNode], &pVert->m_Vec);

		VEC_MIN(*pMin, *pMin, vPos);
		VEC_MAX(*pMax, *pMax, vPos);

		pVert++;
	}
}


// Client 0x1ce37a0. The box of an animation. It tests each key frame but the
// last one: the step is 1, so there is no test between two key frames.
void model_GetAnimBounds(Model *pModel, ModelAnim *pAnim, DVector *pMin, DVector *pMax)
{
	DDWORD i;
	float t;

	pMin->Init(100000.0f, 100000.0f, 100000.0f);
	VEC_NEGATE(*pMax, *pMin);

	if(pAnim->m_KeyFrames.GetSize() == 1)
	{
		model_AddFrameBounds(pModel, pAnim, 0, 0, 0.0f, pMin, pMax);
		return;
	}

	for(i=0; i < pAnim->m_KeyFrames.GetSize()-1; i++)
	{
		for(t=0.0f; t < 1.0f; t += 1.0f)
		{
			model_AddFrameBounds(pModel, pAnim, i, i+1, t, pMin, pMax);
		}
	}
}


// Client 0x436890, server 0x10014fa0. Returns the copy of a string
// in the string list of the model.
char* model_AddString(Model *pModel, char *pString)
{
	ModelString *pCur;
	DDWORD size;

	for(pCur=pModel->m_StringList; pCur; pCur=pCur->m_pNext)
	{
		if(strcmp(pCur->m_String, pString) == 0)
			return pCur->m_String;
	}

	size = strlen(pString) + sizeof(ModelString);
	pCur = (ModelString*)dalloc(size);
	pModel->m_AnimationMemory += size;

	pCur->m_pNext = pModel->m_StringList;
	pModel->m_StringList = pCur;

	strcpy(pCur->m_String, pString);
	return pCur->m_String;
}


// Client 0x1ce3910.
BOOL model_RemoveString(Model *pModel, char *pString)
{
	ModelString *pCur, *pPrev;

	pPrev = NULL;
	for(pCur=pModel->m_StringList; pCur; pCur=pCur->m_pNext)
	{
		if(strcmp(pCur->m_String, pString) == 0)
			break;

		pPrev = pCur;
	}

	if(!pCur)
		return FALSE;

	if(pPrev)
		pPrev->m_pNext = pCur->m_pNext;

	if(pCur == pModel->m_StringList)
		pModel->m_StringList = pCur->m_pNext;

	pModel->m_AnimationMemory -= strlen(pCur->m_String) + 1 + sizeof(ModelString*);
	dfree(pCur);
	return TRUE;
}
