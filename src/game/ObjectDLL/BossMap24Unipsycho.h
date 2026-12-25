// BossMap24Unipsycho.h -- the two unipsychos of map 24.
//
// object.lto 0x1001ddd0 to 0x100216e0. The names are ours, but for the names
// of the classes and of the properties.
//
// The two characters go around a circle and hit the pipes. When all pipes are
// hit, a ring of fire comes from the center. A player who shoots a pipe
// clears its hit.

#ifndef __BOSSMAP24UNIPSYCHO_H__
#define __BOSSMAP24UNIPSYCHO_H__

#include "AnimState.h"
#include "Boss.h"
#include "BossCommon.h"
#include "MotionMath.h"
#include "Rotation.h"
#include "Sound.h"
#include "SoundState.h"
#include "StrCopy.h"

class CBossCharacterMap24Unipsycho;
class CBossEffectMap24UnipsychoPipe;
class CBossEffectMap24UnipsychoFlame;
class CPlayerObj;

#define UNI_CHARACTERS		2
#define UNI_PIPES			8
#define UNI_DEAD_HEALTH		-9999.0f

// CBossControllerMap24Unipsycho::m_nState.
enum UniState
{
	UNI_IDLE,
	UNI_CIRCLE,
	UNI_SLOWDOWN,
	UNI_FIRE,
	UNI_ENDING,
	UNI_OVER
};

// The size is 0x290.
class CBossControllerMap24Unipsycho : public CBossController
{
	public:

						CBossControllerMap24Unipsycho();							// 0x1001e420
		virtual			~CBossControllerMap24Unipsycho();							// 0x1001e560

		DECLARE_CLASSHANDLE(CBossControllerMap24Unipsycho)
		static CBossControllerMap24Unipsycho*	FromHandle(HOBJECT &hObject);		// 0x1001ddd0

		static float	GetProjectileTurnSpeed();									// 0x1001e3d0
		static float	GetProjectileSpeed();										// 0x1001e3e0
		static float	GetProjectileDamage();										// 0x1001e3f0
		static bool		IsOver();													// 0x1001e400

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x1001e580
		virtual void	InitialUpdate(int nType);									// 0x1001e720
		virtual void	Update();													// 0x1001ef60
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x1001fbf0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x1001f9e0
		virtual void	OnCommand(char *pCommand);									// 0x1001f170

		bool			CreateObjects();											// 0x1001eb00
		void			SetState(int nState);										// 0x1001ee40
		void			MoveCharacters(float fOld, float fNew, float fTime);		// 0x1001f1a0
		void			Move(float fTime);											// 0x1001f420
		void			AimCharacters(float fTime);									// 0x1001f550
		void			GetCirclePos(float fAngle, DVector *pPos);					// 0x1001f5d0
		void			GetCircleRotation(float fAngle, DRotation *pRot);			// 0x1001f620
		bool			AllPipesHit();												// 0x1001f650
		void			HitPipes(float fFrom, float fTo);							// 0x1001f670
		void			HitPipe(int nPipe);											// 0x1001f700
		void			ClearPipe(int nPipe);										// 0x1001f730
		bool			IsMoving();													// 0x1001f750
		bool			IsFiring();													// 0x1001f770
		void			OnCharacterHurt(CBossCharacterMap24Unipsycho *pCharacter);	// 0x1001f780
		void			OnCharacterDead(CBossCharacterMap24Unipsycho *pCharacter);	// 0x1001f7e0
		bool			IsPipeHit(int nPipe);										// 0x1001f8a0
		DVector*		GetPipePos(int nPipe);										// 0x1001f8b0
		float			GetRingRadius();											// 0x1001f8c0
		void			StartRing();												// 0x1001f8e0
		void			PushPlayer(CPlayerObj *pPlayer, float fSpeed, float fUp);	// 0x1001f900

		DVector			m_vRoomCenter;						// +0x58
		DVector			m_vRadiusPoint;						// +0x64
		DVector			m_vPipes[UNI_PIPES];				// +0x70
		float			m_fPipeAngles[UNI_PIPES];			// +0xd0
		bool			m_bPipesHit[UNI_PIPES];				// +0xf0
		float			m_fMoveRate;						// +0xf8
		FixedString<256>	m_Cinematic;					// +0xfc
		float			m_fRadius;							// +0x1fc
		float			m_fTurnSpeed;						// +0x200: radians in one second
		int				m_nState;							// +0x204: a UniState
		float			m_fAngle;							// +0x208: of the first character
		bool			m_bRing;							// +0x20c
		float			m_fRingRadius;						// +0x210
		bool			m_bRingHit;							// +0x214: the ring hit a player
		float			m_fRingTime;						// +0x218
		float			m_fCircleTime;						// +0x21c
		MotionCurve		m_Slowdown;							// +0x220
		float			m_fFireTime;						// +0x230
		float			m_fEndTime;							// +0x234
		HOBJECT			m_hCharacters[UNI_CHARACTERS];		// +0x238
		CBossCharacterMap24Unipsycho	*m_pCharacters[UNI_CHARACTERS];	// +0x240
		HOBJECT			m_hPipes[UNI_PIPES];				// +0x248
		CBossEffectMap24UnipsychoPipe	*m_pPipes[UNI_PIPES];	// +0x268
		HOBJECT			m_hFlame;							// +0x288
		CBossEffectMap24UnipsychoFlame	*m_pFlame;			// +0x28c
};

