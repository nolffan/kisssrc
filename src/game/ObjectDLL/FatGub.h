// FatGub.h -- CFatGub, the drop that CFatLady throws, and its box CGubBox.
//
// object.lto 0x1007da40 to 0x10080090. The names of the members are ours.

#ifndef __FATGUB_H__
#define __FATGUB_H__

#include <string.h>
#include "BaseClass.h"
#include "SafeRef.h"

#define ATTACHNAME_LEN	16

// These are in FatLady.cpp.
extern float	g_fGubCloudDamage;			// 0x10135d90
extern float	g_fGubWait;					// 0x10135d94

enum GubState
{
	GUB_FLY,
	GUB_LAND,
	GUB_WAIT,
	GUB_STOP
};

// The size is 0x118.
class CFatGub : public CBaseClass
{
	public:

						CFatGub(DBYTE nType=OT_MODEL);					// 0x1007dd40
						~CFatGub();										// 0x1007e100

		DECLARE_GAMECLASS(CFatGub)			// 0x1007dba0, 0x1007dc20

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1007e290
		virtual void	InitialUpdate(int nType);						// 0x1007e360
		virtual void	Update();										// 0x1007e900
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x1007ec70
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1007f750
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1007f500
		virtual void	ParentAttachmentRemoved();						// 0x1007f490
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x1007f4c0

		void			Detach();										// 0x1007e1c0
		void			UpdateWait(float fTime, float fFrameTime);		// 0x1007e4f0
		void			UpdateLand(float fTime, float fFrameTime);		// 0x1007e5c0
		void			UpdateFly(float fTime, float fFrameTime);		// 0x1007e720
		bool			DamageObject(HOBJECT hObject);					// 0x1007eaa0
		void			GetSideAxes(DVector vNormal, DVector *pRight, DVector *pUp);	// 0x1007f030
		void			Jump();											// 0x1007f1b0
		void			Splash();										// 0x1007f3c0

		void			SetScaleAxis(DVector vNormal)
		{
			m_vNormal = vNormal;
			m_vScale0.x = (vNormal.x < 0.0f) ? -vNormal.x : vNormal.x;
			m_vScale0.y = (vNormal.y < 0.0f) ? -vNormal.y : vNormal.y;
			m_vScale0.z = (vNormal.z < 0.0f) ? -vNormal.z : vNormal.z;
			GetSideAxes(m_vScale0, &m_vScale1, &m_vScale2);
		}

		int				Attach(HOBJECT hObject, char *pNode)
		{
			if(!m_hObject || !pNode || !hObject)
				return 1;

			DVector vPos;
			DRotation rRot;
			ROT_INIT(rRot);
			VEC_INIT(vPos);
			DRESULT nResult = g_pServerDE->CreateAttachment(hObject, m_hObject, pNode, &vPos, &rRot, &m_hAttachment);
			if(nResult)
				m_hAttachment = 0;
			strncpy(m_NodeName, pNode, ATTACHNAME_LEN-1);
			m_NodeName[ATTACHNAME_LEN-1] = 0;
			return nResult;
		}

		SafeRef			m_hTarget;			// +0x54
		SafeRef			m_hOwner;			// +0x58: a CFatLady
		float			m_Unknown5c;
		int				m_nJumps;			// +0x60
		float			m_fDamage;			// +0x64
		DDWORD			m_nState;			// +0x68: GubState
		DVector			m_vSize;			// +0x6c
		DVector			m_vScale0;			// +0x78
		DVector			m_vNormal;			// +0x84: of the wall
		DVector			m_vScale1;			// +0x90
		DVector			m_vScale2;			// +0x9c
		float			m_fAngle0;			// +0xa8
		float			m_fAngle1;			// +0xac
		float			m_fAngleSpeed;		// +0xb0
		float			m_fScaleFly;		// +0xb4
		float			m_fLandEnd;			// +0xb8
		DVector			m_vLandScale;		// +0xbc
		DRotation		m_rLand;			// +0xc8
		DRotation		m_rStart;			// +0xd8
		float			m_fScaleLand;		// +0xe8
		HATTACHMENT		m_hAttachment;		// +0xec
		char			m_NodeName[ATTACHNAME_LEN];	// +0xf0
		float			m_fNextLand;		// +0x100
		float			m_fWaitEnd;			// +0x104
		float			m_fEndTime;			// +0x108
		SafeRef			m_hBox;				// +0x10c: a CGubBox
		float			m_fHealth;			// +0x110
		bool			m_bSplash;			// +0x114
		bool			m_bLoaded;			// +0x115
		bool			m_bLoadAttach;		// +0x116
};

// A box that touches the objects for CFatGub. The size is 0x70.
class CGubBox : public CBaseClass
{
	public:

						CGubBox(DBYTE nType=OT_NORMAL);					// 0x1007fa20
						~CGubBox();										// 0x1007fa70

		DECLARE_GAMECLASS(CGubBox)			// 0x1007dc70, 0x1007dcf0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1007faf0
		virtual void	InitialUpdate(int nType);						// 0x1007fb30
		virtual void	Update();										// 0x1007fbd0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x1007fc30
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1007ff20
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1007fee0
		virtual void	ParentAttachmentRemoved();						// 0x1007feb0
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x1007fd30

		DRESULT			Attach(HOBJECT hObject, char *pNode);			// 0x1007fd60
		DRESULT			Detach();										// 0x1007fe30

		HATTACHMENT		m_hAttachment;		// +0x54
		SafeRef			m_hGub;				// +0x58
		char			m_NodeName[ATTACHNAME_LEN];	// +0x5c
		bool			m_bLoaded;			// +0x6c
};

#endif  // __FATGUB_H__
