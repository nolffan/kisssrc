// Boss.h -- CBossController, CBossCharacter and CBossEffect, the bases of the bosses of the levels.
//
// object.lto 0x10013010 to 0x100137c0. The names are ours, but for the names of the classes.

#ifndef __BOSS_H__
#define __BOSS_H__

#include "BaseClass.h"

// The object that the level designer puts in the level. It makes the
// character of the boss. The size is 0x58.
class CBossController : public CBaseClass
{
	public:

						CBossController(DBYTE nType=OT_MODEL);
		virtual			~CBossController();

		DECLARE_GAMECLASS(CBossController)					// 0x10013080

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
		virtual void	OnCommand(char *pCommand)	{}		// slot 28

		bool			m_bUnknown54;			// +0x54
};

// The body of the boss. The size is 0x58.
class CBossCharacter : public CBaseClass
{
	public:

						CBossCharacter(DBYTE nType=OT_MODEL);
		virtual			~CBossCharacter();

		DECLARE_GAMECLASS(CBossCharacter)					// 0x100133d0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
		virtual bool	Unknown22()			{return true;}
		virtual bool	Unknown24();
		virtual void	ClearHealth();						// 0x10013490: slot 28

		float			m_fHealth;				// +0x54
};

// The size is 0x54.
class CBossEffect : public CBaseClass
{
	public:

						CBossEffect(DBYTE nType=OT_MODEL);
		virtual			~CBossEffect();

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
};

#endif  // __BOSS_H__
