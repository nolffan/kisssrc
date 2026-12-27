// NightmareEye.h -- the eyes of the boss Nightmare: they look at the camera.
//
// cshell.dll 0x2004d890 to 0x2004e000. The names are ours.

#ifndef __NIGHTMAREEYE_H__
#define __NIGHTMAREEYE_H__

#include "SfxMgr.h"

#define SFX_NIGHTMAREEYE	0x5c

// The size is 0x30.
class NightmareEye : public ObjectEffect
{
	public:

						NightmareEye(ObjectRef &object);			// 0x2004d950
						// The deleting destructor is at 0x2004db90.
		virtual			~NightmareEye();							// 0x2004dbb0
		virtual void	Update(float fTime);						// 0x2004dc50
		virtual bool	IsDone();									// 0x2004dd40

		bool			Create(HMESSAGEREAD hMessage);				// 0x2004dc40

		ObjectRef		m_Eye;						// +0x08
		DVector			m_vPos;						// +0x0c
		DVector			m_vForward;					// +0x18
		DVector			m_vUp;						// +0x24
};

class NightmareEyeCreator : public SfxCreator
{
	public:

						NightmareEyeCreator()	{m_Eyes.Create(10);}	// 0x2004dd50
						// ~NightmareEyeCreator: 0x2004d8d0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004de30
		virtual void	Update(float fTime);						// 0x2004df10
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2004df40
		virtual void	Clear()				{m_Eyes.DeleteAll();}	// 0x2004dfc0

		OwnerPtrList<NightmareEye>	m_Eyes;			// +0x04, ~: 0x2004dde0
};

#endif  // __NIGHTMAREEYE_H__
