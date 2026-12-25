// WeaponEffect.h -- the sounds and the effects of the weapon that another player has.
//
// cshell.dll 0x200df360 to 0x200e2020. The names are ours. PlayerView has one
// object for each weapon.

#ifndef __WEAPONEFFECT_H__
#define __WEAPONEFFECT_H__

#include "WeaponEffectParts.h"
#include "WeaponType.h"

class PlayerView;

#define NUM_EFFECT_SOUNDS		4

// The entries of WeaponType::m_pSounds.
enum WeaponEffectSound
{
	EFFECTSOUND_SELECT		= 1,
	EFFECTSOUND_ATTACK		= 2,
	EFFECTSOUND_LOOP		= 4,		// while the player has the weapon
	EFFECTSOUND_DRACOLOOP	= 5			// while the flame is on
};

// Indices of WeaponEffect::m_pParts.
enum WeaponEffectPart
{
	EFFECTPART_0			= 0,		// the model of the weapon
	EFFECTPART_1			= 1,
	EFFECTPART_2			= 2,
	EFFECTPART_14			= 14,
	EFFECTPART_15			= 15
};

// A sound that repeats. The size is 8.
struct EffectSound
{
	int				m_nSound;			// +0x00: -1 if the entry is free
	HSOUNDDE		m_hSound;			// +0x04
};

// The size is 0x40.
class WeaponEffect
{
	public:

						WeaponEffect(PlayerView *pView);				// 0x200df360
		virtual			~WeaponEffect();								// slot 0: 0x200df3b0, 0x200df3d0

		virtual void	Remove();										// slot 1: 0x200df3e0
		virtual void	Start();										// slot 2: 0x200df3f0
		virtual void	Stop();											// slot 3: 0x200df400
		virtual void	StartAttack();									// slot 4: 0x200df420
		virtual bool	StopAttack();									// slot 5: 0x200df470: false if there was no attack
		virtual void	Update(float fTime);							// slot 6: 0x200df4a0
		virtual void	SetParts(HLOCALOBJ *pParts);					// slot 7: 0x200df4b0
		virtual void	SetObject(HLOCALOBJ hObject);					// slot 8: 0x200df4c0
		virtual void	Clear();										// slot 9: 0x200df4d0
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// slot 10: 0x200df4e0

		HSOUNDDE		PlaySound(int nSound, bool bLoop);				// 0x200df550: gives NULL for a sound that repeats
		void			StopSound(int nSound);							// 0x200df650
		void			MoveSounds(float fTime);						// 0x200df6a0
		void			StopSounds();									// 0x200df6f0

		ObjectHandle	GetPart(int nPart)		{return m_pParts ? m_pParts[nPart] : ObjectHandle(0);}

		WeaponType		*m_pType;				// +0x04
		bool			m_bAttack;				// +0x08
		PlayerView		*m_pView;				// +0x0c
		EffectSound		m_Sounds[NUM_EFFECT_SOUNDS];	// +0x10
		bool			m_bKeySound;			// +0x30: only the keys of the animation start the sound of the attack
		HSOUNDDE		m_hAttackSound;			// +0x34
		ObjectHandle	m_hObject;				// +0x38: the model of the player
		ObjectHandle	*m_pParts;				// +0x3c: PlayerView::m_hParts
};

// The size is 0x40.
class FistsEffect : public WeaponEffect
{
	public:

						FistsEffect(PlayerView *pView);					// 0x200e1e80
		virtual			~FistsEffect()		{}							// 0x200e1ea0, 0x200e1ec0
};

#define NUM_CLAW_RIBBONS		10			// the first half is the right hand

// The size is 0x817c.
class BeastClawsEffect : public WeaponEffect, public RibbonSource
{
	public:

						BeastClawsEffect(PlayerView *pView);			// 0x200e0520
		virtual			~BeastClawsEffect();							// 0x200e05a0, 0x200e05c0

		virtual void	Remove();										// 0x200e0630
		virtual void	Start();										// 0x200e0660
		virtual void	Stop();											// 0x200e0740
		virtual void	StartAttack();									// 0x200e0750
		virtual bool	StopAttack();									// 0x200e0760
		virtual void	Update(float fTime);							// 0x200e0770
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200e07b0

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// slot 0 of RibbonSource: 0x200e08d0

