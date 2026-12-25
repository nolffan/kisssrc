// NodeSphere.h -- a PlasmaSphere on an object, or on a node of a model.
//
// cshell.dll 0x20062580 to 0x20062fe0. The names are ours.

#ifndef __NODESPHERE_H__
#define __NODESPHERE_H__

#include "PlasmaSphere.h"
#include "SfxMgr.h"

#define SFX_OBJECTSPHERE	0x3c	// it turns the object
#define SFX_NODESPHERE		0x3f	// it stays on a node for a time

// The size is 0x23dc.
class NodeSphere : public ActiveItem
{
	public:

						NodeSphere()		{m_hObject = 0;}		// 0x20062b70
						~NodeSphere();								// 0x20062bc0

		virtual void	Init()				{m_hObject = 0;}		// 0x20062ba0
		virtual void	Term();										// 0x20062bb0
		virtual void	Update(float fTime);						// 0x20062d60
		virtual bool	IsDone();									// 0x20062f00

		void			Setup(ObjectRef &object, char *pSprite, DVector *pTurnSpeed, float fScale);	// 0x20062c10
		void			Setup(ObjectRef &object, char *pSprite, DVector *pTurnSpeed, float fScale, float fDuration, DBYTE nNode);	// 0x20062ca0
		void			Clear();									// 0x20062f30

		HLOCALOBJ		m_hObject;					// +0x0010
		PlasmaSphere	m_Sphere;					// +0x0014
		DVector			m_vTurnSpeed;				// +0x23b4
		int				m_nNode;					// +0x23c0: -1 is the object
		float			m_fTime;					// +0x23c4
		float			m_fDuration;				// +0x23c8
		DRotation		m_Rot;						// +0x23cc
};

class NodeSphereCreator : public SfxPoolCreator<NodeSphere>
{
	public:

						NodeSphereCreator()			{m_pPool = new ActivePool<NodeSphere>(16);}	// 0x20062600

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20062810
		virtual void	Update(float fTime);						// 0x20062910
		// OnObjectRemove: 0x20062a20
		// Clear: 0x20062b00

		void			AddSphere(ObjectRef &object, char *pSprite, DVector *pTurnSpeed, float fScale);	// 0x20062720
		void			AddNodeSphere(ObjectRef &object, char *pSprite, DVector *pTurnSpeed, float fScale, float fDuration, DBYTE nNode);	// 0x20062790

		DDWORD			m_nFrame;					// +0x08
};

#endif  // __NODESPHERE_H__
