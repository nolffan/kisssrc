// LeveleffectBatwing.h -- CLeveleffectBatwing, a group of bats that follows a path.
//
// object.lto 0x1003b1c0 to 0x1003bf20. The names of the functions and of the members are ours.

#ifndef __LEVELEFFECTBATWING_H__
#define __LEVELEFFECTBATWING_H__

#include "BaseClass.h"
#include "BossCommon.h"
#include "CinematicPath.h"
#include "PathCurve.h"
#include "Sound.h"
#include "StrCopy.h"

// The size is 0x274.
class CLeveleffectBatwing : public CBaseClass
{
	public:

						CLeveleffectBatwing();					// 0x1003b380
		virtual			~CLeveleffectBatwing();					// 0x1003b460

		static CLeveleffectBatwing*	Find(char *pName);			// 0x1003b2a0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1003b500
		virtual void	InitialUpdate(int nType);							// 0x1003b610
		virtual void	Update();											// 0x1003b6f0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1003bd90
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1003bc50
		virtual void	Unknown20(DamageInfo *pDamage);			// 0x1003b870
		virtual bool	Unknown22()		{return true;}

		void			KillBats(int nBats);					// 0x1003b890
		void			StartPath();							// 0x1003b930
		void			NextPoint();							// 0x1003b9c0
		void			SendBats();								// 0x1003ba60: the clients get the number of bats
		void			SetDims();								// 0x1003ba80: more bats use more space
		void			Bite(float fTime, DVector *pPos);		// 0x1003bb20
		void			KillAll();								// 0x1003bc40

		char*			GetName();								// 0x10042a70, as other classes

		FixedString<32>	m_Name;					// +0x54
		FixedString<32>	m_PathName;				// +0x74
		CCinematicPath	*m_pPath;				// +0x94
		DamageBar		m_Bar;					// +0x98
		bool			m_bAlive;				// +0xc4
		long			m_nBats;				// +0xc8: 1 to 100
		bool			m_bPathRead;			// +0xcc
		PathCurve		m_Curve;				// +0xd0
		bool			m_bMoving;				// +0x11c
		int				m_nPoint;				// +0x120
		float			m_fTime;				// +0x124: in this part of the path
		float			m_fPartTime;			// +0x128
		SoundPlayer		m_Sound;				// +0x12c
		float			m_fRadius;				// +0x26c
		bool			m_bLoaded;				// +0x270
};

#endif  // __LEVELEFFECTBATWING_H__
