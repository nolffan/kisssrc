//------------------------------------------------------------------
//
//	FILE	  : animtracker.cpp
//
//	PURPOSE	  : The animation tracker of a model instance: where the
//              model is in its animation, and the transition from one
//              animation to the next.
//
//	CREATED	  : Client.exe 0x401000..0x401467; server.dll
//              0x10001000..0x100013ad.
//
//	NOTE	  : The names are from the LithTech 3.x engine
//              (model/src/animtracker.cpp). KISS keeps the
//              indices of the animation and of the key frames, as 3.x
//              does (Shogo's 1.0 keeps pointers). The transition time is the console variable
//              ModelTransitionMS for all the animations (3.x: a time for
//              each animation).
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "de_objects.h"
#include "model.h"


// Defined in other files (to headers at integration)

	// The engine variable "ModelTransitionMS" (200 at the start). The
	// file that has g_EngineVars defines it (not known).
	// Client 0x482764, server 0x10046c44.
	extern long g_CV_ModelTransitionMS;


// The model structures: model.h. The tracker flags are a D_WORD
// (LTAnimTracker::m_wFlags).


// ------------------------------------------------------------------ //
// Internal functions.
// ------------------------------------------------------------------ //



// KISS server 0x10001cc3.
// The time between the two key frames, 0 to 1.
void trk_UpdatePositionInterpolant(LTAnimTracker *pTracker)
{
	AnimKeyFrame *pPrev, *pCur;

	if(pTracker->m_Prev.m_iFrame == pTracker->m_Cur.m_iFrame || !pTracker->IsValid())
	{
		pTracker->m_Percent = 0.0f;
	}
	else
	{
		pPrev = pTracker->GetPrevFrame();
		pCur = pTracker->GetCurFrame();
		pTracker->m_Percent =
			(float)(pTracker->m_Cur.m_Time - pPrev->m_Time) /
			(float)(pCur->m_Time - pPrev->m_Time);
	}
}


// KISS: tells the string key callback that the animation is at its end
// (inline: server 0x10001ae6, 0x10001ba1).
inline void trk_NotifyEnd(LTAnimTracker *pTracker)
{
	if(pTracker->m_StringKeyCallback && (pTracker->m_wFlags & AT_NOTIFYEND))
	{
		AnimKeyFrame frame;

		pTracker->m_wFlags &= ~AT_NOTIFYEND;
		frame.m_pString = "animdone";
		pTracker->m_StringKeyCallback(pTracker, &frame);
	}
}


// ------------------------------------------------------------------ //
// Functions.
// ------------------------------------------------------------------ //

// Client 0x401000, server 0x10001000; KISS server 0x100018a9.
void trk_Init(LTAnimTracker *pTracker, Model *pModel, DDWORD iAnim)
{
	memset(pTracker, 0, sizeof(LTAnimTracker));

	if(pModel)
	{
		pTracker->m_pModel = pModel;

		if(!(pTracker->m_wFlags & AT_NOANIMCHECK) && iAnim >= pModel->m_Anims.GetSize())
			iAnim = 0;

		pTracker->m_Prev.m_iAnim = pTracker->m_Cur.m_iAnim = iAnim;
		pTracker->m_Prev.m_iFrame = pTracker->m_Cur.m_iFrame = 0;
		pTracker->m_wFlags |= AT_PLAYING;
		pTracker->m_InterpolationMS = NOT_INTERPOLATING;
	}

	pTracker->m_wFlags |= AT_LOOPING;
}


// Client 0x401070, server 0x10001055; KISS server 0x100018ff.
void trk_Update(LTAnimTracker *pTracker, DDWORD msDelta)
{
	if(pTracker->m_Flags & AT_PLAYING)
	{
		trk_ScanToKeyFrame(pTracker, msDelta, TRUE);
	}
}


// Client 0x401090, server 0x1000106f; KISS server 0x10001919.
DBOOL trk_IsStopped(LTAnimTracker *pTracker)
{
	ModelAnim *pAnim;
	DDWORD iLast;

	if(pTracker->IsValid())
	{
		pAnim = pTracker->m_pModel->m_Anims[pTracker->m_Cur.m_iAnim];
		if(!(pTracker->m_Flags & AT_LOOPING))
		{
			iLast = pAnim->m_KeyFrames.GetSize() - 1;
			if(iLast == 0 || pTracker->m_Cur.m_Time == pAnim->m_KeyFrames[iLast].m_Time + 1)
				return TRUE;
		}
	}

	return FALSE;
}


// KISS server 0x1000195b. TRUE if the tracker has a model and the two
// animation indices are in the model.
BOOL LTAnimTracker::IsValid()
{
	return m_pModel && m_Cur.m_iAnim < m_pModel->m_Anims.GetSize() && m_Prev.m_iAnim < m_pModel->m_Anims.GetSize();
}


