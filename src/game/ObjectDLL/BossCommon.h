// BossCommon.h -- what the files of the bosses use from the other parts of the DLL.
//
// object.lto. The names are ours. Other files define these functions and data.

#ifndef __BOSSCOMMON_H__
#define __BOSSCOMMON_H__

#include <math.h>
#include <string.h>
#include "BaseClass.h"
#include "Damage.h"
#include "Gibs.h"
#include "MotionMath.h"

// The health bar of a boss. A bar shows if the console variable DamageBars is
// not less than m_nLevel. The size is 0x2c.
class DamageBar
{
	public:

					DamageBar();													// 0x100eaa50
					DamageBar(int nLevel, float fMax, char *pName, float fTime);	// 0x100eaab0

		int			m_nLevel;			// +0x00
		float		m_fMax;				// +0x04
		char		m_Name[32];			// +0x08
		float		m_fTime;			// +0x28
};

void	ShowDamageBar(HOBJECT *phObject, float fHealth, DamageBar *pBar);	// 0x100ea7c0
void	HideDamageBar(HOBJECT *phObject);									// 0x100eaa10

extern int		g_nDifficulty;			// 0x1015b678: 0 is the lowest, 4 is the highest

// Starts the script object with this name.
void	RunScriptObject(char *pName);										// 0x10041f20

// Effects on the clients. The first gives the ID of the beam, or -1.
int		StartBeam(HOBJECT hObject, char *pNode, DVector *pPos, char *pSprite, DDWORD dwFlags);	// 0x100d9bb0
void	StopBeam(int nID);													// 0x100da110
void	StartSparks(HOBJECT hObject, char *pSprite, DVector *pPos, DVector *pDir);	// 0x100da450

// A beam between two nodes of two models.
void	StartNodeBeam(HOBJECT hObject1, char *pNode1, HOBJECT hObject2, char *pNode2, char *pSprite, DDWORD dwFlags);	// 0x100d9da0
void	AddSpriteTrail(CBaseClass *pObject, DVector *pVec, char *pSprite, float fVal);	// 0x100da6b0
void	AddSpinSprite(CBaseClass *pObject, DVector *pSpin, char *pSprite);				// 0x100daa00
void	AddBurst(DVector *pPos, char *pSprite, float fVal, DBYTE nVal);					// 0x100dab00

// Copies pIn to pOut, and turns it by a random angle that is not more than fAngle.
void	SpreadRotation(DRotation *pIn, DRotation *pOut, float fAngle);			// 0x100d2c70

extern DVector	g_vUp;					// 0x1016de48

#define SPR_LIGHTNING	"sprites/credits/lightning.spr"

// A direction. (The name is ours.)
class Direction : public DVector
{
	public:

		// Makes the length 1, and gives the old length. A short vector
		// becomes 0, 0, 1. (0x10018a20)
		float		Normalize()
		{
			float fLen = MagSqr();
			if(fLen < 0.0001f)
			{
				Init(0.0f, 0.0f, 1.0f);
				return 0.0f;
			}
			fLen = (float)sqrt(fLen);
			*this *= 1.0f / fLen;
			return fLen;
		}

		// Retail has this function out of line at 0x1001ca40, and copies of it.
		float		DotRef(const DVector &v) const	{return x*v.x + y*v.y + z*v.z;}

		// The same as Normalize, with DotRef.
		float		NormalizeDot()
		{
			float fLen = DotRef(*this);
			if(fLen < 0.0001f)
			{
				Init(0.0f, 0.0f, 1.0f);
				return 0.0f;
			}
			fLen = (float)sqrt(fLen);
			*this *= 1.0f / fLen;
			return fLen;
		}

		// The same, but without the height.
		float		NormalizeXZ()
		{
			float fLen = x*x + z*z;
			if(fLen < 0.0001f)
			{
				Init(0.0f, 0.0f, 1.0f);
				return 0.0f;
			}
			y = 0.0f;
			fLen = (float)sqrt(fLen);
			float fScale = 1.0f / fLen;
			x *= fScale;
			z *= fScale;
			return fLen;
		}
};

