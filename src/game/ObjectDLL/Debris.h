// Debris.h -- CDebris, a brush that breaks into pieces.
//
// object.lto 0x10036fe0 to 0x10037fa0. The names of the functions and of the members are ours.

#ifndef __DEBRIS_H__
#define __DEBRIS_H__

#include "BaseClass.h"
#include "Rotation.h"
#include "StrCopy.h"

// The size is 0x194.
class CDebris : public CBaseClass
{
	public:

						CDebris();								// 0x10037050
		virtual			~CDebris();								// 0x100370a0

		virtual DDWORD	ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead);	// 0x10037510
		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10037150
		virtual void	InitialUpdate(int nType);							// 0x10037480
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10037e10
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10037cb0
		virtual void	Unknown20(DamageInfo *pDamage);						// 0x10037c60
		virtual bool	Unknown22();							// 0x10037c90
		virtual DBYTE	Unknown26();							// 0x10037ca0

		virtual void	Destroy();								// 0x10037540
		virtual void	Unknown29()		{}

		void			CacheFiles();							// 0x10037620
		void			ThrowPieces();							// 0x10037660
		void			ReadFlags();							// 0x10037b10

		bool			m_bVisible;				// +0x54
		bool			m_bSolid;				// +0x55
		bool			m_bCanDamage;			// +0x56
		float			m_fHitPoints;			// +0x58
		char			m_DestroySound[PATHNAME_LEN];	// +0x5c
		char			m_Texture[PATHNAME_LEN];		// +0xdb
		int				m_nTexture;				// +0x15c: in the texture index file, or -1
		long			m_nMinDebris;			// +0x160
		long			m_nMaxDebris;			// +0x164
		float			m_fMaxVelocity;			// +0x168
		float			m_fMinVelocity;			// +0x16c
		float			m_fSpread;				// +0x170: radians
		int				m_nType;				// +0x174: in the table of DebrisModels
		float			m_fMinScale;			// +0x178
		float			m_fMaxScale;			// +0x17c
		DRotation		m_Rotation;				// +0x180
		DBYTE			m_nFlags;				// +0x190: DEBRISFLAG_
};

// The clients get these flags. (The names are ours.)
#define DEBRISFLAG_SMOKE		0x01
#define DEBRISFLAG_FIRE			0x02
#define DEBRISFLAG_BOUNCE		0x04
#define DEBRISFLAG_BOUNCEHIGH	0x08
#define DEBRISFLAG_MODEL		0x10		// the message has the number of the model
#define DEBRISFLAG_TEXTUREINDEX	0x20		// the message has the index of the texture, not the name

#endif  // __DEBRIS_H__
