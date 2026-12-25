// BossCathFatlady.h -- the boss "Fatlady" of the cathedral: its controller and its body.
//
// object.lto 0x10018c30 to 0x10019a00. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __BOSSCATHFATLADY_H__
#define __BOSSCATHFATLADY_H__

#include "Boss.h"
#include "BossCommon.h"
#include "BossWalker.h"

// CBossControllerCathFatlady::m_nState.
enum CathFatladyState
{
	CATHFATLADY_NONE,
	CATHFATLADY_HIDDEN,
	CATHFATLADY_FADEIN,
	CATHFATLADY_DONE
};

// The size is 0x90.
class CBossControllerCathFatlady : public CBossController
{
	public:

						CBossControllerCathFatlady();				// 0x10018df0
		virtual			~CBossControllerCathFatlady();

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10018e60
		virtual void	InitialUpdate(int nType);					// 0x10018ec0
		virtual void	Update();									// 0x10018f30
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100191d0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10019130
		virtual void	OnCommand(char *pCommand);			// 0x10019060: slot 28

		void			SetState(int nState);				// 0x100190d0

		bool			m_bActive;				// +0x58
		DVector			m_vStart;				// +0x5c
		DRotation		m_rFacing;				// +0x68
		DVector			m_vStageCenter;			// +0x78: no code of the class uses it
		int				m_nState;				// +0x84: a CathFatladyState
		float			m_fTime;				// +0x88
		HOBJECT			m_hCharacter;			// +0x8c
};

// The size is 0x64.
class CBossCharacterCathFatlady : public CBossCharacter
{
	public:

						CBossCharacterCathFatlady();				// 0x10019440
		virtual			~CBossCharacterCathFatlady();				// 0x100194d0

		DECLARE_GAMECLASS(CBossCharacterCathFatlady)		// 0x10019370

		static CBossCharacterCathFatlady*	Spawn(DVector *pPos, DRotation *pRot);		// 0x100196e0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10019530
		virtual void	InitialUpdate(int nType);					// 0x100195d0
		virtual void	Update();									// 0x10019680
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100199a0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10019970

		void			SetAlpha(float fAlpha);				// 0x10019750
		void			Fall();								// 0x100197f0
		void			Attack();							// 0x100198c0
		void			Pose();								// 0x10019940

		HOBJECT			m_hController;			// +0x58
		int				m_nState;				// +0x5c: 1 after Fall, 2 after Attack
		BossWalker		*m_pWalker;				// +0x60
};

#endif  // __BOSSCATHFATLADY_H__
