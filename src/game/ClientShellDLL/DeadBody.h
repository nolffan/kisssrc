// DeadBody.h -- the body of a player after the death. The client has four of them.
//
// cshell.dll 0x20063340 to 0x20063ed0. The names are ours.

#ifndef __DEADBODY_H__
#define __DEADBODY_H__

#include "PlayerView.h"
#include "SfxMgr.h"

#define SFX_DEADBODY		0x24

#define MAX_DEADBODIES		4

// The size is 0x46c.
class DeadBody : public PlayerView
{
	public:

						DeadBody()									// 0x20063760
		{
			Init();
		}
						// ~DeadBody: 0x20063ec0

		void			Init()
		{
			m_fStartTime = 0.0f;
			m_fEndTime = 0.0f;
			m_pNextActive = 0;
			m_pNextFree = 0;
			m_hObject = 0;
			m_hTorso = 0;
		}

		void			Term()
		{
			if(m_hObject)
			{
				g_pClientDE->DeleteObject(m_hObject);
				m_hObject = 0;
			}
			if(m_hTorso)
			{
				g_pClientDE->DeleteObject(m_hTorso);
				m_hTorso = 0;
			}
		}

		float			m_fStartTime;				// +0x458
		float			m_fEndTime;					// +0x45c: nothing reads it
		bool			m_bUsed;					// +0x460
		DeadBody		*m_pNextActive;				// +0x464
		DeadBody		*m_pNextFree;				// +0x468
};

// Alloc always has an item: it frees the oldest one. The size is 0x14.
class DeadBodyPool : public Pool<DeadBody>
{
	public:

						DeadBodyPool(int nMax) : Pool<DeadBody>(nMax)	{m_pActive = 0;}
						~DeadBodyPool()		{FreeAll();}			// 0x20063840

		DeadBody*		Alloc();									// 0x20063360
		bool			Free(DeadBody *pBody);						// 0x200633f0
		bool			FreeOldest();								// 0x20063500
		void			FreeAll();									// 0x20063560

		DeadBody		*m_pActive;					// +0x0c
		int				m_nActive;					// +0x10
};

class DeadBodyCreator : public SfxCreator
{
	public:

						DeadBodyCreator() : m_Pool(MAX_DEADBODIES)	{}	// 0x20063680
						~DeadBodyCreator()		{Clear();}			// 0x200637a0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200638c0
		virtual void	Update(float fTime);						// 0x20063a50
		virtual void	OnObjectRemove(ObjectRef &object)	{}		// 0x20063a70
		virtual void	Clear();									// 0x20063a80

		DeadBodyPool	m_Pool;						// +0x04
};

HLOCALOBJ	CreateBody(PlayerView *pView);			// 0x20063aa0: a copy of the object of the player

#endif  // __DEADBODY_H__
