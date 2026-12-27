//------------------------------------------------------------------
//
//	FILE	  : boxtrace.h
//
//	PURPOSE	  : The trace of a box through the BSP of the world
//              (shared/boxtrace.cpp).
//
//	NOTE	  : The names are ours, after CM_BoxTrace of Quake II: the
//              code has its form.
//
//------------------------------------------------------------------

#ifndef __BOXTRACE_H__
#define __BOXTRACE_H__


	#include "de_world.h"


	#define BOXTRACE_EPSILON	0.03125f
	#define MAX_BOXTRACE_LEAVES	512


	// The result of a trace.
	class BoxTraceResult
	{
	public:

					BoxTraceResult();		// KISS client 0x1ca2fc0

		void		Clear()
		{
			m_bAllSolid = 0;
			m_bStartSolid = 0;
			m_Fraction = 1.0f;
			m_SurfaceMask = 1;
			m_Dist = 0.0f;
			m_Unknown_0x34 = 0;
			m_pPoly = 0;
			VEC_SET(m_Normal, 0.0f, 0.0f, 0.0f);
			VEC_SET(m_EndPos, 0.0f, 0.0f, 0.0f);
		}

		int			m_bAllSolid;		// +0x00
		int			m_bStartSolid;		// +0x04
		float		m_Fraction;			// +0x08
		DVector		m_EndPos;			// +0x0c
		DVector		m_Normal;			// +0x18
		float		m_Dist;				// +0x24
		DDWORD		m_SurfaceFlags;		// +0x28
		D_WORD		m_SurfaceMask;		// +0x2c Surface +0x5c
		WorldPoly	*m_pPoly;			// +0x30
		DDWORD		m_Unknown_0x34;		// +0x34 always 0
		Node		*m_pNode;			// +0x38
	};

	typedef char __check_BoxTraceResult[(sizeof(BoxTraceResult) == 0x3c) ? 1 : -1];


	// The parameters of a trace in one structure (not used).
	struct BoxTraceQuery
	{
		DVector		m_Start;			// +0x00
		DVector		m_End;				// +0x0c
		DVector		m_Mins;				// +0x18
		DVector		m_Maxs;				// +0x24
		WorldBsp	*m_pBsp;			// +0x30
		Node		*m_pRoot;			// +0x34
		D_WORD		m_Mask;				// +0x38
	};


	// The leaves that a box touches.
	class BoxLeafList
	{
	public:

		void		Find(DVector *pMins, DVector *pMaxs, Node *pRoot);	// KISS client 0x1ca3090
		void		Find_R(Node *pNode);								// KISS client 0x1ca3000

		int			m_nLeaves;							// +0x000
		Leaf		*m_Leaves[MAX_BOXTRACE_LEAVES];		// +0x004
		DVector		m_Mins;								// +0x804
		DVector		m_Maxs;								// +0x810
		Node		*m_pTopNode;						// +0x81c the first node that divides the box
	};


	class BoxTrace
	{
	public:

					BoxTrace();			// KISS client 0x1ca30f0

		// KISS client 0x1ca3100. mask: a surface stops the box if one
		// of these bits is set in its +0x5c.
		int			Trace(DVector *pStart, DVector *pEnd, DVector *pMins, DVector *pMaxs,
						WorldBsp *pBsp, Node *pRoot, D_WORD mask, BoxTraceResult *pResult);
		// KISS client 0x1ca33c0.
		int			Trace(BoxTraceQuery *pQuery, BoxTraceResult *pResult);

	private:

		void		TestInLeaf(Leaf *pLeaf);						// KISS client 0x1ca33f0
		void		Trace_R(Node *pNode, float p1f, float p2f, DVector *p1, DVector *p2);	// KISS client 0x1ca3400
		int			IsInPoly(WorldPoly *pPoly, DVector *pPos);
		int			ClipToNode(Node *pNode);						// KISS client 0x1ca38d0

		int				m_nTraces;		// +0x00
		int				m_CheckCount;	// +0x04
		WorldBsp		*m_pBsp;		// +0x08
		Node			*m_pRoot;		// +0x0c
		DVector			m_Start;		// +0x10
		DVector			m_End;			// +0x1c
		DVector			m_Mins;			// +0x28
		DVector			m_Maxs;			// +0x34
		bool			m_bPoint;		// +0x40
		DVector			m_Extents;		// +0x44
		D_WORD			m_Mask;			// +0x50
		BoxTraceResult	*m_pResult;		// +0x54
	};

	typedef char __check_BoxTrace[(sizeof(BoxTrace) == 0x58) ? 1 : -1];


#endif  // __BOXTRACE_H__
