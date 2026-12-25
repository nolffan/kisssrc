// MoveMgr.h -- the movement of the player: the client moves the player and tells the server.
//
// cshell.dll 0x200ba5a0 to 0x200be7d0. The names are ours.

#ifndef __MOVEMGR_H__
#define __MOVEMGR_H__

#include "ClientGlobals.h"
#include "Pool.h"

// What the player does: bits.
#define CONTROL_RUN			0x00001
#define CONTROL_DUCK		0x00002
#define CONTROL_JUMP		0x00004
#define CONTROL_FORWARD		0x00008
#define CONTROL_BACKWARD	0x00010
#define CONTROL_LEFT		0x00020
#define CONTROL_RIGHT		0x00040
#define CONTROL_STRAFE		0x00080
#define CONTROL_POSE		0x00100
#define CONTROL_STRAFERIGHT	0x00200
#define CONTROL_STRAFELEFT	0x00400
#define CONTROL_FIRE		0x00800
#define CONTROL_SPECIAL		0x01000
#define CONTROL_USE			0x02000
#define CONTROL_LOOKUP		0x04000
#define CONTROL_LOOKDOWN	0x08000
#define CONTROL_MOVEUP		0x10000

// The mouse or the joystick moves the player: bits.
#define AXIS_FORWARD		1
#define AXIS_BACKWARD		2
#define AXIS_LEFT			4
#define AXIS_RIGHT			8

// A container that the player is in. The size is 0x30.
class MoveContainer : public PoolItem
{
	public:

						MoveContainer()		{m_pNext = 0;}		// 0x200ba790
						~MoveContainer()	{}					// 0x2004e5d0

		virtual void	Init()				{}

		DBYTE			m_nDrag;			// +0x0c: the number of an item of s_fDrag
		DBYTE			m_nGravity;			// +0x0d: of s_fGravity
		DBYTE			m_nDepth;			// +0x0e: 0 to 5: how much of the player is in it
		DVector			m_vCurrent;			// +0x10
		int				m_nCode;			// +0x1c: CC_
		bool			m_bHidden;			// +0x20
		HLOCALOBJ		m_hObject;			// +0x24
		D_WORD			m_nID;				// +0x28: of the server
		MoveContainer	*m_pNext;			// +0x2c
};

// The size is 0x14.
class MoveContainerList : public Pool<MoveContainer>
{
	public:

						MoveContainerList(int nMax) : Pool<MoveContainer>(nMax)
		{
			m_nCount = 0;
			m_pFirst = 0;
		}
						~MoveContainerList()	{RemoveAll();}		// 0x200ba7e0

		void			RemoveAll()
		{
			MoveContainer *pItem = m_pFirst;
			while(pItem)
			{
				MoveContainer *pNext = pItem->m_pNext;
				Free(pItem);
				pItem = pNext;
			}
			m_nCount = 0;
			m_pFirst = 0;
		}

		void			Add(MoveContainer &item)
		{
			MoveContainer *pItem = Alloc();
			if(pItem)
			{
				MoveContainer *pNext = m_pFirst;
				m_pFirst = pItem;
				pItem->m_pNext = pNext;
				m_nCount++;
				pNext = pItem->m_pNext;
				*pItem = item;
				pItem->m_pNext = pNext;
			}
		}

		void			Remove(D_WORD nID)
		{
			MoveContainer *pLast = 0;
			for(MoveContainer *pItem = m_pFirst; pItem; pItem = pItem->m_pNext)
			{
				if(pItem->m_nID == nID)
				{
					if(!pLast)
						m_pFirst = pItem->m_pNext;
					else
						pLast->m_pNext = pItem->m_pNext;
					Free(pItem);
					m_nCount--;
					return;
				}
				pLast = pItem;
			}
		}

		MoveContainer	*m_pFirst;			// +0x0c
		int				m_nCount;			// +0x10
};

// The size is 0x1ec.
class MoveMgr
{
	public:

						MoveMgr(CClientShell *pShell);				// 0x200ba650
						~MoveMgr();									// 0x200ba7b0

		bool			Init(CClientShell *pShell);					// 0x200ba8a0
		void			ReadAxes(float *pOffsets);					// 0x200ba980: the mouse moves the player with the strafe key
		void			ReadCommands();								// 0x200baa80
		bool			ReadSceneCommands();						// 0x200a7f80: false if no scene moves the player. Another file has it
		void			UpdateGround(DVector *pVel);				// 0x200bad10

