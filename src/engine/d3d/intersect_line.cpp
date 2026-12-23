// intersect_line.cpp -- line intersection with the world BSP.
//
// KISS: 0x1000b870 i_IntersectLine, 0x1000bb40 i_IntersectLineNode (from the
// engine, new in d3d.ren), 0x1000be80 the initializer of an unused object.
// A line segment against the BSP nodes. The walk does not recurse: it
// keeps the far part of each crossed segment on a stack of 400 entries.
//
// Evidence: A pool (0x1004c040 .. 0x1004c05c) and string boundary on
// each side. The callers are in drawpsys_tri.cpp and drawmodel.cpp
// (0x10008429, 0x1000a269, 0x1000c31e).
//
// Related source: PH intersect_line.cpp (a later, recursive version)
//
// Functions (retail address, size, name):
//   0x1002a0a0   816  i_IntersectLine (the csv row 0x1002a3a7 is a label
//                     inside it)


// Includes...

#include "r_types.h"
#include <windows.h>
#include <math.h>
#include "intersect_line.h"


// Defines...

#define INTERSECT_EPSILON		0.01f		// KISS (1.0: 0.1f)
#define INTERSECT_STACK_SIZE	400

// Surface::m_Flags: the surface is solid (name ours).
#define SURF_SOLID				(1<<0)


// Structures...

// The far part of a crossed segment.
struct IntersectStackEntry
{
	Node		*m_pNode;			// The node to walk.
	Node		*m_pCrossNode;		// The node whose plane the segment crosses.
	DVector		m_Point1;			// The intersection point.
	DVector		m_Point2;			// The end of the segment.
};

// An object that this file makes and that no code uses. The names are ours.
struct UnusedQuery
{
				UnusedQuery()
				{
					m_Unknown00 = 0;
					m_Unknown04 = 0;
					m_Unknown08 = 1;
					m_Unknown4C = 1.0f;
					m_Unknown50 = 0;
					m_Unknown54 = 0;
					m_Unknown48 = 1;
					VEC_INIT(m_Vectors[0]);
					VEC_INIT(m_Vectors[1]);
					VEC_INIT(m_Vectors[2]);
					VEC_INIT(m_Vectors[3]);
					VEC_INIT(m_Vectors[4]);
				}

	DWORD		m_Unknown00;
	DWORD		m_Unknown04;
	DWORD		m_Unknown08;
	DVector		m_Vectors[5];		// +0x0c
	WORD		m_Unknown48;
	float		m_Unknown4C;
	DWORD		m_Unknown50;
	DWORD		m_Unknown54;
};


// Globals...

static UnusedQuery	g_UnusedQuery;			// 0x1011f808


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	i_IntersectLine   [0x1000b870]
//
//	PURPOSE:	Finds the first solid node that the segment from pPoint1
//				to pPoint2 touches. It returns the node whose plane the
//				segment crosses there (or NULL), the point and the plane
//				that faces pPoint1. The callback (can be NULL) gets each
//				node that the walk goes through. KISS: the callers
//				give a last argument (1) that is not used.
// ----------------------------------------------------------------------- //

Node* i_IntersectLine(Node *pRoot, DVector *pPoint1, DVector *pPoint2,
	DVector *pIPos, DPlane *pIPlane, void (*fn)(Node *pNode), BOOL bUnused)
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

		dot1 = DIST_TO_PLANE(point1, *pRoot->m_pPlane);
		dot2 = DIST_TO_PLANE(point2, *pRoot->m_pPlane);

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
			VEC_LERP(pStackPos->m_Point1, point1, point2, t);
			pStackPos->m_pNode = pRoot->m_Sides[!side];
			VEC_COPY(pStackPos->m_Point2, point2);
			pStackPos->m_pCrossNode = pRoot;
			VEC_COPY(point2, pStackPos->m_Point1);
			pRoot = pRoot->m_Sides[side];
			pStackPos++;
		}
	}

	if(pHit)
	{
		VEC_COPY(*pIPos, point1);

		if(DIST_TO_PLANE(*pPoint1, *pHit->m_pPlane) > 0.0f)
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


// Is pPt inside the convex polygon (on the side of each edge plane)?
inline BOOL InsideConvex(WorldPoly *pPoly, DVector *pPt)
{
	DPlane edgePlane;
	DVector vTemp;
	DVector *pNormal;
	SPolyVertex *pCur, *pPrev, *pEnd;
	float radius, distSqr;

	if(!(pPoly->m_pSurface->m_Flags & SURF_SOLID))
		return FALSE;

	// KISS: a fast test with the sphere of the polygon.
	VEC_SUB(vTemp, pPoly->m_Center, *pPt);
	radius = pPoly->m_Radius;
	distSqr = (vTemp.y*vTemp.y) + ((vTemp.x*vTemp.x) + (vTemp.z*vTemp.z));
	if(distSqr > radius*radius)
		return FALSE;

	pNormal = &pPoly->m_pSurface->m_pPlane->m_Normal;
	pEnd = &pPoly->m_Vertices[pPoly->m_nVertices];
	pPrev = pEnd - 1;

	for(pCur=pPoly->m_Vertices; pCur != pEnd; )
	{
		VEC_SUB(vTemp, pPrev->m_Vertex->m_Vec, pCur->m_Vertex->m_Vec);
		VEC_CROSS(edgePlane.m_Normal, *pNormal, vTemp);
		VEC_NORM(edgePlane.m_Normal);
		edgePlane.m_Dist = edgePlane.m_Normal.x*pCur->m_Vertex->m_Vec.x + (edgePlane.m_Normal.y*pCur->m_Vertex->m_Vec.y + edgePlane.m_Normal.z*pCur->m_Vertex->m_Vec.z);

		if(DIST_TO_PLANE(*pPt, edgePlane) < -INTERSECT_EPSILON)
			return FALSE;

		pPrev = pCur;
		++pCur;
	}

	return TRUE;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	i_IntersectLineNode   [0x1000bb40]
//
//	PURPOSE:	Finds the first polygon that the segment of pQuery touches
//				(front side). The engine has the same function
//				(shared/intersect_line.cpp).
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
