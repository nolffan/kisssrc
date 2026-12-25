// WorldProperties.h -- WorldProperties, the object with the properties of a level.
//
// object.lto 0x10103c50 to 0x10104ca0. The name of the class is in the retail binary. The
// other names are ours.

#ifndef __WORLDPROPERTIES_H__
#define __WORLDPROPERTIES_H__

#include "BaseClass.h"
#include "StrCopy.h"

extern bool		g_bStartsWithCamera;		// 0x1016de74: the first cinematic uses the camera

// The size is 0x154.
class WorldProperties : public CBaseClass
{
	public:

						WorldProperties();								// 0x101044d0
						~WorldProperties();								// 0x10104510

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10104530
		virtual void	InitialUpdate(int nType);						// 0x10104805
		virtual void	Update();										// 0x10104830
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10104ae0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10104980

		void			PlayMusic(char *pMusic);						// 0x10104870

		FixedString<256>	m_StartingCinematic;	// +0x54
};

#endif  // __WORLDPROPERTIES_H__
