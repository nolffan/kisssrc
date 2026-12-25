//------------------------------------------------------------------
//
//	FILE	  : animtracker.h
//
//	PURPOSE	  : The animation trackers of the model objects
//              (LTAnimTracker, de_objects.h). The functions are in
//              shared/animtracker.cpp.
//
//	NOTE	  : The names are from LithTech 3.x (the trk_ functions).
//
//------------------------------------------------------------------

#ifndef __ANIMTRACKER_H__
#define __ANIMTRACKER_H__


	#include "de_objects.h"
	#include "model.h"


	// The members of LTAnimTracker (KISS). They are inline: server.dll
	// (small code) has them out of line, client.exe has not.

	// Server 0x1000195b. TRUE if the tracker has a model and the two
	// animation indices are in the model.
	inline BOOL LTAnimTracker::IsValid()
	{
		return m_pModel && m_Cur.m_iAnim < m_pModel->m_Anims.GetSize() && m_Prev.m_iAnim < m_pModel->m_Anims.GetSize();
	}

	// Server 0x10001d1d.
	inline AnimKeyFrame* LTAnimTracker::GetCurFrame()
	{
		ModelAnim *pAnim = m_pModel->m_Anims[m_Cur.m_iAnim];
		return &pAnim->m_KeyFrames[m_Cur.m_iFrame];
	}

	// Server 0x10001d38.
	inline AnimKeyFrame* LTAnimTracker::GetPrevFrame()
	{
		ModelAnim *pAnim = m_pModel->m_Anims[m_Prev.m_iAnim];
		return &pAnim->m_KeyFrames[m_Prev.m_iFrame];
	}



	void			trk_Init(LTAnimTracker *pTracker, Model *pModel, DDWORD iAnim);				// Client 0x401000, server 0x10001000
	void			trk_Update(LTAnimTracker *pTracker, DDWORD msDelta);						// Client 0x401070, server 0x10001055
	DBOOL			trk_IsStopped(LTAnimTracker *pTracker);										// Client 0x401090, server 0x1000106f
	DBOOL			trk_SetCurFrame(LTAnimTracker *pTracker, DDWORD iFrame);					// KISS client 0x1ca3d40 (name ours)
	void			trk_SetCurTime(LTAnimTracker *pTracker, DDWORD msTime, DBOOL bTransition);	// Client 0x4010d0, server 0x10001099

	// Returns the result in al (callers test it).
	DBOOL			trk_SetCurAnim(LTAnimTracker *pTracker, DDWORD iAnim, DBOOL bTransition);	// Client 0x401120, server 0x100010e1
	DBOOL			trk_SetCurAnimName(LTAnimTracker *pTracker, char *pName, DBOOL bTransition);	// KISS client 0x1ca3c60 (name ours)
	void			trk_Reset(LTAnimTracker *pTracker);											// Client 0x4011c0, server 0x1000115f
	void			trk_ScanToKeyFrame(LTAnimTracker *pTracker, DDWORD msDelta, DBOOL bProcessKeys);	// Client 0x4011f0, server 0x1000118d
	void			trk_ProcessKey(LTAnimTracker *pTracker, ModelAnim *pAnim, DDWORD iFrame);	// Client 0x401390, server 0x100012b4
	AnimKeyFrame*	trk_NextPositionFrame(LTAnimTracker *pTracker, DDWORD iStart, DDWORD &iNextFrame);	// Client 0x401420, server 0x1000132e


#endif  // __ANIMTRACKER_H__
