// BossNightmare.h -- the boss of the nightmare: its controller, the first form of the child, and its eyes.
//
// object.lto 0x10021ec0 to 0x10022ed0. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __BOSSNIGHTMARE_H__
#define __BOSSNIGHTMARE_H__

#include "AnimState.h"
#include "Boss.h"
#include "BossCommon.h"

// The size is 0x5c.
class CBossControllerNightmare : public CBossController
{
	public:

						CBossControllerNightmare();									// 0x10022080
		virtual			~CBossControllerNightmare();								// 0x100220c0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x100220d0
		virtual void	InitialUpdate(int nType);									// 0x100220f0
		virtual void	Update();													// 0x100221b0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x10022270
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x10022240

		static void		OnEyeDead();												// 0x100221d0
		static void		OnChildDead();												// 0x10022230

		DDWORD			m_Unknown58;			// +0x58
};

// The size is 0x68.
class CBossCharacterChild1 : public CBossCharacter
{
	public:

						CBossCharacterChild1();										// 0x100224c0
		virtual			~CBossCharacterChild1();									// 0x10022550

		DECLARE_CLASSHANDLE(CBossCharacterChild1)
		static CBossCharacterChild1*	FromHandle(HOBJECT &hObject);				// 0x100223c0
		static CBossCharacterChild1*	Create(ObjectCreateStruct *pStruct);		// 0x10022440
		static CBossCharacterChild1*	Spawn(DVector *pPos, DRotation *pRot);		// 0x10022560

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{CBossCharacter::PreCreate(pCreate, nType);}	// 0x1001b030
		virtual void	InitialUpdate(int nType);									// 0x10022670
		virtual void	Update();													// 0x10022760
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x10022890
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x10022860
		virtual void	Unknown20(DamageInfo *pDamage);								// 0x100227c0

		void			PlayPain();													// 0x10022850

		DDWORD			m_bDead;				// +0x58
		float			m_fPainTime;			// +0x5c: from the last pain animation
		AnimState		m_Anim;					// +0x60
};

// The size is 0x68.
class CBossCharacterEyeTurret : public CBossCharacter
{
	public:

						CBossCharacterEyeTurret();									// 0x10022a10
		virtual			~CBossCharacterEyeTurret();									// 0x10022ab0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x10022ac0
		virtual void	InitialUpdate(int nType);									// 0x10022b80
		virtual void	Update();													// 0x10022ce0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x10022e70
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x10022e10
		virtual void	Unknown20(DamageInfo *pDamage);								// 0x10022d90

		bool			m_bAlive;				// +0x58
		bool			m_bOpen;				// +0x59
		AnimState		m_Anim;					// +0x5c
		float			m_fTime;				// +0x64: from the last change of m_bOpen
};

#endif  // __BOSSNIGHTMARE_H__
