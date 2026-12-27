// GibCloud.h -- a cloud of blood when a body breaks.
//
// cshell.dll 0x20060340 to 0x20060a90. The names are ours.

#ifndef __GIBCLOUD_H__
#define __GIBCLOUD_H__

#include "SfxMgr.h"

#define SFX_GIBCLOUD		0x27

#define MAX_GIBCLOUDS		16

class Canvas;

// The size is 4.
class GibCloud
{
	public:

						GibCloud(DVector *pPos, DVector *pSize, float fScale, int nSprites);	// 0x20060830
						~GibCloud();

		void			Update(float fTime);						// 0x200609d0
		bool			IsDone();									// 0x200609f0

		Canvas			*m_pCanvas;					// +0x00
};

class GibCloudCreator : public SfxCreator
{
	public:

						GibCloudCreator()	{m_List.Create(MAX_GIBCLOUDS);}	// 0x20060430
						// ~GibCloudCreator: 0x20060380

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200604c0
		virtual void	Update(float fTime);						// 0x20060720
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x200607c0

		// pMin and pMax are the box of the body. The function changes the three vectors.
		virtual void	CreateCloud(DVector *pPos, DVector *pMin, DVector *pMax, float fScale);	// 0x20060540

		OwnerPtrList<GibCloud>	m_List;			// +0x04
};

extern GibCloudCreator	g_GibClouds;		// 0x201a0f10

#endif  // __GIBCLOUD_H__
