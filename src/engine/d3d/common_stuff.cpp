// common_stuff.cpp -- memory, debug output and the console variables.
//
// d3d.ren 0x10010150 .. 0x10010390: 6 functions, 576 bytes.
//
// Memory (dalloc, dalloc_z, dfree), AddDebugMessage, and the console
// variables: the table at .data 0x10041194 (95 entries), the values
// (.data 0x10041100 .. 0x10041193 and .bss 0x10045ad0 .. 0x10045c87),
// AddConsoleVariables and ReadConsoleVariables.
//
// Evidence: The cvar names (.data1 0x1004a390 .. 0x1004a9c0) and then
// "d3drender.dll: out of memory" (0x1004a9d0) and "%s %f" (0x1004a9f0).
// soft.ren has the same order. g_pStruct (0x10045c84) is probably the
// first global of this file (icl puts .bss in the reverse order of
// definition).
//
// Related source: PH common_stuff.cpp; soft.ren 0x10004b40 .. 0x10004d90
//
// Functions (retail address, size, name):
//   0x10010150    64  dalloc
//   0x10010190    80  dalloc_z
//   0x100101e0    32  dfree
//   0x10010200    80  AddDebugMessage
//   0x10010250   160  AddConsoleVariables
//   0x100102f0   160  ReadConsoleVariables


// Includes...

#include "r_types.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d3d_state.h"


void	d3d_SetGamma();									// 0x10013240 (d3d_init.cpp) (?)


// Globals...

RenderStruct	*g_pStruct = NULL;						// 0x10045c84

// Console variables with a value (.data 0x1004431c .. 0x100443cf, in this
// order). No code and no table entry uses the three floats at 0x10044360:
// they can be the variables of console variables that are not there now.

float	g_CV_EnvPanSpeed = 0.0005f;        // 0x1004431c
long	g_CV_DrawWorld = 1;                // 0x10044320
float	g_CV_ShadowZRange = 17.0f;         // 0x10044324
long	g_CV_CloudMapLight = 1;            // 0x10044328
float	g_CV_SkyScale = 1.0f;              // 0x1004432c
float	g_CV_Gamma = 1.0f;                 // 0x10044330 (KISS has no console variable for it)
float	g_CV_MipmapDist = 390.0f;          // 0x10044334
long	g_CV_UseDX6Commands = 1;           // 0x10044338
long	g_CV_UseDX7Commands = 1;           // 0x1004433c
long	g_CV_LightAddPoly = 1;             // 0x10044340
long	g_CV_FogR = 255;                   // 0x10044344
long	g_CV_FogG = 255;                   // 0x10044348
long	g_CV_FogB = 255;                   // 0x1004434c
float	g_CV_FogFarZ = 2000.0f;            // 0x10044350
float	g_CV_ModelDist1 = 150.0f;          // 0x10044354
float	g_CV_ModelDist2 = 250.0f;          // 0x10044358
float	g_CV_ModelDist3 = 350.0f;          // 0x1004435c
float	g_Unused44360 = 800.0f;            // 0x10044360
float	g_Unused44364 = 1300.0f;           // 0x10044364
float	g_Unused44368 = 1800.0f;           // 0x10044368
long	g_CV_ReallyClose = 1;              // 0x1004436c
long	g_CV_SurfSprites = 1024;           // 0x10044370
long	g_CV_DrawCanvases = 1;             // 0x10044374
long	g_CV_ClearScreen = 1;              // 0x10044378
long	g_CV_DrawEnable = 1;               // 0x1004437c
long	g_CV_DrawSky = 1;                  // 0x10044380
long	g_CV_TextureModels = 1;            // 0x10044384
long	g_CV_DrawSprites = 1;              // 0x10044388
long	g_CV_DrawPolyGrids = 1;            // 0x1004438c
long	g_CV_DynamicLight = 1;             // 0x10044390
long	g_CV_LightModels = 1;              // 0x10044394
long	g_CV_ModelFullbrite = 1;           // 0x10044398
long	g_CV_ShadowLodOffset = 100;        // 0x1004439c
long	g_CV_MaxModelShadows = 1;          // 0x100443a0
float	g_CV_LodScale = 1.0f;              // 0x100443a4
long	g_CV_DrawParticles = 1;            // 0x100443a8
long	g_CV_DrawModels = 1;               // 0x100443ac
long	g_CV_DrawLineSystems = 1;          // 0x100443b0
long	g_CV_LightMap = 1;                 // 0x100443b4
long	g_CV_Dither = 1;                   // 0x100443b8
long	g_CV_DrawPortals = 1;              // 0x100443bc
long	g_CV_PortalLightMap = 1;           // 0x100443c0
float	g_CV_WorldWarbleScale = 16.0f;     // 0x100443c4
float	g_CV_WorldWarbleSpeed = 90.0f;     // 0x100443c8
long	g_CV_TintModels = 1;               // 0x100443cc

