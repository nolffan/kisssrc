// ModelTurn.h -- turns an object of the server on the client.
//
// cshell.dll 0x20063ed0 to 0x20064430. The names are ours.

#ifndef __MODELTURN_H__
#define __MODELTURN_H__

#include "SfxMgr.h"

#define SFX_MODELTURN		0x30

// The size is 0x20.
class ModelTurn : public ActiveItem
{
	public:

						ModelTurn()			{Init();}				// 0x20064230
						~ModelTurn();								// 0x20064270

		virtual void	Init()				{m_hObject = 0;}		// 0x20064250
		virtual void	Term();										// 0x20064260
		virtual void	Update(float fTime);						// 0x200642b0
		virtual bool	IsDone();									// 0x20064350

		void			Setup(ObjectRef &object, DVector *pSpeed);	// 0x20064280
		void			Clear();									// 0x20064360

		HLOCALOBJ		m_hObject;					// +0x10
		DVector			m_vSpeed;					// +0x14: around the three axes
};

class ModelTurnCreator : public SfxPoolCreator<ModelTurn>
{
	public:

						ModelTurnCreator()	{m_pPool = new ActivePool<ModelTurn>(16);}	// 0x20063f20

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20064040
		// Update: 0x200640e0
		// OnObjectRemove: 0x20064110
		// Clear: 0x200641d0
};

#endif  // __MODELTURN_H__
