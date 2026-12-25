// SceneLight.h -- the lights of the scenes in the menus.
//
// cshell.dll 0x200106d0 to 0x20010d10, and 0x200262f0 to 0x20027710. The names are ours.

#ifndef __SCENELIGHT_H__
#define __SCENELIGHT_H__

#include "ClientGlobals.h"

#define MAX_SCENE_LIGHTS	4
#define MAX_LIGHT_NODE		64

// How a light moves.
enum LightMove
{
	LIGHTMOVE_WITH			= 1,	// with the object
	LIGHTMOVE_ORBIT			= 2,	// around the object
	LIGHTMOVE_ORBITTIMED	= 3,	// around the object, while m_fTimer2 is more than 2
	LIGHTMOVE_NODE			= 4		// with a node of the object
};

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

		HLOCALOBJ		CreateSprite(DBYTE nType, char *pFile, char *pSkin, DDWORD dwFlags);	// 0x20010b00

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

		void			SetMove(int nMove, HLOCALOBJ hObject, float fPitch, float fYaw, float fRoll)
		{
			m_nMove = nMove;
			m_hObject = hObject;
			m_vSpeed.x = fPitch;
			m_vSpeed.y = fYaw;
			m_vSpeed.z = fRoll;
		}

		void			SetUpdate(LightUpdateFn pfnUpdate)	{m_pfnUpdate = pfnUpdate;}

		void			SetPlace(DVector *pCenter, float x, float y, float z)
		{
			DVector vPos;

			VEC_SET(m_vOffset, x, y, z);
			VEC_COPY(m_vCenter, *pCenter);
			VEC_COPY(vPos, *pCenter);
			VEC_ADD(vPos, vPos, m_vOffset);
			g_pClientDE->SetObjectPos(m_hLight, &vPos);
		}

		void			SetPlace(DVector *pCenter)
		{
			DVector vPos;

			VEC_SET(m_vOffset, 0.0f, 0.0f, 0.0f);
			VEC_COPY(m_vCenter, *pCenter);
			VEC_COPY(vPos, *pCenter);
			g_pClientDE->SetObjectPos(m_hLight, &vPos);
		}

		void			SetRadius(float fRadius)	{g_pClientDE->SetLightRadius(m_hLight, fRadius);}
		void			SetPos(DVector *pPos)		{g_pClientDE->SetObjectPos(m_hLight, pPos);}

		void			SetSpriteScale(float x, float y, float z)
		{
			if(m_hSprite)
			{
				DVector vScale;
				VEC_SET(vScale, x, y, z);
				g_pClientDE->SetObjectScale(m_hSprite, &vScale);
			}
		}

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
		DVector			m_vSpeed;				// +0x10: pitch, yaw, roll in one second
		DVector			m_vOffset;				// +0x1c
		DVector			m_vCenter;				// +0x28
		DVector			m_vColor;				// +0x34
		int				m_nMove;				// +0x40: LIGHTMOVE_
		char			m_NodeName[MAX_LIGHT_NODE];	// +0x44
		LightUpdateFn	m_pfnUpdate;			// +0x84
		HLOCALOBJ		m_hLight;				// +0x88
		HLOCALOBJ		m_hObject;				// +0x8c
		HLOCALOBJ		m_hSprite;				// +0x90
		DRotation		m_rNode;				// +0x94
		DVector			m_vNode;				// +0xa4
		float			m_fTimer;				// +0xb0
		float			m_fTimer2;				// +0xb4
};

// What light to add.
enum SceneLightType
{
	SCENELIGHT_GRAY,			// moves with the object
	SCENELIGHT_PURPLE,			// these four fly around the object
	SCENELIGHT_BLUE,
	SCENELIGHT_RED,
	SCENELIGHT_GREEN,
	SCENELIGHT_FLASH,			// white: flies around the object, and flashes
	SCENELIGHT_HEAD,			// red: on the head
	SCENELIGHT_PULSEBLUE,		// these three have a color that goes up and down
	SCENELIGHT_PULSEBLUESIDE,
	SCENELIGHT_PULSEREDSIDE,
	SCENELIGHT_WHITE,
	SCENELIGHT_NODE,			// on the node of AddNode, with the color of AddNode
	SCENELIGHT_FIRE				// the light of a flame
};

// The size is 0x24.
class SceneLights
{
	public:

		SceneLights()
		{
			m_nLights = 0;
			for(int i=0; i < MAX_SCENE_LIGHTS; i++)
			{
				m_nTypes[i] = 0;
				m_pLights[i] = 0;
			}
		}

		~SceneLights()
		{
			for(int i=0; i < MAX_SCENE_LIGHTS; i++)
			{
				if(m_pLights[i])
				{
					delete m_pLights[i];
					m_pLights[i] = 0;
				}
			}
			m_nLights = 0;
		}

		SceneLight*		Get(int i)
		{
			if(i >= m_nLights)
				return 0;
			return m_pLights[i];
		}

		// NULL if there is no place for the light. pNode can be NULL.
		SceneLight*		Add(int nType, HLOCALOBJ hObject, char *pNode, float fRadius, bool bSprite);	// 0x200262f0
		SceneLight*		AddNode(int nType, HLOCALOBJ hObject, char *pNode, DVector vColor, float fRadius, bool bSprite);	// 0x200270a0
		void			Update(float fTime);		// 0x200270f0

		int				m_nLights;				// +0x00
		SceneLight		*m_pLights[MAX_SCENE_LIGHTS];	// +0x04
		int				m_nTypes[MAX_SCENE_LIGHTS];	// +0x14: SCENELIGHT_
};

#endif  // __SCENELIGHT_H__
