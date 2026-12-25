// Attractor.h -- CAttractor, and COrbiter, which moves around it.
//
// object.lto 0x10066dc0 to 0x10067af0. The names of the members are ours.

#ifndef __ATTRACTOR_H__
#define __ATTRACTOR_H__

#include "BaseClass.h"
#include "SafeRef.h"

// The size is 0x7c.
class COrbiter : public CBaseClass
{
	public:

						COrbiter(DBYTE nType=OT_NORMAL);				// 0x100677f0
						~COrbiter();									// 0x10067840

		DECLARE_CLASSHANDLE(COrbiter)
		static COrbiter*	FromHandle(HOBJECT &hObject);				// 0x10067770

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100678b0
		virtual void	InitialUpdate(int nType);						// 0x100678f0
		virtual void	Update();										// 0x10067950
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10067a20
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100679a0

		HOBJECT			m_hAttractor;		// +0x54
		SafeRef			m_hOwner;			// +0x58
		DVector			m_vVel;				// +0x5c
		float			m_fRate;			// +0x68
		DVector			m_vOffset;			// +0x6c: from the attractor
		bool			m_bDone;			// +0x78: the attractor removes the object
		bool			m_bLoaded;			// +0x79
};

// The size is 0x6c.
class CAttractor : public CBaseClass
{
	public:

						CAttractor(DBYTE nType=OT_NORMAL);				// 0x10066fa0
						~CAttractor();									// 0x10067080

		DECLARE_CLASSHANDLE(CAttractor)
		static CAttractor*	FromHandle(HOBJECT &hObject);				// 0x10066f20

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10067130
		virtual void	InitialUpdate(int nType);						// 0x10067170
		virtual void	Update();										// 0x100671d0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100676f0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100676a0

		virtual void	RemoveOrbiters();								// 0x10067640: 28

		void			Add(HOBJECT hObject, float fRate);				// 0x10067410

		void			SetMax(int nMax)
		{
			m_nMax = nMax;
			if(m_pOrbiters)
			{
				delete[] m_pOrbiters;
				m_pOrbiters = 0;
			}
			m_pOrbiters = new COrbiter*[m_nMax];
			memset(m_pOrbiters, 0, m_nMax * sizeof(COrbiter*));
			m_nOrbiters = 0;
		}

		SafeRef			m_hOwner;			// +0x54
		float			m_fForce;			// +0x58
		float			m_fLastTime;		// +0x5c
		int				m_nMax;				// +0x60
		int				m_nOrbiters;		// +0x64
		COrbiter		**m_pOrbiters;		// +0x68
};

#endif  // __ATTRACTOR_H__
