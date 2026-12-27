//------------------------------------------------------------------
//
//	FILE	  : boxtrace.cpp
//
//	PURPOSE	  : The trace of a box through the BSP of the world.
//              ClientDE::TraceBox uses it (client_filemgr.cpp).
//
//	NOTE	  : KISS client 0x1ca2f20..0x1ca3b27. The code has the form
//              of CM_BoxTrace of Quake II, but it is not complete: the
//              test of a leaf is empty, ClipToNode has no caller, and
//              Trace always gives the fraction 1. The names are ours.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "boxtrace.h"


// KISS client 0x1ca2f20. The side of the plane where the box is: 1 or
// -1. RETAIL BUG: it looks at one corner only, thus it never gives 2 (the
// plane divides the box). Find_R expects 2.
static int bt_BoxOnPlaneSide(DVector *pMins, DVector maxs, DPlane *pPlane)
{
	DVector corners[2];
	int i, side;

	for (i=0; i < 3; i++)
	{
		if (((float*)&pPlane->m_Normal)[i] < 0.0f)
		{
			((float*)&corners[0])[i] = ((float*)pMins)[i];
			((float*)&corners[1])[i] = ((float*)&maxs)[i];
		}
		else
		{
			((float*)&corners[1])[i] = ((float*)pMins)[i];
			((float*)&corners[0])[i] = ((float*)&maxs)[i];
		}
	}

	side = VEC_DOT(corners[0], pPlane->m_Normal) - pPlane->m_Dist < 0.0f ? -1 : 1;
	return side;
}


BoxTraceResult::BoxTraceResult()
{
	Clear();
}


// RETAIL BUG: at the end of the tree pNode is NULL, and it reads the leaf
// from it. Each trace with the same start and end stops the game here.
void BoxLeafList::Find_R(Node *pNode)
{
	int side;

	while (1)
	{
		if (!pNode)
		{
			if (m_nLeaves < MAX_BOXTRACE_LEAVES)
			{
				m_Leaves[m_nLeaves] = pNode->m_pLeaf;
				m_nLeaves++;
			}
			return;
		}

		side = bt_BoxOnPlaneSide(&m_Mins, m_Maxs, pNode->m_pPlane);
		if (side == 2)
		{
			if (!m_pTopNode)
				m_pTopNode = pNode;
			Find_R(pNode->m_Sides[1]);
			pNode = pNode->m_Sides[0];
		}
		else
		{
			pNode = pNode->m_Sides[side];
		}
	}
}


void BoxLeafList::Find(DVector *pMins, DVector *pMaxs, Node *pRoot)
{
	m_nLeaves = 0;
	m_pTopNode = 0;
	VEC_COPY(m_Mins, *pMins);
	VEC_COPY(m_Maxs, *pMaxs);
	Find_R(pRoot);
}


BoxTrace::BoxTrace()
{
}


int BoxTrace::Trace(DVector *pStart, DVector *pEnd, DVector *pMins, DVector *pMaxs,
	WorldBsp *pBsp, Node *pRoot, D_WORD mask, BoxTraceResult *pResult)
{
	int i;

	m_nTraces++;
	m_CheckCount++;

	pResult->Clear();

	if (!pRoot || !pBsp)
		return 0;

	m_pRoot = pRoot;
	m_Mask = mask;
	m_pBsp = pBsp;
	VEC_COPY(m_Start, *pStart);
	VEC_COPY(m_End, *pEnd);
	VEC_COPY(m_Mins, *pMins);
	VEC_COPY(m_Maxs, *pMaxs);
	m_pResult = pResult;

	// The box does not move.
	if (m_Start.x == m_End.x && m_Start.y == m_End.y && m_Start.z == m_End.z)
	{
		BoxLeafList leaves;
		DVector mins, maxs;

		// RETAIL BUG: the position is not added.
		mins.x = m_Mins.x - 1.0f;
		mins.y = m_Mins.y - 1.0f;
		mins.z = m_Mins.z - 1.0f;
		maxs.x = m_Maxs.x + 1.0f;
		maxs.y = m_Maxs.y + 1.0f;
		maxs.z = m_Maxs.z + 1.0f;

		leaves.Find(&mins, &maxs, pRoot);
		for (i=0; i < leaves.m_nLeaves; i++)
		{
			TestInLeaf(leaves.m_Leaves[i]);
			if (m_pResult->m_bAllSolid == 1)
				break;
		}

		return 1;
	}

	if (m_Mins.x == 0.0f && m_Mins.y == 0.0f && m_Mins.z == 0.0f &&
		m_Maxs.x == 0.0f && m_Maxs.y == 0.0f && m_Maxs.z == 0.0f)
	{
		m_bPoint = true;
		m_Extents.x = m_Extents.y = m_Extents.z = 0.0f;
	}
	else
	{
		m_bPoint = false;
		m_Extents.x = -m_Mins.x > m_Maxs.x ? -m_Mins.x : m_Maxs.x;
		m_Extents.y = -m_Mins.y > m_Maxs.y ? -m_Mins.y : m_Maxs.y;
		m_Extents.z = -m_Mins.z > m_Maxs.z ? -m_Mins.z : m_Maxs.z;
	}

	Trace_R(pRoot, 0.0f, 1.0f, &m_Start, &m_End);

	// RETAIL BUG: this removes the result of Trace_R.
	m_pResult->m_Fraction = 1.0f;
	m_pResult->m_EndPos.x = m_End.x;
	m_pResult->m_EndPos.y = m_End.y;
	m_pResult->m_EndPos.z = m_End.z;
	return 0;
}


