// FireBurst.h -- drops of fire that go away from a wall.
//
// cshell.dll 0x20043240 to 0x20043840. The names are ours.

#ifndef __FIREBURST_H__
#define __FIREBURST_H__

#include "SfxMgr.h"
#include "Canvas.h"

#define SFX_FIREBURST		0x0e

#define MAX_FIREBURSTS		32

// The size is 4.
class FireBurst
{
	public:

						FireBurst(DVector *pPos, DVector *pDir);	// 0x20043580
						~FireBurst()
		{
			if(m_pCanvas)
			{
				delete m_pCanvas;
				m_pCanvas = 0;
			}
		}

		void			Update(float fTime);						// 0x20043610
		bool			IsDone();									// 0x20043630
		void			AddDrop(DVector *pPos, DVector *pDir);		// 0x20043650

		Canvas			*m_pCanvas;					// +0x00
};

class FireBurstCreator : public SfxCreator
{
	public:

						FireBurstCreator()	{m_List.Create(MAX_FIREBURSTS);}	// 0x20043330
						// ~FireBurstCreator: 0x20043280

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200433c0
		virtual void	Update(float fTime);						// 0x20043470
		virtual void	Clear()				{m_List.DeleteAll();}	// 0x20043510

		OwnerPtrList<FireBurst>	m_List;				// +0x04
};

#endif  // __FIREBURST_H__
