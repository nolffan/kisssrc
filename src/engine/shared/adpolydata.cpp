//------------------------------------------------------------------
//
//	FILE	  : adpolydata.cpp
//
//	PURPOSE	  : Deletes the objects that the world polygons own
//              (WorldPoly::m_pData).
//
//	NOTE	  : KISS: new. The first object of server.dll
//              (0x10001000..0x10001075). The names are ours.
//
//------------------------------------------------------------------

#include "bdefs.h"
#include "de_world.h"


// Client 0x1cbf820.
void w_DeletePolyData(WorldBsp *pBsp)
{
	DDWORD i;
	WorldPoly *pPoly;

	for(i=0; i < pBsp->m_nPolies; i++)
	{
		pPoly = pBsp->m_Polies[i];
		if(pPoly->m_pData)
		{
			delete pPoly->m_pData;
			pPoly->m_pData = NULL;
		}
	}
}


void w_DeleteWorldPolyData(MainWorld *pWorld)
{
	DLink *pCur, *pNext, *pListHead;
	WorldData *pData;

	if(!pWorld)
		return;

	w_DeletePolyData(pWorld->m_pWorldBsp);

	pListHead = &pWorld->m_WorldDataList.m_Head;
	for(pCur=pListHead->m_pNext; pCur != pListHead; pCur=pNext)
	{
		pData = (WorldData*)pCur->m_pData;
		pNext = pCur->m_pNext;

		w_DeletePolyData(pData->m_pOriginalBsp);
		w_DeletePolyData(pData->m_pWorldBsp);
	}
}
