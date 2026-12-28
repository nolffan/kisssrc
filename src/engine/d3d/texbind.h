// texbind.h -- the inline functions that put a texture on a texture stage.
//
// KISS prints "Bad Texture" and goes on when a texture is missing (retail
// has this code in many functions).

#ifndef __TEXBIND_H__
#define __TEXBIND_H__

	#include <stdio.h>
	#include "r_types.h"
	#include "d3d_state.h"
	#include "common_draw.h"


	// Puts the texture on its stage. 0x1000a7e0.
	inline void d3d_SetStageTextureDirect(RTexture *pTexture)
	{
		float *pScale;
		float fInvWidth, fInvHeight;

		g_pCurTexture[pTexture->m_Stage] = pTexture;
		if(pTexture->m_FrameCode != g_CurFrameCode)
		{
			dl_Remove(&pTexture->m_Link);
			dl_Insert(g_TextureList.m_pPrev, &pTexture->m_Link);
			g_pStruct->m_nTrisDrawn += pTexture->m_MemoryUse;
			pTexture->m_FrameCode = g_CurFrameCode;
		}

		g_pD3DDevice->SetTexture(pTexture->m_Stage, pTexture->m_pD3DTexture);

		fInvWidth = pTexture->m_fInvWidth;
		pScale = g_TextureScale[pTexture->m_Stage];
		fInvHeight = pTexture->m_fInvHeight;
		pScale[0] = fInvWidth;
		pScale[1] = fInvHeight;
		g_nTextureBinds++;
	}

	// The copy of a texture for a stage, or NULL. 0x10027310.
	inline RTexture* d3d_FindStageTexture(RTexture *pList, DWORD stage)
	{
		while(pList)
		{
			if(pList->m_Stage == (BYTE)stage)
				return(pList);

			pList = pList->m_pNext;
		}

		return(NULL);
	}

	// Binds a texture to a texture stage. FALSE: the texture cannot be
	// loaded. 0x1000ca50.
	inline BOOL d3d_SetPolyTexture(SharedTexture *pTexture, DWORD stage)
	{
		RTexture *pData, *pFirst;

		if(!pTexture)
		{
			char msg[256];

			sprintf(msg, "Bad Texture: %p\n", pTexture);
			OutputDebugString(msg);
			return(FALSE);
		}

		pFirst = pTexture->m_pRenderData;
		if(pFirst && (pData = d3d_FindStageTexture(pFirst, stage)))
		{
			if(pData == g_pCurTexture[stage])
				return(TRUE);

			goto Bind;
		}

		pFirst = pTexture->m_pRenderData;
		if(pFirst)
		{
			RTexture *pNew;

			pNew = d3d_SetTexture(pTexture, stage, 1);
			if(!pNew)
				return(FALSE);

			pNew->m_pNext = pFirst->m_pNext;
			pFirst->m_pNext = pNew;
			pData = pNew;
		}
		else
		{
			pData = d3d_SetTexture(pTexture, stage, 0);
			if(!pData)
				return(FALSE);
		}

	Bind:
		d3d_SetStageTextureDirect(pData);
		return(TRUE);
	}

	inline void d3d_DisableStageTexture()
	{
		if(g_pCurTexture[g_CurTextureStage])
		{
			// RETAIL BUG: this clears stage 0, not g_CurTextureStage.
#ifdef KISSSRC_MODERN
			g_pD3DDevice->SetTexture(g_CurTextureStage, NULL);
			g_pCurTexture[g_CurTextureStage] = NULL;
#else
			g_pD3DDevice->SetTexture(0, NULL);
			g_pCurTexture[g_CurTextureStage] = NULL;
#endif
		}
	}

#endif  // __TEXBIND_H__
