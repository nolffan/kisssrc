// CharacterModels.h -- the models of the menus for the characters: the bodies, the heads and
// the cube that they stand on.
//
// cshell.dll 0x2000b870 to 0x2000c740. The names are ours.

#ifndef __CHARACTERMODELS_H__
#define __CHARACTERMODELS_H__

#include "ClientGlobals.h"

class PlayerView;
class RenderList;
class SceneLights;

// The cube in the center. The size is 0x08.
class AvatarCube
{
	public:

						AvatarCube()
		{
			m_hObject = 0;
			m_pLights = 0;
		}

						~AvatarCube()	{Term();}

		void			Create();						// 0x2000b870
		void			Term();							// 0x2000ba90
		void			Update(float fTime);			// 0x2000bb10
		void			AddObjects(RenderList *pList);	// 0x2000bb30

		HLOCALOBJ		m_hObject;				// +0x00
		SceneLights		*m_pLights;				// +0x04: no function makes it
};

// The body of a character. The size is 0x0c.
class Avatar
{
	public:

						Avatar()
		{
			m_pView = 0;
			m_pLights = 0;
			m_hUnknown08 = 0;
		}

						~Avatar()	{Term();}

		HLOCALOBJ		CreateBody(int nCharacter, DVector *pPos, DRotation *pRot);	// 0x2000bc00
		PlayerView*		CreateView(int nCharacter, DVector *pPos, DRotation *pRot, DDWORD dwUserFlags);	// 0x2000be10
		void			Create(int nCharacter, DVector *pPos, DRotation *pRot, DDWORD dwUserFlags);	// 0x2000bfc0
		void			Term();							// 0x2000c030
		void			Update(float fTime);			// 0x2000c0f0
		void			AddObjects(RenderList *pList);	// 0x2000c120

		PlayerView		*m_pView;				// +0x00
		SceneLights		*m_pLights;				// +0x04
		HLOCALOBJ		m_hUnknown08;			// +0x08: no function makes it
};

enum HeadState
{
	HEAD_FADEIN,
	HEAD_FADEOUT,
	HEAD_ON,
	HEAD_OFF
};

// The large head behind the body of a character. The size is 0x14.
class AvatarHead
{
	public:

						AvatarHead();					// 0x2000c280
						~AvatarHead();					// 0x2000c2a0

		void			Term();							// 0x2000c2b0
		void			Create(int nCharacter, DVector *pPos, DRotation *pRot);	// 0x2000c2d0
		void			Update(float fTime);			// 0x2000c600
		void			AddObjects(RenderList *pList);	// 0x2000c710

		void			FadeIn(float fDuration)
		{
			if(m_nState == HEAD_FADEOUT)
				m_fTime = m_fTime / m_fDuration * fDuration;
			else
				m_fTime = 0.0f;
			m_fDuration = fDuration;
			m_nState = HEAD_FADEIN;
		}

		void			FadeOut(float fDuration)
		{
			if(m_nState == HEAD_FADEIN)
				m_fTime = (1.0f - m_fTime / m_fDuration) * fDuration;
			else
				m_fTime = 0.0f;
			m_fDuration = fDuration;
			m_nState = HEAD_FADEOUT;
		}

		HLOCALOBJ		m_hObject;				// +0x00
		float			m_fAlpha;				// +0x04: 0.25: at the end of FadeIn
		int				m_nState;				// +0x08: HEAD_
		float			m_fDuration;			// +0x0c
		float			m_fTime;				// +0x10
};

#endif  // __CHARACTERMODELS_H__
