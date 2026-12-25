// UserMapsMenu.h -- the menu to play the maps of other people.
//
// cshell.dll 0x20031310 to 0x20031fc0. The names are ours.

#ifndef __USERMAPSMENU_H__
#define __USERMAPSMENU_H__

#include "LinkedList.h"
#include "Menu.h"
#include "MenuControl.h"
#include "MenuListBox.h"

#define MAX_MAP_PATH	256

// A file or a folder. The size is 0x204.
struct MapEntry
{
	char			m_Name[MAX_MAP_PATH];		// +0x000
	char			m_Ext[MAX_MAP_PATH];		// +0x100
	int				m_nType;					// +0x200: LISTITEM_
};

enum UserMapsMenuItem
{
	USERMAPSMENU_BACK,
	NUM_USERMAPSMENU_ITEMS
};

// What OpenSelected did.
enum MapResult
{
	MAPRESULT_STARTED,
	MAPRESULT_FOLDER,			// it shows an other folder
	MAPRESULT_ERROR
};

// The size is 0x6fc.
class UserMapsMenu : public Menu
{
	public:

						UserMapsMenu();					// 0x20031310
		virtual			~UserMapsMenu();				// 0x200313c0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20031470
		virtual void	Term();							// 0x20031590
		virtual void	Draw(HSURFACE hDest);			// 0x200315c0
		virtual void	Update();						// 0x200315f0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20031d30
		virtual void	Start();						// 0x20031720
		virtual bool	IsMouseOverItem();				// 0x200316b0

		void			SetFolder(char *pFolder);		// 0x200314d0
		void			FillList();						// 0x20031740
		bool			ReadFolder(char *pFolder);		// 0x20031840
		void			DeleteMaps();					// 0x20031ab0
		MapEntry*		GetMap(int nMap);				// 0x20031b10
		bool			StartMap();						// 0x20031b40
		int				OpenSelected();					// 0x20031be0: MAPRESULT_

		MenuControl		m_Items[NUM_USERMAPSMENU_ITEMS];	// +0x64
		MenuListBox		m_List;					// +0x158
		LinkedList<MapEntry>	m_Maps;			// +0x4f0
		char			m_FirstFolder[MAX_MAP_PATH];	// +0x4f8
		char			m_Folder[MAX_MAP_PATH];	// +0x5f8
		int				m_nButton;				// +0x6f8
};

#endif  // __USERMAPSMENU_H__
