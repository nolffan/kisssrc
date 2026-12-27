//------------------------------------------------------------------
//
//	FILE	  : model.h
//
//	PURPOSE	  : The model of the engine: the structures that a model
//              file (.abc, "MonolithExport Model File v6") gives, and
//              the functions of model.cpp.
//
//	NOTE	  : Ours. Each offset and size is proven by the code of
//              model.cpp (Client 0x434270..0x436b45, server
//              0x1001365d..0x100151a5). The names follow the model
//              library of LithMayaExport (1999, the same model
//              generation; lithtools talon/src/LT2/tools/LithMayaExport/
//              model.h), where the fields are the same. Shogo's Model
//              has a DLink of the users at +0x34 and three more dwords
//              than that library before the vertices.
//
//              animtracker.cpp and impl_common.cpp have their own
//              short copies of Model and ModelAnim: they can include
//              this header at integration.
//
//------------------------------------------------------------------

#ifndef __MODEL_H__
#define __MODEL_H__


	// Includes....
	#include "bdefs.h"
	#include "Dynarray.h"
	#include "reflist.h"


	class Model;
	struct ModelNode;
	struct ModelAnim;
	struct AnimNode;
	struct AnimKeyFrame;
	struct LTAnimTracker;	// de_objects.h

	// The function of a key (the same typedef as de_objects.h).
	typedef void (*StringKeyCallback)(LTAnimTracker *pTracker, AnimKeyFrame *pFrame);


	// AnimKeyFrame::m_KeyType (animtracker.cpp).
	#define KEYTYPE_POSITION	0
	#define KEYTYPE_CALLBACK	1


	// ModelNode::m_Flags.
	#define MNODE_REMOVABLE		(1<<0)
	#define MNODE_TRIS			(1<<1)
	#define MNODE_DEFORMATION	(1<<2)	// Its vertices are animated (model_CountNodes Client 0x4356b4).
	// KISS: new (d3d.ren 0x1000f0a0, 0x10001180; the meaning is from the code, the names are ours).
	#define MNODE_ENVMAP		(1<<3)	// The environment map covers its triangles.
	#define MNODE_ENVMAPONLY	(1<<4)	// The environment map, and no pass with the skin.
	#define MNODE_SCROLLU		(1<<5)	// The environment map moves in u.
	#define MNODE_SCROLLV		(1<<6)	// The environment map moves in v.


	// Model::m_Flags.
	#define MODELFLAG_CACHED		(1<<0)	// The file cache needs it (servermgr.cpp).
	#define MODELFLAG_NODEFLAGS		(1<<1)	// KISS: a node has a flag of 0x78 (server 0x10016369). Name ours.


	// One string of a model (model_AddString Client 0x436890): strlen
	// + 8 bytes, the newest first in Model::m_StringList.
	struct ModelString
	{
		ModelString		*m_pNext;			// +0x00
		char			m_String[4];		// +0x04
	};


	// A vertex: 0x1c bytes (model_LoadGeometry Client 0x434cbc).
	struct ModelVert
	{
		DVector			m_Vec;				// +0x00 in the space of its node
		float			m_u, m_v;			// +0x0c (model_SetupVertexUVs Client 0x4342c0)
		char			m_Normal[3];		// +0x14 compressed (x 127)
		DBYTE			m_iNode;			// +0x17 the index of its node
		D_WORD			m_Replacements[2];	// +0x18 the LOD collapse targets
	};

	typedef char __check_ModelVert[(sizeof(ModelVert) == 0x1c) ? 1 : -1];


	// A triangle: 10 bytes (model_LoadGeometry Client 0x434b28).
	struct ModelTri
	{
		D_WORD			m_Indices[3];		// +0x00 into Model::m_Verts
		char			m_Normal[3];		// +0x06 compressed (x 127)
		DBYTE			m_iNode;			// +0x09 the node of its first vertex (Client 0x434da6)
	};


	// The texture coordinates of the three corners of a triangle:
	// 0x18 bytes (Model::m_TriUVs, Model::m_GenTriUVs).
	struct UVPair
	{
		float			u, v;
	};

	struct ModelTriUVs
	{
		UVPair			m_UVs[3];
	};


	// The transform of a node at one key frame: 0x1c bytes
	// (model_LoadAnimNode Client 0x435143).
	struct NodeKeyFrame
	{
		DVector			m_Translation;		// +0x00
		float			m_Quaternion[4];	// +0x0c x, y, z, w
	};


	// One key frame of an animation: 0x2c bytes (model_LoadAnim
	// Client 0x434fc1).
	struct AnimKeyFrame
	{
						AnimKeyFrame();		// server 0x10015323

		DDWORD			m_Time;				// +0x00 in ms
		DVector			m_vMin;				// +0x04 the bounding box
		DVector			m_vMax;				// +0x10
		char			*m_pString;			// +0x1c the command string (model_AddString)
		DBYTE			m_KeyType;			// +0x20 KEYTYPE_; = 0 at the load (Client 0x401396)
		DBYTE			m_Unknown_0x21[3];	// +0x21
		StringKeyCallback	m_pCallback;	// +0x24 (Client 0x4013a7)
		DDWORD			m_Unknown_0x28;		// +0x28
	};

	typedef char __check_AnimKeyFrame2[(sizeof(AnimKeyFrame) == 0x2c) ? 1 : -1];


	// A node of the model. KISS: 0x40 bytes (1.0: 0x38; the stride of
	// model_LoadNode, server 0x10016869).
	struct ModelNode
	{
						ModelNode();		// server 0x10015588

		// Sets m_iParent of this node and of all the nodes below it.
		void			SetParents(DDWORD iParent);	// server 0x10015bdf

		char			*m_pName;			// +0x00 (model_AddString)
		DVector			m_vMin;				// +0x04
		DVector			m_vMax;				// +0x10
		D_WORD			*m_DefVertices;		// +0x1c the vertices that it animates
		DDWORD			m_nDefVertices;		// +0x20
		DDWORD			m_Unknown_0x24;		// +0x24
		D_WORD			m_NodeIndex;		// +0x28 (model_FillFlatNodeList server 0x10016dd6)
		DBYTE			m_Flags;			// +0x2a MNODE_
		DBYTE			m_Unknown_0x2b;		// +0x2b
		DDWORD			m_ID;				// +0x2c KISS: Model::RemoveNode finds the node with it. Name ours.
		ModelNode		*m_Children;		// +0x30
		DDWORD			m_nChildren;		// +0x34
		D_WORD			m_FlatIndex;		// +0x38 KISS: the same value as m_NodeIndex (0x10016ddd). Name ours.
		DDWORD			m_iParent;			// +0x3c KISS: m_FlatIndex of the parent, -1 for the root (0x10015bdf). Name ours.
	};

	typedef char __check_ModelNode[(sizeof(ModelNode) == 0x40) ? 1 : -1];


	// The track of one node in one animation: 0x34 bytes (the stride
	// of model_LoadAnimNode Client 0x435256).
	struct AnimNode
	{
						AnimNode();			// server 0x100153b2

		ModelNode		*m_pNode;			// +0x00
		ModelAnim		*m_pAnim;			// +0x04
		DBYTE			*m_pDefVertexData;	// +0x08 3 bytes for each animated vertex at each key frame
		DDWORD			m_Unknown_0x0c;		// +0x0c
		DVector			m_DefScale;			// +0x10 a vertex is byte * m_DefScale + m_DefTranslation
		DVector			m_DefTranslation;	// +0x1c
		NodeKeyFrame	*m_KeyFrames;		// +0x28 one for each AnimKeyFrame
		AnimNode		*m_pParent;			// +0x2c
		AnimNode		*m_Children;		// +0x30 m_pNode->m_nChildren of them
	};

	typedef char __check_AnimNode[(sizeof(AnimNode) == 0x34) ? 1 : -1];


	// An animation. KISS: 0x78 bytes (1.0: 0x74; the constructor is
	// server 0x10015358).
	struct ModelAnim
	{
						ModelAnim();		// server 0x10015358
						~ModelAnim();		// server 0x100153e9
		void			Term();				// server 0x100153fd

		char			*m_pName;			// +0x00 (model_AddString)
		DDWORD			m_AnimTime;			// +0x04
		DVector			m_vDims;			// +0x08 half of the box (the AnimDims chunk)
		AnimNode		**m_DefAnimNodes;	// +0x14 the nodes with MNODE_DEFORMATION
		DVector			m_vMin;				// +0x18
		DVector			m_vMax;				// +0x24
		float			m_Radius;			// +0x30 (model_LoadAnim Client 0x434faf)
		CMoArray<AnimKeyFrame, NoCache>	m_KeyFrames;	// +0x34 KISS: an array object (1.0: a pointer and a count)
		AnimNode		**m_AnimNodes;		// +0x40 one for each node, by index
		AnimNode		m_RootNode;			// +0x44
	};

	typedef char __check_ModelAnim2[(sizeof(ModelAnim) == 0x78) ? 1 : -1];


	// The model. KISS: 0x154 bytes (1.0: 0xfc; model_Create server
	// 0x10016bd4, the constructor 0x1001543a).
	class Model
	{
	public:
						Model();			// server 0x1001543a
						~Model();			// server 0x100155cc

		// Each gives NULL if there is no such name. pIndex can be NULL.
		ModelNode*		FindNode(char *pName, DDWORD *pIndex);	// server 0x100156dc
		ModelAnim*		FindAnim(char *pName, DDWORD *pIndex);	// server 0x100158e4
		void			FlipRoot(DMatrix *pMat);				// server 0x100173b2 (name ours)
		void			FlipNode(DMatrix *pMat);				// server 0x10010a54 (name ours)

		// Makes all the rotations of the key frames again from their
		// matrices.
		void			ConvertRotations();	// server 0x10015729

		void			ParseCommandString();	// server 0x1001598f

		// KISS: the functions that change a model (client.exe only; no code
		// calls them). The names are from the later engine.
		ModelNode*		FindParent(ModelNode *pNode, ModelNode *pRoot, DDWORD *pIndex);	// client 0x1cdeef0
		void			UnrotateAnimNode(ModelAnim *pAnim, AnimNode *pAnimNode);		// client 0x1cdef60
		void			UnrotateNode(ModelNode *pNode);									// client 0x1cdf300
		void			UntranslateAnimNode(ModelAnim *pAnim, AnimNode *pAnimNode);		// client 0x1cdf350
		void			UntranslateNode(ModelNode *pNode);								// client 0x1cdf470
		BOOL			RemoveNode(ModelNode *pNode);									// client 0x1cdf4c0
		BOOL			RemoveRemovableNodes();											// client 0x1cdfa30
		BOOL			AddAnim(char *pName);											// client 0x1cdfa80

		DLink			m_Link;				// +0x00 m_pData is the model
		char			*m_pFilename;		// +0x0c = g_EmptyString
		DDWORD			m_GeometryMemory;	// +0x10 (g_ModelGeometryMemory)
		DDWORD			m_AnimationMemory;	// +0x14 (g_ModelAnimationMemory)
		DVector			m_vMin;				// +0x18 the box of all the animations
		DVector			m_vMax;				// +0x24
		float			m_Radius;			// +0x30
		ObjRefList		m_ObjectRefs;		// +0x34 the users: the destructor calls them
		DDWORD			m_FileID;			// +0x3c the ID of its file (se_LoadModel)
		DDWORD			m_Flags;			// +0x40 MODELFLAG_
		ModelNode		m_RootNode;			// +0x44
		ModelNode		**m_FlatNodeList;	// +0x84
		DDWORD			m_nNodes;			// +0x88
		ModelNode		**m_DefNodes;		// +0x8c the nodes with MNODE_DEFORMATION
		DDWORD			m_nDefNodes;		// +0x90
		DDWORD			m_nDWordNodes;		// +0x94 (m_nNodes + 3) / 4
		DDWORD			m_nVerts;			// +0x98
		ModelVert		*m_Verts;			// +0x9c
		DDWORD			m_nNormalVerts;		// +0xa0 the vertices at full detail
		DDWORD			m_nTris;			// +0xa4
		ModelTri		*m_Tris;			// +0xa8
		ModelTriUVs		*m_TriUVs;			// +0xac one for each triangle (the file)
		ModelTriUVs		*m_GenTriUVs;		// +0xb0 one for each triangle (model_CalcTriUVs)
		DDWORD			m_nLODs;			// +0xb4
		float			m_LODStartDist;		// +0xb8 = 200 ("LODSTARTDIST")
		float			m_LODIncrement;		// +0xbc = 7 ("LODINCREMENT")
		float			m_LODMaxDist;		// +0xc0 = 200000 ("LODMAXDIST")
		float			m_MipmapDistAdd;	// +0xc4 = 0 ("MIPMAPDISTADD")
		D_WORD			*m_VertexStartNum;	// +0xc8 m_nLODs + 1 of them
		DMatrix			*m_Transforms;		// +0xcc one for each node
		DDWORD			m_nTransforms;		// +0xd0
		char			*m_CommandString;	// +0xd4 (the Header chunk)
		ModelString		*m_StringList;		// +0xd8
		DDWORD			m_bFlipRoot;		// +0xdc KISS: from the TransformInfo chunk, = 1 without it: the transform of the root node is mirrored (server 0x1001718e; name ours)
		float			m_DrawIndexedDist;	// +0xe0 = 500 ("DrawIndexedDist")
		DDWORD			*m_TriStripDWords;	// +0xe4 (the TriStrips chunk)
		DDWORD			m_nTriStripDWords;	// +0xe8
		D_WORD			*m_TriStripWords;	// +0xec
		DDWORD			m_nTriStripWords;	// +0xf0
		ModelTri		**m_TriStripTris;	// +0xf4
		DDWORD			m_nTriStripTris;	// +0xf8
		CMoArray<ModelAnim*, NoCache>	m_Anims;	// +0xfc KISS: an array object of pointers (1.0: ModelAnims and a count)
		// KISS: the "NormalRef" command of the command string: a node and an
		// animation, and the inverse transform of the node at the start of
		// the animation (server 0x1001592c, 0x10015adc). Names ours.
		DMatrix			m_NormalRefTransform;	// +0x108
		DDWORD			m_iNormalRefNode;		// +0x148 = -1
		DDWORD			m_iNormalRefAnim;		// +0x14c = -1
		DBYTE			m_bNormalRefValid;		// +0x150
	};

	typedef char __check_Model[(sizeof(Model) == 0x154) ? 1 : -1];


	// Two key frames of a model, and the part between them. Only client.exe
	// has its functions, and nothing calls them. The names are ours.
	struct ModelFrameRef
	{
		BOOL			IsValid();			// Client 0x1ce0530
		ModelAnim*		GetPrevAnim();		// Client 0x1ce05a0
		ModelAnim*		GetCurAnim();		// Client 0x1ce05b0

		Model			*m_pModel;			// +0x00
		DDWORD			m_iPrevAnim;		// +0x04
		DDWORD			m_iPrevFrame;		// +0x08
		DDWORD			m_iCurAnim;			// +0x0c
		DDWORD			m_iCurFrame;		// +0x10
		float			m_Percent;			// +0x14 0 to 1
	};


	// What all the models use (memorywatch.cpp prints them).
	extern DDWORD g_ModelGeometryMemory;	// Client 0x48bde0
	extern DDWORD g_ModelAnimationMemory;	// Client 0x48bde4


	// The functions of model.cpp (names ours).
	Model*		model_Load(DStream *pStream);
	Model*		model_Create();
	void		model_Delete(Model *pModel);
	char*		model_AddString(Model *pModel, char *pString);
	// KISS: the deformation of one node (0x1c bytes; server 0x100171c9;
	// name ours).
	struct NodeDefInfo
	{
		DVector			m_Scale;			// +0x00
		DVector			m_Translation;		// +0x0c
		DBYTE			m_bDeformation;		// +0x18 0 = the node has no deformation
	};

	// The animation of a name or NULL; pIndex (can be NULL) gets the
	// index. KISS: server 0x1001768b (name ours).
	ModelAnim*	model_FindAnim(Model *pModel, char *pName, DDWORD *pIndex);
	char*		model_GetAnimName(Model *pModel, DDWORD iAnim);	// KISS server 0x100176d8 (name ours)

	void		model_SetupNodeTransforms(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
					DDWORD iKey1, DDWORD iKey2, float t, DMatrix *pMats, NodeDefInfo *pDefInfo);
	void		model_GetNodeTransform(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
					DDWORD iKey1, DDWORD iKey2, float t, DDWORD iNode, DMatrix *pMat, DMatrix *pOut);


#endif  // __MODEL_H__
