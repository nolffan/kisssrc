// GameEngine.h -- the engine, for the source that cshell.dll and object.lto share.
//
// ClientDE and ServerDE have many functions with the same names. This source
// calls them through g_pGameDE. ClientShellDLL.dsp defines CLIENTSHELL.

#ifndef __GAMEENGINE_H__
#define __GAMEENGINE_H__

#ifdef CLIENTSHELL
	#include <windows.h>
	#include "cpp_client_de.h"
	#include "common_de.h"
	#include "physics_lt.h"

	extern ClientDE	*g_pClientDE;
	#define g_pGameDE	g_pClientDE
#else
	#include "cpp_server_de.h"
	#include "common_de.h"
	#include "physics_lt.h"

	extern ServerDE	*g_pServerDE;
	#define g_pGameDE	g_pServerDE
#endif

extern CommonLT		*g_pCommonLT;
extern PhysicsLT	*g_pPhysicsLT;

extern DVector		g_vUp;
extern DVector	g_vAxisZ;			// 0x201c8da0
extern DVector		g_vDown;

#endif  // __GAMEENGINE_H__
