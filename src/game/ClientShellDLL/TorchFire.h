// TorchFire.h -- the flames of a torch.
//
// cshell.dll 0x2005a180 to 0x2005ab20. The names are ours.

#ifndef __TORCHFIRE_H__
#define __TORCHFIRE_H__

#include "SfxMgr.h"
#include "EmitTracker.h"
#include "StrCopy.h"

#define SFX_TORCH			0x12
#define SFX_TORCHCOLORED	0x13

// The size is 0xa4.
class TorchFire : public ObjectEffect
{
	public:

						TorchFire(ObjectRef &object, float fScale, DVector *pColor, DVector *pEndColor, char *pSprite);	// 0x2005a6e0
						// The deleting destructor is at 0x2005a7e0.
		virtual			~TorchFire();								// 0x2005a800
		virtual void	Update(float fTime);						// 0x2005a870
		virtual bool	IsDone();									// 0x2005a970

		void			AddFlame(DVector *pPos);					// 0x2005a980
		void			OnRemove();									// 0x2005aab0

		ObjectRef		m_Torch;					// +0x08
		bool			m_bFirst;					// +0x0c
		DVector			m_vPos;						// +0x10
		float			m_fDist;					// +0x1c: 8, between the flames
		float			m_fScale;					// +0x20
		DVector			m_vColor;					// +0x24
		DVector			m_vEndColor;				// +0x30
		FixedString<0x40>	m_Sprite;				// +0x3c
		EmitTracker		m_Tracker;					// +0x7c
};

class TorchFireCreator : public SfxCreator
{
	public:

						TorchFireCreator()							// 0x2005a270
		{
			m_List.Create(96);
			m_nFrame = 0xffffffff;
		}
						// ~TorchFireCreator: 0x2005a1c0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2005a310
		virtual void	Update(float fTime);						// 0x2005a560
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2005a630
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x2005a6a0

		OwnerPtrList<TorchFire>	m_List;			// +0x04, ~: 0x2005aac0
		DDWORD			m_nFrame;					// +0x10
};

#endif  // __TORCHFIRE_H__