int BoxTrace::Trace(BoxTraceQuery *pQuery, BoxTraceResult *pResult)
{
	return Trace(&pQuery->m_Start, &pQuery->m_End, &pQuery->m_Mins, &pQuery->m_Maxs,
		pQuery->m_pBsp, pQuery->m_pRoot, pQuery->m_Mask, pResult);
}


void BoxTrace::TestInLeaf(Leaf *pLeaf)
{
}


// Server 0x100017a3. The compiler of client.exe expands it in Trace_R. (The
// name is ours.)
inline int BoxTrace::IsInPoly(WorldPoly *pPoly, DVector *pPos)
{
	DPlane *pSurfacePlane;
	SPolyVertex *pCur, *pPrev, *pEnd;
	DVector edge;
	DPlane edgePlane;
	float len;

	pSurfacePlane = pPoly->m_pSurface->m_pPlane;
	pEnd = &pPoly->m_Vertices[pPoly->m_nVertices];
	pCur = pPoly->m_Vertices;
	pPrev = pEnd - 1;
	while (pCur != pEnd)
	{
		VEC_SUB(edge, pPrev->m_Vertex->m_Vec, pCur->m_Vertex->m_Vec);
		edgePlane.m_Normal.x = edge.y*pSurfacePlane->m_Normal.z - edge.z*pSurfacePlane->m_Normal.y;
		edgePlane.m_Normal.y = edge.z*pSurfacePlane->m_Normal.x - edge.x*pSurfacePlane->m_Normal.z;
		edgePlane.m_Normal.z = edge.x*pSurfacePlane->m_Normal.y - edge.y*pSurfacePlane->m_Normal.x;
		len = 1.0f / (float)sqrt(VEC_DOT(edgePlane.m_Normal, edgePlane.m_Normal));
		VEC_MULSCALAR(edgePlane.m_Normal, edgePlane.m_Normal, len);
		edgePlane.m_Dist = VEC_DOT(pCur->m_Vertex->m_Vec, edgePlane.m_Normal);
		if (VEC_DOT(edgePlane.m_Normal, *pPos) - edgePlane.m_Dist < BOXTRACE_EPSILON)
			return 0;

		pPrev = pCur;
		pCur++;
	}

	return 1;
}


