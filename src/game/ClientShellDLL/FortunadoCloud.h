// FortunadoCloud.h -- the cloud when the boss Fortunado goes away, and the smoke behind an object.
//
// cshell.dll 0x2004d030 to 0x2004d7d0. The names are ours.

#ifndef __FORTUNADOCLOUD_H__
#define __FORTUNADOCLOUD_H__

#include "SfxMgr.h"
#include "EmitTracker.h"

#define SFX_FORTUNADOCLOUD	0x57

#define MAX_FORTUNADOSMOKES	100

// Leaves smoke behind the object. The size is 0x30.
class FortunadoSmoke : public ObjectEffect
{
	public:

						FortunadoSmoke(ObjectRef &object);			// 0x2004d570
						// The deleting destructor is at 0x2004d600.
		virtual			~FortunadoSmoke();							// 0x2004d620
		virtual void	Update(float fTime);						// 0x2004d680
		virtual bool	IsDone();									// 0x2004d770

		EmitTracker		m_Tracker;					// +0x08
};

class FortunadoCloudCreator : public SfxCreator
{
	public:

						FortunadoCloudCreator() : m_Effects(200)	{m_Smokes.Create(MAX_FORTUNADOSMOKES);}	// 0x2004d130
						// ~FortunadoCloudCreator: 0x2004d070

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004d1e0
		virtual void	Update(float fTime);						// 0x2004d2b0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2004d2f0
		virtual void	Clear();									// 0x2004d360

		void			AddCloud(DVector *pPos);					// 0x2004d3b0

		OwnerPtrList<FortunadoSmoke>	m_Smokes;	// +0x04, ~: 0x2004d780
		EffectList		m_Effects;					// +0x10
};

#endif  // __FORTUNADOCLOUD_H__