// Console variables without a value, and the state of the renderer
// (.bss, in the order of the addresses).

DWORD	g_SurfaceMemFlag;                  // 0x1016676c (DDSCAPS_VIDEOMEMORY or DDSCAPS_SYSTEMMEMORY)
long	g_CV_Bilinear;                     // 0x10166770
DWORD	g_ScreenBitDepth;                  // 0x10166778 (always 16)
long	g_CV_DrawGuns;                     // 0x1016677c
long	g_CV_ShowPVS;                      // 0x10166780
long	g_CV_Saturate;                     // 0x1016678c
long	g_CV_MasterPaletteMode;            // 0x10166790
HWND	g_hWnd;                            // 0x10166794
long	g_CV_DetailTextures;               // 0x101667a4
long	g_bNoLightmaps;                    // 0x101667ac (?) (d3d_Init sets it to 0; InitDevice reads it)
long	g_CV_MaxTexAspectRatio;            // 0x101667b4
DWORD	g_bSaturate;                       // 0x101667c0 (name ours)
DWORD	g_bWindowed;                       // 0x101667c4
float	g_CV_EnvScale;                     // 0x101667d0
DWORD	g_nFramesDrawn;                    // 0x101667d8 (?) (common_draw increments it)
long	g_CV_EnvMapEnable;                 // 0x101667dc
long	g_CV_OptimizeSurfaces;             // 0x101667f0
float	g_CV_SkyFogFarZ;                   // 0x101667f4
long	g_CV_GroupOffset0;                 // 0x101667f8
long	g_CV_GroupOffset1;                 // 0x101667fc
long	g_CV_GroupOffset2;                 // 0x10166800
long	g_CV_GroupOffset3;                 // 0x10166804
long	g_CV_GroupOffset4;                 // 0x10166808
long	g_CV_GroupOffset5;                 // 0x1016680c
long	g_CV_GroupOffset6;                 // 0x10166810
long	g_CV_GroupOffset7;                 // 0x10166814
long	g_CV_GroupOffset8;                 // 0x10166818
long	g_CV_GroupOffset9;                 // 0x1016681c
long	g_CV_EnvMapAll;                    // 0x10166820
float	g_CV_LightSaturate;                // 0x10166824
float	g_CV_WarbleScale;                  // 0x10166828
float	g_CV_SkyFogNearZ;                  // 0x1016682c
long	g_CV_Use32BitTextures;             // 0x10166838
DWORD	g_bSysMem;                         // 0x1016683c (the "SysMem" console variable)
DWORD	g_ScreenWidth;                     // 0x10166840
long	g_CV_MaxTextureSize;               // 0x10166848
DWORD	g_ScreenHeight;                    // 0x10166858
float	g_CV_ColorScale;                   // 0x10166864
long	g_CV_ShowSkySplits;                // 0x10166868
long	g_CV_FilterOptimized;              // 0x1016687c
long	g_CV_FixTJunc;                     // 0x10166880
DWORD	g_ScreenFormat;                    // 0x10166884 (1: 5-5-5, 0: 5-6-5)
float	g_CV_WarbleSpeed;                  // 0x10166888
long	g_CV_BrightRamps;                  // 0x1016688c
float	g_CV_SoftBrightScale;              // 0x10166890
BYTE	*g_pModelLightTable;               // 0x10166898 (?) (width*height bytes)
void	*g_pModelLightTableTexture;        // 0x1016689c (?) (the texture that made the table)
long	g_CV_TripleBuffer;                 // 0x101668a4
long	g_CV_InvertHack;                   // 0x101668a8
long	g_CV_Force1Pass;                   // 0x101668ac
long	g_CV_ModelWarble;                  // 0x101668b0
long	g_CV_CoolFog;                      // 0x101668b4
long	g_CV_RGBRast;                      // 0x101668b8
long	g_CV_RefRast;                      // 0x101668bc
long	g_CV_MMXRast;                      // 0x101668c0
long	g_CV_Force2Pass;                   // 0x101668c4
long	g_CV_FogEnable;                    // 0x101668c8
float	g_CV_FogNearZ;                     // 0x101668cc
long	g_CV_LockPVS;                      // 0x101668d0
long	g_CV_Texture4444;                  // 0x101668d4
long	g_CV_ShowFullbriteModels;          // 0x101668d8
long	g_CV_MipmapOffset;                 // 0x101668dc
long	g_CV_ShowTextureUpload;            // 0x101668e0
long	g_CV_BumpMap;                      // 0x101668e4
long	g_CV_ShowFillInfo;                 // 0x101668e8
long	g_CV_DrawAll;                      // 0x101668ec
long	g_CV_ShowSplits;                   // 0x101668f0
long	g_CV_ShadowLight;                  // 0x101668f4
long	g_CV_FastLight;                    // 0x101668f8
long	g_CV_ShowTextureCounts;            // 0x101668fc
long	g_CV_LodOffset;                    // 0x10166900
long	g_CV_Wireframe;                    // 0x10166904
long	g_CV_ModelBoxes;                   // 0x10166908
float	g_CV_MipmapBias;                   // 0x1016690c
long	g_CV_RenderDebug;                  // 0x10166910
long	g_CV_ShowPolyCounts;               // 0x10166914
long	g_CV_DrawFlat;                     // 0x10166918
long	g_CV_LightmapsOnly;                // 0x1016691c
float	g_CV_VisInterval;                  // 0x10166920
long	g_CV_ShowPortalBounds;             // 0x10166924
long	g_CV_WarbleWorld;                  // 0x10166928

