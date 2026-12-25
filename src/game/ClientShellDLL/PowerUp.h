// PowerUp.h -- what the player sees when the character becomes stronger.
//
// cshell.dll 0x2005c080 to 0x2005e190. The names are ours. The client has one
// only, thus it shows one at a time.

#ifndef __POWERUP_H__
#define __POWERUP_H__

#include "FirePillar.h"
#include "FlyingSprite.h"
#include "OrbitTrail.h"
#include "PlasmaSphere.h"
#include "SfxMgr.h"

#define SFX_POWERUP			0x35

// A sprite that changes its width and its height. The size is 0x88.
class SparkleSprite : public FlyingSprite
{
	public:

						SparkleSprite()								// 0x2005c4a0
		{
			m_nSpeedX = 0;
			m_nSpeedY = 0;
			m_fAngleX = 0.0f;
			m_fAngleY = 0.0f;
			m_fScale = 1.0f;
		}
						// ~SparkleSprite: 0x2005e000

		virtual void	UpdateEffect(float fTime);					// 0x2005dd30

		void			SetSparkle(float fScale, float fSpeedX, float fSpeedY, float fRange);

		float			m_fScale;					// +0x6c: the center
		int				m_nSpeedX;					// +0x70: in entries of g_TrigTable each second
		int				m_nSpeedY;					// +0x74
		float			m_fAngleX;					// +0x78: an index of g_TrigTable
		float			m_fAngleY;					// +0x7c
		float			m_fRangeX;					// +0x80
		float			m_fRangeY;					// +0x84
};

// A FirePillar that changes with the time. No function that we know uses it. The size is 0x168.
class GrowingPillar
{
	public:

						GrowingPillar();							// 0x2005d9d0
						~GrowingPillar();							// 0x2005da40

		void			Setup(char *pSprite, DVector *pPos, DVector *pEndPos, DVector *pDir, float fTextureWidth,	// 0x2005da90
							float fTopAlpha, float fEndTopAlpha, float fBottomAlpha, float fEndBottomAlpha,
							float fHeight, float fEndHeight, float fTopRadius, float fEndTopRadius,
							float fBottomRadius, float fEndBottomRadius, float fTime);
		void			Clear();									// 0x2005dbf0
		void			Update(float fTime);						// 0x2005dc00
		bool			IsDone();									// 0x2005dd10

		FirePillar		m_Pillar;					// +0x000
		DVector			m_vStartPos;				// +0x120
		DVector			m_vMove;					// +0x12c
		float			m_fTopRadius;				// +0x138
		float			m_fTopRadiusChange;			// +0x13c
		float			m_fBottomRadius;			// +0x140
		float			m_fBottomRadiusChange;		// +0x144
		float			m_fTopAlpha;				// +0x148
		float			m_fTopAlphaChange;			// +0x14c
		float			m_fBottomAlpha;				// +0x150
		float			m_fBottomAlphaChange;		// +0x154
		float			m_fStartHeight;				// +0x158
		float			m_fHeightChange;			// +0x15c
		float			m_fTime;					// +0x160
		float			m_fAge;						// +0x164
};

// The size is 0x2404.
class PowerUp
{
	public:

						PowerUp();									// 0x2005c1f0
						~PowerUp();									// 0x2005c510

		void			Start(HLOCALOBJ hObject, DVector *pPos, float fTime);	// 0x2005c6f0
		void			Update(float fTime);						// 0x2005c7d0
		void			UpdateSphere(float fTime);					// 0x2005cbb0
		void			UpdateRays(float fTime);					// 0x2005cf80
		void			UpdateSparkles(float fTime);				// 0x2005d220
		void			UpdateBeams(float fTime);					// 0x2005d350
		void			Clear();									// 0x2005d450
		void			Stop();										// 0x2005d5e0
		void			AddRay();									// 0x2005d5f0
		void			AddBeam();									// 0x2005d730
		void			AddSparkle(DVector *pPos);					// 0x2005d850

		ActivePool<OrbitTrail>		*m_pRays;		// +0x0000: they leave sparkles
		ActivePool<SparkleSprite>	*m_pSparkles;	// +0x0004
		ActivePool<OrbitTrail>		*m_pBeams;		// +0x0008
		PlasmaSphere	m_Sphere;					// +0x000c
		HLOCALOBJ		m_hObject;					// +0x23ac
		DVector			m_vPos;						// +0x23b0
		bool			m_bActive;					// +0x23bc
		float			m_fAge;						// +0x23c0
		float			m_fTime;					// +0x23c4
		float			m_fNextRay;					// +0x23c8
		float			m_fNextBeam;				// +0x23cc
		float			m_fSphereTime;				// +0x23d0
		bool			m_bSphere;					// +0x23d4
		DRotation		m_Rot;						// +0x23d8
		DVector			m_vTurnSpeed;				// +0x23e8
		float			m_fSparkleTime;				// +0x23f4: of the last sparkle
		DVector			m_vAccel;					// +0x23f8: of the sparkles
};

class PowerUpCreator : public SfxCreator
{
	public:

						PowerUpCreator()	{}						// 0x2005c110
						~PowerUpCreator()	{}						// 0x2005c130

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2005c140
		virtual void	Update(float fTime);						// 0x2005c1a0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2005c1c0
		virtual void	Clear();									// 0x2005c1e0
		virtual void	Start(HLOCALOBJ hObject, DVector *pPos);	// 0x2005c170

		PowerUp			m_PowerUp;					// +0x0004
};

void	StartPowerUp(HLOCALOBJ hObject, DVector *pPos);				// 0x2005c0f0

#endif  // __POWERUP_H__
