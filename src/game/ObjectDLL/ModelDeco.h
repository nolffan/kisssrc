// ModelDeco.h -- CModelDeco, a model that a player can use.
//
// object.lto 0x10040450 to 0x10040c00. The names of the functions and of the members are ours.

#ifndef __MODELDECO_H__
#define __MODELDECO_H__

#include "Model.h"
#include "ScriptCommands.h"

// The size is 0x1a4.
class CModelDeco : public CModel
{
	public:

						CModelDeco();							// 0x100404c0
		virtual			~CModelDeco();							// 0x100405a0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10040640
		virtual void	InitialUpdate(int nType);							// 0x10040790
		virtual void	Update();											// 0x10040850
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10040b30
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10040a90
		virtual void	Unknown18(DDWORD p1);					// 0x100409a0: a player uses it
		virtual void	Unknown19(DDWORD p1);					// 0x100409d0
		virtual void	Unknown20(DamageInfo *pDamage);			// 0x10040940
		virtual bool	Unknown22();							// 0x10040990
		virtual DBYTE	Unknown25();							// 0x100409f0
		virtual void	Hide();									// 0x10040a20
		virtual void	Show();									// 0x10040a60

		void			SetUseFlag(bool bUse);					// 0x100408c0

		CBaseClass		*m_pBox;				// +0x15c: a player can use this in place of the model
		DVector			m_vBoxCorner1;			// +0x160
		DVector			m_vBoxCorner2;			// +0x16c
		bool			m_bUseScriptOnce;		// +0x178
		ScriptCommands	*m_pUseScript;			// +0x17c
		bool			m_bDamagedByWeapons;	// +0x180
		FixedString<32>	m_DamageScript;			// +0x181: a script object
		bool			m_bUsed;				// +0x1a1
		bool			m_bBoxCreated;			// +0x1a2
		bool			m_bUseFlag;				// +0x1a3
};

#endif  // __MODELDECO_H__
