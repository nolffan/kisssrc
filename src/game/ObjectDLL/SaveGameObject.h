// SaveGameObject.h -- CSaveGameObject, the base of the objects that only save data.
//
// object.lto 0x100f9290 to 0x100f9390. (Only the part that the level objects use.)

#ifndef __SAVEGAMEOBJECT_H__
#define __SAVEGAMEOBJECT_H__

#include "BaseClass.h"

// The size is 0x54.
class CSaveGameObject : public CBaseClass
{
	public:

						CSaveGameObject();						// 0x100f9290
		virtual			~CSaveGameObject();						// 0x100f92d0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType)	{}
		virtual void	InitialUpdate(int nType)	{g_pServerDE->RemoveObject(m_hObject);}
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10001a50: does nothing
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10001a50: does nothing
};

#endif  // __SAVEGAMEOBJECT_H__
