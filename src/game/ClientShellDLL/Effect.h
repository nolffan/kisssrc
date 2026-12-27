// Effect.h -- the base classes of the special effects.
//
// cshell.dll 0x20071b40 to 0x20071b70, 0x20075950 to 0x20075a80 and
// 0x20075dd0 to 0x200760c0. The names are ours.

#ifndef __EFFECT_H__
#define __EFFECT_H__

#include <string.h>
#include "EffectObject.h"
#include "PtrList.h"

// Something that changes with the time and then ends. The size is 4.
class Effect
{
	public:

		virtual			~Effect();							// 0x20071b40
		virtual void	Update(float fTime) = 0;
		virtual bool	IsDone() = 0;
};

// An effect that owns an object of the client. The size is 8.
class ObjectEffect : public Effect
{
	public:

						ObjectEffect(ObjectRef &object);	// 0x20075950
		virtual			~ObjectEffect();					// 0x200759c0

		void			SetObject(ObjectRef &object);		// 0x20075a10
		void			DeleteObject();						// 0x20075a20

		HLOCALOBJ		GetHandle()			{return m_Object.m_hObject;}

		ObjectRef		m_Object;			// +0x04
};

// A list that updates its effects, and deletes them when they are done. The
// size is 0xc.
class EffectList
{
	public:

						EffectList(int nMax);				// 0x20075dd0
						~EffectList();						// 0x20075e60

		void			Update(float fTime);				// 0x20075eb0
		bool			Add(Effect *pEffect);				// 0x20075fc0: deletes the effect if the list is full
		void			DeleteAll();						// 0x20076000
		bool			IsFull();							// 0x20076040

		OwnerPtrList<Effect>	m_List;		// +0x00, ~: 0x20076060
};

// The arguments of a new effect at a place. The size is 0x228. Two names of
// files, and then the position and the scale.
class EffectFiles
{
	public:

						EffectFiles();						// 0x200760b0

		char			m_Filename[0x100];		// +0x000
		char			m_SkinName[0x100];		// +0x100
		DVector			m_vPos;					// +0x200
		DVector			m_vUnknown20c;			// +0x20c
		DVector			m_vUnknown218;			// +0x218: 1, 1, 1
		float			m_Unknown224;			// +0x224: 1
};

// An effect that is only a model. It never ends. The size is 8.
class ModelEffect : public ObjectEffect
{
	public:

						ModelEffect(ObjectRef &object);		// 0x20076100
		virtual			~ModelEffect();						// 0x20076140
		virtual void	Update(float fTime);				// 0x20076300
		virtual bool	IsDone();							// 0x200762f0
};

ModelEffect*	CreateModelEffect(EffectFiles *pFiles);		// 0x20076150

#endif  // __EFFECT_H__