		void			StartRibbons(int nFirst, int nEnd)
		{
			for(int i=nFirst; i < nEnd; i++)
				m_Ribbons[i].Start();
		}

		void			StopRibbons(int nFirst, int nEnd)
		{
			for(int i=nFirst; i < nEnd; i++)
				m_Ribbons[i].Stop();
		}

		TimedRibbon		m_Ribbons[NUM_CLAW_RIBBONS];	// +0x44
};

#define NUM_BLADE_RIBBONS		4

// The size is 0x33f8.
class PunisherEffect : public WeaponEffect, public RibbonSource
{
	public:

						PunisherEffect(PlayerView *pView);				// 0x200dfb40
		virtual			~PunisherEffect();								// 0x200dfbd0, 0x200dfbf0

		virtual void	Remove();										// 0x200dfc60
		virtual void	Start();										// 0x200dfc90
		virtual void	Stop();											// 0x200dfcf0
		virtual void	StartAttack();									// 0x200dfd00
		virtual bool	StopAttack();									// 0x200dfd10
		virtual void	Update(float fTime);							// 0x200dfd20
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200dfe40

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// slot 0 of RibbonSource: 0x200dfd90

		void			StartRibbon();
		void			StopRibbon();

		TimedRibbon		m_Ribbons[NUM_BLADE_RIBBONS];	// +0x44
		TimedRibbon		*m_pRibbon;				// +0x33f4: the ribbon that grows
};

// The size is 0x33f8.
class ThornBladeEffect : public WeaponEffect, public RibbonSource
{
	public:

						ThornBladeEffect(PlayerView *pView);			// 0x200df730
		virtual			~ThornBladeEffect();							// 0x200df7c0, 0x200df7e0

		virtual void	Remove();										// 0x200df850
		virtual void	Start();										// 0x200df880
		virtual void	Stop();											// 0x200df8e0
		virtual void	StartAttack();									// 0x200df8f0
		virtual bool	StopAttack();									// 0x200df900
		virtual void	Update(float fTime);							// 0x200df910
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200dfa20

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// slot 0 of RibbonSource: 0x200df980

		void			StartRibbon();
		void			StopRibbon();

		TimedRibbon		m_Ribbons[NUM_BLADE_RIBBONS];	// +0x44
		TimedRibbon		*m_pRibbon;				// +0x33f4: the ribbon that grows
};

// The size is 0x220.
class TwisterEffect : public WeaponEffect
{
	public:

						TwisterEffect(PlayerView *pView);				// 0x200dff60
		virtual			~TwisterEffect();								// 0x200dffd0, 0x200dfff0

		virtual void	Remove();										// 0x200e0060
		virtual void	Start();										// 0x200e0080
		virtual void	Stop();											// 0x200e0120
		virtual void	StartAttack();									// 0x200e0130
		virtual bool	StopAttack();									// 0x200e0140
		virtual void	Update(float fTime);							// 0x200e0170

		DBYTE			m_Unknown40[0x18];
		StripSphere		m_Left;					// +0x58
		StripSphere		m_Right;				// +0x13c
};

// The size is 0x40.
class ScourgeEffect : public WeaponEffect
{
	public:

						ScourgeEffect(PlayerView *pView);				// 0x200e1d10
		virtual			~ScourgeEffect()	{}							// 0x200e1d30, 0x200e1d50

		virtual void	Remove();										// 0x200e1d60
		virtual void	Start();										// 0x200e1d70
		virtual void	Stop();											// 0x200e1dd0
		virtual void	StartAttack();									// 0x200e1de0
		virtual bool	StopAttack();									// 0x200e1e40
		virtual void	Update(float fTime);							// 0x200e1e50
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200e1e60

		void			PlayAnim(char *pName)
		{
			HLOCALOBJ hObject = GetPart(EFFECTPART_0);
			HMODELANIM hAnim = g_pClientDE->GetAnimIndex(hObject, pName);
			g_pClientDE->SetModelLooping(hObject, DFALSE);
			g_pClientDE->SetModelAnimation(hObject, hAnim);
		}
};

// The size is 0x40.
class MagmaCannonEffect : public WeaponEffect
{
	public:

						MagmaCannonEffect(PlayerView *pView);			// 0x200e0a20
		virtual			~MagmaCannonEffect()	{}						// 0x200e0a40, 0x200e0a60

