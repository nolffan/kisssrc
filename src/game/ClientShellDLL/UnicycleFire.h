// UnicycleFire.h -- the burning rider of a unicycle: his fire, his wheel and his light.
//
// cshell.dll 0x200455b0 to 0x20047170. The names are ours.

#ifndef __UNICYCLEFIRE_H__
#define __UNICYCLEFIRE_H__

#include "SfxMgr.h"
#include "Canvas.h"
#include "EmitTracker.h"
#include "Sound.h"
#include "SceneLight.h"
#include "WheelTracker.h"

#define SFX_UNICYCLEFIRE	0x0f

#define USRFLG_FIREOUT		0x80		// the fire of the rider goes out

// Fire on a node of the rider. The size is 0x70.
class NodeFire
{
	public:

						NodeFire(ObjectRef &object);				// 0x200460f0
						~NodeFire();								// 0x200461c0

		virtual void	Update(float fTime);						// 0x20046210
		virtual bool	IsDone();									// 0x20046430

		void			SetNode(char *pNode)
		{
			if(!pNode)
				m_NodeName[0] = 0;
			else
			{
				strncpy(m_NodeName, pNode, sizeof(m_NodeName)-1);
				m_NodeName[sizeof(m_NodeName)-1] = 0;
			}
		}

		void			AddFire(DVector *pPos, bool bSmoke);		// 0x20046460
		void			Clear();									// 0x20046760

		HLOCALOBJ		m_hObject;					// +0x04
		bool			m_bFirst;					// +0x08
		DVector			m_vPos;						// +0x0c
		char			m_NodeName[16];				// +0x18
		EmitTracker		m_Tracker;					// +0x28
		VelocityTracker	m_Velocity;					// +0x50
		Canvas			*m_pCanvas;					// +0x68
		float			m_fEndTime;					// +0x6c: -1 while the fire burns
};

// The legs and the wheel of the rider. The size is 0x194.
class UnicycleModel
{
	public:

						UnicycleModel(ObjectRef &object);			// 0x20046790
						~UnicycleModel();							// 0x20046b30

		virtual void	Update(float fTime);						// 0x20046be0
		virtual bool	IsDone()			{return false;}			// 0x20047040

		HLOCALOBJ		m_hObject;					// +0x004
		WheelTracker	m_Tracker;					// +0x008
		DVector			m_vWheelPos;				// +0x020
		HLOCALOBJ		m_hLegs;					// +0x02c
		DDWORD			m_Unknown30;				// +0x030
		float			m_fWheelAngle;				// +0x034
		HLOCALOBJ		m_hWheel;					// +0x038
		SoundPlayer		m_Sound;					// +0x03c
		bool			m_bUnknown178;				// +0x178
		VelocityTracker	m_Velocity;					// +0x17c
};

// The size is 0xc8.
class FireLight : public SceneLight
{
	public:

						FireLight();								// 0x20045740
						// ~FireLight: 0x20045f60

		bool			IsDone();									// 0x20045760
		virtual void	Update(float fTime);						// 0x20045790

		DVector			m_vFlicker;					// +0xb8
		float			m_fNextTime;				// +0xc4
};

class UnicycleFireCreator : public SfxCreator
{
	public:

						UnicycleFireCreator()						// 0x20045960
		{
			m_Fires.Create(48);
			m_Models.Create(16);
			m_Lights.Create(16);
		}
						// ~UnicycleFireCreator: 0x200455f0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20045aa0
		virtual void	Update(float fTime);						// 0x20045db0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20045f70
		virtual void	Clear()				{m_Fires.DeleteAll();}	// 0x200460a0

		OwnerPtrList<NodeFire>		m_Fires;		// +0x04, ~: 0x20047050
		OwnerPtrList<UnicycleModel>	m_Models;		// +0x10, ~: 0x200470b0
		OwnerPtrList<FireLight>		m_Lights;		// +0x1c, ~: 0x20047110
};

#endif  // __UNICYCLEFIRE_H__
