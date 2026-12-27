// LightningEffect.h -- lightning between objects, or places, of the level.
//
// cshell.dll 0x20060a90 to 0x20061650. The names are ours.

#ifndef __LIGHTNINGEFFECT_H__
#define __LIGHTNINGEFFECT_H__

#include "SfxMgr.h"
#include "Lightning.h"

#define SFX_LIGHTNING_OBJECTS	0x19	// from a node to a node of another object
#define SFX_LIGHTNING_PLACES	0x1a	// from a place to a place
#define SFX_LIGHTNING_OBJECT	0x1b	// from a node to a place

// The word of the message.
#define LIGHTNING_STARTFLARE	0x0001
#define LIGHTNING_ENDFLARE		0x0002
#define LIGHTNING_THIN			0x0004
#define LIGHTNING_NARROW		0x0008
#define LIGHTNING_MEDIUM		0x0010
#define LIGHTNING_SEGMENT8		0x0020
#define LIGHTNING_SEGMENT16		0x0040
#define LIGHTNING_SEGMENT32		0x0080
#define LIGHTNING_SHORT			0x0100	// the time
#define LIGHTNING_MIDDLE		0x0200
#define LIGHTNING_LONG			0x0400
#define LIGHTNING_NUMBER		0x0800	// the message has a number for the end
#define LIGHTNING_REMOVE		0x1000
#define LIGHTNING_SEGMENT128	0x2000
#define LIGHTNING_SLOW			0x4000
#define LIGHTNING_SLOWER		0x8000

#define LIGHTNING_NODE_LEN		0x40

// The size is 0x2a0.
class LightningEffect : public ObjectEffect
{
	public:

						LightningEffect(ObjectRef &object);			// 0x20061370
						// The deleting destructor is at 0x20061400.
		virtual			~LightningEffect();							// 0x20061420
		virtual void	Update(float fTime);						// 0x20061490
		virtual bool	IsDone();									// 0x200615c0

		void			Remove();									// 0x200615f0

		HLOCALOBJ		m_hStart;					// +0x08
		HLOCALOBJ		m_hEnd;						// +0x0c
		char			m_StartNode[LIGHTNING_NODE_LEN];	// +0x10
		char			m_EndNode[LIGHTNING_NODE_LEN];		// +0x50
		DVector			m_vStart;					// +0x90
		DVector			m_vEnd;						// +0x9c
		float			m_fDuration;				// +0xa8: less than 0 has no end
		float			m_fTime;					// +0xac
		DBYTE			m_nType;					// +0xb0
		int				m_nNumber;					// +0xb4
		D_WORD			m_nFlags;					// +0xb8
		Lightning		m_Lightning;				// +0xbc
};

class LightningCreator : public SfxCreator
{
	public:

						LightningCreator()							// 0x20060bb0
		{
			m_List.Create(128);
			m_nFrame = 0xffffffff;
		}
						// ~LightningCreator: 0x20060ad0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20060c50
		virtual void	Update(float fTime);						// 0x20061130
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20061250
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x200612c0

		bool			RemoveNumber(int nNumber);					// 0x20061300

		OwnerPtrList<LightningEffect>	m_List;			// +0x04, ~: 0x20061600
		DDWORD			m_nFrame;					// +0x10
};

#endif  // __LIGHTNINGEFFECT_H__