// The other globals of this file. Their KISS addresses are not known.

DWORD	g_ModelLightTableHeight;           // (?)
DWORD	g_ModelLightTableWidth;            // (?)
DWORD	g_ModelLightTableMaxY;             // (?) (height-1)
DWORD	g_ModelLightTableMaxX;             // (?) (width-1)
float	g_LastLightSaturate;               // (d3d_draw.cpp)
DWORD	g_bLightSaturateSet;
DWORD	g_ScreenScaleX;                    // (?) (d3d_Init sets it to 1)
DWORD	g_ScreenScaleY;                    // (?) (d3d_Init sets it to 1)
float	g_FogValues[7];                    // [0..2] (fog color - 0.5)*2*255 (r, g, b), [3] FogFarZ - FogNearZ, [4..6] the fog color from 0 to 1 (d3d_SetGamma)
DWORD	g_bWarbleScaleSet;
float	g_LastWarbleScale;
DWORD	g_bGammaSet;
float	g_LastGamma;
DWORD	g_bFogSet;
long	g_LastFogEnable;
long	g_LastFogB;
long	g_LastFogG;
long	g_LastFogR;
float	g_LastFogNearZ;                    // (?)
float	g_LastFogFarZ;                     // (?)
DWORD	g_bMipmapBiasSet;
float	g_LastMipmapBias;
DWORD	g_bDitherSet;
long	g_LastDither;
DWORD	g_bBilinearSet;
long	g_LastBilinear;

// The table (.data 0x100443d0, 109 entries).

