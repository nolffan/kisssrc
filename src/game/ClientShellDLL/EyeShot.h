// EyeShot.h -- the shots of an eye turret: two flares, and sparks at the end.
//
// cshell.dll 0x2004e5d0 to 0x2004f020. The names are ours.

#ifndef __EYESHOT_H__
#define __EYESHOT_H__

#include "SfxMgr.h"
#include "Canvas.h"

#define SFX_EYESHOT			0x5d

// The size is 0x28.
class EyeShot : public ActiveItem
{
	public:

						EyeShot()			{m_hObject = 0; m_pCanvas = 0; m_hFlare = 0;}	// 0x2004e960
						~EyeShot();									// 0x2004e9a0

		virtual void	Init()				{m_hObject = 0; m_pCanvas = 0; m_hFlare = 0;}	// 0x2004e980
		virtual void	Term()				{Clear();}				// 0x2004e990
		virtual void	Update(float fTime);						// 0x2004ebc0
		virtual bool	IsDone();									// 0x2004ed10

		void			Setup(ObjectRef &object);					// 0x2004e9b0
		void			Clear();									// 0x2004ed30
		void			Explode();									// 0x2004ed80

		HLOCALOBJ		m_hObject;					// +0x10
		HLOCALOBJ		m_hFlare;					// +0x14
		Canvas			*m_pCanvas;					// +0x18
		DVector			m_vPos;						// +0x1c
};

class EyeShotCreator : public SfxTimedPoolCreator<EyeShot>
{
	public:

						EyeShotCreator()	{m_pPool = new ActivePool<EyeShot>(32);}	// 0x2004e630

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004e750
		virtual void	Update(float fTime);						// 0x2004e7d0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2004e8c0
		// Clear: 0x2004e8f0
};

#endif  // __EYESHOT_H__
