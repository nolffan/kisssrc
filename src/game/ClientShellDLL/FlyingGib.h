// FlyingGib.h -- a part of a body that flies: it leaves blood in the air and on the walls.
//
// cshell.dll 0x2005ec00 to 0x20060340. The names are ours.

#ifndef __FLYINGGIB_H__
#define __FLYINGGIB_H__

#include "SfxMgr.h"
#include "MovingObject.h"
#include "EmitTracker.h"
#include "Rotation.h"

#define SFX_FLYINGGIB		0x23

class Canvas;

// The size is 0x98.
class FlyingGib : public BouncingObject, public ActiveItem
{
	public:

						FlyingGib()									// 0x2005f270
		{
			m_bDone = false;
			m_fTime = 0.0f;
			m_pCanvas = 0;
			m_bBlood = false;
			m_bFade = true;
			m_fFadeTime = 5.0f;
			VEC_INIT(m_vLastSplat);
			Reset();
		}
						~FlyingGib();								// 0x2005f350

		virtual void	OnTouch(CollisionInfo *pInfo, float fForce);	// 0x2005fc10
		virtual void	UpdateGib(float fTime);						// 0x2005f9f0
		virtual bool	IsDone();									// 0x2005fb80

		virtual void	Init()										// 0x2005f310
		{
			m_bDone = false;
			m_fTime = 0.0f;
			m_pCanvas = 0;
			m_bBlood = false;
			m_bFade = true;
			m_fFadeTime = 5.0f;
			VEC_INIT(m_vLastSplat);
			Reset();
		}
		virtual void	Term()				{Clear();}				// 0x2005f340

		// nGib is a line of the table of the models. nType is not used.
		void			Setup(DBYTE nGib, DVector *pPos, DVector *pDir, Rotation *pRot, float fSpeed, int nType, float fScale);	// 0x2005f3c0
		void			Setup(char *pModel, char *pSkin, DVector *pPos, DVector *pDir, Rotation *pRot, float fSpeed, int nType, float fScale,
							float fBounce, float fFadeTime, bool bFade);	// 0x2005f5c0
		void			Setup(HLOCALOBJ hObject, DVector *pDir, float fSpeed, int nType, float fScale, float fBounce, float fFadeTime, bool bFade);	// 0x2005f780
		void			Clear();									// 0x2005fba0
		void			AddDrop(DVector vPos);						// 0x2005ff80

		bool			m_bDone;					// +0x4c
		float			m_fTime;					// +0x50
		float			m_fFadeTime;				// +0x54
		bool			m_bFade;					// +0x58
		bool			m_bAnimDims;				// +0x59: nothing sets it
		DVector			m_vLastSplat;				// +0x5c: of the last blood on a wall
		EmitTracker		m_Tracker;					// +0x68
		Canvas			*m_pCanvas;					// +0x90
		bool			m_bBlood;					// +0x94
};

class FlyingGibCreator : public PoolCreatorBase<FlyingGib>
{
	public:

						FlyingGibCreator()		{m_pPool = new ActivePool<FlyingGib>(64);}	// 0x2005ec70
						~FlyingGibCreator()		{DeletePool();}		// 0x2005eda0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2005edd0
		virtual void	Update(float fTime);						// 0x2005f0c0
		// Clear: 0x2005f1f0

		// The last function has the first address of the table.
		virtual void	AddGib(HLOCALOBJ hObject, DVector *pDir, int nType, float fSpeed, float fScale, float fBounce, float fFadeTime, bool bFade);	// 0x2005f010
		virtual void	AddModel(char *pModel, char *pSkin, DVector *pPos, DVector *pDir, Rotation *pRot, int nType, float fSpeed, float fScale,
							float fBounce, float fFadeTime, bool bFade);	// 0x2005ef50
		virtual void	AddNumber(DVector *pPos, DVector *pDir, Rotation *pRot, DBYTE nGib, int nType, float fSpeed, float fScale);	// 0x2005eeb0
};

extern FlyingGibCreator	g_FlyingGibs;		// 0x201a0ef8
extern int				g_nGibs;			// 0x201a0f00: how many gibs there were

#endif  // __FLYINGGIB_H__
