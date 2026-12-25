// DetailMenu.h -- the settings of the detail.
//
// cshell.dll 0x2000de10 to 0x2000fd50. The names are ours.

#ifndef __DETAILMENU_H__
#define __DETAILMENU_H__

#include "Menu.h"

class MenuControl;

enum DetailMenuItem
{
	DETAILMENU_DETAIL,		// c_GlobalDetail
	DETAILMENU_PARTICLES,		// c_DetailParticles
	DETAILMENU_POLYGRIDS,		// c_DetailPolyGrids
	DETAILMENU_HEADBOB,		// c_DetailHeadBob
	DETAILMENU_WEAPONFX,		// c_DetailFirstPersonWeaponFX
	DETAILMENU_DX6,		// c_EnableDx6Cmds
	DETAILMENU_FOG,		// c_EnableFog
	DETAILMENU_TRIPLEBUF,		// c_EnableTripBuf
	DETAILMENU_MULTITEX,		// c_EnableMultiTex
	DETAILMENU_OPTSURF,		// c_EnableOptSurf
	DETAILMENU_LIGHTMAP,		// c_EnableLightmap
	DETAILMENU_ENVMAP,		// c_EnableEnvMap
	DETAILMENU_TEXTURESIZE,		// MaxTextureSize
	DETAILMENU_FLASHBLEND,		// c_DetailFlashblend
	DETAILMENU_PORTALS,		// c_DrawPortals
	DETAILMENU_BACK,
	NUM_DETAILMENU_ITEMS
};

// The size is 0xa8.
class DetailMenu : public Menu
{
	public:

						DetailMenu();				// 0x2000e200
		virtual			~DetailMenu();			// 0x2000e260

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2000e2b0
		virtual void	Load();							// 0x2000e2e0
		virtual void	Term();							// 0x2000f370
		virtual void	Draw(HSURFACE hDest);			// 0x2000f3b0
		virtual void	Update();						// 0x2000f3f0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2000f520
		virtual void	Start();						// 0x2000f760
		virtual bool	IsMouseOverItem();				// 0x2000f4c0

		void			OnSliderKey(int nKey, bool bFirst);	// 0x2000f780
		bool			OnListKey(int nKey, bool bFirst);	// 0x2000f7b0
		bool			OnCheckBoxKey(int nKey, bool bFirst);	// 0x2000f800

		// These put a group of settings on the values for a detail.
		void			SetDetail();					// 0x2000f850
		void			SetLow();						// 0x2000f890
		void			SetMedium();					// 0x2000f950
		void			SetHigh();						// 0x2000fa20
		void			ReadSettings();					// 0x2000fb00
		bool			IsList(int nItem);				// 0x2000fd20

		MenuControl		*m_pItems[NUM_DETAILMENU_ITEMS];	// +0x64
		int				m_nButton;				// +0xa4
};

#endif  // __DETAILMENU_H__
