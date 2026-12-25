// Model.h -- CModel, a model without a function in the game.
//
// object.lto 0x1003f7d0 to 0x10040100. The names of the functions and of the members are ours.

#ifndef __MODEL_H__
#define __MODEL_H__

#include "AnimState.h"
#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x15c.
class CModel : public CBaseClass
{
	public:

						CModel();								// 0x1003f990
		virtual			~CModel();								// 0x1003fa00

		static CModel*	Find(char *pName);						// 0x1003f8b0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1003fa80
		virtual void	InitialUpdate(int nType);							// 0x1003fc40
		virtual void	Update();											// 0x1003ff30
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10040090
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10040060

		virtual void	Hide();									// 0x10040000
		virtual void	Show();									// 0x10040030

		// False if the model does not have the animation.
		bool			LoopAnim(char *pAnim);					// 0x1003ff60
		bool			PlayAnim(char *pAnim);					// 0x1003ffb0
		char*			GetName();								// 0x10042a70, as other classes

		FixedString<256>	m_Name;				// +0x54
		AnimState		m_Anim;					// +0x154
};

#endif  // __MODEL_H__
