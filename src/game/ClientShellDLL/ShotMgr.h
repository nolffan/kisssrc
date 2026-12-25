// ShotMgr.h -- the shots that the client shows: rays, balls, and vortexes.
//
// cshell.dll 0x2009c980 to 0x2009d890. The names are ours.

#ifndef __SHOTMGR_H__
#define __SHOTMGR_H__

#include <stdarg.h>
#include "EffectDecls.h"
#include "Timer.h"

#define SFX_SHOT			0x40	// the number of the creator
#define MAX_SHOTS			127
#define NO_SHOT_ID			-1

enum ShotType
{
	SHOT_MAGMACANNON,
	SHOT_ZEROCANNON,
	SHOT_SCOURGE,
	SHOT_WINDBLADE,
	SHOT_STARGAZE,
	SHOT_GALAXION,
	SHOT_DRACO,
	SHOT_TWISTER,
	SHOT_SPIRITLANCE,
	SHOT_SCOURGEGLOW	= 13
};

// The first byte of the message of the server. Most values are a ShotType.
enum ShotMessage
{
	SHOTMSG_MAGMACANNON,
	SHOTMSG_ZEROCANNON,
	SHOTMSG_SCOURGE,
	SHOTMSG_WINDBLADE,
	SHOTMSG_STARGAZE,
	SHOTMSG_GALAXION,
	SHOTMSG_TWISTER				= 7,
	SHOTMSG_SPIRITLANCE			= 9,
	SHOTMSG_SPIRITLANCE_END		= 10,
	SHOTMSG_SCOURGEGLOW			= 13,
	SHOTMSG_SCOURGEGLOW_END		= 14,
	SHOTMSG_MAGMABLAST			= 15
};

// The arguments of a new shot are after the last argument of ShotMgr::AddShot.
#define ARG_FLOAT(args)			((float)va_arg(args, double))
#define ARG_VECTOR(args, vec)	{(vec).x = va_arg(args, float); (vec).y = va_arg(args, float); (vec).z = va_arg(args, float);}

// The size is 0x28.
class Shot : public ObjectEffect
{
	public:

						Shot(ObjectRef &object);				// 0x2009d6e0
		virtual			~Shot();								// 0x2009d780

		virtual void	Update(float fTime)			{}			// slot 1: 0x2009d7b0
		virtual bool	IsDone()					{return false;}	// slot 2: 0x2009d7c0
		virtual void	Init(va_list args)			{}			// slot 3: 0x2009d790
		// bServer is false if a weapon of this client makes the shot.
		virtual bool	Start(bool bServer)			{return true;}	// slot 4: 0x2009d7a0
		virtual void	UpdateShot(float fTime) = 0;			// slot 5
		virtual void	Stop()						{m_bDone = true;}	// slot 6: 0x2009d7d0
		virtual void	OnClear()					{}			// slot 7: 0x2009d820
		virtual void	OnObjectRemove(ObjectRef &object)	{}	// slot 8: 0x2009d830: for each object of the client
		virtual bool	CanRemove()					{return true;}	// slot 9: 0x2009d810: the owner is gone

		int				GetIndex();								// 0x2009d7e0: in the list, or -1

		bool			m_bDone;			// +0x08
		char			m_nID;				// +0x09
		int				m_nType;			// +0x0c: a ShotType
		HLOCALOBJ		m_hOwner;			// +0x10
		Timer			m_Timer;			// +0x14
};

// The creator of the shots. The size is 0x14.
class ShotMgr : public SfxCreator
{
	public:

						ShotMgr();									// 0x2009ca40

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2009cae0
		virtual void	Update(float fTime);						// 0x2009d500
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2009d610
		virtual void	Clear();									// 0x2009d690

		// If the list has a shot with the number nID, this shot starts again.
		static Shot*	AddShot(ShotMgr *pMgr, ObjectRef owner, int nType, bool bServer, char nID, ...);	// 0x2009d1f0

		Shot*			GetShot(int i)		{return (i >= 0 && i < m_Shots.m_nItems) ? m_Shots.m_pItems[i] : 0;}

		OwnerPtrList<Shot>	m_Shots;		// +0x04
		bool			m_Unknown10;
};

extern ShotMgr			g_ShotMgr;			// 0x201c0f00

#endif  // __SHOTMGR_H__
