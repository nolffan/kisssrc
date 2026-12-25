//------------------------------------------------------------------
//
//	FILE	  : intersect_line.cpp
//
//	PURPOSE	  : Line segments against the world BSP.
//
//	NOTE	  : In both binaries. Client.exe 0x42f840..0x42fdf0,
//              server.dll 0x10011206..0x100116e6. SPLIT.md gave this
//              range to lasm.cpp. The name is from LithTech 3.x
//              (world/src/intersect_line.cpp). d3d.ren has its own
//              copy of i_IntersectLine (d3d/intersect_line.cpp).
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "de_world.h"
#include "intersect_line.h"


// Defines....

// KISS server 0x10041460 and 0x10041218 (1.0: 0.1f).
#define INTERSECT_EPSILON		0.01f
#define INTERSECT_STACK_SIZE	400

// Surface::m_Flags: the surface is solid (name ours). InsideConvex
// tests it (server 0x100115e9).
#define SURF_SOLID				(1<<0)


// Structures....

// The far part of a crossed segment (i_IntersectLine). 0x20 bytes.
struct IntersectStackEntry
{
	Node		*m_pNode;			// +0x00 the node to walk
	Node		*m_pCrossNode;		// +0x04 the node whose plane the segment crosses
	DVector		m_Point1;			// +0x08 the intersection point
	DVector		m_Point2;			// +0x14 the end of the segment
};


// ----------------------------------------------------------------------- //
// Is pPt inside the convex polygon (on the side of each edge plane)?
// Server 0x100115da; Client.exe expands it into i_IntersectLineNode.
// The 3.x name.
// ----------------------------------------------------------------------- //

inline BOOL InsideConvex(WorldPoly *pPoly, DVector *pPt)
{
	DPlane edgePlane;
	DVector vTemp, vPt;
	DVector *pNormal;
	SPolyVertex *pCur, *pPrev, *pEnd;

	if(!(pPoly->m_pSurface->m_Flags & SURF_SOLID))
		return FALSE;

	// KISS: first the sphere of the polygon.
	vPt = *pPt;
	VEC_SUB(vTemp, pPoly->m_Center, vPt);
	if(VEC_MAGSQR(vTemp) > pPoly->m_Radius*pPoly->m_Radius)
		return FALSE;

	pNormal = &pPoly->m_pSurface->m_pPlane->m_Normal;
	pEnd = &pPoly->m_Vertices[pPoly->m_nVertices];
	pPrev = pEnd - 1;

	for(pCur=pPoly->m_Vertices; pCur != pEnd; )
	{
		VEC_SUB(vTemp, pPrev->m_Vertex->m_Vec, pCur->m_Vertex->m_Vec);
		VEC_CROSS(edgePlane.m_Normal, *pNormal, vTemp);
		VEC_NORM(edgePlane.m_Normal);
		edgePlane.m_Dist = VEC_DOT(edgePlane.m_Normal, pCur->m_Vertex->m_Vec);

		if(DIST_TO_PLANE(*pPt, edgePlane) < -INTERSECT_EPSILON)
			return FALSE;

		pPrev = pCur;
		++pCur;
	}

	return TRUE;
}


// ----------------------------------------------------------------------- //
// Finds the first solid node that the segment from pPoint1 to pPoint2
// touches. It returns the node whose plane the segment crosses there
// (or NULL), the point and the plane that faces pPoint1. The callback
// (can be NULL) gets each node that the walk goes through. The walk does
// not recurse: it keeps the far part of each crossed segment on a stack.
// Client 0x42f840, server 0x10011206.
//
// The parenthesized plane operand of the x term of the plane test at
// the end makes the compiler load the plane first, as retail does.
// NEAR: (both) the same size and instructions. Some registers of the
// copies of point2 differ (Client: the stack entry; server: the copy
// from the stack entry). A struct copy to the stack entry fixes the
// Client copy (one block left) but breaks the server copy.
// ----------------------------------------------------------------------- //

