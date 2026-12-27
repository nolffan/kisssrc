// GasJet.h -- gas that comes from some nodes of a model for a time.
//
// cshell.dll 0x2003e150 to 0x2003ea00. The names are ours.

#ifndef __GASJET_H__
#define __GASJET_H__

#include "SfxMgr.h"
#include "EmitTracker.h"

#define SFX_GASJET			0x17

#define MAX_JETNODES		3

// The directions of a jet: the axes of the object.
#define JET_FORWARD			0
#define JET_RIGHT			1
#define JET_LEFT			2
#define JET_BACKWARD		3
#define JET_UP				4
#define JET_DOWN			5

// The size is 0xa8.
class GasJet
{
	public:

						GasJet();									// 0x2003e5d0
						// The destructor (0x2003e4f0) only deletes the trackers.

		HLOCALOBJ		GetHandle()			{return m_hObject;}
		void			Update(float fTime);						// 0x2003e890
		void			UpdateNode(int i, float fTime);				// 0x2003e650
		void			AddGas(DVector *pPos, DVector *pVel);		// 0x2003e8e0

		HLOCALOBJ		m_hObject;					// +0x00
		int				m_nNodes;					// +0x04
		int				m_nNode[MAX_JETNODES];		// +0x08: lines of NodeIndices.txt
		int				m_nDir[MAX_JETNODES];		// +0x14: JET_
		EmitTracker		m_Tracker[MAX_JETNODES];	// +0x20
		float			m_fEndTime;					// +0x98
		float			m_fTime;					// +0x9c
		bool			m_bFirst;					// +0xa0
		float			m_fSpeed;					// +0xa4
};

class GasJetCreator : public SfxCreator
{
	public:

						GasJetCreator()		{m_List.Create(16);}	// 0x2003e1c0
						~GasJetCreator();	// 0x2003e250

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003e330
		virtual void	Update(float fTime);						// 0x2003e470
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2003e510
		virtual void	Clear()				{m_List.DeleteAll();}	// 0x2003e580

		OwnerPtrList<GasJet>	m_List;				// +0x04, ~: 0x2003e9a0
};

#endif  // __GASJET_H__
