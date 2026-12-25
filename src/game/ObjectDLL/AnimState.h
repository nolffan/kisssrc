// AnimState.h -- the animation of a model: one that loops, and one that plays one time.
//
// object.lto 0x100d32d0 to 0x100d3510. The names are ours.

#ifndef __ANIMSTATE_H__
#define __ANIMSTATE_H__

#include "BaseClass.h"

class AnimState
{
	public:

					AnimState();									// 0x100d32c0

		void		SetLooping(HMODELANIM hAnim, CBaseClass *pObject);
		void		PlayOnce(HMODELANIM hAnim, CBaseClass *pObject);
		void		StopOnce(CBaseClass *pObject);
		void		PlayFinal(HMODELANIM hAnim, CBaseClass *pObject);
		void		OnStringKey(char *pKey, CBaseClass *pObject);
		bool		Update(CBaseClass *pObject);
		bool		IsPlayingOnce();
		void		Save(HMESSAGEWRITE hWrite, DDWORD dwParam);
		void		Load(HMESSAGEREAD hRead, DDWORD dwParam);

		HMODELANIM	m_hLooping;			// +0x00
		bool		m_bOnce;			// +0x04
};

#endif  // __ANIMSTATE_H__
