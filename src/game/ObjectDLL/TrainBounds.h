// TrainBounds.h -- CTrainBounds, a box of the demon train, which kills.
//
// object.lto 0x10046090 to 0x100475b0. The names of the functions and of the members are ours.

#ifndef __TRAINBOUNDS_H__
#define __TRAINBOUNDS_H__

#include "BaseClass.h"

// The size is 0x64.
class CTrainBounds : public CBaseClass
{
	public:

						CTrainBounds();							// 0x10047180
		virtual			~CTrainBounds();						// 0x100471c0

		DECLARE_GAMECLASS(CTrainBounds)

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x100471d0
		virtual void	InitialUpdate(int nType);							// 0x100471f0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);		// 0x10047270
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10047530
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100474c0

		void			AddOther(HOBJECT hObject)
		{
			if(m_nOthers < 2)
			{
				m_hOther[m_nOthers] = hObject;
				m_nOthers++;
			}
		}

		HOBJECT			m_hOther[2];			// +0x54: the other boxes of the train
		int				m_nOthers;				// +0x5c
		HOBJECT			m_hTrain;				// +0x60
};

#endif  // __TRAINBOUNDS_H__
