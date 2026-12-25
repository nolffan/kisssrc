// FireSwarm.h -- the balls of fire that stay on a boss when it dies. (The names are ours.)

#ifndef __FIRESWARM_H__
#define __FIRESWARM_H__

#include "ClientGlobals.h"
#include "Motion.h"
#include "Visual.h"

// Two groups of balls that fly around the object.
__forceinline SwarmVisual* CreateFireSwarm(ObjectRef &object, int nFirst, float fFirstRadius, int nSecond, float fSecondRadius)
{
	SwarmVisualInfo info;

	g_pClientDE->GetObjectPos(object.m_hObject, &info.m_vPos);
	info.m_First.m_vScale = g_vEighth;
	info.m_First.m_nSprites = nFirst;
	info.m_First.m_fAlpha = 1.0f;
	info.m_First.m_fRadius = fFirstRadius;
	info.m_First.m_fRadiusRange = 1.0f;
	info.m_First.m_fSpeed = MATH_CIRCLE * 2.0f;
	info.m_First.m_fSpeedRange = MATH_CIRCLE;
	info.m_First.m_bLoop = false;
	info.m_First.m_bRandomFrame = false;
	info.m_First.SetFilename("sprites\\particles\\FireBall.spr");
	info.m_First.m_dwFlags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY;
	info.m_Second.m_vScale = g_vEighth;
	info.m_Second.m_nSprites = nSecond;
	info.m_Second.m_fAlpha = 0.7f;
	info.m_Second.m_fRadius = fSecondRadius;
	info.m_Second.m_fRadiusRange = 1.0f;
	info.m_Second.m_fSpeed = MATH_CIRCLE * 2.0f;
	info.m_Second.m_fSpeedRange = MATH_CIRCLE;
	info.m_Second.m_bLoop = false;
	info.m_Second.m_bRandomFrame = false;
	info.m_Second.SetFilename("sprites\\particles\\FireBallOuter.spr");
	info.m_Second.m_dwFlags = FLAG_VISIBLE | FLAG_SPRITECHROMAKEY;
	return CreateSwarmVisual(&info);
}

#endif  // __FIRESWARM_H__
