// FlickerLight.h -- a light that has the brightness of the letters of a string.
//
// cshell.dll 0x20052530 to 0x20052f10. The names are ours.

#ifndef __FLICKERLIGHT_H__
#define __FLICKERLIGHT_H__

#include "SfxMgr.h"

#define SFX_FLICKERLIGHT	0x38

#define MAX_LIGHTPATTERN	32

#define LIGHTMSG_PATTERN	0x01	// the message has the string, not a number
#define LIGHTMSG_FAST		0x08	// 20 letters each second, not 10
#define LIGHTMSG_COLOR		0x20	// the color changes
#define LIGHTMSG_RADIUS		0x40	// the radius changes

// The size is 0x40.
class PatternLight
{
	public:

						PatternLight()
		{
			strncpy(m_Pattern, "a", MAX_LIGHTPATTERN-1);
			m_Pattern[MAX_LIGHTPATTERN-1] = 0;
			m_nPos = 0;
			m_nLen = 1;
			VEC_SET(m_vColor, 1.0f, 1.0f, 1.0f);
			m_fRadius = 128.0f;
			m_nFlags = 0;
			m_hLight = 0;
		}
						~PatternLight()		{Clear();}

		void			Create(DVector *pPos, DVector *pColor, float fRadius, char *pPattern, DBYTE nFlags);	// 0x20052ac0
		void			Step(float fTime);							// 0x20052cc0: the next letter
		void			Clear();									// 0x20052d70

		// 'a' is 1, and 'z' is almost 0.
		float			GetBrightness()		{return 1.0f - ((float)m_Pattern[m_nPos] - 97.0f) * (1.0f/26.0f);}

		HLOCALOBJ		m_hLight;					// +0x00
		float			m_fRadius;					// +0x04
		DVector			m_vColor;					// +0x08
		char			m_Pattern[MAX_LIGHTPATTERN];	// +0x14
		int				m_nPos;						// +0x34
		int				m_nLen;						// +0x38
		DBYTE			m_nFlags;					// +0x3c
};

// The size is 0x58.
class FlickerLight : public ActiveItem
{
	public:

						FlickerLight()		{m_hObject = 0; m_fNextTime = 0.0f;}	// 0x200526a0
						~FlickerLight()		{Term();}					// 0x20052710

		virtual void	Init()				{m_hObject = 0; m_fNextTime = 0.0f;}	// 0x20052720
		virtual void	Term()				{m_Light.Clear();}		// 0x20052730

		void			Setup(HLOCALOBJ hObject, DVector *pPos, DVector *pColor, float fRadius, char *pPattern, DBYTE nFlags);	// 0x200529d0
		void			Update(float fTime);						// 0x20052a20

		PatternLight	m_Light;					// +0x10
		HLOCALOBJ		m_hObject;					// +0x50: the light goes with it
		float			m_fNextTime;				// +0x54
};

class FlickerLightCreator : public PoolCreatorBase<FlickerLight>
{
	public:

						FlickerLightCreator()						// 0x200525a0
		{
			m_pPool = new ActivePool<FlickerLight>(32);
			m_nFrame = (DDWORD)-1;
		}
						~FlickerLightCreator()	{DeletePool();}		// 0x20052740

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20052770
		virtual void	Update(float fTime);						// 0x20052890
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x200528d0
		// Clear: 0x20052960

		DDWORD			m_nFrame;					// +0x08
};

#endif  // __FLICKERLIGHT_H__
