// ClientWeapon.h -- the base class of the weapons that the player sees in the hand.
//
// cshell.dll 0x20094e60 to 0x200975b0. The names are ours.

#ifndef __CLIENTWEAPON_H__
#define __CLIENTWEAPON_H__

#include "AimFrame.h"
#include "ClientObject.h"
#include "Timer.h"
#include "WeaponType.h"

class CClientShell;

#define NO_ANIM				-1
#define ANIM_IDLE2			4		// a weapon does not have to have this animation

// Bits of ClientWeapon::m_nKeyFlags: keys of the model that the weapon ignores.
enum
{
	KEYFLAG_NOFLASH		= 0x01,
	KEYFLAG_NOATTACK	= 0x02,
	KEYFLAG_NOSOUND		= 0x04,
	KEYFLAG_NOANIMDONE	= 0x08,
	KEYFLAG_NORECOIL	= 0x10
};

#define MAX_WEAPON_SOUNDS	4

// A sound that repeats. The size is 0x84.
struct WeaponSound
{
	char			m_Name[128];			// empty if the entry is free
	HSOUNDDE		m_hSound;				// +0x80
};

// The number of the player's current frame.
extern DDWORD		g_nFrame;				// 0x201d2f98

// The size is 0x31c.
class ClientWeapon
{
	public:

						ClientWeapon();									// 0x20094e60
		virtual			~ClientWeapon();								// slot 0: 0x20094f70

		virtual bool	Create();										// slot 1: 0x20095360
		virtual void	Remove();										// slot 2: 0x200955d0
		virtual void	HideMuzzle();									// slot 3: 0x200956b0
		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x20094fe0
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x200950e0
		virtual bool	Attack();										// slot 6: 0x200951d0
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x20095310
		virtual void	HideLight();									// slot 8: 0x20094f80
		virtual void	Unknown9()		{}								// slot 9: 0x200964c0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x20095b80
		virtual void	UpdateAlways(float fTime)	{}					// slot 11: 0x20095d00
		virtual void	SetPos(DVector *pPos, Rotation *pRot);			// slot 12: 0x20095d10
		virtual void	Show(bool bShow);								// slot 13: 0x200966f0
		virtual void	StopAttack(bool b);								// slot 14: 0x200968f0
		virtual bool	CanAttack();									// slot 15: 0x20096a00
		virtual int		OnOtherKey(int i, char **ppArgs, int nArgs);	// slot 16: 0x20096b80
		virtual void	OnAnimStart()	{}								// slot 17: 0x200966d0
		virtual void	OnAnimEnd()		{}								// slot 18: 0x200966e0
		virtual void	SendAttack(int nIndex, DVector vPos, Rotation rRot, DBYTE nFlags);	// slot 19: 0x20096fd0
		virtual void	WriteAttack(HMESSAGEWRITE hWrite)	{}			// slot 20: 0x20097110
		virtual void	Unknown21(int p1)	{}							// slot 21: 0x20097120
		virtual void	Unknown22()		{}								// slot 22: 0x20097570
		virtual void	Unknown23()		{}								// slot 23: 0x20097580
		virtual bool	CanIdle()		{return true;}					// slot 24: 0x20096a60

		void			SetShell(CClientShell *pShell);					// 0x20094fb0
		bool			Attack(bool bAnim);								// 0x200952e0
		bool			CreateFlash();									// 0x200956c0
		bool			CreateLight();									// 0x20095960
		int				GetAnim(int nModel, int nAnim);					// 0x20095ac0: -1 if the model does not have it
		int				GetAnim(ObjectRef object, int nModel, int nAnim);	// 0x20095b20
		void			UpdateFlash();									// 0x200960c0
		int				GetAmmo();										// 0x20096490
		bool			SelectOther();									// 0x200964d0
		void			PlayAnim(ObjectRef object, bool bLoop, int nModel, int nAnim);	// 0x20096620
		void			ShowFlash(bool bShow);							// 0x200967c0
		void			AddRecoil(float x, float y, float z);			// 0x200968b0
		bool			AimAtTarget(DVector vFrom, Rotation *pRot);		// 0x20096900
		void			ResetAnim();									// 0x20096a40
		void			OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x20096a70

		// The keys of the model. Each function gives the number of the next argument.
		int				OnFlashKey(int i, char **ppArgs, int nArgs);	// 0x20096b90
		int				OnSoundKey(int i, char **ppArgs, int nArgs);	// 0x20096c90
		int				OnAnimDoneKey(int i, char **ppArgs, int nArgs);	// 0x20096dc0
		int				OnRecoilKey(int i, char **ppArgs, int nArgs);	// 0x20096ec0

		void			SendSelect(int nWeapon);						// 0x20096f50
		void			SendSelectReady(int nWeapon);					// 0x20096f90
		void			AimAtPoint(DVector vFrom, Rotation *pRot);		// 0x20097130
		void			UpdateBob(float fTime);							// 0x20097280

		HSOUNDDE		PlaySound(char *pName, int nPriority, DDWORD dwFlags);	// 0x20097390
		HSOUNDDE		PlaySound(int nSound, int nPriority, DDWORD dwFlags);	// 0x200973e0
		void			StopSound(HSOUNDDE hSound);						// 0x20097420
		void			StopSound(char *pName);							// 0x20097440
		void			AddSound(char *pName, HSOUNDDE hSound);			// 0x20097470
		HSOUNDDE		FindSound(char *pName);							// 0x200974e0
		void			RemoveSound(char *pName);						// 0x20097530
		bool			IsMelee();										// 0x20097590

		ObjectHandle		m_Model;			// +0x04
		CClientShell	*m_pShell;			// +0x08
		WeaponType		*m_pType;			// +0x0c
		ObjectHandle		m_Flash;			// +0x10
		ObjectHandle		m_Light;			// +0x14
		Timer			m_LightTimer;		// +0x18
		int				m_nNextWeapon;		// +0x2c: an ItemID, or 0
		int				m_nAnim;			// +0x30: NO_ANIM if no animation plays
		int				m_nModel;			// +0x34: the entry in WeaponType::m_pModels
		int				m_nFlashModel;		// +0x38
		int				m_nReadyAnim;		// +0x3c
		int				m_nAwayAnim;		// +0x40
		int				m_nAttackAnim;		// +0x44
		int				m_nIdleAnim;		// +0x48
		ObjectHandle		m_Model2;			// +0x4c
		float			m_fBobX;			// +0x50
		float			m_fBobY;			// +0x54
		float			m_Unknown58;
		float			m_Unknown5c;
		float			m_Unknown60;
		Timer			m_KickTimer;		// +0x64
		bool			m_bAttack;			// +0x78: an attack in this frame
		DDWORD			m_nAttackFrame;		// +0x7c
		bool			m_bShow;			// +0x80
		AimFrame		m_Aim;				// +0x84
		DVector			m_vMuzzle;			// +0xc4
		float			m_fFlashEnd;		// +0xd0: -1 if there is no flash
		DDWORD			m_nFlashFrame;		// +0xd4
		float			m_fIdleTime;		// +0xd8
		bool			m_bAttacking;		// +0xdc
		int				m_nAttacks;			// +0xe0: the attacks to do in the next update
		WeaponSound		m_Sounds[MAX_WEAPON_SOUNDS];	// +0xe4
		DDWORD			m_nKeyFlags;		// +0x2f4
		Timer			m_Unknown2f8;
		int				m_nCharge;			// +0x30c: 0 to 65535
		bool			m_Unknown310;
		float			m_fBobSize;			// +0x314
		float			m_fBobAngle;		// +0x318
};

#endif  // __CLIENTWEAPON_H__
