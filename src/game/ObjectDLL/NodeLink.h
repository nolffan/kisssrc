// NodeLink.h -- CNodeLink, one end of a link between two node volumes.
//
// object.lto 0x10094940 to 0x10094b70. The names of the members are ours.

#ifndef __NODELINK_H__
#define __NODELINK_H__

#include "BaseClass.h"

// The size is 0x260.
class CNodeLink : public CBaseClass
{
	public:

						CNodeLink(DBYTE nType=OT_NORMAL);				// 0x10094a30

		DECLARE_CLASSHANDLE(CNodeLink)
		static CNodeLink*	FromHandle(HOBJECT &hObject);				// 0x100949b0
		static CNodeLink*	Get(HOBJECT hObject)	{return FromHandle(hObject);}

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10094a70
		virtual void	InitialUpdate(int nType);						// 0x10094b50
		virtual void	Update()	{g_pServerDE->RemoveObject(m_hObject);}

		char			m_NodeVolume[256];		// +0x54
		char			m_NodeLink[256];		// +0x154: the name of the other end
		DVector			m_Unknown254;
};

#endif  // __NODELINK_H__
