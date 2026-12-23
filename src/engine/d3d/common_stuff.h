// common_stuff.h -- memory, debug output and console variables of d3d.ren
// (common_stuff.cpp, 0x10010150 .. 0x10010390).

#ifndef __COMMON_STUFF_H__
#define __COMMON_STUFF_H__

	#include "render.h"


	// A console variable of the renderer (0x14 bytes). The table is at
	// 0x100443d0 (109 entries). Read gives the value to m_pIntVal (as an
	// int) or to m_pFloatVal.
	struct ConVar
	{
		char		*m_pName;			// 0x00
		long		*m_pIntVal;			// 0x04
		float		*m_pFloatVal;		// 0x08
		float		m_DefaultVal;		// 0x0c
		HRENDERVAR	m_hVar;				// 0x10
	};


	// The engine's RenderStruct (RenderDLLSetup keeps the pointer).
	extern RenderStruct	*g_pStruct;			// 0x10166894

	// d3d_Init sets it to 0. InitDevice sets it when the device cannot
	// do lightmaps. ReadConsoleVariables then sets LightMap to 0.
	extern long			g_bNoLightmaps;		// 0x101667ac

	// The console variables with a value (.data).
	extern float  g_CV_EnvPanSpeed;         // 0x1004431c
	extern long   g_CV_DrawWorld;           // 0x10044320
	extern float  g_CV_ShadowZRange;        // 0x10044324
	extern long   g_CV_CloudMapLight;       // 0x10044328
	extern float  g_CV_SkyScale;            // 0x1004432c
	extern float  g_CV_Gamma;               // 0x10044330
	extern float  g_CV_MipmapDist;          // 0x10044334
	extern long   g_CV_UseDX6Commands;      // 0x10044338
	extern long   g_CV_UseDX7Commands;      // 0x1004433c
	extern long   g_CV_LightAddPoly;        // 0x10044340
	extern long   g_CV_FogR;                // 0x10044344
	extern long   g_CV_FogG;                // 0x10044348
	extern long   g_CV_FogB;                // 0x1004434c
	extern float  g_CV_FogFarZ;             // 0x10044350
	extern float  g_CV_ModelDist1;          // 0x10044354
	extern float  g_CV_ModelDist2;          // 0x10044358
	extern float  g_CV_ModelDist3;          // 0x1004435c
	extern long   g_CV_ReallyClose;         // 0x1004436c
	extern long   g_CV_SurfSprites;         // 0x10044370
	extern long   g_CV_DrawCanvases;        // 0x10044374
	extern long   g_CV_ClearScreen;         // 0x10044378
	extern long   g_CV_DrawEnable;          // 0x1004437c
	extern long   g_CV_DrawSky;             // 0x10044380
	extern long   g_CV_TextureModels;       // 0x10044384
	extern long   g_CV_DrawSprites;         // 0x10044388
	extern long   g_CV_DrawPolyGrids;       // 0x1004438c
	extern long   g_CV_DynamicLight;        // 0x10044390
	extern long   g_CV_LightModels;         // 0x10044394
	extern long   g_CV_ModelFullbrite;      // 0x10044398
	extern long   g_CV_ShadowLodOffset;     // 0x1004439c
	extern long   g_CV_MaxModelShadows;     // 0x100443a0
	extern float  g_CV_LodScale;            // 0x100443a4
	extern long   g_CV_DrawParticles;       // 0x100443a8
	extern long   g_CV_DrawModels;          // 0x100443ac
	extern long   g_CV_DrawLineSystems;     // 0x100443b0
	extern long   g_CV_LightMap;            // 0x100443b4
	extern long   g_CV_Dither;              // 0x100443b8
	extern long   g_CV_DrawPortals;         // 0x100443bc
	extern long   g_CV_PortalLightMap;      // 0x100443c0
	extern float  g_CV_WorldWarbleScale;    // 0x100443c4
	extern float  g_CV_WorldWarbleSpeed;    // 0x100443c8
	extern long   g_CV_TintModels;          // 0x100443cc

	// The console variables without a value (.bss).
	extern long   g_CV_Bilinear;            // 0x10166770
	extern long   g_CV_DrawGuns;            // 0x1016677c
	extern long   g_CV_ShowPVS;             // 0x10166780
	extern long   g_CV_Saturate;            // 0x1016678c
	extern long   g_CV_MasterPaletteMode;   // 0x10166790
	extern long   g_CV_DetailTextures;      // 0x101667a4
	extern long   g_CV_MaxTexAspectRatio;   // 0x101667b4
	extern DWORD  g_bSaturate;              // 0x101667c0 (name ours) g_CV_Saturate, or 0 if the device cannot (d3d_RenderScene)
	extern float  g_CV_EnvScale;            // 0x101667d0
	extern long   g_CV_EnvMapEnable;        // 0x101667dc
	extern long   g_CV_OptimizeSurfaces;    // 0x101667f0
	extern float  g_CV_SkyFogFarZ;          // 0x101667f4
	extern long   g_CV_GroupOffset0;        // 0x101667f8
	extern long   g_CV_GroupOffset1;        // 0x101667fc
	extern long   g_CV_GroupOffset2;        // 0x10166800
	extern long   g_CV_GroupOffset3;        // 0x10166804
	extern long   g_CV_GroupOffset4;        // 0x10166808
	extern long   g_CV_GroupOffset5;        // 0x1016680c
	extern long   g_CV_GroupOffset6;        // 0x10166810
	extern long   g_CV_GroupOffset7;        // 0x10166814
	extern long   g_CV_GroupOffset8;        // 0x10166818
	extern long   g_CV_GroupOffset9;        // 0x1016681c
	extern long   g_CV_EnvMapAll;           // 0x10166820
	extern float  g_CV_LightSaturate;       // 0x10166824
	extern float  g_CV_WarbleScale;         // 0x10166828
	extern float  g_CV_SkyFogNearZ;         // 0x1016682c
	extern long   g_CV_Use32BitTextures;    // 0x10166838
	extern long   g_CV_MaxTextureSize;      // 0x10166848
	extern float  g_CV_ColorScale;          // 0x10166864
	extern long   g_CV_ShowSkySplits;       // 0x10166868
	extern long   g_CV_FilterOptimized;     // 0x1016687c
	extern long   g_CV_FixTJunc;            // 0x10166880
	extern float  g_CV_WarbleSpeed;         // 0x10166888
	extern long   g_CV_BrightRamps;         // 0x1016688c
	extern float  g_CV_SoftBrightScale;     // 0x10166890
	extern long   g_CV_TripleBuffer;        // 0x101668a4
	extern long   g_CV_InvertHack;          // 0x101668a8
	extern long   g_CV_Force1Pass;          // 0x101668ac
	extern long   g_CV_ModelWarble;         // 0x101668b0
	extern long   g_CV_CoolFog;             // 0x101668b4
	extern long   g_CV_RGBRast;             // 0x101668b8
	extern long   g_CV_RefRast;             // 0x101668bc
	extern long   g_CV_MMXRast;             // 0x101668c0
	extern long   g_CV_Force2Pass;          // 0x101668c4
	extern long   g_CV_FogEnable;           // 0x101668c8
	extern float  g_CV_FogNearZ;            // 0x101668cc
	extern long   g_CV_LockPVS;             // 0x101668d0
	extern long   g_CV_Texture4444;         // 0x101668d4
	extern long   g_CV_ShowFullbriteModels; // 0x101668d8
	extern long   g_CV_MipmapOffset;        // 0x101668dc
	extern long   g_CV_ShowTextureUpload;   // 0x101668e0
	extern long   g_CV_BumpMap;             // 0x101668e4
	extern long   g_CV_ShowFillInfo;        // 0x101668e8
	extern long   g_CV_DrawAll;             // 0x101668ec
	extern long   g_CV_ShowSplits;          // 0x101668f0
	extern long   g_CV_ShadowLight;         // 0x101668f4
	extern long   g_CV_FastLight;           // 0x101668f8
	extern long   g_CV_ShowTextureCounts;   // 0x101668fc
	extern long   g_CV_LodOffset;           // 0x10166900
	extern long   g_CV_Wireframe;           // 0x10166904
	extern long   g_CV_ModelBoxes;          // 0x10166908
	extern float  g_CV_MipmapBias;          // 0x1016690c
	extern long   g_CV_RenderDebug;         // 0x10166910
	extern long   g_CV_ShowPolyCounts;      // 0x10166914
	extern long   g_CV_DrawFlat;            // 0x10166918
	extern long   g_CV_LightmapsOnly;       // 0x1016691c
	extern float  g_CV_VisInterval;         // 0x10166920
	extern long   g_CV_ShowPortalBounds;    // 0x10166924
	extern long   g_CV_WarbleWorld;         // 0x10166928


	void*	dalloc(unsigned long size);							// 0x10010150
	void*	dalloc_z(unsigned long size);						// 0x10010190
	void	dfree(void *ptr);									// 0x100101e0
	void	AddMessage(char *pMsg, ...);						// KISS 0x1001aa70
	void	AddDebugMessage(int debugLevel, char *pMsg, ...);	// 0x10010200
	void	AddConsoleVariables();								// 0x10010250
	void	ReadConsoleVariables();								// 0x100102f0

	// conparse.cpp
	void			MyStrUpr(char *pStr);						// 0x10010390
	unsigned long	CountBits(DWORD val);						// 0x100103e0

#endif  // __COMMON_STUFF_H__