// A beam between two points.
void	StartPointBeam(DVector *pFrom, DVector *pTo, char *pSprite, D_WORD wFlags);	// 0x100d9a30

// A beam between two nodes, with the indices of the names.
void	StartNodeBeam(HOBJECT hObject1, int nNode1, HOBJECT hObject2, int nNode2, int nSprite, D_WORD wFlags);	// 0x100d9ff0

// A sprite on a node of a model. It turns.
void	AddNodeSprite(CBaseClass *pObject, DVector *pSpin, char *pNode, char *pSprite, float fVal1, float fVal2);	// 0x100da800

// Makes a gib from a model.
void	SpawnGib(char *pModel, char *pSkin, HOBJECT hObject, DVector *pPos, DVector *pVel, DRotation *pRot,
			float fScale, int n1, float fTime, int nBlood, bool bUnknown);		// 0x100d9530

// Gives false for the object that is pUserData.
DBOOL	RayFilter(HOBJECT hObject, void *pUserData);				// 0x10102730

// The commands of MID_CINEMATIC to the clients. (The names are ours.)
void	StartCinematic();											// 0x100c5880: command 4
void	SetCinematicCamera(DVector *pPos, DRotation *pRot);			// 0x100c58c0: command 5
void	EndCinematic();												// 0x100c5960: command 7
void	SetCinematicFlag0(bool bFlag);								// 0x100c59a0: command 0
void	SetCinematicFlag1(bool bFlag);								// 0x100c5a10: command 1

// Sets a flag at +0x13e. Its meaning is not known.
inline void SetPlayerFlag13e(void *pPlayer)
{
	((bool*)pPlayer)[0x13e] = true;
}

void	SetAIPaused(bool bPaused);									// 0x1006bd20

// Keeps a frame time that is too long at 0.2 seconds.
inline float LimitFrameTime(float fTime)
{
	return fTime > 0.2f ? 0.2f : fTime;
}

// The length of a line. A short line gives 0.
inline float LineLength(float x, float y, float z)
{
	float fLen = x*x + y*y + z*z;
	if(fLen <= 0.00001)
		return 0.0f;
	return (float)sqrt(fLen);
}

inline float LineLengthXZ(float x, float z)
{
	float fLen = x*x + z*z;
	if(fLen <= 0.00001)
		return 0.0f;
	return (float)sqrt(fLen);
}

// Changes an angle to an angle from 0 to 2 pi.
inline void WrapAngle(float &fAngle)
{
	fAngle = (float)(fAngle - floor(fAngle * (1.0f/MATH_CIRCLE)) * MATH_CIRCLE);
}

// Makes an invisible object that gives the damage to its owner. The names are ours.
CBaseClass*	AddHitBox(DVector *pPos, DVector *pMin, DVector *pMax, HOBJECT hOwner, DDWORD dwClipFlags);	// 0x100d63d0

// The same as LineLengthXZ, but with a different limit.
inline float LineLengthXZ2(float x, float z)
{
	float fLen = x*x + z*z;
	if(fLen < 0.0001f)
		return 0.0f;
	return (float)sqrt(fLen);
}

// A function that some points give, with a line between two points.
class Curve
{
	public:

					Curve();										// 0x10002c40
					~Curve();										// 0x10002c50

		void		SetLine(float x1, float y1, float x2, float y2);	// 0x10102c70
		void		AddPoint(float x, float y);						// 0x10102ca0
		float		Get(float x);									// 0x10102db0

		DDWORD		m_Unknown00;
		DDWORD		m_Unknown04;
};

void	AddExplosion(DVector *pPos);									// 0x100da3c0 (name ours)

// A string property goes to an array of 127 characters.
#define COPY_SCRIPTNAME(dest, src) \
	if(!(src)) \
		(dest)[0] = 0; \
	else \
	{ \
		strncpy((dest), (src), sizeof(dest)-1); \
		(dest)[sizeof(dest)-1] = 0; \
	}

#endif  // __BOSSCOMMON_H__
