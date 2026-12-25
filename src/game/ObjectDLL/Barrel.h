// Barrel.h -- CBarrel, a barrel that explodes.
//
// object.lto 0x1003a440 to 0x1003b0b0. The names of the functions and of the members are ours.

#ifndef __BARREL_H__
#define __BARREL_H__

#include "BaseClass.h"

// The size is 0x68.
class CBarrel : public CBaseClass
{
	public:

						CBarrel();								// 0x1003a530
		virtual			~CBarrel();								// 0x1003a580

		DECLARE_GAMECLASS(CBarrel)								// 0x1003a4b0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1003a590
		virtual void	InitialUpdate(int nType);							// 0x1003a6e0
		virtual void	Update();											// 0x1003a7e0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1003b040
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1003afc0
		virtual void	Unknown20(DamageInfo *pDamage);			// 0x1003a870
		virtual bool	Unknown22()		{return true;}
		virtual bool	Unknown23()		{return true;}

		void			Push(DVector *pDir, float fDamage);		// 0x1003a8e0
		void			StartExplosion();						// 0x1003aa90: after a short time
		void			Explode();								// 0x1003aaf0

		bool			m_bExploding;			// +0x54
		float			m_fHealth;				// +0x58
		float			m_fTime;				// +0x5c
		float			m_fDelay;				// +0x60
		bool			m_bActive;				// +0x64
};

#endif  // __BARREL_H__