// The size is 0x1bc.
class CBossCharacterMap24Unipsycho : public CBossCharacter
{
	public:

						CBossCharacterMap24Unipsycho();								// 0x10020090
		virtual			~CBossCharacterMap24Unipsycho();							// 0x10020140

		DECLARE_CLASSHANDLE(CBossCharacterMap24Unipsycho)
		static CBossCharacterMap24Unipsycho*	FromHandle(HOBJECT &hObject);		// 0x1001fea0
		static CBossCharacterMap24Unipsycho*	Create(ObjectCreateStruct *pStruct);	// 0x1001ff20

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x100201a0
		virtual void	InitialUpdate(int nType);									// 0x10020210
		virtual void	Update();													// 0x10020380
		virtual void	TouchNotify(ObjectRef hObject, float fForce);				// 0x10020500
		virtual void	ModelStringKey(void *pData);								// 0x10020750
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x10020c70
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x10020c00
		virtual void	Unknown20(DamageInfo *pDamage);								// 0x100208f0
		virtual void	ClearHealth()	{m_fHealth = UNI_DEAD_HEALTH;}				// 0x10020110

		void			PlayAttackSound();											// 0x10020550
		void			PlayDeathSound();											// 0x100205b0
		void			PlayPainSound();											// 0x10020610
		void			CacheFiles();												// 0x10020670
		void			Shoot(DVector *pPos);										// 0x10020830
		bool			IsDead();													// 0x10020980
		void			Die();														// 0x100209a0
		void			TouchPlayer(CPlayerObj *pPlayer, float fForce);				// 0x10020a40
		void			SetController(HOBJECT hController);							// 0x10020b60
		void			PlayAttack();												// 0x10020b70
		void			PlayRun();													// 0x10020b80
		void			PlayPain();													// 0x10020bb0
		CBossControllerMap24Unipsycho*	GetController();							// 0x10020be0

		HOBJECT			m_hController;			// +0x58
		float			m_fTouchTime;			// +0x5c
		float			m_fPushTime;			// +0x60
		HMODELANIM		m_hRun;					// +0x64
		HMODELANIM		m_hAttack;				// +0x68
		HMODELANIM		m_hPain;				// +0x6c
		HMODELANIM		m_hDeath;				// +0x70
		AnimState		m_Anim;					// +0x74
		SoundPlayer		m_Sound;				// +0x7c
};

// The size is 0x68.
class CBossEffectMap24UnipsychoPipe : public CBossEffect
{
	public:

						CBossEffectMap24UnipsychoPipe();							// 0x10021060
		virtual			~CBossEffectMap24UnipsychoPipe();							// 0x100210b0

		DECLARE_CLASSHANDLE(CBossEffectMap24UnipsychoPipe)
		static CBossEffectMap24UnipsychoPipe*	FromHandle(HOBJECT &hObject);		// 0x10020ce0
		static CBossEffectMap24UnipsychoPipe*	Create(ObjectCreateStruct *pStruct);	// 0x10020d60

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x10021140
		virtual void	InitialUpdate(int nType);									// 0x10021160
		virtual void	Update();													// 0x100211f0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x10021490
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x10021430
		virtual void	Unknown20(DamageInfo *pDamage);								// 0x10021270
		virtual void	OnBoxRemoved(HOBJECT hBox);									// 0x10021250: slot 28

		void			SetController(HOBJECT hController, int nPipe);				// 0x100212a0
		void			CheckHit();													// 0x100213c0
		CBossControllerMap24Unipsycho*	GetController();								// 0x10021680

		HOBJECT			m_hController;			// +0x54
		int				m_nPipe;				// +0x58
		bool			m_bHit;					// +0x5c
		HOBJECT			m_hBox;					// +0x60
		SoundState		*m_pSound;				// +0x64
};

// The size is 0x58.
class CBossEffectMap24UnipsychoFlame : public CBossEffect
{
	public:

						CBossEffectMap24UnipsychoFlame();							// 0x10021520
		virtual			~CBossEffectMap24UnipsychoFlame();							// 0x10021560

		DECLARE_CLASSHANDLE(CBossEffectMap24UnipsychoFlame)
		static CBossEffectMap24UnipsychoFlame*	FromHandle(HOBJECT &hObject);		// 0x10020ea0
		static CBossEffectMap24UnipsychoFlame*	Create(ObjectCreateStruct *pStruct);	// 0x10020f20

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);				// 0x10021570
		virtual void	InitialUpdate(int nType);									// 0x10021590
		virtual void	Update();													// 0x10021600
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);				// 0x100216a0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x1009c650

		void			SetController(HOBJECT hController);							// 0x10021630
		void			SendRadius();												// 0x10021640
		CBossControllerMap24Unipsycho*	GetController();								// 0x10021680

		HOBJECT			m_hController;			// +0x54
};

#endif  // __BOSSMAP24UNIPSYCHO_H__