		// The argument names are not sure: no code calls it.
		void			StepUp(bool p1, bool p2, bool bUp, bool p4, bool p5, bool bDown, float fHeight, DVector *pPos);	// 0x200baf00: nothing calls it
		bool			IsInLiquid();								// 0x200baf90

		// The velocity that the player wants, and its size.
		void			GetWishMove(DVector *pForward, DVector *pRight, DVector *pUp, DVector *pWish, float *pSpeed);	// 0x200bafd0
		float			GetFriction();								// 0x200bb400
		void			ApplyLadder(MoveContainer *pItem, DVector *pVel);	// 0x200bb410
		void			ApplyLiquid(MoveContainer *pItem, DVector *pVel);	// 0x200bb440
		bool			IsClimbing()		{return m_bClimbing;}	// 0x200bb834
		int				GetDepth(HLOCALOBJ hContainer);				// 0x200bb840: 0 to 5
		void			UpdateContainers();							// 0x200bb950
		void			ApplyContainers(DVector *pVel);				// 0x200bba20
		void			ApplyFriction(DVector *pVel, float fFriction);	// 0x200bbb00
		void			Accelerate(DVector *pWish, float fSpeed, DVector *pVel, float fAccel);	// 0x200bbbd0
		void			MoveNoClip(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel);	// 0x200bbcc0
		void			MoveSpectator(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel);	// 0x200bbd60
		bool			CanJumpOut(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel);	// 0x200bbdf0
		void			JumpOut(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel);		// 0x200bc190
		void			MoveOnLadder(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel);	// 0x200bc230
		void			MoveInLiquid(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel);	// 0x200bc2c0
		void			MoveOnGround(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel);	// 0x200bc3c0
		void			Move();										// 0x200bc560
		void			UpdateModel(bool bForce);					// 0x200bc8b0
		bool			Unknownbc9b0();								// 0x200bc9b0
		void			SetStandDims(int p1);						// 0x200bc9c0
		void			ApplyVelocity();							// 0x200bca10
		void			ApplyOffset();								// 0x200bcad0
		void			MoveTo(DVector *pPos);						// 0x200bcb50
		void			SendUpdate();								// 0x200bcb80
		void			UpdateShellSpeed();							// 0x200bcd30
		void			UpdateClientObject();						// 0x200bcda0
		void			SlowDown();									// 0x200bcde0
		void			Update();									// 0x200bcf40
		void			SendView();									// 0x200bd040: with the "use" command
		void			SetNoClip(bool bOn);						// 0x200bd0d0
		void			SetSpectator(bool bOn);						// 0x200bd1a0
		void			CreateModel(char *pModel, char *pSkin);		// 0x200bd230

		void			ReadContainer(HMESSAGEREAD hRead, MoveContainer *pItem);	// 0x200bd570
		void			ReadNewContainers(HMESSAGEREAD hRead);		// 0x200bd660
		void			ReadOldContainers(HMESSAGEREAD hRead);		// 0x200bd7a0
		void			ReadPhysics(HMESSAGEREAD hRead);			// 0x200bd870
		void			ReadPos(HMESSAGEREAD hRead);				// 0x200bdc10
		void			SetPendingPos(DVector vPos);				// 0x200bdd70
		void			ApplyPendingPos();							// 0x200bdd90
		void			ReadImpulse(HMESSAGEREAD hRead);			// 0x200bddc0
		void			ReadVelocity(HMESSAGEREAD hRead);			// 0x200bde40: no effect
		void			Unknownbde80();								// 0x200bde80: empty

		// The arguments of the client shell functions of the same name.
		DRESULT			OnObjectMove(HLOCALOBJ hObj, bool bTeleport, DVector *pNewPos);			// 0x200bde90
		DRESULT			OnObjectRotate(HLOCALOBJ hObj, bool bTeleport, DRotation *pNewRot);		// 0x200bdf10
		void			OnObjectRemove(HLOCALOBJ hObj);				// 0x200bdf90
		void			OnModelKey(HLOCALOBJ hObj, ArgList *pArgs);	// 0x200bdfb0
		void			AddOffset(DVector *pOffset);				// 0x200bdfd0

		void			UpdateStepSounds();							// 0x200be040
		void			GetStepSounds(char **ppLeft, char **ppRight);	// 0x200be370
		char*			GetLandSound();								// 0x200be480
		bool			StartDuck();								// 0x200be4f0
		bool			StopDuck();									// 0x200be540: false if there is no room
		void			UpdateDuck();								// 0x200be590