// Client 0x4010d0, server 0x10001099; KISS server 0x10001979.
void trk_SetCurTime(LTAnimTracker *pTracker, DDWORD msTime, DBOOL bTransition)
{
	// If we're not transitioning, then prev should move to the same keyframe as cur.
	if(!pTracker->IsValid() || !bTransition)
	{
		pTracker->m_Prev.m_Time = pTracker->m_Cur.m_Time = 0;
		pTracker->m_Prev.m_iFrame = pTracker->m_Cur.m_iFrame = 0;
		pTracker->m_CurKey = 0;
	}

	pTracker->m_Cur.m_Time = 0;
	pTracker->m_Cur.m_iFrame = 0;
	pTracker->m_CurKey = 0;

	trk_ScanToKeyFrame(pTracker, msTime, FALSE);
}


// Client 0x401120, server 0x100010e1; KISS server 0x100019b9.
DBOOL trk_SetCurAnim(LTAnimTracker *pTracker, DDWORD iAnim, DBOOL bTransition)
{
	pTracker->m_wFlags |= AT_NOTIFYEND;

	if(!(pTracker->m_wFlags & AT_NOANIMCHECK) && iAnim >= pTracker->m_pModel->m_Anims.GetSize())
		return FALSE;

	memcpy(&pTracker->m_Prev, &pTracker->m_Cur, sizeof(TrackerFrameRef));

	pTracker->m_Cur.m_iAnim = iAnim;
	pTracker->m_Percent = 0.0f;
	pTracker->m_CurKey = 0;
	pTracker->m_Cur.m_iFrame = 0;
	pTracker->m_Cur.m_Time = 0;

	if(bTransition && pTracker->IsValid())
	{
		// Start the interpolation.
		pTracker->m_InterpolationMS = 0;
	}
	else
	{
		pTracker->m_InterpolationMS = NOT_INTERPOLATING;
		memcpy(&pTracker->m_Prev, &pTracker->m_Cur, sizeof(TrackerFrameRef));
	}

	return TRUE;
}


// KISS client 0x1ca3d40 (name ours). Goes to a key frame of the current
// animation.
DBOOL trk_SetCurFrame(LTAnimTracker *pTracker, DDWORD iFrame)
{
	AnimKeyFrame *pFrame;

	pTracker->m_wFlags |= AT_NOTIFYEND;

	if(!(pTracker->m_wFlags & AT_NOANIMCHECK) &&
		iFrame >= pTracker->m_pModel->m_Anims[pTracker->m_Cur.m_iAnim]->m_KeyFrames.GetSize())
	{
		return FALSE;
	}

	memcpy(&pTracker->m_Prev, &pTracker->m_Cur, sizeof(TrackerFrameRef));

	pFrame = &pTracker->m_pModel->m_Anims[pTracker->m_Cur.m_iAnim]->m_KeyFrames[iFrame];
	pTracker->m_Percent = 1.0f;
	pTracker->m_CurKey = iFrame;
	pTracker->m_Cur.m_iFrame = iFrame;
	pTracker->m_Cur.m_Time = pFrame->m_Time;
	pTracker->m_InterpolationMS = NOT_INTERPOLATING;
	memcpy(&pTracker->m_Prev, &pTracker->m_Cur, sizeof(TrackerFrameRef));
	return TRUE;
}


// Client 0x4011c0, server 0x1000115f; KISS server 0x10001a35.
void trk_Reset(LTAnimTracker *pTracker)
{
	pTracker->m_Prev.m_iAnim = pTracker->m_Cur.m_iAnim;
	pTracker->m_CurKey = 0;
	pTracker->m_Prev.m_iFrame = pTracker->m_Cur.m_iFrame = 0;
	pTracker->m_Prev.m_Time = pTracker->m_Cur.m_Time = 0;
	pTracker->m_Percent = 0.0f;
}


