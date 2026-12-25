// RailBeam.h -- a straight beam with a spiral of particles.
//
// cshell.dll 0x2003f6d0 to 0x20040340. The names are ours.

#ifndef __RAILBEAM_H__
#define __RAILBEAM_H__

#include "SfxMgr.h"

#define SFX_RAILBEAM		0x2a

// The size is 0x1c.
class RailBeam : public ActiveItem
{
	public:

						RailBeam()			{Init();}				// 0x2003fdb0
						~RailBeam();								// 0x2003fdf0

		virtual void	Init()				{m_hLines = 0; m_hLine = 0; m_fTime = 0.0f;}	// 0x2003fdd0
		virtual void	Term()				{Clear();}				// 0x2003fde0

		void			Setup(DVector *pFrom, DVector *pTo, DBYTE nSprite);	// 0x2003fe00
		void			Update(float fTime);						// 0x20040090
		bool			IsDone();									// 0x20040140
		void			Clear();									// 0x20040170

		HLOCALOBJ		m_hLines;					// +0x10
		HDELINE			m_hLine;					// +0x14
		float			m_fTime;					// +0x18
};

class RailBeamCreator : public SfxTimedPoolCreator<RailBeam>
{
	public:

						RailBeamCreator()	{m_pPool = new ActivePool<RailBeam>(32);}	// 0x2003f760
						~RailBeamCreator()	{DeletePool();}			// 0x2003f880

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003f8b0
		// Update: 0x2003fc30, OnObjectRemove: 0x2003fd30, Clear: 0x2003fd40
};

#endif  // __RAILBEAM_H__
