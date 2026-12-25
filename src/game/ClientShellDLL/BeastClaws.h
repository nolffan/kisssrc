// BeastClaws.h -- the claws of the Beast King.
//
// cshell.dll 0x200830d0 to 0x200836b0. The names are ours.

#ifndef __BEASTCLAWS_H__
#define __BEASTCLAWS_H__

#include "ClientWeapon.h"
#include "Ribbon.h"

#define NUM_CLAWS		10			// the first half is the right hand

// The size is 0x845c.
class BeastClawsWeapon : public ClientWeapon, public RibbonSource
{
	public:

						BeastClawsWeapon(CClientShell *pShell);			// 0x200830d0
		virtual			~BeastClawsWeapon();							// 0x20083190

		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x20083230
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x20083270
		virtual void	HideLight();									// slot 8: 0x20083210
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x200832a0
		virtual void	Show(bool bShow);								// slot 13: 0x20083410
		virtual int		OnOtherKey(int i, char **ppArgs, int nArgs);	// slot 16: 0x200832f0

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// slot 0 of RibbonSource: 0x20083570

		void			CreateRibbons();								// 0x20083450
		void			RemoveRibbons();								// 0x20083550

		void			StartRibbons(int nFirst, int nEnd)
		{
			if(g_pClientDE->GetObjectFlags(m_Model) & FLAG_VISIBLE)
			{
				for(; nFirst < nEnd; nFirst++)
					m_Ribbons[nFirst].Start();
			}
		}

		void			StopRibbons(int nFirst, int nEnd)
		{
			for(; nFirst < nEnd; nFirst++)
				m_Ribbons[nFirst].Stop();
		}

		bool			m_Unknown320;
		bool			m_Unknown321;
		TimedRibbon		m_Ribbons[NUM_CLAWS];	// +0x324
};

#endif  // __BEASTCLAWS_H__
