// BossCommon.h -- what the files of the bosses use from the other parts of the DLL.
//
// object.lto. The names are ours. Other files define these functions and data.

#ifndef __BOSSCOMMON_H__
#define __BOSSCOMMON_H__

#include <math.h>
#include <string.h>
#include "BaseClass.h"
#include "Damage.h"

// The health bar of a boss. A bar shows if the console variable DamageBars is
// not less than m_nLevel. The size is 0x2c.
class DamageBar
{
	public:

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

// Throws a part of a body. The velocity is pVel, the position is random in the box.
void	SpawnGib(HOBJECT hObject, DVector *pPos, DVector *pMin, DVector *pMax, float fUnknown, DVector *pVel,
			float fTime, int nUnknown, int nUnknown2);							// 0x100d9890
// Copies pIn to pOut, and turns it by a random angle that is not more than fAngle.
void	SpreadRotation(DRotation *pIn, DRotation *pOut, float fAngle);			// 0x100d2c70

// Turns pFrom to pTo with a limited rate.
void	TurnVector(DVector *pFrom, DVector *pTo, float fRate, float fTime, DVector *pOut);	// 0x100d2910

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
};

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

void	AddMuzzleFlash(DVector *pPos, DVector *pDir, char *pSprite, float fVal1, float fVal2);	// 0x100da570 (name ours)
void	AddNodeFlare(HOBJECT hObject, char *pNode, char *pSprite, float fScale);	// 0x100da1a0 (name ours)
void	AddPoundEffect(DVector *pPos, float fScale);					// 0x100da320 (name ours)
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
