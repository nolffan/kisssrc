// Torch.h -- CTorch, a flame.
//
// object.lto 0x1004c810 to 0x1004d640. The names of the functions and of the members are ours.

#ifndef __TORCH_H__
#define __TORCH_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x118.
class CTorch : public CBaseClass
{
	public:

						CTorch(DBYTE nType=OT_NORMAL);			// 0x1004d020
		virtual			~CTorch();								// 0x1004d0b0

		static CTorch*	Find(char *pName);						// 0x1004c960

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1004d0d0
		virtual void	InitialUpdate(int nType);							// 0x1004d2a0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004d490
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004d430

		void			Start();								// 0x1004d3f0
		void			Stop();									// 0x1004d410
		char*			GetName();								// 0x10042a70, as other classes

		char			m_Name[0x7f];			// +0x54
		char			m_Sprite[SPRITENAME_LEN];	// +0xd3
		float			m_fScale;				// +0x114
};

#endif  // __TORCH_H__