ConVar g_ConVars[] =
{
	{"DetailTextures",          &g_CV_DetailTextures,         NULL,                         1.0f},
	{"MaxTexAspectRatio",       &g_CV_MaxTexAspectRatio,      NULL,                         8.0f},
	{"32BitTextures",           &g_CV_Use32BitTextures,       NULL,                         0.0f},
	{"MaxTextureSize",          &g_CV_MaxTextureSize,         NULL,                         16384.0f},
	{"DrawGuns",                &g_CV_DrawGuns,               NULL,                         1.0f},
	{"ColorScale",              NULL,                         &g_CV_ColorScale,             1.0f},
	{"TintModels",              &g_CV_TintModels,             NULL,                         1.0f},
	{"SoftBrightScale",         NULL,                         &g_CV_SoftBrightScale,        1.5f},
	{"Saturate",                &g_CV_Saturate,               NULL,                         0.0f},
	{"Bilinear",                &g_CV_Bilinear,               NULL,                         1.0f},
	{"EnvMapEnable",            &g_CV_EnvMapEnable,           NULL,                         0.0f},
	{"Texture4444",             &g_CV_Texture4444,            NULL,                         0.0f},
	{"FixTJunc",                &g_CV_FixTJunc,               NULL,                         0.0f},
	{"ModelDist1",              NULL,                         &g_CV_ModelDist1,             150.0f},
	{"ModelDist2",              NULL,                         &g_CV_ModelDist2,             250.0f},
	{"ModelDist3",              NULL,                         &g_CV_ModelDist3,             350.0f},
	{"LightSaturate",           NULL,                         &g_CV_LightSaturate,          1.0f},
	{"FilterOptimized",         &g_CV_FilterOptimized,        NULL,                         0.0f},
	{"ShowPVS",                 &g_CV_ShowPVS,                NULL,                         0.0f},
	{"OptimizeSurfaces",        &g_CV_OptimizeSurfaces,       NULL,                         0.0f},
	{"BrightRamps",             &g_CV_BrightRamps,            NULL,                         0.0f},
	{"MasterPaletteMode",       &g_CV_MasterPaletteMode,      NULL,                         0.0f},
	{"ShowSkySplits",           &g_CV_ShowSkySplits,          NULL,                         0.0f},
	{"WarbleSpeed",             NULL,                         &g_CV_WarbleSpeed,            25.0f},
	{"WarbleScale",             NULL,                         &g_CV_WarbleScale,            0.92f},
	{"EnvMapAll",               &g_CV_EnvMapAll,              NULL,                         0.0f},
	{"EnvPanSpeed",             NULL,                         &g_CV_EnvPanSpeed,            0.0005f},
	{"EnvScale",                NULL,                         &g_CV_EnvScale,               1.0f},
	{"DrawWorld",               &g_CV_DrawWorld,              NULL,                         1.0f},
	{"ShadowZRange",            NULL,                         &g_CV_ShadowZRange,           17.0f},
	{"CloudMapLight",           &g_CV_CloudMapLight,          NULL,                         1.0f},
	{"SkyScale",                NULL,                         &g_CV_SkyScale,               1.0f},
	{"GroupOffset0",            &g_CV_GroupOffset0,           NULL,                         0.0f},
	{"GroupOffset1",            &g_CV_GroupOffset1,           NULL,                         0.0f},
	{"GroupOffset2",            &g_CV_GroupOffset2,           NULL,                         0.0f},
	{"GroupOffset3",            &g_CV_GroupOffset3,           NULL,                         0.0f},
	{"GroupOffset4",            &g_CV_GroupOffset4,           NULL,                         0.0f},
	{"GroupOffset5",            &g_CV_GroupOffset5,           NULL,                         0.0f},
	{"GroupOffset6",            &g_CV_GroupOffset6,           NULL,                         0.0f},
	{"GroupOffset7",            &g_CV_GroupOffset7,           NULL,                         0.0f},
	{"GroupOffset8",            &g_CV_GroupOffset8,           NULL,                         0.0f},
	{"GroupOffset9",            &g_CV_GroupOffset9,           NULL,                         0.0f},
	{"TripleBuffer",            &g_CV_TripleBuffer,           NULL,                         0.0f},
	{"MipmapDist",              NULL,                         &g_CV_MipmapDist,             375.0f},
	{"UseDX6Commands",          &g_CV_UseDX6Commands,         NULL,                         1.0f},
	{"UseDX7Commands",          &g_CV_UseDX7Commands,         NULL,                         1.0f},
	{"ClearScreen",             &g_CV_ClearScreen,            NULL,                         1.0f},
	{"InvertHack",              &g_CV_InvertHack,             NULL,                         0.0f},
	{"Force1Pass",              &g_CV_Force1Pass,             NULL,                         0.0f},
	{"LightAddPoly",            &g_CV_LightAddPoly,           NULL,                         1.0f},
	{"ModelWarble",             &g_CV_ModelWarble,            NULL,                         0.0f},
	{"CoolFog",                 &g_CV_CoolFog,                NULL,                         0.0f},
	{"MMXRast",                 &g_CV_MMXRast,                NULL,                         0.0f},
	{"RGBRast",                 &g_CV_RGBRast,                NULL,                         0.0f},
	{"RefRast",                 &g_CV_RefRast,                NULL,                         0.0f},
	{"Force2Pass",              &g_CV_Force2Pass,             NULL,                         0.0f},
	{"FogEnable",               &g_CV_FogEnable,              NULL,                         0.0f},
	{"FogR",                    &g_CV_FogR,                   NULL,                         255.0f},
	{"FogG",                    &g_CV_FogG,                   NULL,                         255.0f},
	{"FogB",                    &g_CV_FogB,                   NULL,                         255.0f},
	{"FogNearZ",                NULL,                         &g_CV_FogNearZ,               0.0f},
	{"FogFarZ",                 NULL,                         &g_CV_FogFarZ,                2000.0f},
	{"SkyFogNearZ",             NULL,                         &g_CV_SkyFogNearZ,            0.0f},
	{"SkyFogFarZ",              NULL,                         &g_CV_SkyFogFarZ,             2000.0f},
	{"MipmapOffset",            &g_CV_MipmapOffset,           NULL,                         0.0f},
	{"LockPVS",                 &g_CV_LockPVS,                NULL,                         0.0f},
	{"DrawEnable",              &g_CV_DrawEnable,             NULL,                         1.0f},
	{"ShowFullbriteModels",     &g_CV_ShowFullbriteModels,    NULL,                         0.0f},
	{"ShowTextureUpload",       &g_CV_ShowTextureUpload,      NULL,                         0.0f},
	{"BumpMap",                 &g_CV_BumpMap,                NULL,                         0.0f},
	{"DrawSky",                 &g_CV_DrawSky,                NULL,                         1.0f},
	{"TextureModels",           &g_CV_TextureModels,          NULL,                         1.0f},
	{"ShowFillInfo",            &g_CV_ShowFillInfo,           NULL,                         0.0f},
	{"DrawAll",                 &g_CV_DrawAll,                NULL,                         0.0f},
	{"DrawSprites",             &g_CV_DrawSprites,            NULL,                         1.0f},
	{"ReallyClose",             &g_CV_ReallyClose,            NULL,                         1.0f},
	{"SurfSprites",             &g_CV_SurfSprites,            NULL,                         1024.0f},
	{"DrawCanvases",            &g_CV_DrawCanvases,           NULL,                         1.0f},
	{"DrawPolyGrids",           &g_CV_DrawPolyGrids,          NULL,                         1.0f},
	{"DrawParticles",           &g_CV_DrawParticles,          NULL,                         1.0f},
	{"DrawModels",              &g_CV_DrawModels,             NULL,                         1.0f},
	{"DrawLineSystems",         &g_CV_DrawLineSystems,        NULL,                         1.0f},
	{"ShowSplits",              &g_CV_ShowSplits,             NULL,                         0.0f},
	{"ShadowLight",             &g_CV_ShadowLight,            NULL,                         0.0f},
	{"DynamicLight",            &g_CV_DynamicLight,           NULL,                         1.0f},
	{"FastLight",               &g_CV_FastLight,              NULL,                         0.0f},
	{"LightModels",             &g_CV_LightModels,            NULL,                         1.0f},
	{"ModelFullbrite",          &g_CV_ModelFullbrite,         NULL,                         1.0f},
	{"ShowTextureCounts",       &g_CV_ShowTextureCounts,      NULL,                         0.0f},
	{"ShadowLodOffset",         &g_CV_ShadowLodOffset,        NULL,                         100.0f},
	{"MaxModelShadows",         &g_CV_MaxModelShadows,        NULL,                         1.0f},
	{"LodScale",                NULL,                         &g_CV_LodScale,               1.0f},
	{"LodOffset",               &g_CV_LodOffset,              NULL,                         0.0f},
	{"Wireframe",               &g_CV_Wireframe,              NULL,                         0.0f},
	{"ModelBoxes",              &g_CV_ModelBoxes,             NULL,                         0.0f},
	{"MipmapBias",              NULL,                         &g_CV_MipmapBias,             0.0f},
	{"RenderDebug",             &g_CV_RenderDebug,            NULL,                         0.0f},
	{"ShowPolyCounts",          &g_CV_ShowPolyCounts,         NULL,                         0.0f},
	{"LightMap",                &g_CV_LightMap,               NULL,                         1.0f},
	{"DrawFlat",                &g_CV_DrawFlat,               NULL,                         0.0f},
	{"LightmapsOnly",           &g_CV_LightmapsOnly,          NULL,                         0.0f},
	{"Dither",                  &g_CV_Dither,                 NULL,                         1.0f},
	{"DrawPortals",             &g_CV_DrawPortals,            NULL,                         1.0f},
	{"VisInterval",             NULL,                         &g_CV_VisInterval,            1.0f},
	{"ShowPortalBounds",        &g_CV_ShowPortalBounds,       NULL,                         0.0f},
	{"PortalLightMap",          &g_CV_PortalLightMap,         NULL,                         1.0f},
	{"WarbleWorld",             &g_CV_WarbleWorld,            NULL,                         0.0f},
	{"WorldWarbleScale",        NULL,                         &g_CV_WorldWarbleScale,       16.0f},
	{"WorldWarbleSpeed",        NULL,                         &g_CV_WorldWarbleSpeed,       90.0f},
};


