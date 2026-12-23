// clipvert.h -- the vertex of the polygon clippers and of the draw code
// (the 32-byte D3DTLVERTEX, FVF 0x1c4, as d3d.ren uses it).
//
// Include this header after the definition of DVector (the SDK's
// _CVector<float>, or a local copy of it with the same name).
//
// The files read the color as a DWORD (m_Diffuse) or as four bytes
// (m_Color: b, g, r, a). The union gives the two names; the layout and
// the code do not change.

#ifndef __CLIPVERT_H__
#define __CLIPVERT_H__

	struct ClipVert
	{
		DVector			m_vPos;				// +0x00 (x, y: the screen; z: the depth)
		float			m_fRHW;				// +0x0c
		union
		{
			DWORD		m_Diffuse;			// +0x10
			BYTE		m_Color[4];			// +0x10 (b, g, r, a)
		};
		DWORD			m_Specular;			// +0x14
		float			m_fU;				// +0x18
		float			m_fV;				// +0x1c
	};

	// The vertex with two pairs of texture coordinates: the texture and the
	// light map (or the detail texture). FVF 0x2c4. The name is ours.
	struct LMVert
	{
		DVector			m_vPos;				// +0x00
		float			m_fRHW;				// +0x0c
		union
		{
			DWORD		m_Diffuse;			// +0x10
			BYTE		m_Color[4];			// +0x10 (b, g, r, a)
		};
		union
		{
			DWORD		m_Specular;			// +0x14
			BYTE		m_SpecularColor[4];	// +0x14 (b, g, r, fog)
		};
		float			m_fU;				// +0x18 the texture
		float			m_fV;				// +0x1c
		float			m_fU2;				// +0x20 the light map
		float			m_fV2;				// +0x24
	};

	#define LMVERT_FVF	(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2)

#endif  // __CLIPVERT_H__