// Client 0x4011f0, server 0x1000118d; KISS server 0x10001a56.
void trk_ScanToKeyFrame(LTAnimTracker *pTracker, DDWORD msDelta, DBOOL bProcessKeys)
{
	ModelAnim *pAnim;
	DDWORD iEndKey, endTime;

	if(!pTracker->IsValid())
	{
		pTracker->m_Cur.m_Time += msDelta;
		return;
	}

	pAnim = pTracker->m_pModel->m_Anims[pTracker->m_Cur.m_iAnim];

	// Are we interpolating between two animations?
	if(pTracker->m_InterpolationMS != NOT_INTERPOLATING)
	{
		pTracker->m_InterpolationMS += (D_WORD)msDelta;
		msDelta = pTracker->m_InterpolationMS;

		// If we are done with the interpolation, go on with the rest of the time.
		if(msDelta > (DDWORD)g_CV_ModelTransitionMS)
		{
			trk_Reset(pTracker);
			msDelta = pTracker->m_InterpolationMS - g_CV_ModelTransitionMS;
			pTracker->m_InterpolationMS = NOT_INTERPOLATING;
		}
		else
		{
			pTracker->m_Percent = (float)(long)msDelta / g_CV_ModelTransitionMS;
			return;
		}
	}

	if(pAnim->m_KeyFrames.GetSize() <= 1)
	{
		pTracker->m_CurKey = 0;
		pTracker->m_Percent = 0.0f;
		pTracker->m_Cur.m_Time = 0;
		trk_NotifyEnd(pTracker);
		return;
	}

	iEndKey = pAnim->m_KeyFrames.GetSize() - 1;
	endTime = pAnim->m_KeyFrames[iEndKey].m_Time;

	// Update the time.
	pTracker->m_Prev.m_Time = pTracker->m_Cur.m_Time;
	pTracker->m_Cur.m_Time += msDelta;

	if(!(pTracker->m_Flags & AT_LOOPING))
	{
		pTracker->m_Cur.m_Time = MIN(pTracker->m_Cur.m_Time, endTime+1);
	}

	// Now scan through the key frames.
	while(pTracker->m_CurKey <= iEndKey)
	{
		if(pTracker->m_Cur.m_Time <= pAnim->m_KeyFrames[pTracker->m_CurKey].m_Time)
			break;

		if(bProcessKeys)
		{
			trk_ProcessKey(pTracker, pAnim, pTracker->m_CurKey);
		}

		++pTracker->m_CurKey;
	}

	if(pTracker->m_CurKey == (iEndKey+1))
	{
		if(pTracker->m_wFlags & AT_LOOPING)
		{
			pTracker->m_Cur.m_Time %= endTime;
			pTracker->m_CurKey = 0;
		}
		else
		{
			trk_NotifyEnd(pTracker);
		}
	}

	// Make sure the frames are updated if we didn't process keys.
	if(!bProcessKeys)
	{
		pTracker->m_Prev.m_iFrame = pTracker->m_Cur.m_iFrame = pTracker->m_CurKey;
	}

	trk_UpdatePositionInterpolant(pTracker);
}


// Client 0x401390, server 0x100012b4; KISS server 0x10001bda.
// Process key frames that have callbacks associated with them.
void trk_ProcessKey(LTAnimTracker *pTracker, ModelAnim *pAnim, DDWORD iFrame)
{
	AnimKeyFrame *pFrame, *pNextPosition;
	DDWORD iNextPosition;

	pFrame = &pAnim->m_KeyFrames[iFrame];
	if(pFrame->m_KeyType == KEYTYPE_CALLBACK)
	{
		if((pTracker->m_Flags & AT_DOCALLBACKS) && pFrame->m_pCallback)
			pFrame->m_pCallback(pTracker, pFrame);
	}
	else if(pFrame->m_KeyType == KEYTYPE_POSITION)
	{
		// Is there a string for this key?
		if(pFrame->m_pString[0] != 0 && pTracker->m_StringKeyCallback)
			pTracker->m_StringKeyCallback(pTracker, pFrame);

		pNextPosition = trk_NextPositionFrame(pTracker, iFrame+1, iNextPosition);
		if(pNextPosition)
		{
			if(pTracker->m_Cur.m_Time <= pNextPosition->m_Time)
			{
				pTracker->m_Prev.m_iFrame = iFrame;
				pTracker->m_Cur.m_iFrame = pNextPosition - pAnim->m_KeyFrames.GetArray();
			}
			else
			{
				pTracker->m_Prev.m_iFrame = pTracker->m_Cur.m_iFrame = pNextPosition - pAnim->m_KeyFrames.GetArray();
			}
		}
		else
		{
			pTracker->m_Prev.m_iFrame = pTracker->m_Cur.m_iFrame = iFrame;
		}
	}
}


// Client 0x401420, server 0x1000132e; KISS server 0x10001c73.
AnimKeyFrame* trk_NextPositionFrame(LTAnimTracker *pTracker, DDWORD iStart, DDWORD &iNextFrame)
{
	ModelAnim *pAnim;
	DDWORD i;

	pAnim = pTracker->m_pModel->m_Anims[pTracker->m_Cur.m_iAnim];
	if(pAnim)
	{
		for(i=iStart; i < pAnim->m_KeyFrames.GetSize(); i++)
		{
			if(pAnim->m_KeyFrames[i].m_KeyType == KEYTYPE_POSITION)
			{
				iNextFrame = i;
				return &pAnim->m_KeyFrames[i];
			}
		}
	}

	return NULL;
}


// KISS server 0x10001d1d.
AnimKeyFrame* LTAnimTracker::GetCurFrame()
{
	return &m_pModel->m_Anims[m_Cur.m_iAnim]->m_KeyFrames[m_Cur.m_iFrame];
}


// KISS server 0x10001d38.
AnimKeyFrame* LTAnimTracker::GetPrevFrame()
{
	return &m_pModel->m_Anims[m_Prev.m_iAnim]->m_KeyFrames[m_Prev.m_iFrame];
}