// Rounds with the FPU (no _ftol).
inline long RoundFloatToLong(float val)
{
	long ret;

	__asm
	{
		fld		val
		fistp	ret
	}

	return(ret);
}


#define NUM_CONVARS		(sizeof(g_ConVars) / sizeof(g_ConVars[0]))


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	dalloc   [0x10010150]
// ----------------------------------------------------------------------- //

void* dalloc(unsigned long size)
{
	void *ret;

	ret = malloc(size);
	if(!ret && g_pStruct)
		g_pStruct->ConsolePrint("d3drender.dll: out of memory");

	return(ret);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	dalloc_z   [0x10010190]
// ----------------------------------------------------------------------- //

void* dalloc_z(unsigned long size)
{
	void *ret;

	ret = malloc(size);
	if(ret)
	{
		memset(ret, 0, size);
	}
	else
	{
		if(g_pStruct)
			g_pStruct->ConsolePrint("d3drender.dll: out of memory");
	}

	return(ret);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	dfree   [0x100101e0]
// ----------------------------------------------------------------------- //

void dfree(void *ptr)
{
	if(ptr)
		free(ptr);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AddMessage   [KISS 0x1001aa70]
//
//	PURPOSE:	Prints a message (AddDebugMessage without the level).
// ----------------------------------------------------------------------- //

void AddMessage(char *pMsg, ...)
{
	char str[256];
	va_list marker;

	va_start(marker, pMsg);
	vsprintf(str, pMsg, marker);
	va_end(marker);

	g_pStruct->ConsolePrint(str);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AddDebugMessage   [0x10010200]
//
//	PURPOSE:	Prints a message if the RenderDebug level is high enough.
// ----------------------------------------------------------------------- //

void AddDebugMessage(int debugLevel, char *pMsg, ...)
{
	char str[256];
	va_list marker;

	if(debugLevel <= g_CV_RenderDebug)
	{
		// RETAIL BUG: vsprintf has no limit. A message of more than 255
		// characters (for example a long device name) writes past str.
		va_start(marker, pMsg);
#ifdef KISSSRC_MODERN
		_vsnprintf(str, sizeof(str)-1, pMsg, marker);
		str[sizeof(str)-1] = 0;
#else
		vsprintf(str, pMsg, marker);
#endif
		va_end(marker);

		g_pStruct->ConsolePrint(str);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AddConsoleVariables   [0x10010250]
//
//	PURPOSE:	Gets the console variables. Sets the default value of
//				each variable that the console does not have.
// ----------------------------------------------------------------------- //

void AddConsoleVariables()
{
	DWORD i;
	ConVar *pVar;
	HRENDERVAR hVar;
	char *pName;
	float defaultVal;
	char str[256];

	for(pVar=g_ConVars; pVar < &g_ConVars[NUM_CONVARS]; pVar++)
	{
		pName = pVar->m_pName;
		defaultVal = pVar->m_DefaultVal;

		hVar = g_pStruct->GetParameter(pName);
		if(!hVar)
		{
			sprintf(str, "%s %f", pName, defaultVal);
			g_pStruct->RunConsoleString(str);
			hVar = g_pStruct->GetParameter(pName);
		}

		pVar->m_hVar = hVar;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ReadConsoleVariables   [0x100102f0]
//
//	PURPOSE:	Reads the values of all the console variables.
// ----------------------------------------------------------------------- //

void ReadConsoleVariables()
{
	DWORD i;

	for(i=0; i < NUM_CONVARS; i++)
	{
		if(g_ConVars[i].m_pIntVal)
		{
			*g_ConVars[i].m_pIntVal = RoundFloatToLong(g_pStruct->GetParameterValueFloat(g_ConVars[i].m_hVar));
		}
		else if(g_ConVars[i].m_pFloatVal)
		{
			*g_ConVars[i].m_pFloatVal = g_pStruct->GetParameterValueFloat(g_ConVars[i].m_hVar);
		}
	}

	d3d_SetGamma();

	if(g_bNoLightmaps)
		g_CV_LightMap = 0;
}
