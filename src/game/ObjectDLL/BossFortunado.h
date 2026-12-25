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

						CBossControllerFortunado();
		virtual			~CBossControllerFortunado();

		DECLARE_GAMECLASS(CBossControllerFortunado)			// 0x1001a640

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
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

						CBossCharacterFortunado();
		virtual			~CBossCharacterFortunado();

		static CBossCharacterFortunado*	Create(ObjectCreateStruct *pStruct);			// 0x1001ad00
		static CBossCharacterFortunado*	Spawn(DVector *pPos, DRotation *pRot, CBossControllerFortunado *pController);	// 0x1001af00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{CBossCharacter::PreCreate(pCreate, nType);}	// 0x1001b030
		virtual void	InitialUpdate(int nType);
		virtual void	Update();
		virtual void	ModelStringKey(void *pData);
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
		virtual void	Unknown20(DamageInfo *pDamage);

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

						CBossFortunadoGasCloud();
		virtual			~CBossFortunadoGasCloud();

		static CBossFortunadoGasCloud*	Create(ObjectCreateStruct *pStruct);			// 0x1001cfe0
		static CBossFortunadoGasCloud*	Spawn(DVector *pPos);							// 0x1001d160

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);
		virtual void	Update();
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);

		float			m_fTime;				// +0x54
		DVector			m_vPos;					// +0x58
};

// The size is 0x78.
class CBossFortunadoMissile : public CBossEffect
{
	public:

						CBossFortunadoMissile();
		virtual			~CBossFortunadoMissile();

		DECLARE_GAMECLASS(CBossFortunadoMissile)			// 0x1001cf10

		static CBossFortunadoMissile*	Spawn(float fScale);							// 0x1001d580

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{}
		virtual void	InitialUpdate(int nType);
		virtual void	Update();
		virtual void	TouchNotify(ObjectRef hObject, float fForce);
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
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
