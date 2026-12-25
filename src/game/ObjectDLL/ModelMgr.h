// ModelMgr.h -- the models that the server knows, with the parts that can come off. (The names are ours.)
//
// object.lto 0x100ddf30, 0x10100d10. Not complete.

#ifndef __MODELMGR_H__
#define __MODELMGR_H__

struct GibInfo;

// 0x10164298: the models and their gibs.
class ModelMgr
{
	public:

		GibInfo*	AddKnown(int nModel);			// 0x100ddf30
		void		Clear();						// 0x10100d10
		void		AddSanjuro();					// 0x100e01a0

		int			m_nMax;							// +0x00
		int			m_nModels;						// +0x04
		void		**m_pModels;					// +0x08
};

extern ModelMgr	g_ModelMgr;							// 0x10164298

#endif  // __MODELMGR_H__
