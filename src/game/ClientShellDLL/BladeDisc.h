// BladeDisc.h -- the disc that a blade master throws, with a trail.
//
// cshell.dll 0x2003be80 to 0x2003ce60. The names are ours.

#ifndef __BLADEDISC_H__
#define __BLADEDISC_H__

#include "SfxMgr.h"
#include "EmitTracker.h"

#define SFX_BLADEDISC		0x20
#define SFX_BLADEDISCHIT	0x21

class BeamTrail;
class NodeSprite;

// The size is 0x58.
class BladeDisc
{
	public:

						BladeDisc(HLOCALOBJ hObject);				// 0x2003c4a0
						~BladeDisc();						// 0x2003c6c0

		virtual void	Update(float fTime);						// 0x2003c6d0
		virtual bool	IsDone();									// 0x2003c9e0

		// The object is gone: only the trail stays, and it fades.
		void			Detach();									// 0x2003be80
		HLOCALOBJ		GetHandle()			{return m_hObject;}
		void			Clear();									// 0x2003ca10
		void			StopTurn();									// 0x2003ca80
		void			DeleteSprites();							// 0x2003ca90
		void			UpdateTrail(float fTime);					// 0x2003caf0: without the object
		void			OnHit(DVector *pPos);						// 0x2003cc40
		void			AddSpark(DVector *pPos, DVector *pDir);		// 0x2003ccf0

		HLOCALOBJ		m_hObject;					// +0x04
		DVector			m_vPos;						// +0x08
		DVector			m_vAngles;					// +0x14
		float			m_Unknown20;				// +0x20: 100
		bool			m_bFirst;					// +0x24
		float			m_fAlpha;					// +0x28
		HLOCALOBJ		m_hUnknown2c;				// +0x2c: moves with the disc, but nothing makes it
		HLOCALOBJ		m_hFlare;					// +0x30
		bool			m_bTurn;					// +0x34
		VelocityTracker	m_Velocity;					// +0x38
		BeamTrail		*m_pTrail;					// +0x50
		NodeSprite		*m_pSprite;					// +0x54
};

class BladeDiscCreator : public SfxCreator
{
	public:

						BladeDiscCreator()	{m_List.Create(32); m_nFrame = -1;}	// 0x2003bf90

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003c030
		virtual void	Update(float fTime);						// 0x2003c370
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2003c400
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x2003c450

		OwnerPtrList<BladeDisc>	m_List;			// +0x04, ~: 0x2003ce00
		DDWORD			m_nFrame;					// +0x10: of the last update
};

#endif  // __BLADEDISC_H__