Node* i_IntersectLine(Node *pRoot, DVector *pPoint1, DVector *pPoint2,
	DVector *pIPos, DPlane *pIPlane, void (*fn)(Node *pNode), DDWORD clipToFlags)
{
	IntersectStackEntry stack[INTERSECT_STACK_SIZE];
	IntersectStackEntry *pStackPos;
	DVector point2, point1;
	float dot1, dot2, t;
	int side;
	Node *pHit;
	DPlane *pPlane;

	pHit = NULL;
	point1.x = pPoint1->x;
	point1.y = pPoint1->y;
	point1.z = pPoint1->z;
	pStackPos = stack;
	point2.x = pPoint2->x;
	point2.y = pPoint2->y;
	point2.z = pPoint2->z;

	while(1)
	{
		while(pRoot->m_Flags & NF_IN)
		{
			if(pStackPos == stack)
				return(NULL);

			pStackPos--;
			pHit = pStackPos->m_pCrossNode;
			point1 = pStackPos->m_Point1;
			point2 = pStackPos->m_Point2;
			pRoot = pStackPos->m_pNode;
		}

		if(pRoot->m_Flags & NF_OUT)
			break;

		if(fn)
			fn(pRoot);

		pPlane = pRoot->m_pPlane;
		dot1 = DIST_TO_PLANE(point1, *pPlane);
		dot2 = DIST_TO_PLANE(point2, *pPlane);

		if(dot1 > -INTERSECT_EPSILON && dot2 > -INTERSECT_EPSILON)
		{
			pRoot = pRoot->m_Sides[1];
		}
		else if(dot1 < INTERSECT_EPSILON && dot2 < INTERSECT_EPSILON)
		{
			pRoot = pRoot->m_Sides[0];
		}
		else
		{
			// Walk the near part now, keep the far part on the stack.
			side = dot1 > 0.0f;
			t = -dot1 / (dot2 - dot1);

			pStackPos->m_pCrossNode = pRoot;
			pStackPos->m_pNode = pRoot->m_Sides[!side];
			pRoot = pRoot->m_Sides[side];
			VEC_COPY(pStackPos->m_Point2, point2);
			pStackPos++;

			VEC_LERP(pStackPos[-1].m_Point1, point1, point2, t);
			VEC_COPY(point2, pStackPos[-1].m_Point1);
		}
	}

	if(pHit)
	{
		VEC_COPY(*pIPos, point1);

		if((pPoint1->x * (pHit->m_pPlane->m_Normal.x) + pHit->m_pPlane->m_Normal.y*pPoint1->y + pHit->m_pPlane->m_Normal.z*pPoint1->z - pHit->m_pPlane->m_Dist) > 0.0f)
		{
			pIPlane->m_Normal.x = pHit->m_pPlane->m_Normal.x;
			pIPlane->m_Normal.y = pHit->m_pPlane->m_Normal.y;
			pIPlane->m_Normal.z = pHit->m_pPlane->m_Normal.z;
			pIPlane->m_Dist = pHit->m_pPlane->m_Dist;
		}
		else
		{
			pIPlane->m_Normal.x = -pHit->m_pPlane->m_Normal.x;
			pIPlane->m_Normal.y = -pHit->m_pPlane->m_Normal.y;
			pIPlane->m_Normal.z = -pHit->m_pPlane->m_Normal.z;
			pIPlane->m_Dist = -pHit->m_pPlane->m_Dist;
		}
	}

	return(pHit);
}


// ----------------------------------------------------------------------- //
// Finds the first polygon that the segment of pQuery touches (front
// side). It fills in m_pNodeHit and *m_pIntersectPt and returns TRUE.
// It recurses into the side of the first point first. Client 0x42fb10,
// server 0x10011447 (name ours; 3.x: IntersectLineNode). The static
// iPoint has a guard and an empty destructor for atexit (Client
// 0x42fdf0, server 0x100116e6: one `ret`).
// ----------------------------------------------------------------------- //

