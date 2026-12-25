// FountainFlow.h -- the water of the fountain of the city square: three leaks that turn with a model.
//
// cshell.dll 0x2004f930 to 0x2004fd50. The names are ours.

#ifndef __FOUNTAINFLOW_H__
#define __FOUNTAINFLOW_H__

#include "SfxMgr.h"

#define SFX_FOUNTAIN		0x47

class WaterLeak;

class FountainFlowCreator : public SfxCreator
{
	public:

						FountainFlowCreator();						// 0x2004f980

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004f9a0
		virtual void	Update(float fTime);						// 0x2004fac0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2004fce0
		virtual void	Clear();									// 0x2004fd00

		void			DeleteLeaks();								// 0x2004fd10

		HLOCALOBJ		m_hObject;					// +0x04
		WaterLeak		*m_pLeak1;					// +0x08
		WaterLeak		*m_pLeak2;					// +0x0c
		WaterLeak		*m_pLeak3;					// +0x10
		float			m_fFloor;					// +0x14: the user flags have it
};

#endif  // __FOUNTAINFLOW_H__
