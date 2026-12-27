// GasbagCloud.h -- the gas of CGasbag.
//
// object.lto 0x10086e50 to 0x10087b80. The names of the members are ours.

#ifndef __GASBAGCLOUD_H__
#define __GASBAGCLOUD_H__

#include "BaseClass.h"
#include "SafeRef.h"

// A part of the cloud. The size is 0x64.
class CGasbagCloud : public CBaseClass
{
	public:

						CGasbagCloud(DBYTE nType=OT_SPRITE);			// 0x10087000
						~CGasbagCloud();	// 0x10087050

		static CGasbagCloud*	Create(ObjectCreateStruct *pStruct);	// 0x10086fb0
		static CGasbagCloud*	CreateAt(DVector *pPos, HOBJECT hOwner);	// 0x100875c0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100870c0
		virtual void	InitialUpdate(int nType);						// 0x100871b0
		virtual void	Update();										// 0x100871f0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x10087400
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100877b0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10087740

		float			m_fNextDamage;		// +0x54
		bool			m_bFade;			// +0x58
		bool			m_bFadeStart;		// +0x59
		float			m_fFadeStart;		// +0x5c
		SafeRef			m_hOwner;			// +0x60
};

// The gas that stays where the monster died. The size is 0x5c.
class CGasbagContainer : public CBaseClass
{
	public:

						CGasbagContainer();								// 0x10087840
						~CGasbagContainer();	// 0x10087880

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10087890
		virtual void	InitialUpdate(int nType);						// 0x100878c0
		virtual void	Update()	{g_pServerDE->RemoveObject(m_hObject);}
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x10087940
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10087b40
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10087b00

		float			m_fNextDamage;		// +0x54
		HOBJECT			m_hOwner;			// +0x58
};

extern float	g_fGasbagCloudDamage;		// 0x101362e0

#endif  // __GASBAGCLOUD_H__
