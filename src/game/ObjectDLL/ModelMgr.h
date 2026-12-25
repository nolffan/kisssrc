// ModelMgr.h -- the models that the server knows, with the parts that can come off.
//
// object.lto 0x100dda30 to 0x100ea640. The names of the registration functions are in the
// retail binary. The other names are ours.

#ifndef __MODELMGR_H__
#define __MODELMGR_H__

#include <string.h>
#include "ObjectGroup.h"

#define MAX_GIBNODES		32

// A node of a model, and the model that comes off with it. The size is 0xa0.
class GibNode
{
	public:

		GibNode(char *pName, char *pModel, char *pSkin)
		{
			m_pName = pName;
			m_pModel = pModel;
			m_pSkin = pSkin;
			m_bFixed = false;
			m_nChildren = 0;
			m_nIter = 0;
			m_bWhenDead = true;
			m_bWhenAlive = false;
			m_Unknown9b = true;
			m_bMain = false;
		}

		DRESULT		AddChild(char *pName);					// 0x100de700

		char*		FirstChild()
		{
			m_nIter = 0;
			if(!m_nChildren)
				return 0;
			m_nIter = 1;
			return m_Children[0];
		}

		char*		NextChild()
		{
			if(m_nIter >= m_nChildren)
				return 0;
			return m_Children[m_nIter++];
		}

		char		*m_pName;						// +0x00
		char		*m_pModel;						// +0x04: starts with '@' and the number of a skin, or not
		char		*m_pSkin;						// +0x08
		char		*m_pParent;						// +0x0c
		int			m_nChildren;					// +0x10
		char		*m_Children[MAX_GIBNODES];		// +0x14
		int			m_nIter;						// +0x94
		bool		m_bFixed;						// +0x98: it does not come off
		bool		m_bWhenDead;					// +0x99: it can come off a dead body
		bool		m_bWhenAlive;					// +0x9a: it can come off a living body
		bool		m_Unknown9b;					// +0x9b
		bool		m_bMain;						// +0x9c: the root of the body
};

// The nodes of one model. The size is 0x1c.
class GibInfo : public OwnerPtrList<GibNode>
{
	public:

		GibInfo(char *pName)
		{
			m_pName = pName;
			SetMax(MAX_GIBNODES);
			m_nIter = 0;
			m_pMain = 0;
		}

		~GibInfo()				{DeleteAll();}				// 0x100ddea0

		GibNode*	FindNode(char *pName);			// 0x100ddbd0
		GibNode*	AddNode(char *pName, char *pModel, char *pSkin);	// 0x100ddc20

		GibNode*	GetNode(int i)
		{
			if(i >= m_nItems)
				return 0;
			return m_pItems[i];
		}

		GibNode*	First()
		{
			m_nIter = 0;
			if(!m_nItems)
				return 0;
			m_nIter = 1;
			return m_pItems[0];
		}

		GibNode*	Next()
		{
			if(m_nIter >= m_nItems)
				return 0;
			int i = m_nIter;
			m_nIter = i + 1;
			return m_pItems[i];
		}

		char		*m_pName;						// +0x0c
		int			m_nIter;						// +0x10
		bool		m_bCanBreak;					// +0x14
		GibNode		*m_pMain;						// +0x18
};

// 0x10164298: the models and their gibs.
class ModelMgr : public OwnerPtrList<GibInfo>
{
	public:

		ModelMgr()									// 0x100dda50
		{
			SetMax(MAX_GIBNODES);
			m_pCurrent = 0;
		}

		~ModelMgr()				{DeleteAll();}		// 0x100ddaf0

		GibInfo*	FindInfo(char *pName);			// 0x100ddd00
		GibInfo*	BeginRegisterModel(char *pName);	// 0x100ddd50
		void		EndRegisterModel();				// 0x100dde30
		GibInfo*	AddKnown(int nModel);			// 0x100ddf30: gives the parts of a MODEL_

		GibInfo		*m_pCurrent;					// +0x0c
};

extern ModelMgr	g_ModelMgr;							// 0x10164298

GibInfo*	Register_MODEL_HEADLESS_WATER();		// 0x100de0c0
GibInfo*	Register_MODEL_HEADLESS_EARTH();		// 0x100de760
GibInfo*	Register_MODEL_HEADLESS_AIR();		// 0x100deda0
GibInfo*	Register_MODEL_HEADLESS_FIRE();		// 0x100df3e0
GibInfo*	Register_MODEL_HEADLESS_NIGHTMARE();		// 0x100dfa20
GibInfo*	Register_MODEL_BALLBUSTER();		// 0x100e0060
GibInfo*	Register_MODEL_SANJURO();		// 0x100e01a0
GibInfo*	Register_MODEL_STARBEARER();		// 0x100e0250
GibInfo*	Register_MODEL_CELESTIAL();		// 0x100e0f50
GibInfo*	Register_MODEL_DEMON();		// 0x100e1c50
GibInfo*	Register_MODEL_CANNONBALL();		// 0x100e2950
GibInfo*	Register_MODEL_BUSTERFLASH();		// 0x100e2a70
GibInfo*	Register_MODEL_STUMP();		// 0x100e2b90
GibInfo*	Register_MODEL_UNIPSYCHO();		// 0x100e32c0
GibInfo*	Register_MODEL_ARACHNICLOWN();		// 0x100e3d00
GibInfo*	Register_MODEL_FATLADY();		// 0x100e4fc0
GibInfo*	Register_MODEL_ROTSACK();		// 0x100e5100
GibInfo*	Register_MODEL_ROTSACK_HANGING();		// 0x100e5240
GibInfo*	Register_MODEL_GASBAG();		// 0x100e5380
GibInfo*	Register_MODEL_LARVA();		// 0x100e54c0
GibInfo*	Register_MODEL_BLADEMASTER();		// 0x100e5fc0
GibInfo*	Register_MODEL_STRUTTER_FIRE();		// 0x100e6d40
GibInfo*	Register_MODEL_STRUTTER_ICE();		// 0x100e8090
GibInfo*	Register_MODEL_TICKLER();		// 0x100e93e0
GibInfo*	Register_MODEL_STRONGMAN();		// 0x100e9520
GibInfo*	Register_MODEL_GRINDER();		// 0x100e9660
GibInfo*	Register_MODEL_MEANIE_BEANIE();		// 0x100e97b0

#endif  // __MODELMGR_H__
