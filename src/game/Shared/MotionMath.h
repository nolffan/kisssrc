// MotionMath.h -- vectors, rotations and curves for the motion of the objects.
//
// object.lto 0x100d28c0 to 0x100d32d0. The names are ours.

#ifndef __MOTIONMATH_H__
#define __MOTIONMATH_H__

#include "VectorNorm.h"

// Gives a random direction with the length 1.
void	RandomDirection(DVector *pDir);						// 0x100d28c0, 0x200b13a0

// Turns a direction to another direction, at most fRate * fTime radians.
void	TurnDirection(DVector *pFrom, DVector *pTo, float fRate, float fTime, DVector *pOut);	// 0x100d2910, 0x200b13f0

// Turns a rotation around a random axis, at most fMaxAngle radians.
void	RandomizeRotation(DRotation *pIn, DRotation *pOut, float fMaxAngle);	// 0x100d2c70, 0x200b1750

// The same for a direction. Only cshell.dll has it.
void	RandomizeDirection(DVector *pIn, DVector *pOut, float fMaxAngle);	// 0x200b17b0

void	RotateVectorY(DVector *pIn, DVector *pOut, float fAngle);	// 0x100d2cd0, 0x200b18d0
void	RotateVector(DVector *pIn, DVector *pAxis, DVector *pOut, float fAngle);	// 0x100d2d10, 0x200b1910

// Changes a speed to another speed. Gives the distance.
float	ChangeSpeed(float fTime, float fAccel, float fSpeed, float fNewSpeed, float *pSpeed);	// 0x100d2da0, 0x200b19f0

// Turns pForward around pUp to the side of pTarget.
void	TurnToTarget(DVector *pForward, DVector *pTarget, DVector *pUp, float fRate, float fTime);	// 0x100d2e60, 0x200b1a60

float	AimAtHeight(DVector *pDir, DVector *pFrom, DVector *pTo, DVector *pOut);	// 0x100d2fe0, 0x200b1be0

// true if the plane cuts an edge of the box, or a line. Only cshell.dll has them.
bool	BoxCrossesPlane(DVector *pMin, DVector *pMax, DVector *pPos, DPlane *pPlane);	// 0x200b1cb0
bool	LineCrossesPlane(DVector *pFrom, DVector *pTo, DPlane *pPlane);	// 0x200b21e0

// Gives the sides of a plane that a box touches: 1 the front, 2 the back.
int		BoxPlaneSides(DVector *pMin, DVector *pMax, DPlane *pPlane);	// 0x100d30b0, 0x200b22c0

extern DVector	g_vDown;				// 0x1016de08

// A motion with a constant acceleration.
class MotionCurve
{
	public:

					MotionCurve();								// 0x100d3200
		void		Set(float fAccel, float fSpeed, float fStart, float fTime);	// 0x100d3220
		void		Advance(float fTime);						// 0x100d3260
		float		GetSpeed();									// 0x100d3270
		float		GetExtreme();								// 0x100d3280
		float		GetPos(float fTime);						// 0x100d32a0
		void		Save(HMESSAGEWRITE hWrite);					// 0x100c7180
		void		Load(HMESSAGEREAD hRead);					// 0x100c71e0

		float		m_fAccel;			// +0x00
		float		m_fSpeed;			// +0x04
		float		m_fStart;			// +0x08
		float		m_fTime;			// +0x0c
};

#endif  // __MOTIONMATH_H__
