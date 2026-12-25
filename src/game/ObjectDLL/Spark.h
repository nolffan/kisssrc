// Spark.h -- CSpark, an object that makes sparks.
//
// object.lto 0x1004bd50 to 0x1004c4c0. The names of the functions and of the members are ours.

#ifndef __SPARK_H__
#define __SPARK_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x16c.
class CSpark : public CBaseClass
{
	public:

						CSpark(DBYTE nType=OT_NORMAL);			// 0x1004bec0
		virtual			~CSpark();								// 0x1004bf30

		static CSpark*	Find(char *pName);						// 0x1004be30

		virtual DDWORD	ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead);	// 0x1004c210

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1004bf40
		virtual void	InitialUpdate(int nType);							// 0x1004c070
		virtual void	Update();											// 0x1004c170
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004c330
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004c2a0

		bool			m_bOn;					// +0x54
		float			m_fMinTime;				// +0x58
		float			m_fMaxTime;				// +0x5c
		bool			m_bStartOn;				// +0x60
		char			m_Sprite[0x7f];			// +0x61
		char			m_Name[0x7f];			// +0xe0
		DVector			m_vDir;					// +0x160
};

#endif  // __SPARK_H__
