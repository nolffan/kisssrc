// WeaponEffect.h -- the effects of a weapon that another player has. Partial.
//
// The classes are at cshell.dll 0x200df360 to 0x200e2030 and belong to
// another file. Only the constructors and the virtual functions that
// PlayerView uses are here. The names are ours.

#ifndef __WEAPONEFFECT_H__
#define __WEAPONEFFECT_H__

#include "ClientGlobals.h"

class PlayerView;

// The size is 0x40.
class WeaponEffect
{
	public:

						WeaponEffect(PlayerView *pView);				// 0x200df360
		virtual			~WeaponEffect();								// slot 0: 0x200df3b0
		virtual void	Remove();										// slot 1: 0x200df3e0
		virtual void	Start();										// slot 2: 0x200df3f0
		virtual void	Stop();											// slot 3: 0x200df400
		virtual void	StartAttack();									// slot 4: 0x200df420
		virtual bool	StopAttack();									// slot 5: 0x200df470
		virtual void	Update(float fTime);							// slot 6: 0x200df4a0
		virtual void	SetParts(HLOCALOBJ *pParts);					// slot 7: 0x200df4b0
		virtual void	SetObject(HLOCALOBJ hObject);					// slot 8: 0x200df4c0
		virtual void	Clear();										// slot 9: 0x200df4d0
		virtual void	OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// slot 10: 0x200df4e0

		DBYTE			m_Unknown04[0x3c];
};

// The size is 0x40.
class FistsEffect : public WeaponEffect
{
	public:

						FistsEffect(PlayerView *pView);			// 0x200e1e80
};

// The size is 0x817c.
class BeastClawsEffect : public WeaponEffect
{
	public:

						BeastClawsEffect(PlayerView *pView);			// 0x200e0520

		DBYTE			m_Unknown40[0x813c];
};

// The size is 0x33f8.
class PunisherEffect : public WeaponEffect
{
	public:

						PunisherEffect(PlayerView *pView);			// 0x200dfb40

		DBYTE			m_Unknown40[0x33b8];
};

// The size is 0x33f8.
class ThornBladeEffect : public WeaponEffect
{
	public:

						ThornBladeEffect(PlayerView *pView);			// 0x200df730

		DBYTE			m_Unknown40[0x33b8];
};

// The size is 0x220.
class TwisterEffect : public WeaponEffect
{
	public:

						TwisterEffect(PlayerView *pView);			// 0x200dff60

		DBYTE			m_Unknown40[0x1e0];
};

// The size is 0x40.
class ScourgeEffect : public WeaponEffect
{
	public:

						ScourgeEffect(PlayerView *pView);			// 0x200e1d10
};

// The size is 0x40.
class MagmaCannonEffect : public WeaponEffect
{
	public:

						MagmaCannonEffect(PlayerView *pView);			// 0x200e0a20
};

// The size is 0x44.
class ZeroCannonEffect : public WeaponEffect
{
	public:

						ZeroCannonEffect(PlayerView *pView);			// 0x200e0bc0

		DBYTE			m_Unknown40[0x4];
};

// The size is 0x40.
class WindBladeEffect : public WeaponEffect
{
	public:

						WindBladeEffect(PlayerView *pView);			// 0x200e1ed0
};

// The size is 0x60.
class DracoEffect : public WeaponEffect
{
	public:

						DracoEffect(PlayerView *pView);			// 0x200e0dd0

		DBYTE			m_Unknown40[0x20];
};

// The size is 0x40.
class GalaxionEffect : public WeaponEffect
{
	public:

						GalaxionEffect(PlayerView *pView);			// 0x200e1f20
};

// The size is 0x40.
class SpiritLanceEffect : public WeaponEffect
{
	public:

						SpiritLanceEffect(PlayerView *pView);			// 0x200e1fd0
};

// The size is 0x178.
class StargazeEffect : public WeaponEffect
{
	public:

						StargazeEffect(PlayerView *pView);			// 0x200e1300

		DBYTE			m_Unknown40[0x138];
};

#endif  // __WEAPONEFFECT_H__
