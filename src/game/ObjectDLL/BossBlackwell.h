// BossBlackwell.h -- the boss Blackwell: its controller, its nodes, its body and its projectiles.
//
// object.lto 0x10013a80 to 0x10018c20. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __BOSSBLACKWELL_H__
#define __BOSSBLACKWELL_H__

#include "Boss.h"
#include "BossCommon.h"
#include "BossNode.h"
#include "SafeRef.h"

// The size is 0x7c.
class CBossControllerBlackwell : public CBossController
{
	public:

						CBossControllerBlackwell();
		virtual			~CBossControllerBlackwell();

		DECLARE_GAMECLASS(CBossControllerBlackwell)			// 0x10013cd0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);
		virtual void	Update();
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
		virtual void	OnCommand(char *pCommand);			// 0x10013f00: slot 28

		void			GetCenterPos(DVector *pPos);		// 0x10013fd0

		SafeRef			m_hCharacter;			// +0x58
		float			m_fStartY;				// +0x5c
		DVector			m_vBattleStart;			// +0x60
		DVector			m_vCenterRing;			// +0x6c
		int				m_bStarted;				// +0x78
};

// The size is 0x2b8.
class blackwellNode_t : public CBossNode
{
	public:

						blackwellNode_t(DBYTE nType=OT_WORLDMODEL);
		virtual			~blackwellNode_t();

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);

		bool			m_bDoubleSpawn;			// +0x2b4
};

// Not complete.
class CBossCharacterBlackwell : public CBossCharacter
{
	public:

		static CBossCharacterBlackwell*	FromHandle(HOBJECT &hObject);	// 0x100143a0
		static CBossCharacterBlackwell*	Spawn(DVector *pPos, DRotation *pRot, bool bClone, CBossControllerBlackwell *pController);	// 0x100144d0

		void			OnStageDone();						// 0x100159b0
		void			PlayAnim(int nAnim);				// 0x10015a10
		void			SetGoal(DVector *pPos);				// 0x10016d60
		void			Start();							// 0x10016d90
};

// The path of a missile that falls.
struct MissilePath
{
		void			Set(DVector *pFrom, DVector *pTo, float fTime);

		void			GetPos(float fTime, DVector *pPos)
		{
			float fDist = m_fSpeed * fTime;
			pPos->x = m_vDir.x * fDist + m_vStart.x;
			pPos->z = m_vDir.z * fDist + m_vStart.z;
			pPos->y = (m_fSpeedY - fTime * 300.0f) * fTime + m_vStart.y;
		}

		DVector			m_vStart;				// +0x00
		Direction		m_vDir;					// +0x0c
		float			m_fSpeedY;				// +0x18
		float			m_fSpeed;				// +0x1c
};

// The size is 0x7c.
class CBossBlackwellHatMissile : public CBossEffect
{
	public:

						CBossBlackwellHatMissile();
		virtual			~CBossBlackwellHatMissile();

		DECLARE_GAMECLASS(CBossBlackwellHatMissile)			// 0x10017830

		static CBossBlackwellHatMissile*	Spawn(DVector *pFrom, DVector *pTo, float fTime);	// 0x100179b0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{}
		virtual void	InitialUpdate(int nType);
		virtual void	Update();
		virtual void	TouchNotify(ObjectRef hObject, float fForce);
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
		virtual void	Unknown20(DamageInfo *pDamage);

		void			Steer();							// 0x10017d60: not written
		void			Explode();							// 0x10018080
		void			DamagePlayers(DVector *pPos);		// 0x100180d0

		MissilePath		m_Path;					// +0x54
		float			m_fTimeLeft;			// +0x74
		float			m_fTime;				// +0x78: from the start of the path
};

// The size is 0x6c.
class CBossBlackwellFireBreath : public CBossEffect
{
	public:

						CBossBlackwellFireBreath();
		virtual			~CBossBlackwellFireBreath();

		static CBossBlackwellFireBreath*	Create(ObjectCreateStruct *pStruct);			// 0x100184e0
		static CBossBlackwellFireBreath*	Spawn(DVector *pPos, DVector *pDir);			// 0x10018620

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)		{}
		virtual void	InitialUpdate(int nType);
		virtual void	Update();
		virtual void	TouchNotify(ObjectRef hObject, float fForce);
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);

		void			Steer(DVector *pPos, float fDelta);								// 0x10018910
		void			Remove();														// 0x10018b50
		void			SetDims(DVector *pMin, DVector *pMax, bool bFlag);				// 0x100187f0

		float			m_fTime;				// +0x54
		bool			m_bSteer;				// +0x58
		DVector			m_vDir;					// +0x5c
		float			m_fSpeed;				// +0x68
};

#endif  // __BOSSBLACKWELL_H__