		virtual void	Remove();										// 0x200e0a70
		virtual void	Start();										// 0x200e0a80
		virtual void	Stop();											// 0x200e0a90
		virtual void	StartAttack();									// 0x200e0aa0
		virtual bool	StopAttack();									// 0x200e0b80
		virtual void	Update(float fTime);							// 0x200e0b90
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200e0ba0
};

// The size is 0x44.
class ZeroCannonEffect : public WeaponEffect
{
	public:

						ZeroCannonEffect(PlayerView *pView);			// 0x200e0bc0
		virtual			~ZeroCannonEffect()	{}							// 0x200e0be0, 0x200e0c00

		virtual void	Remove();										// 0x200e0c10
		virtual void	Start();										// 0x200e0c30
		virtual void	Stop();											// 0x200e0c50
		virtual void	StartAttack();									// 0x200e0c70
		virtual bool	StopAttack();									// 0x200e0c80
		virtual void	Update(float fTime);							// 0x200e0c90
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200e0db0

		int				m_Unknown40;
};

// The size is 0x40.
class WindBladeEffect : public WeaponEffect
{
	public:

						WindBladeEffect(PlayerView *pView);				// 0x200e1ed0
		virtual			~WindBladeEffect()	{}							// 0x200e1ef0, 0x200e1f10
};

// The size is 0x60.
class DracoEffect : public WeaponEffect, public FlameSource
{
	public:

						DracoEffect(PlayerView *pView);					// 0x200e0dd0
		virtual			~DracoEffect();									// 0x200e0e90, 0x200e0eb0

		virtual void	Remove();										// 0x200e0f10
		virtual void	Start();										// 0x200e0f40
		virtual void	Stop();											// 0x200e0fa0
		virtual void	StartAttack();									// 0x200e0fb0
		virtual bool	StopAttack();									// 0x200e0fd0
		virtual void	Update(float fTime);							// 0x200e1010
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200e10f0

		virtual void	GetAim(DVector *pPos, DRotation *pRot);			// slot 0 of FlameSource: 0x200e1110
		virtual void	OnShotGone();									// slot 1 of FlameSource: 0x200e12f0

		void			UpdateScale();									// 0x200e1090

		DracoShot		*m_pShot;				// +0x44
		Timer			m_Timer;				// +0x48: from the start of the attack to the flame
		bool			m_bStartLoop;			// +0x5c: the sound that repeats must start
};

// The size is 0x40.
class GalaxionEffect : public WeaponEffect
{
	public:

						GalaxionEffect(PlayerView *pView);				// 0x200e1f20
		virtual			~GalaxionEffect()	{}							// 0x200e1f40, 0x200e1f60

		virtual void	Remove();										// 0x200e1f70
		virtual void	Start();										// 0x200e1f90
		virtual void	Stop();											// 0x200e1fb0
};

// The size is 0x40.
class SpiritLanceEffect : public WeaponEffect
{
	public:

						SpiritLanceEffect(PlayerView *pView);			// 0x200e1fd0
		virtual			~SpiritLanceEffect()	{}						// 0x200e1ff0, 0x200e2010
};

// The size is 0x178.
class StargazeEffect : public WeaponEffect
{
	public:

						StargazeEffect(PlayerView *pView);				// 0x200e1300
		virtual			~StargazeEffect();								// 0x200e1380, 0x200e13a0

		virtual void	Remove();										// 0x200e13f0
		virtual void	Start();										// 0x200e1410
		virtual void	Stop();											// 0x200e1550
		virtual void	StartAttack();									// 0x200e1570
		virtual bool	StopAttack();									// 0x200e1580
		virtual void	Update(float fTime);							// 0x200e1590
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x200e1cb0

		void			RemoveStar();									// 0x200e1c50

		StripPoly		m_Star;					// +0x40: between the hands
		ObjectHandle	m_hStar;				// +0x134: the object that has the polygon
		DVector			m_vAngles;				// +0x138: degrees
		DVector			m_vPhases;				// +0x144: for the sine of the angles
		Timer			m_Unknown150;			// nothing starts it
		Timer			m_ShrinkTimer;			// +0x164: nothing reads it
};

#endif  // __WEAPONEFFECT_H__
