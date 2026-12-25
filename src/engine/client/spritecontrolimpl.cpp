//------------------------------------------------------------------
//
//	FILE	  : spritecontrolimpl.cpp
//
//	PURPOSE	  : SpriteControlImpl: the functions of the SpriteControl
//              interface.
//
//	NOTE	  : The addresses are KISS client.exe addresses.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "de_objects.h"
#include "sprite.h"
#include "spritecontrolimpl.h"


#define SC_TRACKER(pSprite)	((SpriteTrackerFields*)&(pSprite)->m_SpriteTracker)


// 0x1d15ac0.
DRESULT SpriteControlImpl::GetNumAnims(DDWORD &nAnims)
{
	nAnims = SC_TRACKER(m_pSprite)->m_pSprite->m_nAnims;
	return DE_OK;
}


// 0x1d15ae0.
DRESULT SpriteControlImpl::GetNumFrames(DDWORD iAnim, DDWORD &nFrames)
{
	Sprite *pSprite;

	pSprite = SC_TRACKER(m_pSprite)->m_pSprite;
	if (iAnim >= pSprite->m_nAnims)
	{
		RETURN_ERROR(2, SpriteControl::GetNumFrames, DE_INVALIDPARAMS);
	}

	nFrames = pSprite->m_Anims[iAnim].m_nFrames;
	return DE_OK;
}


// 0x1d15b50.
DRESULT SpriteControlImpl::GetCurPos(DDWORD &iAnim, DDWORD &iFrame)
{
	SpriteAnim *pAnim;

	pAnim = SC_TRACKER(m_pSprite)->m_pCurAnim;
	iAnim = pAnim - SC_TRACKER(m_pSprite)->m_pSprite->m_Anims;
	iFrame = SC_TRACKER(m_pSprite)->m_pCurFrame - pAnim->m_Frames;
	return DE_OK;
}


// 0x1d15ba0.
DRESULT SpriteControlImpl::SetCurPos(DDWORD iAnim, DDWORD iFrame)
{
	Sprite *pSprite;
	SpriteAnim *pAnim;

	pSprite = SC_TRACKER(m_pSprite)->m_pSprite;
	if (iAnim < pSprite->m_nAnims)
	{
		pAnim = &pSprite->m_Anims[iAnim];
		if (iFrame < pAnim->m_nFrames)
		{
			SC_TRACKER(m_pSprite)->m_pCurAnim = pAnim;
			SC_TRACKER(m_pSprite)->m_pCurFrame = &SC_TRACKER(m_pSprite)->m_pCurAnim->m_Frames[iFrame];
			SC_TRACKER(m_pSprite)->m_MsCurTime = (DDWORD)((float)iFrame /
				(int)SC_TRACKER(m_pSprite)->m_pSprite->m_Anims[iAnim].m_nFrames * (int)pAnim->m_MsAnimLength);
			return DE_OK;
		}
	}

	RETURN_ERROR(2, SpriteControl::SetCurPos, DE_INVALIDPARAMS);
}


// 0x1d15c70.
DRESULT SpriteControlImpl::GetFlags(DDWORD &flags)
{
	flags = SC_TRACKER(m_pSprite)->m_Flags;
	return DE_OK;
}


// 0x1d15c90.
DRESULT SpriteControlImpl::SetFlags(DDWORD flags)
{
	SC_TRACKER(m_pSprite)->m_Flags = flags;
	return DE_OK;
}
