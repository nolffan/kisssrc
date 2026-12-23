// drawparticles.cpp -- particle systems.
//
// d3d.ren 0x10021860 .. 0x10021bf0: 9 functions, 912 bytes.
//
// Particle systems (the module table type 6: 0x10021860, 0x100218e0), the
// initializer 0x10021a80 of a CMoArray at 0x100466c0 and its destructor,
// and the CMoArray members.
//
// Evidence: The initializer ends the file's functions; the CMoArray
// members are COMDAT functions after it. 0x10021c30 is the polygrid
// module (next file).
//
// Related source: PH drawparticles.cpp
//
// Functions (retail address, size, name):
//   0x10021860   128  d3d_ParticlePreFrame (module table type 6)
//   0x100218e0   336  d3d_ProcessParticles (module table type 6)
//   0x10021a30    80  d3d_DrawParticleSystems
//   0x10021a80    80  dynamic initializer: CMoArray<WORD> g_ParticleIndices (0x100466c0)
//   0x10021ad0    32  atexit destructor of g_ParticleIndices
//   0x10021af0    32  CMoArray<WORD>::_AllocateTArray (COMDAT)
//   0x10021b10    48  CMoArray<WORD>::_DeleteAndDestroyArray (COMDAT, shared by ICF)
//   0x10021b40   112  CMoArray<WORD>::SetSize (COMDAT)
//   0x10021bb0    64  CMoArray<WORD>::Init (COMDAT)
//
// 0x10021bf0 (Mat_Identity) is not here. It is the first COMDAT of
// drawpolygrid.obj: with /Qip, icl puts its out-of-line COMDAT copies
// before the first function of the object.
//
// CMoArray<WORD>::_InitArray is not here: ICF folds it with the copy at
// 0x10032dd0 (tagnodes.cpp), and Init calls that copy.


// Includes...

#include "r_types.h"
#include "visibleset.h"
#include "d3d_state.h"


#include "common_draw.h"


// The view parameters of the frame (common_draw.cpp (?)).

// StdLith struct_bank.h.


// A link of an object queue (0x10 bytes, from g_ObjectLinkBank).

extern StructBank	g_ObjectLinkBank;			// 0x10045a98 (common_init.cpp (?))

void	d3d_DrawParticleSystem(LTParticleSystem *pSystem);	// 0x10007dc0 (drawpsys_tri.cpp)


// Defines...

// Each particle is a quad: 4 vertices, 2 triangles, 6 indices.
#define MAX_PARTICLES_PER_BATCH		128
#define PARTICLE_INDICES			(MAX_PARTICLES_PER_BATCH*6)


// Globals...

DLink				g_ParticleSystems;			// 0x1016a190 (KISS clears it, but does not use it)
CMoArray<WORD>		g_ParticleIndices;			// 0x100466c0


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ParticlePreFrame   [0x10021860]
//
//	PURPOSE:	Clears the particle system queue. The first time, makes
//				the index list of the particle quads.
// ----------------------------------------------------------------------- //

void d3d_ParticlePreFrame()
{
	DWORD i;
	WORD *pIndex, iVert;

	dl_TieOff(&g_ParticleSystems);

	if(g_ParticleIndices.GetSize() == 0)
	{
		g_ParticleIndices.SetSize(PARTICLE_INDICES);
		if(g_ParticleIndices.GetSize() == PARTICLE_INDICES)
		{
			iVert = 0;
			pIndex = g_ParticleIndices.GetArray();
			for(i=0; i < MAX_PARTICLES_PER_BATCH; i++)
			{
				*pIndex++ = iVert++;
				*pIndex++ = iVert++;
				*pIndex++ = iVert++;

				*pIndex++ = iVert - 3;
				*pIndex++ = iVert - 1;
				*pIndex++ = iVert;
				++iVert;
			}
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ClipSphere
//
//	PURPOSE:	Returns FALSE if the sphere is outside a view plane.
//				Clears the bit of each plane that the sphere is fully
//				inside of.
// ----------------------------------------------------------------------- //

inline BOOL d3d_ClipSphere(DVector *pPos, float radius, DPlane *pPlanes, DWORD *pClipFlags)
{
	int i;
	float dist;

	*pClipFlags = 0x3f;
	for(i=0; i < 6; i++)
	{
		dist = VEC_DOT(*pPos, pPlanes[i].m_Normal) - pPlanes[i].m_Dist;
		if(dist < -radius)
			return FALSE;

		if(dist > radius)
			*pClipFlags &= ~(1 << i);
	}

	return TRUE;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessParticles   [0x1002c020]
//
//	PURPOSE:	Puts a particle system in the visible set.
// ----------------------------------------------------------------------- //

void d3d_ProcessParticles(LTObject *pObject)
{
	d3d_GetVisibleSet()->m_ParticleSystems.Add(pObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawParticles   [0x1002c070]
//
//	PURPOSE:	Draws a particle system that is in the view.
//
//	NEAR:		in d3d_ClipSphere the order of two products, and the
//				compare of the loop counter, are different.
// ----------------------------------------------------------------------- //

static void d3d_DrawParticles(ViewParams *pParams, LTObject *pObject)
{
	LTParticleSystem *pSystem;
	DWORD clipFlags;
	float radius;

	pSystem = (LTParticleSystem*)pObject;

	radius = DMAX(pSystem->m_Scale.x, DMAX(pSystem->m_Scale.y, pSystem->m_Scale.z)) * pSystem->m_SystemRadius;
	if(d3d_ClipSphere(&pSystem->m_SystemCenter, radius, g_ViewParams.m_ClipPlanes, &clipFlags))
	{
		pObject->m_Flags |= FLAG_INTERNAL1;
		d3d_DrawParticleSystem(pSystem);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawParticleSystems   [0x1002c150]
// ----------------------------------------------------------------------- //

void d3d_DrawParticleSystems()
{
	VisibleSet *pVisibleSet;

	if(g_CV_DrawParticles)
	{
		pVisibleSet = d3d_GetVisibleSet();
		pVisibleSet->m_ParticleSystems.Draw(&g_ViewParams, d3d_DrawParticles);
	}
}
