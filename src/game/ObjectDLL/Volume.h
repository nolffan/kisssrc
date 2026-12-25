// Volume.h -- CVolume, a volume that changes the movement of the objects in it.
//
// object.lto 0x100338e0 to 0x100365d0. The names of the functions and of the members are ours.

#ifndef __VOLUME_H__
#define __VOLUME_H__

#include "BaseClass.h"
#include "Damage.h"
#include "NamedList.h"
#include "ObjectPool.h"
#include "SoundState.h"
#include "StrCopy.h"

enum VolumeState
{
	VOLUME_CLOSED,
	VOLUME_OPENING,
	VOLUME_OPEN,
	VOLUME_CLOSING
};

// The size is 0x224.
class CVolume : public CBaseClass
{
	public:

						CVolume();								// 0x10034130
		virtual			~CVolume();								// 0x100342d0

		DECLARE_GAMECLASS(CVolume)								// 0x10033fb0

		static CVolume*	Find(char *pName);						// 0x100340a0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100343d0
		virtual void	InitialUpdate(int nType);				// 0x100347b0
		virtual void	Update();								// 0x10034a60
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10035d30
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10035a00
		virtual void	AffectPhysics(void *pData);				// 0x10034f40

		virtual void	TouchObject(ContainerPhysics *pPhysics, float fTime);	// 0x10034cf0
		virtual void	ApplyGravity(ContainerPhysics *pPhysics);				// 0x100350a0

		// These change the state.
		virtual void	StartOpen();							// 0x100353a0
		virtual void	EndOpen();								// 0x10035410
		virtual void	StartClose();							// 0x10035470
		virtual void	EndClose();								// 0x100354e0
		virtual void	Reverse();								// 0x10035530
		virtual void	SetClosed();							// 0x100355a0
		virtual void	SetOpen();								// 0x10035600

		void			CreateSurface();						// 0x100350d0
		void			SetState(int nState);					// 0x10035660
		void			StartSound();							// 0x10035720
		void			EndSound();								// 0x10035730
		float			GetFraction(float fDuration, float fTime, DBOOL bAccelerative);	// 0x10035740
		void			Move();									// 0x10035770
		void			Open();									// 0x10035910
		void			Close();								// 0x10035930
		char*			GetName();								// 0x10035950
		void			SetOpenTime(float fTime);				// 0x10035960
		void			SetCloseTime(float fTime);				// 0x100359a0
		void			ForceClosed();							// 0x100359e0
		void			ForceOpen();							// 0x100359f0

		D_WORD			m_nID;						// +0x54
		float			m_fDamageInterval;			// +0x58
		float			m_fNextTime;				// +0x5c
		float			m_fExpireTime;				// +0x60
		float			m_fDamage;					// +0x64
		float			m_fDamageLow;				// +0x68
		float			m_fDamageHigh;				// +0x6c
		int				m_nFriction;				// +0x70: for g_VolumeFriction
		int				m_nGravity;					// +0x74: for g_VolumeGravity
		DVector			m_vCurrent;					// +0x78
		DBYTE			m_bShowSurface;				// +0x84
		DBYTE			m_bHidden;					// +0x85
		DBYTE			m_bMoveable;				// +0x86
		DVector			m_vLastPos;					// +0x88
		float			m_fXScaleMin;				// +0x94
		float			m_fXScaleMax;				// +0x98
		float			m_fYScaleMin;				// +0x9c
		float			m_fYScaleMax;				// +0xa0
		float			m_fXScaleDuration;			// +0xa4
		float			m_fYScaleDuration;			// +0xa8
		float			m_fSurfaceHeight;			// +0xac
		DVector			m_vTroughColor;				// +0xb0
		DVector			m_vCrestColor;				// +0xbc
		float			m_fSurfaceAlpha;			// +0xc8
		long			m_nSurfacePolies;			// +0xcc
		char			m_SurfaceSprite[PATHNAME_LEN];	// +0xd0
		char			m_Name[PATHNAME_LEN];		// +0x14f
		TouchPool		m_Touches;					// +0x1d0
		SoundState		*m_pSound;					// +0x1e0
		HOBJECT			m_hSurface;					// +0x1e4
		DVector			m_vOpenPos;					// +0x1e8
		DVector			m_vPos;						// +0x1f4
		DVector			m_vMove;					// +0x200: from m_vPos to m_vOpenPos
		float			m_fMoveDist;				// +0x20c
		float			m_fOpenTime;				// +0x210
		float			m_fCloseTime;				// +0x214
		float			m_fMoveTime;				// +0x218
		int				m_nState;					// +0x21c
		DBYTE			m_bAccelerative;			// +0x220
};

extern float	g_VolumeGravity[8];		// 0x1013ff84
extern float	g_VolumeFriction[];		// 0x1013ffa4

#endif  // __VOLUME_H__
