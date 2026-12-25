// SceneLight.h -- the lights of the scenes in the menus. Partial.
//
// The class (cshell.dll 0x200106d0 to 0x20010d10) belongs to the menus: only
// what the effects use is here. The names are ours.

#ifndef __SCENELIGHT_H__
#define __SCENELIGHT_H__

#include "ClientGlobals.h"

#define MAX_LIGHT_NODE		64

enum LightMove
{
	LIGHTMOVE_NODE			= 4		// with a node of the object
};

// The size is 0xb8.
class SceneLight
{
	public:

						SceneLight();					// 0x200106d0
						~SceneLight()	{SceneLight::Term();}	// 0x20010730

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

		void			SetRadius(float fRadius)	{g_pClientDE->SetLightRadius(m_hLight, fRadius);}

		void			SetNode(HLOCALOBJ hObject, char *pNode)
		{
			m_nMove = LIGHTMOVE_NODE;
			m_hObject = hObject;
			strncpy(m_NodeName, pNode, MAX_LIGHT_NODE-1);
			m_NodeName[MAX_LIGHT_NODE-1] = 0;
		}

		float			m_fPitch;				// +0x04
		float			m_fYaw;					// +0x08
		float			m_fRoll;				// +0x0c
		DVector			m_vSpeed;				// +0x10
		DVector			m_vOffset;				// +0x1c
		DVector			m_vCenter;				// +0x28
		DVector			m_vColor;				// +0x34
		int				m_nMove;				// +0x40: LIGHTMOVE_
		char			m_NodeName[MAX_LIGHT_NODE];	// +0x44
		void			*m_pfnUpdate;			// +0x84
		HLOCALOBJ		m_hLight;				// +0x88
		HLOCALOBJ		m_hObject;				// +0x8c
		HLOCALOBJ		m_hSprite;				// +0x90
		DRotation		m_rNode;				// +0x94
		DVector			m_vNode;				// +0xa4
		float			m_fTimer;				// +0xb0
		float			m_fTimer2;				// +0xb4
};

#endif  // __SCENELIGHT_H__
