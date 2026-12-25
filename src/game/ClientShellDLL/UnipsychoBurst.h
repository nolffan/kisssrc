// UnipsychoBurst.h -- the end of a ball of fire of the unipsycho.
//
// cshell.dll 0x200478d0 to 0x20047f10. The names are ours.

#ifndef __UNIPSYCHOBURST_H__
#define __UNIPSYCHOBURST_H__

#include "SfxMgr.h"
#include "Canvas.h"

#define SFX_UNIPSYCHOBURST		0x11

#define MAX_UNIPSYCHOBURSTS		16

// The size is 4.
class UnipsychoBurst
{
	public:

						UnipsychoBurst(DVector *pPos, DVector *pDir);	// 0x20047c10
						~UnipsychoBurst()
		{
			if(m_pCanvas)
			{
				delete m_pCanvas;
				m_pCanvas = 0;
			}
		}

		void			Update(float fTime);						// 0x20047ca0
		bool			IsDone();									// 0x20047cc0
		void			AddFlame(DVector *pPos, DVector *pDir);		// 0x20047ce0

		Canvas			*m_pCanvas;					// +0x00
};

class UnipsychoBurstCreator : public SfxCreator
{
	public:

						UnipsychoBurstCreator()	{m_List.Create(MAX_UNIPSYCHOBURSTS);}	// 0x200479c0
						// ~UnipsychoBurstCreator: 0x20047910

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20047a50
		virtual void	Update(float fTime);						// 0x20047b00
		virtual void	Clear()				{m_List.DeleteAll();}	// 0x20047ba0

		OwnerPtrList<UnipsychoBurst>	m_List;		// +0x04
};

#endif  // __UNIPSYCHOBURST_H__