void BoxTrace::Trace_R(Node *pNode, float p1f, float p2f, DVector *p1, DVector *p2)
{
	DPlane *pPlane;
	WorldPoly *pPoly;
	float t1, t2, offset, frac, frac2, idist, midf;
	DVector mid;
	int side;

	// Something nearer is already hit.
	if (m_pResult->m_Fraction <= p1f)
		return;

	if (!pNode || (pNode->m_Flags & (NF_IN|NF_OUT)))
		return;

	pPlane = pNode->m_pPlane;
	t1 = VEC_DOT(*p1, pPlane->m_Normal) - pPlane->m_Dist;
	t2 = VEC_DOT(pPlane->m_Normal, *p2) - pPlane->m_Dist;
	offset = (float)(fabs(m_Extents.x * pPlane->m_Normal.x) +
		fabs(m_Extents.y * pPlane->m_Normal.y) +
		fabs(m_Extents.z * pPlane->m_Normal.z));

	// Both points are on one side.
	if (t1 >= offset && t2 >= offset)
	{
		Trace_R(pNode->m_Sides[1], p1f, p2f, p1, p2);
		return;
	}
	if (t1 < -offset && t2 < -offset)
	{
		Trace_R(pNode->m_Sides[0], p1f, p2f, p1, p2);
		return;
	}

	// Put the crossing point BOXTRACE_EPSILON away from the plane.
	if (t1 < t2)
	{
		idist = 1.0f / (t1 - t2);
		side = 0;
		frac2 = (t1 + offset + BOXTRACE_EPSILON) * idist;
		frac = (t1 - offset + BOXTRACE_EPSILON) * idist;
	}
	else if (t1 > t2)
	{
		idist = 1.0f / (t1 - t2);
		side = 1;
		frac2 = (t1 - offset - BOXTRACE_EPSILON) * idist;
		frac = (t1 + offset + BOXTRACE_EPSILON) * idist;
	}
	else
	{
		side = 1;
		frac = 1.0f;
		frac2 = 0.0f;
	}

	// Go to the plane.
	if (frac < 0.0f)
		frac = 0.0f;
	else if (frac > 1.0f)
		frac = 1.0f;

	VEC_SUB(mid, *p2, *p1);
	VEC_MULSCALAR(mid, mid, frac);
	VEC_ADD(mid, mid, *p1);
	midf = p1f + (p2f - p1f) * frac;
	Trace_R(pNode->m_Sides[side], p1f, midf, p1, &mid);

	// Is the point in the polygon of the node?
	if (side == 1)
	{
		pPoly = pNode->m_pPoly;
		if (pPoly)
		{
			if ((m_Mask & pPoly->m_pSurface->m_Unknown_0x5c) && (pPoly->m_pSurface->m_Flags & 1) &&
				IsInPoly(pPoly, &mid) == 1)
			{
				m_pResult->m_Fraction = frac;
				m_pResult->m_Normal.x = pPlane->m_Normal.x;
				m_pResult->m_Normal.y = pPlane->m_Normal.y;
				m_pResult->m_Normal.z = pPlane->m_Normal.z;
				m_pResult->m_Dist = pPlane->m_Dist;
				m_pResult->m_pPoly = pNode->m_pPoly;
				m_pResult->m_SurfaceMask = pNode->m_pPoly->m_pSurface->m_Unknown_0x5c;
				m_pResult->m_SurfaceFlags = pNode->m_pPoly->m_pSurface->m_Flags;
				m_pResult->m_pNode = pNode;
				return;
			}
		}
	}

	// Go past the plane.
	if (frac2 < 0.0f)
		frac2 = 0.0f;
	else if (frac2 > 1.0f)
		frac2 = 1.0f;

	VEC_SUB(mid, *p2, *p1);
	VEC_MULSCALAR(mid, mid, frac2);
	VEC_ADD(mid, mid, *p1);
	midf = p1f + (p2f - p1f) * frac2;
	Trace_R(pNode->m_Sides[side != 1], midf, p2f, &mid, p2);
}


int BoxTrace::ClipToNode(Node *pNode)
{
	DPlane *pPlane;
	float enterFrac, leaveFrac, dist, d1, d2, f;
	int bGetOut, bStartOut;
	DVector offset;

	pPlane = pNode->m_pPlane;
	enterFrac = -1.0f;
	leaveFrac = 1.0f;

	// RETAIL BUG: the test is the wrong way. Only a box has an offset.
	if (m_bPoint == true)
	{
		offset.x = pPlane->m_Normal.x < 0.0f ? m_Maxs.x : m_Mins.x;
		offset.y = pPlane->m_Normal.y < 0.0f ? m_Maxs.y : m_Mins.y;
		offset.z = pPlane->m_Normal.z < 0.0f ? m_Maxs.z : m_Mins.z;
		dist = pPlane->m_Dist - VEC_DOT(offset, pPlane->m_Normal);
	}
	else
	{
		dist = pPlane->m_Dist;
	}

	d1 = VEC_DOT(m_Start, pPlane->m_Normal) - dist;
	d2 = VEC_DOT(m_End, pPlane->m_Normal) - dist;

	bGetOut = 0;
	bStartOut = 0;
	if (d2 > 0.0f)
		bGetOut = 1;
	if (d1 > 0.0f)
		bStartOut = 1;

	if (d1 > 0.0f && d2 >= d1)
		return 0;
	if (d1 <= 0.0f && d2 <= 0.0f)
		return 0;

	if (d1 > d2)
	{
		f = (d1 - BOXTRACE_EPSILON) / (d1 - d2);
		if (f > enterFrac)
			enterFrac = f;
	}
	else
	{
		f = (d1 + BOXTRACE_EPSILON) / (d1 - d2);
		if (f < leaveFrac)
			leaveFrac = f;
	}

	if (!bStartOut)
	{
		m_pResult->m_bStartSolid = 1;
		if (!bGetOut)
			m_pResult->m_bAllSolid = 1;
		return 1;
	}

	if (enterFrac < leaveFrac && enterFrac > -1.0 && enterFrac < m_pResult->m_Fraction)
	{
		if (enterFrac < 0.0f)
			enterFrac = 0.0f;

		m_pResult->m_Fraction = enterFrac;
		m_pResult->m_Normal.x = pPlane->m_Normal.x;
		m_pResult->m_Normal.y = pPlane->m_Normal.y;
		m_pResult->m_Normal.z = pPlane->m_Normal.z;
		m_pResult->m_Dist = pPlane->m_Dist;
		m_pResult->m_pPoly = pNode->m_pPoly;
		m_pResult->m_SurfaceMask = pNode->m_pPoly->m_pSurface->m_Unknown_0x5c;
		m_pResult->m_SurfaceFlags = pNode->m_pPoly->m_pSurface->m_Flags;
		m_pResult->m_pNode = pNode;
		return 1;
	}

	return 0;
}
