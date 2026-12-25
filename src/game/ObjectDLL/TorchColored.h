// TorchColored.h -- CTorchColored, a flame with two colors.
//
// object.lto 0x1004c680 to 0x1004d020. The names of the functions and of the members are ours.

#ifndef __TORCHCOLORED_H__
#define __TORCHCOLORED_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x120.
class CTorchColored : public CBaseClass
{
	public:

						CTorchColored(DBYTE nType=OT_NORMAL);	// 0x1004ca40

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1004cac0
		virtual void	InitialUpdate(int nType);							// 0x1004ccf0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004cf40
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004ce90

		void			Start();								// 0x1004d3f0, as CTorch

		DBYTE			m_StartR;				// +0x54
		DBYTE			m_StartG;				// +0x55
		DBYTE			m_StartB;				// +0x56
		DBYTE			m_EndR;					// +0x57
		DBYTE			m_EndG;					// +0x58
		DBYTE			m_EndB;					// +0x59
		float			m_fScale;				// +0x5c
		char			m_Name[0x7f];			// +0x60
		char			m_Sprite[SPRITENAME_LEN];	// +0xdf
};

#endif  // __TORCHCOLORED_H__