int i_IntersectLineNode(Node *pRoot, LineQuery *pQuery)
{
	static DVector iPoint;			// Client 0x48bda0, server 0x1004df18
	static float t;					// Client 0x48bdb0, server 0x1004df28
	float dot1, dot2;
	int side;

	while(1)
	{
		if(pRoot->m_Flags & (NF_IN|NF_OUT))
			return FALSE;

		if(pQuery->m_pCallback)
			pQuery->m_pCallback(pRoot);

		dot1 = DIST_TO_PLANE(*pQuery->m_pP0, *pRoot->m_pPlane);
		dot2 = DIST_TO_PLANE(*pQuery->m_pP1, *pRoot->m_pPlane);

		if(dot1 > -INTERSECT_EPSILON && dot2 > -INTERSECT_EPSILON)
		{
			pRoot = pRoot->m_Sides[1];
		}
		else if(dot1 < INTERSECT_EPSILON && dot2 < INTERSECT_EPSILON)
		{
			pRoot = pRoot->m_Sides[0];
		}
		else
		{
			side = dot1 > 0.0f;

			// Test the side the starting point is on.
			if(i_IntersectLineNode(pRoot->m_Sides[side], pQuery))
				return TRUE;

			// Check for a polygon intersection.
			if(side == 1 && pRoot->m_pPoly &&
				(pRoot->m_pPoly->m_pSurface->m_Unknown_0x5c & pQuery->m_ClipToFlags))
			{
				t = -dot1 / (dot2 - dot1);
				VEC_LERP(iPoint, *pQuery->m_pP0, *pQuery->m_pP1, t);

				if(InsideConvex(pRoot->m_pPoly, &iPoint) == side)
				{
					pQuery->m_pNodeHit = pRoot;
					VEC_COPY(*pQuery->m_pIntersectPt, iPoint);
					return TRUE;
				}
			}

			// Go into the other side.
			pRoot = pRoot->m_Sides[!side];
		}
	}
}


// ----------------------------------------------------------------------- //
// KISS: a second trace of a segment, in the form of the box trace
// (boxtrace.cpp). No function calls it. All of the names are ours.
// ----------------------------------------------------------------------- //

class SegmentTrace
{
public:

				SegmentTrace()
				{
					Clear();
				}

				// KISS client 0x1cd8e40, server 0x10012c61.
	void		Clear()
				{
					m_bAllSolid = 0;
					m_bStartSolid = 0;
					m_bInOpen = 1;
					m_Fraction = 1.0f;
					m_pNode = 0;
					m_Unknown_0x54 = 0;
					m_Mask = 1;
					VEC_INIT(m_Start);
					VEC_INIT(m_End);
					VEC_INIT(m_HitPos);
					VEC_INIT(m_Unknown_0x30);
					VEC_INIT(m_Unknown_0x3c);
				}

	int			m_bAllSolid;		// +0x00
	int			m_bStartSolid;		// +0x04
	int			m_bInOpen;			// +0x08
	DVector		m_Start;			// +0x0c
	DVector		m_End;				// +0x18
	DVector		m_HitPos;			// +0x24
	DVector		m_Unknown_0x30;		// +0x30 always 0
	DVector		m_Unknown_0x3c;		// +0x3c always 0
	D_WORD		m_Mask;				// +0x48 selects the surfaces
	float		m_Fraction;			// +0x4c
	Node		*m_pNode;			// +0x50 the node of the polygon
	int			m_Unknown_0x54;		// +0x54 always 0
};

// KISS client 0x1d4c200, server 0x10049b10.
static SegmentTrace g_SegmentTrace;


