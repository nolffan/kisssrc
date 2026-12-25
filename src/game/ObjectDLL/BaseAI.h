// BaseAI.h -- CBaseAI, the base of the monsters and of some bosses.
//
// object.lto 0x1006b350 to 0x1006d3d0. The names of the members and of the
// functions are ours.

#ifndef __BASEAI_H__
#define __BASEAI_H__

#include "BaseClass.h"
#include "AIGoal.h"
#include "MonsterAnims.h"

// What a shot hit. (Not complete.)
struct SplatInfo
{
	DDWORD		m_Unknown00;
	DDWORD		m_Unknown04;
	HPOLY		m_hPoly;				// +0x08
	DPlane		m_Plane;				// +0x0c
	HOBJECT		m_hObject;				// +0x1c
	DVector		m_vDir;					// +0x20
	float		m_fDist;				// +0x2c
};

enum BloodType
{
	BLOOD_RED		= 1,
	BLOOD_GREEN		= 2
};

// The size is 0x160.
class CBaseAI : public CBaseClass
{
	public:

						CBaseAI(DBYTE nType=OT_WORLDMODEL);				// 0x1006b520
						~CBaseAI();										// 0x1006b7f0

		DECLARE_GAMECLASS(CBaseAI)										// 0x1006b440
		static CBaseAI*	FromObject(CBaseClass *pObject);				// 0x1006b4c0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1006b8b0
		virtual void	InitialUpdate(int nType);						// 0x1006b960
		virtual void	Update();										// 0x1006ba20
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1006d0c0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1006cd60
		virtual bool	Unknown21()			{return Unknown28();}		// 0x1006bde0
		virtual bool	Unknown24()			{return false;}

		virtual bool	Unknown28()			{return false;}
		virtual void	Resume();										// 0x1006bd60: 29, after a pause
		virtual void	AddSplat(SplatInfo *pInfo);						// 0x1006be00: 30
		virtual void	Think();										// 0x1006bbb0: 31
		virtual void	Move();											// 0x1006bbc0: 32
		virtual void	CheckGround();									// 0x1006c6b0: 33
		virtual void	PlaySound(char *pName);							// 0x1006cab0: 34
		virtual void	InitAnims();									// 0x1006c750: 35
		virtual void	SetAnim(char *pName, bool bLoop);				// 0x1006caf0: 37
		virtual void	SetAnim(int nAnim, bool bLoop);					// 0x1006cc20: 36

		void			Accelerate(DVector vDir, float fSpeed, DVector *pVel, float fAccel, float fTime);	// 0x1006bc00
		float			CanSeePoint(DVector vPos, HOBJECT hObject);		// 0x1006bf20: the distance, or -1
		float			CanSeeObject(HOBJECT hObject, bool bCheckCone);	// 0x1006c190: the distance, or -1
		bool			TurnToObject(HOBJECT hObject);					// 0x1006c3b0
		bool			TurnToPoint(DVector vPos);						// 0x1006c410: true if the turn is complete
		bool			TurnToDir(DVector vDir);						// 0x1006c620

		void			SetNextUpdate(float fTime)
						{g_pServerDE->SetNextUpdate(m_hObject, fTime);}

		void			StartAnim(HMODELANIM hAnim, bool bLoop)
		{
			bool bWasLoop = g_pServerDE->GetModelLooping(m_hObject) ? true : false;
			bool bDone = (g_pServerDE->GetModelPlaybackState(m_hObject) & MS_PLAYDONE) != 0;

			m_bLoop = bLoop;
			if(hAnim != m_hAnim)
			{
				g_pServerDE->SetModelLooping(m_hObject, bLoop ? DTRUE : DFALSE);
				g_pServerDE->SetModelAnimation(m_hObject, hAnim);
				m_hAnim = hAnim;
			}
			else if(m_bRestartAnim == true || bDone == true)
			{
				g_pServerDE->ResetModelAnimation(m_hObject);
				g_pServerDE->SetModelLooping(m_hObject, bLoop ? DTRUE : DFALSE);
			}
			else if(bLoop != bWasLoop)
				g_pServerDE->SetModelLooping(m_hObject, bLoop ? DTRUE : DFALSE);
			m_bRestartAnim = false;
		}

		DVector			m_vPos;				// +0x54
		DVector			m_vForward;			// +0x60
		float			m_fTime;			// +0x6c
		float			m_fFrameTime;		// +0x70
		float			m_fUpdateInterval;	// +0x74
		float			m_fThinkInterval;	// +0x78
		float			m_fNextThink;		// +0x7c
		float			m_fMoveInterval;	// +0x80
		float			m_fNextMove;		// +0x84
		float			m_fGroundInterval;	// +0x88
		float			m_fNextGround;		// +0x8c
		bool			m_bOnGround;		// +0x90
		float			m_fLandTime;		// +0x94: the last sound of a landing
		AIStuck			m_Stuck;			// +0x98
		AIGoal			m_Goal;				// +0xd4
		float			m_fSightRange;		// +0x120
		float			m_fSightCos;		// +0x124
		float			m_fSightLight;		// +0x128: 1 if the light is not important
		DVector			m_vEye;				// +0x12c
		DVector			m_vTurnRate;		// +0x138
		float			m_fTurnTime;		// +0x144
		bool			m_bFaceGoal;		// +0x148
		bool			m_bPaused;			// +0x149
		bool			m_bLoop;			// +0x14a
		HMODELANIM		m_hAnim;			// +0x14c
		bool			m_bRestartAnim;		// +0x150
		MonsterAnims	*m_pAnims;			// +0x154
		DDWORD			m_dwFlags;			// +0x158: AIF_
		int				m_nBlood;			// +0x15c: a BloodType
};

// Gives an object the dimensions of its animation.
inline void SetDimsToAnim(HOBJECT hObject, DVector *pMin, DVector *pMax)
{
	g_pServerDE->GetModelAnimUserDims(hObject, pMin, pMax, g_pServerDE->GetModelAnimation(hObject));
	g_pPhysicsLT->SetObjectDims(hObject, pMin, pMax, 0);
}

// The flags of m_dwFlags.
#define AIF_ACCELERATE	0x01				// the velocity changes slowly
#define AIF_FLY			0x02
#define AIF_NOMOVE		0x04
#define AIF_NOGIB		0x10

// The two switches of the AI: the pause, and the second one makes the monsters blind.
void	SetAIPaused(bool bPaused);			// 0x1006bd20
bool	IsAIPaused();						// 0x1006bd30
void	SetAIBlind(bool bBlind);			// 0x1006bd40
bool	IsAIBlind();						// 0x1006bd50

// Text for a debug build. It does nothing in retail (0x10001140).
void	AIPrintf(CBaseAI *pAI, char *pFormat, ...);

#endif  // __BASEAI_H__
