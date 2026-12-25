// HudDecls.h -- what the HUD uses of the menus and of the camera.
//
// Partial: the classes belong to the files SceneLight.h, Matrix.h and
// ViewSize.h, which have all of their members. This file has the same guards.
// The names are ours.

#ifndef __HUDDECLS_H__
#define __HUDDECLS_H__

#include "ClientGlobals.h"
#include "Rotation.h"

#ifndef __SCENELIGHT_H__
#define __SCENELIGHT_H__

class SceneLight;

typedef void	(*LightUpdateFn)(SceneLight *pLight, float fTime);

// The size is 0xb8.
class SceneLight
{
	public:

						SceneLight();					// 0x200106d0
						~SceneLight();					// 0x20010730

		virtual void	Create(int nUnknown);			// 0x20010740
		virtual void	Update(float fTime);			// 0x20010890
		virtual void	Term();							// 0x20010aa0

		void			SetColor(float r, float g, float b)
		{
			m_vColor.x = r;
			m_vColor.y = g;
			m_vColor.z = b;
			g_pClientDE->SetLightColor(m_hLight, r, g, b);
		}

		void			SetMove(int nMove, HLOCALOBJ hObject)
		{
			m_nMove = nMove;
			m_hObject = hObject;
		}

		void			SetRadius(float fRadius)	{g_pClientDE->SetLightRadius(m_hLight, fRadius);}
		void			SetPos(DVector *pPos)		{g_pClientDE->SetObjectPos(m_hLight, pPos);}

		DBYTE			m_Unknown04[0x30];
		DVector			m_vColor;				// +0x34
		int				m_nMove;				// +0x40: LIGHTMOVE_
		DBYTE			m_Unknown44[0x40];
		LightUpdateFn	m_pfnUpdate;			// +0x84
		HLOCALOBJ		m_hLight;				// +0x88
		HLOCALOBJ		m_hObject;				// +0x8c
		DBYTE			m_Unknown90[0x28];
};

#endif  // __SCENELIGHT_H__


#ifndef __MATRIX_H__
#define __MATRIX_H__

// The size is 0x40.
class Matrix
{
	public:

		// From the world to a camera.
		void		SetView(DVector *pForward, DVector *pRight, DVector *pUp, DVector *pPos);	// 0x200d4750

		float		m[4][4];
};

// *pOut = m * v
struct MatrixPoint : public DVector
{
	void			Transform(Matrix *pMatrix, DVector *pIn);	// 0x20082630
};

#endif  // __MATRIX_H__


#ifndef __VIEWSIZE_H__
#define __VIEWSIZE_H__

void	StartLetterbox();								// 0x200d3250
void	StopLetterbox();								// 0x200d3290
float	GetDefaultFOV();								// 0x200d33b0

#endif  // __VIEWSIZE_H__


#ifndef __PAMPHLETVIEWER_H__
#define __PAMPHLETVIEWER_H__

class PamphletViewer
{
	public:

		void		Open();								// 0x200dd160: not sure

		bool		m_bOpen;				// +0x00
};

extern PamphletViewer	g_PamphletViewer;	// 0x201d7bb8

#endif  // __PAMPHLETVIEWER_H__

#endif  // __HUDDECLS_H__
