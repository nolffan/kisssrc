// FogMgr.h -- the fog of the world.
//
// cshell.dll 0x200d27b0 to 0x200d3250. The names are ours.

#ifndef __FOGMGR_H__
#define __FOGMGR_H__

#include "ClientGlobals.h"

#define MAX_FOG_TIME	100.0f

// The size is 0x28.
struct FogSettings
{
	FogSettings();				// 0x200d27f0

	FogSettings&	operator=(FogSettings &fog)
	{
		m_bFog = fog.m_bFog;
		m_fNear = fog.m_fNear;
		m_fFar = fog.m_fFar;
		m_vColor.x = fog.m_vColor.x;
		m_vColor.y = fog.m_vColor.y;
		m_vColor.z = fog.m_vColor.z;
		m_bSkyFog = fog.m_bSkyFog;
		m_fSkyNear = fog.m_fSkyNear;
		m_fSkyFar = fog.m_fSkyFar;
		m_bClipping = fog.m_bClipping;
		return *this;
	}

	char		m_bFog;			// +0x00
	float		m_fNear;		// +0x04
	float		m_fFar;			// +0x08
	DVector		m_vColor;		// +0x0c: 0 to 255
	char		m_bSkyFog;		// +0x18
	float		m_fSkyNear;		// +0x1c
	float		m_fSkyFar;		// +0x20
	char		m_bClipping;	// +0x24: do not draw what is behind the fog
};

// The size is 0x58.
class FogMgr
{
	public:

					FogMgr();								// 0x200d2830
					~FogMgr();								// 0x200d2850

		void		ReadVars();								// 0x200d2860: the console variables of the server
		void		Apply(FogSettings *pFog);				// 0x200d2aa0
		void		Set(FogSettings *pFog);					// 0x200d2cd0
		void		SetTimed(FogSettings *pFog, float fTime);	// 0x200d2d20
		void		Update(float fFrameTime);				// 0x200d2dc0
		void		ReadMessage(HMESSAGEREAD hRead);		// 0x200d2ee0
		void		Save(HMESSAGEWRITE hWrite);				// 0x200d2ff0
		void		Load(HMESSAGEREAD hRead);				// 0x200d3130

		FogSettings	m_Current;		// +0x00
		FogSettings	m_Target;		// +0x28
		float		m_fTime;		// +0x50: until the fog is m_Target
		bool		m_bLoaded;		// +0x54: a saved game has the fog
};

extern FogMgr	g_FogMgr;		// 0x201d1698

#endif  // __FOGMGR_H__
