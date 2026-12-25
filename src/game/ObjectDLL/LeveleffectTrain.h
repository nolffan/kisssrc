// LeveleffectTrain.h -- CLeveleffectTrain, the demon train, which moves along a path.
//
// object.lto 0x10045fa0 to 0x10047640. The names of the functions and of the members are ours.

#ifndef __LEVELEFFECTTRAIN_H__
#define __LEVELEFFECTTRAIN_H__

#include "BaseClass.h"
#include "PathCurve.h"
#include "Sound.h"

// The size is 0x26c.
class CCinematicPath;

class CLeveleffectTrain : public CBaseClass
{
	public:

						CLeveleffectTrain();					// 0x100462c0
		virtual			~CLeveleffectTrain();					// 0x100463a0

		DECLARE_GAMECLASS(CLeveleffectTrain)					// 0x10046100

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10046440
		virtual void	InitialUpdate(int nType);							// 0x10046620
		virtual void	Update();											// 0x10046900
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10046fe0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10046ea0

		void			StartCurve();							// 0x10046d70
		void			NextPoint();							// 0x10046e00

		char			m_Name[32];				// +0x54
		char			m_PathName[32];			// +0x74
		CCinematicPath	*m_pPath;				// +0x94
		bool			m_bPathFound;			// +0x98: the first update found the path
		PathCurve		m_Curve;				// +0x9c
		bool			m_bMove;				// +0xe8
		DVector			m_vLastPos;				// +0xec
		int				m_nPoint;				// +0xf8
		float			m_fDist;				// +0xfc: on the curve
		float			m_fLength;				// +0x100
		SoundPlayer		m_WheelSound;			// +0x104
		bool			m_bLoaded;				// +0x244
		float			m_fSpeed;				// +0x248
		float			m_fNextBreath;			// +0x24c
		float			m_fNextScream;			// +0x250
		HOBJECT			m_hFront;				// +0x254
		HOBJECT			m_hMiddle;				// +0x258
		HOBJECT			m_hBack;				// +0x25c
		DVector			m_vDir;					// +0x260
};

#endif  // __LEVELEFFECTTRAIN_H__
