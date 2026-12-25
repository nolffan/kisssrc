// Hellspore.h -- CHellspore, a plant that shoots.
//
// object.lto 0x1003c4f0 to 0x1003cdb0. The names of the functions and of the members are ours.

#ifndef __HELLSPORE_H__
#define __HELLSPORE_H__

#include "AnimState.h"
#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x7c.
class CHellspore : public CBaseClass
{
	public:

						CHellspore();							// 0x1003c7f0
		virtual			~CHellspore();							// 0x1003c870

		static CHellspore*	Find(char *pName);					// 0x1003c710

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1003c890
		virtual void	InitialUpdate(int nType);							// 0x1003ca00
		virtual void	ModelStringKey(void *pData);						// 0x1003cae0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1003cd20
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1003ccb0

		void			Shoot();								// 0x1003cb30
		void			Start();								// 0x1003cc70
		void			Stop();									// 0x1003cc90
		char*			GetName();								// 0x10042a70, as other classes

		FixedString<16>	m_Name;					// +0x54
		int				m_nRealm;				// +0x64: gives the skin and the model
		AnimState		m_Anim;					// +0x68
		bool			m_bShooting;			// +0x70
		float			m_Unknown74;			// +0x74: only saved and loaded
		float			m_fSpeed;				// +0x78: of the projectile
};


// The projectile of a hellspore. The size is 0x6c.
class CProjectileHellspore : public CBaseClass
{
	public:

						CProjectileHellspore();					// 0x1003cdb0
		virtual			~CProjectileHellspore();				// 0x1003ce00

		static CProjectileHellspore*	Create(ObjectCreateStruct *pStruct);	// 0x1003c650

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1003ce10
		virtual void	InitialUpdate(int nType);							// 0x1003ce90
		virtual void	Update();											// 0x1003cfe0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);		// 0x1003d030
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1003d320
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1003d2c0

		void			Explode();								// 0x1003d1c0
		void			Launch(float fSpeed, DVector *pDir);	// 0x1003d240

		int				m_nRealm;				// +0x54
		DVector			m_vDir;					// +0x58
		float			m_fSpeed;				// +0x64
		float			m_fTime;				// +0x68
};

#endif  // __HELLSPORE_H__