// KISS client 0x1cd8ec0.
// POSSIBLE RETAIL BUG: the fraction of the result is that of the part of the
// segment in this node (frac), and not that of the full segment (fMid).
static void i_TraceSegment_R(Node *pNode, float f1, float f2, DVector *p1, DVector *p2)
{
	float dot1, dot2, offset, frac, frac2, invDist, fMid;
	DVector vMid;
	int i, side;

	if(g_SegmentTrace.m_Fraction <= f1)
		return;

	if(!pNode)
		return;

	if(pNode->m_Flags & (NF_IN|NF_OUT))
		return;

	offset = 0.0f;
	dot1 = pNode->m_pPlane->m_Normal.x * p1->x + p1->y * pNode->m_pPlane->m_Normal.y + p1->z * pNode->m_pPlane->m_Normal.z - pNode->m_pPlane->m_Dist;
	dot2 = pNode->m_pPlane->m_Normal.x * p2->x + p2->y * pNode->m_pPlane->m_Normal.y + p2->z * pNode->m_pPlane->m_Normal.z - pNode->m_pPlane->m_Dist;

	if(dot1 >= 0.0f && dot2 >= 0.0f)
	{
		i_TraceSegment_R(pNode->m_Sides[1], f1, f2, p1, p2);
		return;
	}

	if(dot1 < 0.0f && dot2 < 0.0f)
	{
		i_TraceSegment_R(pNode->m_Sides[0], f1, f2, p1, p2);
		return;
	}

	// Put the crosspoint a small distance on the near side.
	if(dot1 < dot2)
	{
		side = 0;
		invDist = 1.0f / (dot1 - dot2);
		frac2 = (dot1 + offset + INTERSECT_EPSILON) * invDist;
		frac = (dot1 - offset + INTERSECT_EPSILON) * invDist;
	}
	else if(dot1 > dot2)
	{
		side = 1;
		invDist = 1.0f / (dot1 - dot2);
		frac2 = (dot1 - offset - INTERSECT_EPSILON) * invDist;
		frac = (dot1 + offset + INTERSECT_EPSILON) * invDist;
	}
	else
	{
		side = 1;
		frac = 1.0f;
		frac2 = 0.0f;
	}

	// Move up to the node.
	if(frac < 0.0f)
		frac = 0.0f;
	else if(frac > 1.0f)
		frac = 1.0f;

	fMid = (f2 - f1) * frac + f1;
	for(i=0; i < 3; i++)
		((float*)&vMid)[i] = (((float*)p2)[i] - ((float*)p1)[i]) * frac + ((float*)p1)[i];

	i_TraceSegment_R(pNode->m_Sides[side], f1, fMid, p1, &vMid);

	if(side == 1 && pNode->m_pPoly && (pNode->m_pPoly->m_pSurface->m_Unknown_0x5c & g_SegmentTrace.m_Mask))
	{
		if(InsideConvex(pNode->m_pPoly, &vMid))
		{
			g_SegmentTrace.m_pNode = pNode;
			g_SegmentTrace.m_Fraction = frac;
			return;
		}
	}

	// Go past the node.
	if(frac2 < 0.0f)
		frac2 = 0.0f;
	else if(frac2 > 1.0f)
		frac2 = 1.0f;

	fMid = (f2 - f1) * frac2 + f1;
	for(i=0; i < 3; i++)
		((float*)&vMid)[i] = (((float*)p2)[i] - ((float*)p1)[i]) * frac2 + ((float*)p1)[i];

	i_TraceSegment_R(pNode->m_Sides[side != 1], fMid, f2, &vMid, p2);
}


// KISS client 0x1cd92f0. The same work as i_IntersectLineNode.
int i_TraceSegment(WorldBsp *pBsp, LineQuery *pQuery)
{
	DVector *p0, *p1;

	p0 = pQuery->m_pP0;
	p1 = pQuery->m_pP1;

	g_SegmentTrace.m_bAllSolid = 0;
	g_SegmentTrace.m_bStartSolid = 0;
	g_SegmentTrace.m_bInOpen = 1;
	g_SegmentTrace.m_Fraction = 1.0f;
	g_SegmentTrace.m_pNode = 0;
	g_SegmentTrace.m_Unknown_0x54 = 0;
	g_SegmentTrace.m_Mask = pQuery->m_ClipToFlags;
	VEC_COPY(g_SegmentTrace.m_Start, *p0);
	VEC_COPY(g_SegmentTrace.m_End, *p1);
	VEC_COPY(g_SegmentTrace.m_HitPos, *p1);
	VEC_SET(g_SegmentTrace.m_Unknown_0x30, 0.0f, 0.0f, 0.0f);
	VEC_SET(g_SegmentTrace.m_Unknown_0x3c, 0.0f, 0.0f, 0.0f);

	i_TraceSegment_R(pBsp->m_RootNode, 0.0f, 1.0f, &g_SegmentTrace.m_Start, &g_SegmentTrace.m_End);

	if(g_SegmentTrace.m_Fraction == 1.0f)
	{
		VEC_COPY(g_SegmentTrace.m_HitPos, g_SegmentTrace.m_End);
	}
	else
	{
		VEC_SUB(g_SegmentTrace.m_HitPos, g_SegmentTrace.m_End, g_SegmentTrace.m_Start);
		VEC_MULSCALAR(g_SegmentTrace.m_HitPos, g_SegmentTrace.m_HitPos, g_SegmentTrace.m_Fraction);
		VEC_ADD(g_SegmentTrace.m_HitPos, g_SegmentTrace.m_HitPos, g_SegmentTrace.m_Start);
	}

	VEC_COPY(*pQuery->m_pIntersectPt, g_SegmentTrace.m_HitPos);
	pQuery->m_pNodeHit = g_SegmentTrace.m_pNode;
	return g_SegmentTrace.m_pNode != 0;
}
