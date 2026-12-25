// DisplayMenu.h -- the menu of the renderer, the device and the mode of the screen.
//
// cshell.dll 0x20031fa0 to 0x200342a0. The names are ours.

#ifndef __DISPLAYMENU_H__
#define __DISPLAYMENU_H__

#include "Menu.h"
#include "VideoModes.h"

class MenuControl;

enum DisplayMenuItem
{
	DISPLAYMENU_RENDERER,
	DISPLAYMENU_DEVICE,
	DISPLAYMENU_MODE,
	DISPLAYMENU_DEPTH,
	DISPLAYMENU_GAMMA,
	DISPLAYMENU_TEST,
	DISPLAYMENU_APPLY,
	DISPLAYMENU_BACK,
	NUM_DISPLAYMENU_ITEMS
};

// The size is 0x4eec.
class DisplayMenu : public Menu
{
	public:

						DisplayMenu();					// 0x200320d0
		virtual			~DisplayMenu();					// 0x200321c0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20032210
		virtual void	Load();							// 0x20032250
		virtual void	Term();							// 0x20032a70
		virtual void	Draw(HSURFACE hDest);			// 0x20032ab0
		virtual void	Update();						// 0x20032af0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20032c20
		virtual void	Start();						// 0x20032d80
		virtual bool	IsMouseOverItem();				// 0x20032bc0

		void			OnSliderKey(int nKey, bool bFirst);	// 0x20032da0
		bool			OnListKey(int nKey, bool bFirst);	// 0x20032dd0
		void			ReadModes();					// 0x20032e20: from the engine
		void			FillRenderers();				// 0x20033290
		void			FillDevices(VideoRenderer *pRenderer);	// 0x200333b0
		void			FillModes(VideoDevice *pDevice);	// 0x20033550: also the depths
		void			SelectRenderer(int nRenderer);	// 0x20033850: keeps the device and the mode if possible
		void			SelectDevice(int nDevice);		// 0x20033a50
		void			SetNewMode(bool bTest);			// 0x20033bc0
		void			ReadMode();						// 0x20033d80: the mode that is in use
		void			ShowSelection();				// 0x200340d0
		void			SelectDepth(int nMode, int nDepth);	// 0x200341e0: the largest depth if nDepth is not possible

		MenuControl		*m_pItems[NUM_DISPLAYMENU_ITEMS];	// +0x64
		int				m_nButton;				// +0x84: DISPLAYMENU_
		VideoRenderers	m_Modes;				// +0x88
		int				m_nRenderer;			// +0x4edc
		int				m_nDevice;				// +0x4ee0
		int				m_nMode;				// +0x4ee4
		int				m_nDepth;				// +0x4ee8: 0 = 8 bits, 1 = 16 bits, 2 = 32 bits
};

#endif  // __DISPLAYMENU_H__
