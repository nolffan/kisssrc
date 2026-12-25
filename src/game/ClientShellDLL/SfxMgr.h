// SfxMgr.h -- the manager of the special effects.
//
// cshell.dll 0x2007ff40 to 0x200802b0. The names are ours. The server sends
// an effect with a message. The first byte is the number of the effect, and it
// selects the creator that reads the rest.

#ifndef __SFXMGR_H__
#define __SFXMGR_H__

#include "Effect.h"
#include "EffectPool.h"

#define MAX_SFX_CREATORS	256

class SfxCreator
{
	public:

		// A new object, or a message without an object.
		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)		{}	// 0x200801f0
		// A message for an effect that is there.
		virtual void	OnMessage(DBYTE nId, HMESSAGEREAD hMessage)						{}	// 0x20080200
		virtual void	Update(float fTime)												{}	// 0x20080210
		virtual void	OnObjectRemove(ObjectRef &object)								{}	// 0x20080220
		virtual void	Clear()															{}	// 0x20080230
};

void	RegisterSfx(DBYTE nId, SfxCreator *pCreator);		// 0x2007ff40

// A static object of this class registers a creator.
class SfxRegister
{
	public:

				SfxRegister(DBYTE nId, SfxCreator *pCreator);	// 0x2007ff90
};

void	InitEffects();												// 0x2007ffb0
void	CreateSfx(ObjectRef object, HMESSAGEREAD hMessage);			// 0x20080020
void	OnSfxMessage(HMESSAGEREAD hMessage);						// 0x20080080
bool	AddEffect(Effect *pEffect);									// 0x200800d0
void	TermEffects();												// 0x200800f0
void	UpdateEffects();											// 0x20080120
void	OnSfxObjectRemove(ObjectRef object, bool bKeepItems);		// 0x20080180
void	OnSfxObjectDelete(ObjectRef object);						// 0x20080240
void	ClearEffects();												// 0x20080260
void	SetRemoveHidden(bool bRemove);								// 0x20080290
bool	GetRemoveHidden();											// 0x200802a0


// A creator with a list of effects. T is an Effect.
template<class T>
class SfxListCreator : public SfxCreator
{
	public:

						SfxListCreator(int nMax)		{m_List.Create(nMax);}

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

		virtual void	OnObjectRemove(ObjectRef &object)
		{
			for(int i=0; i < m_List.m_nItems; i++)
			{
				if(m_List.m_pItems[i]->m_Object.m_hObject == object.m_hObject)
				{
					m_List.DeleteItem(i);
					i--;
				}
			}
		}

		virtual void	Clear()							{m_List.DeleteAll();}

		OwnerPtrList<T>	m_List;				// +0x04
};


// A creator with a pool of effects. T is a PoolEffect.
template<class T>
class SfxPoolCreator : public SfxCreator
{
	public:

						SfxPoolCreator(int nMax)		{m_pPool = new ActivePool<T>(nMax);}

		virtual void	Update(float fTime)
		{
			for(T *pItem = m_pPool->m_pActive; pItem; pItem = (T*)pItem->m_pNextActive)
				pItem->Update(fTime);
		}

		virtual void	OnObjectRemove(ObjectRef &object)
		{
			T *pNext;
			for(T *pItem = m_pPool->m_pActive; pItem; pItem = pNext)
			{
				pNext = (T*)pItem->m_pNextActive;
				if(pItem->m_Object.m_hObject == object.m_hObject)
					m_pPool->Free(pItem);
			}
		}

		virtual void	Clear()							{m_pPool->FreeAll();}

		void			DeletePool()
		{
			if(m_pPool)
			{
				delete m_pPool;
				m_pPool = 0;
			}
		}

		ActivePool<T>	*m_pPool;			// +0x04
};

#endif  // __SFXMGR_H__
