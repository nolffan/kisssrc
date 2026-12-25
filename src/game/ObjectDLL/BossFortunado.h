// BossFortunado.h -- the boss Fortunado: its controller, its body, its gas cloud and its missile.
//
// object.lto 0x1001a370 to 0x1001ddd0. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __BOSSFORTUNADO_H__
#define __BOSSFORTUNADO_H__

#include "AnimState.h"
#include "Boss.h"
#include "BossCommon.h"
#include "BossWalker.h"
#include "SafeRef.h"
#include "StrCopy.h"

class CBossCharacterFortunado;

// CBossControllerFortunado::m_nStage.
enum FortunadoStage
{
	FORTUNADO_NONE,
	FORTUNADO_WAIT,
	FORTUNADO_SMALL,
	FORTUNADO_MEDIUM,
	FORTUNADO_LARGE,
	FORTUNADO_DEAD
};

// The size is 0xc0.
class CBossControllerFortunado : public CBossController
{
	public:

						CBossControllerFortunado();					// 0x1001a6c0
		virtual			~CBossControllerFortunado();

		DECLARE_GAMECLASS(CBossControllerFortunado)			// 0x1001a640

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1001a740
		virtual void	InitialUpdate(int nType);					// 0x1001a840
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1001aaf0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1001aa30
		virtual void	OnCommand(char *pCommand);			// 0x1001a8b0: slot 28

		void			OnStageDone();						// 0x1001a980
		void			MakeGas(DVector *pPos);				// 0x1001aa20

		bool			m_bActive;				// +0x58
		DVector			m_vStart;				// +0x5c
		DRotation		m_rFacing;				// +0x68
		DVector			m_vRoomCenter;			// +0x78
		float			m_fRoomRadius;			// +0x84
		FixedString<16>	m_SmallScript;			// +0x88
		FixedString<16>	m_MediumScript;			// +0x98
		FixedString<16>	m_DeadScript;			// +0xa8
		int				m_nStage;				// +0xb8: a FortunadoStage
		CBossCharacterFortunado	*m_pCharacter;	// +0xbc: retail does not save it
};

// CBossCharacterFortunado::m_nState.
enum FortunadoState
{
	FORTUNADO_IDLE,
	FORTUNADO_CHASE,
	FORTUNADO_THROW,
	FORTUNADO_RETURN1,		// goes back to the start position
	FORTUNADO_GROW1,
	FORTUNADO_JUMP,
	FORTUNADO_RETURN2,
	FORTUNADO_GROW2,
	FORTUNADO_SPIN			// throws missiles in the air
};

// The size is 0xd0.
class CBossCharacterFortunado : public CBossCharacter
{
	public:

						CBossCharacterFortunado();					// 0x1001ad80
		virtual			~CBossCharacterFortunado();					// 0x1001ae40

		static CBossCharacterFortunado*	Create(ObjectCreateStruct *pStruct);			// 0x1001ad00
		static CBossCharacterFortunado*	Spawn(DVector *pPos, DRotation *pRot, CBossControllerFortunado *pController);	// 0x1001af00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{CBossCharacter::PreCreate(pCreate, nType);}	// 0x1001b030
		virtual void	InitialUpdate(int nType);					// 0x1001b050
		virtual void	Update();									// 0x1001b280
		virtual void	ModelStringKey(void *pData);				// 0x1001b1d0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1001cbd0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1001ca60
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x1001bbf0

		void			Start();							// 0x1001bca0
		void			EndSmall();							// 0x1001bce0
		void			Grow1();							// 0x1001bd00
		void			Grow2();							// 0x1001bd20
		void			StartJumps();						// 0x1001bd40
		void			EndMedium();						// 0x1001bd60
		void			Explode();							// 0x1001bd80
		void			StartJump();						// 0x1001bf00: to the player
		void			SetScale(float fScale);				// 0x1001c140
		void			SetState(int nState);				// 0x1001c2c0
		void			PlayWalk();							// 0x1001c3d0
		void			PlayStand();						// 0x1001c3e0
		void			MakeGas();							// 0x1001c3f0
		void			MakeRightMissile();					// 0x1001c440
		void			MakeLeftMissile();					// 0x1001c490
		void			ThrowRightMissile();				// 0x1001c4d0
		void			ThrowLeftMissile();					// 0x1001c6d0
		void			RemoveMissiles();					// 0x1001c8c0
		void			MoveMissiles();						// 0x1001c920: to the hands

		HOBJECT			m_hController;			// +0x58
		BossWalker		*m_pWalker;				// +0x5c
		int				m_nState;				// +0x60: a FortunadoState
		AnimState		m_Anim;					// +0x64
		DVector			m_vStart;				// +0x6c
		float			m_fChaseTime;			// +0x78
		float			m_fJumpTime;			// +0x7c
		float			m_fJumpY;				// +0x80
		DVector			m_vJumpFrom;			// +0x84
		DVector			m_vJumpTo;				// +0x90
		Direction		m_vJumpDir;				// +0x9c
		float			m_fJumpDist;			// +0xa8
		SafeRef			m_hLeftMissile;			// +0xac
		SafeRef			m_hRightMissile;		// +0xb0
		float			m_fScale;				// +0xb4
		float			m_fGrowTime;			// +0xb8
		float			m_fGrowScale;			// +0xbc: the scale at the start
		int				m_nJumps;				// +0xc0
		float			m_fSpinTime;			// +0xc4
		float			m_fSpinShotTime;		// +0xc8
		float			m_fReturnTime;			// +0xcc
};

// The size is 0x64.
class CBossFortunadoGasCloud : public CBossEffect
{
	public:

						CBossFortunadoGasCloud();					// 0x1001d0b0
		virtual			~CBossFortunadoGasCloud();					// 0x1001d150

		static CBossFortunadoGasCloud*	Create(ObjectCreateStruct *pStruct);			// 0x1001cfe0
		static CBossFortunadoGasCloud*	Spawn(DVector *pPos);							// 0x1001d160

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1001d1a0
		virtual void	InitialUpdate(int nType);					// 0x1001d1c0
		virtual void	Update();									// 0x1001d2c0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1001d480
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1001d440

		float			m_fTime;				// +0x54
		DVector			m_vPos;					// +0x58
};

// The size is 0x78.
class CBossFortunadoMissile : public CBossEffect
{
	public:

						CBossFortunadoMissile();					// 0x1001d4c0
		virtual			~CBossFortunadoMissile();					// 0x1001d570

		DECLARE_GAMECLASS(CBossFortunadoMissile)			// 0x1001cf10

		static CBossFortunadoMissile*	Spawn(float fScale);							// 0x1001d580

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{}
		virtual void	InitialUpdate(int nType);					// 0x1001d670
		virtual void	Update();									// 0x1001d7c0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x1001d960
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1001dd70
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1001dd00
		virtual bool	Unknown24()			{return false;}								// 0x1001d540

		void			Throw(DVector *pDir, float fSpeed);								// 0x1001d9d0
		void			DamageObjects(DVector *pPos);									// 0x1001da70

		float			m_fSpeed;				// +0x54
		float			m_fTime;				// +0x58
		bool			m_bThrown;				// +0x5c
		DVector			m_vDir;					// +0x60
		Direction		m_vSpinAxis;			// +0x6c
};

#endif  // __BOSSFORTUNADO_H__
