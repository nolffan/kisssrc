// NodeSprite.h -- a sprite on a node of a model: it fades when the camera cannot see it.
//
// cshell.dll 0x20056680 to 0x200575f0. The names are ours.

#ifndef __NODESPRITE_H__
#define __NODESPRITE_H__

#include "SfxMgr.h"
#include "Random.h"

#define SFX_NODESPRITE			0x1c
#define SFX_NODESPRITETIME		0x1d	// with a time
#define SFX_NODESPRITEREMOVE	0x1e

// The size is 0x44.
class NodeSprite : public ActiveItem
{
	public:

						NodeSprite()									// 0x20056cd0
		{
			Init();
			m_fTimer = Random(0.0f, 0.25f);
			m_fInRate = m_fOutRate = 3.8f;
			m_fInterval = 0.0f;
			m_hObject = 0;
			m_bVisible = false;
			m_nState = 1;
			m_fFadeInTime = 0.25f;
			m_fFadeOutTime = 0.25f;
			m_fAlpha = 0.95f;
		}
						~NodeSprite();						// 0x20056d30

		virtual void	Init();										// 0x20056d40
		virtual void	Term()				{Clear();}				// 0x20056d80
		virtual void	Update(float fTime);						// 0x20056f70
		virtual bool	IsDone();									// 0x200574d0

		// nSprite is a line of SpriteIndices.txt, and nNode of NodeIndices.txt.
		bool			Setup(HLOCALOBJ hModel, DBYTE nId, DBYTE nNode, DBYTE nSprite, float fEndTime, float fTime);	// 0x20056d90
		void			Clear();									// 0x20057500

		void			SetFadeInTime(float fTime)
		{
			m_fFadeInTime = fTime;
			m_fInRate = m_fAlpha / fTime;
		}
		void			SetFadeOutTime(float fTime)
		{
			m_fFadeOutTime = fTime;
			m_fOutRate = m_fAlpha / fTime;
		}
		void			SetAlpha(float fAlpha)
		{
			m_fAlpha = fAlpha;
			m_fInRate = fAlpha / m_fFadeInTime;
			m_fOutRate = fAlpha / m_fFadeOutTime;
		}

		HLOCALOBJ		m_hObject;					// +0x10
		HLOCALOBJ		m_hModel;					// +0x14
		float			m_fInterval;				// +0x18: between two tests
		float			m_fTimer;					// +0x1c
		bool			m_bVisible;					// +0x20
		int				m_nState;					// +0x24: FLARE_ of LightFlare.h
		DBYTE			m_nId;						// +0x28
		DBYTE			m_nNode;					// +0x29
		float			m_fEndTime;					// +0x2c
		float			m_fFadeInTime;				// +0x30
		float			m_fInRate;					// +0x34
		float			m_fFadeOutTime;				// +0x38
		float			m_fOutRate;					// +0x3c
		float			m_fAlpha;					// +0x40
};

class NodeSpriteCreator : public SfxPoolCreator<NodeSprite>
{
	public:

						NodeSpriteCreator()	{m_pPool = new ActivePool<NodeSprite>(64); m_nFrame = -1;}	// 0x20056730

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20056830
		virtual void	Update(float fTime);						// 0x20056a10
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20056b40
		// Clear: 0x20056bd0

		void			Remove(HLOCALOBJ hObject, DBYTE nNode);		// 0x20056c40

		DDWORD			m_nFrame;					// +0x08
};

#endif  // __NODESPRITE_H__
