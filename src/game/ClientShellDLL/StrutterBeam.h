// StrutterBeam.h -- the beams that the strutter fires.
//
// cshell.dll 0x20041f80 to 0x200428e0. The names are ours.

#ifndef __STRUTTERBEAM_H__
#define __STRUTTERBEAM_H__

#include "SfxMgr.h"

#define SFX_STRUTTERBEAM	0x29

// The size is 0x1c.
class StrutterBeam : public ActiveItem
{
	public:

						StrutterBeam()		{Init();}				// 0x20042390
						~StrutterBeam();							// 0x200423d0

		virtual void	Init()				{m_hLines = 0; m_hLine = 0; m_fTime = 0.0f;}	// 0x200423b0
		virtual void	Term()				{Clear();}				// 0x200423c0

		void			Setup(DVector *pFrom, DVector *pTo, DBYTE nSprite);	// 0x200423e0
		void			Update(float fTime);						// 0x20042660
		bool			IsDone();									// 0x20042700
		void			Clear();									// 0x20042730

		HLOCALOBJ		m_hLines;					// +0x10
		HDELINE			m_hLine;					// +0x14
		float			m_fTime;					// +0x18
};

class StrutterBeamCreator : public SfxTimedPoolCreator<StrutterBeam>
{
	public:

						StrutterBeamCreator()	{m_pPool = new ActivePool<StrutterBeam>(32);}	// 0x20041ff0
						~StrutterBeamCreator()	{DeletePool();}		// 0x20042110

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20042140
		// Update: 0x20042210, OnObjectRemove: 0x20042310, Clear: 0x20042320
};

#endif  // __STRUTTERBEAM_H__
