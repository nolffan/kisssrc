// BloodSpurt.h -- blood that comes out of a node of a model.
//
// cshell.dll 0x20064620 to 0x20065380. The names are ours.

#ifndef __BLOODSPURT_H__
#define __BLOODSPURT_H__

#include "SfxMgr.h"
#include "EmitTracker.h"

#define SFX_SPURT_NODE		0x08	// in the direction of the node
#define SFX_SPURT_NODES		0x09	// in the direction between two nodes
#define SFX_SPURT_STOP		0x0a
#define SFX_SPURT_STOPALL	0x0b

// The kinds.
#define SPURT_BLOOD			0
#define SPURT_SMOKE			1
#define SPURT_GREEN			2

class Canvas;

// The size is 0x50.
class BloodSpurt
{
	public:

						BloodSpurt(ObjectRef &object, int nNode, int nFromNode, DBYTE nId);	// 0x20064c50
						~BloodSpurt();								// 0x20064d30

		virtual void	Update(float fTime);						// 0x20064da0
		virtual bool	IsDone();									// 0x20065090
		virtual void	AddDrop(DVector *pPos, DVector *pDir);		// 0x200650a0

		HLOCALOBJ		m_hObject;					// +0x04
		bool			m_bFirst;					// +0x08
		float			m_fLastTime;				// +0x0c
		int				m_nKind;					// +0x10
		int				m_nNode;					// +0x14
		int				m_nFromNode;				// +0x18
		float			m_fSpeed;					// +0x1c: the smallest speed
		DBYTE			m_nId;						// +0x20
		EmitTracker		m_Tracker;					// +0x24: nothing uses it
		Canvas			*m_pCanvas;					// +0x4c
};

class BloodSpurtCreator : public SfxCreator
{
	public:

						BloodSpurtCreator()							// 0x20064780
		{
			m_List.Create(64);
			m_nFrame = 0xffffffff;
		}
						// ~BloodSpurtCreator: 0x20064660

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20064820
		virtual void	Update(float fTime);						// 0x20064ac0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20064b90
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x20064c00

		OwnerPtrList<BloodSpurt>	m_List;			// +0x04, ~: 0x20065320
		DDWORD			m_nFrame;					// +0x10
};

#endif  // __BLOODSPURT_H__
