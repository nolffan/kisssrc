// BarrelFlame.h -- burning pieces that jump on the floor and leave flames. The time counter calls them "Barrel Explosion".
//
// cshell.dll 0x20072ac0 to 0x20073960. The names are ours.

#ifndef __BARRELFLAME_H__
#define __BARRELFLAME_H__

#include "SfxMgr.h"
#include "EmitTracker.h"

#define SFX_BARRELFLAME		0x4e	// The server can not make them.

// The size is 0x120.
class BarrelFlameInfo
{
	public:

		DVector			m_vPos;						// +0x000
		DVector			m_vVel;						// +0x00c
		char			m_Sprite[0x100];			// +0x018
		float			m_fTime;					// +0x118
		float			m_fScale;					// +0x11c
};

// The size is 0x150.
class BarrelFlame : public Effect
{
	public:

						BarrelFlame();								// 0x20072d80
						~BarrelFlame();	// 0x20072e00
						// The deleting destructor is at 0x20072de0.
		virtual void	Update(float fTime);						// 0x20072fc0
		virtual bool	IsDone();									// 0x20073560

		bool			Read(HMESSAGEREAD hMessage);				// 0x20072e60
		void			AddFlames(DVector *pPos, float fTime);		// 0x20073580

		char			m_Sprite[0x100];			// +0x004
		float			m_fScale;					// +0x104
		DVector			m_vPos;						// +0x108
		DVector			m_vVel;						// +0x114
		float			m_fTimeLeft;				// +0x120
		float			m_fAge;						// +0x124
		EmitTracker		m_Tracker;					// +0x128
};

BarrelFlame*	AddBarrelFlame(BarrelFlameInfo *pInfo);				// 0x20072e70

// A creator for effects without an object.
template<class T, int MAX_ITEMS>
class SfxEffectCreator : public SfxCreator
{
	public:

						SfxEffectCreator()	{m_List.Create(MAX_ITEMS);}

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
		{
			T *pItem = new T;
			if(pItem->Read(hMessage))
			{
				if(!m_List.AddItem(pItem))
					delete pItem;
			}
			else
				delete pItem;
		}

		virtual void	Update(float fTime)
		{
			for(int i=0; i < m_List.m_nItems; i++)
			{
				m_List.m_pItems[i]->Update(fTime);
				if(m_List.m_pItems[i]->IsDone() == true)
				{
					m_List.DeleteItem(i);
					i--;
				}
			}
		}

		virtual void	Clear()							{m_List.DeleteAll();}

		OwnerPtrList<T>	m_List;				// +0x04
};

class BarrelFlameCreator : public SfxEffectCreator<BarrelFlame, 40>
{
	public:

						BarrelFlameCreator()	{}					// 0x20072b10
						// ~BarrelFlameCreator: 0x20072ac0
						// Create: 0x200737b0
		virtual void	Update(float fTime);						// 0x20072c20
						// Update of the base class: 0x20073860
						// Clear: 0x200738e0
						// ~OwnerPtrList<BarrelFlame>: 0x20073760
};

#endif  // __BARRELFLAME_H__
