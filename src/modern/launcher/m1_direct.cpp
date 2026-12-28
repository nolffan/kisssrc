// M-1 (docs/MODERN.md): which of the modern build's two programs this is.
// The other objects are the same in both programs. This file, compiled
// two times (build/build.mk), makes the difference:
//
//   M1_DIRECT 1   psycho.exe: starts the game directly, as if Play had
//                 been clicked.
//   M1_DIRECT 0   PsychoLauncher.exe: the launcher.
//
// Both wait until the game stops (m1_launch.h).

#ifndef M1_DIRECT
#error M1_DIRECT must be 0 or 1 (build/build.mk)
#endif

extern "C" int g_bM1Direct;
int g_bM1Direct = M1_DIRECT;
