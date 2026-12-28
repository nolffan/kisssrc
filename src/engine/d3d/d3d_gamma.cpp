// d3d_gamma.cpp -- the gamma ramp of the primary surface.
//
// KISS d3d.ren 0x1001f0e0: 1 function, 332 bytes. Shogo does not have it.
//
// Evidence: The name of the file is ours. The function is not expanded in
// d3d_SetGamma, although d3d_init.cpp is compiled with /Ob2 and the function
// is small. Thus it is in a file of its own. It is between the functions of
// d3d_draw.cpp and d3d_init.cpp, and the linker has the files in the order
// of their names.
//
// Functions (retail address, size, name):
//   0x1001f0e0   332  d3d_UpdateGammaRamp


// Includes...

#include "r_types.h"
#include <math.h>
#include "d3d_state.h"


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CalcGammaRamp   (inline; name ours)
// ----------------------------------------------------------------------- //

static inline void d3d_CalcGammaRamp(DDGAMMARAMP *pRamp, float b, float g, float r)
{
	for(int i=0; i < 256; i++)
	{
		pRamp->red[i] = (WORD)((BYTE)(pow(i * (1.0 / 255.0), r) * 255.0) << 8);
		pRamp->green[i] = (WORD)((BYTE)(pow(i * (1.0 / 255.0), g) * 255.0) << 8);
		pRamp->blue[i] = (WORD)((BYTE)(pow(i * (1.0 / 255.0), b) * 255.0) << 8);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UpdateGammaRamp   [KISS 0x1001f0e0] (name ours)
//
//	PURPOSE:	Sets the gamma ramp of the primary surface when the console
//				variable "Gamma" changed (full screen only).
// ----------------------------------------------------------------------- //

void d3d_UpdateGammaRamp()
{
	HRENDERVAR hVar;
	LPDIRECTDRAWGAMMACONTROL pGammaControl;
	DDGAMMARAMP ramp;

	hVar = g_pStruct->GetParameter("Gamma");
	g_CV_Gamma = g_pStruct->GetParameterValueFloat(hVar);

	if(g_CV_Gamma != g_LastGamma || !g_bGammaSet)
	{
		if(!g_bWindowed && g_D3DCaps.m_bPrimaryGamma == TRUE)
		{
			// RETAIL BUG: the gamma control is not released.
			if(g_pFrontBuffer->QueryInterface(IID_IDirectDrawGammaControl, (void**)&pGammaControl) == DD_OK)
			{
				d3d_CalcGammaRamp(&ramp, g_CV_Gamma, g_CV_Gamma, g_CV_Gamma);

				if(pGammaControl->SetGammaRamp(0, &ramp) == DD_OK)
				{
					g_bGammaSet = TRUE;
					g_LastGamma = g_CV_Gamma;
				}
#ifdef KISSSRC_MODERN
				pGammaControl->Release();
#endif
			}
		}
	}
}