		// A cinematic can move the player to a point.
		void			SetTarget(DVector vPos);					// 0x200be630
		void			ClearTarget();								// 0x200be650
		bool			HasTarget()			{return m_bTarget;}		// 0x200be660
		bool			IsBlocked();								// 0x200be670: the speed is not that of the target
		void			SetTargetSpeed(float fSpeed);				// 0x200be6f0
		float			GetTargetSpeed()	{return m_fTargetSpeed;}	// 0x200be710
		bool			IsAtTarget(float fDist, bool bMove);		// 0x200be720

		bool				m_bPendingPos;		// +0x000
		DVector				m_vPendingPos;		// +0x004
		bool				m_bTarget;			// +0x010
		DVector				m_vTarget;			// +0x014
		float				m_fTargetSpeed;		// +0x020
		float				m_fMaxTargetSpeed;	// +0x024
		DBYTE				m_nPosCode;			// +0x028: from the server, and back to it
		DVector				m_Unknown2c;
		HLOCALOBJ			m_hObject;			// +0x038: the player, on this client only
		DDWORD				m_Unknown3c;
		float				m_fSendTime;		// +0x040: the time since the last update for the server
		DDWORD				m_dwFlags;			// +0x044: CONTROL_
		DDWORD				m_dwOldFlags;		// +0x048
		DDWORD				m_dwAxes;			// +0x04c: AXIS_
		float				m_fAxisTime;		// +0x050
		bool				m_bOnGround;		// +0x054
		bool				m_bInLiquid;		// +0x055
		bool				m_bInContainer;		// +0x056
		bool				m_bClimbing;		// +0x057
		bool				m_bSwimming;		// +0x058: at the surface
		bool				m_Unknown59;
		bool				m_bJumpOut;			// +0x05a: out of the water
		bool				m_Unknown5b;
		bool				m_bSpectator;		// +0x05c
		bool				m_bWasUnderWater;	// +0x05d
		bool				m_bRun;				// +0x05e
		bool				m_Unknown5f;
		bool				m_bNoClip;			// +0x060
		bool				m_bUnderWater;		// +0x061: the camera
		bool				m_bSticky;			// +0x062: in quicksand or in cold tar
		float				m_fJumpSpeed;		// +0x064
		float				m_fJumpScale;		// +0x068
		float				m_Unknown6c;		// from the server
		float				m_fWalkSpeed;		// +0x070
		float				m_fRunSpeed;		// +0x074
		DDWORD				m_Unknown78;
		float				m_Unknown7c;		// from the server
		float				m_fAccel;			// +0x080
		float				m_fAccelScale;		// +0x084
		float				m_fMaxSpeed;		// +0x088
		MoveContainerList	*m_pContainers;		// +0x08c
		DVector				m_vMin;				// +0x090
		DVector				m_vVelocity;		// +0x09c
		float				m_fFrameTime;		// +0x0a8
		float				m_fTime;			// +0x0ac
		DDWORD				m_Unknownb0;
		float				m_fGroundTime;		// +0x0b4: the last time on the ground
		bool				m_bScene;			// +0x0b8: a scene moves the player
		char				m_ModelName[0x7f];	// +0x0b9
		char				m_SkinName[0x7f];	// +0x138
		bool				m_bOffset;			// +0x1b7
		DVector				m_vOffset;			// +0x1b8: from the server: for the next frame
		bool				m_bTeleported;		// +0x1c4
		bool				m_bLeftStep;		// +0x1c5
		float				m_fStepTime;		// +0x1c8
		HPOLY				m_hGround;			// +0x1cc
		bool				m_bDuck;			// +0x1d0
		bool				m_bOldDuck;			// +0x1d1
		float				m_fDuckEnd;			// +0x1d4: a time
		float				m_fDuckStart;		// +0x1d8: a time
		int					m_nDepth;			// +0x1dc: 0 to 5
		int					m_nLiquid;			// +0x1e0: CC_
		bool				m_bAlwaysRun;		// +0x1e4
		int					m_Unknown1e8;
};

extern DVector			g_vPlayerMin;			// 0x201c5d88: the box of the player
extern DVector			g_vPlayerMax;			// 0x201c5d78

#endif  // __MOVEMGR_H__
