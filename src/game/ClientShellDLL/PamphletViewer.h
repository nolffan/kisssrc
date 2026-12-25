// PamphletViewer.h -- the book that shows the pamphlets.
//
// cshell.dll 0x200dcf30 to 0x200df360. The names are ours.

#ifndef __PAMPHLETVIEWER_H__
#define __PAMPHLETVIEWER_H__

#include "PamphletParts.h"
#include "../Shared/Timer.h"

#define NUM_PAMPHLET_PAGES		5
#define MAX_PAGE_PAMPHLETS		50

// The buttons of the viewer. The first ones select a page.
enum PamphletButton
{
	PAMPHLET_ARTIFACTS,
	PAMPHLET_WEAPONS,
	PAMPHLET_FIENDS,
	PAMPHLET_ARMOR,
	PAMPHLET_CHARACTERS,
	PAMPHLET_LEFT,
	PAMPHLET_RIGHT,
	PAMPHLET_EXIT,
	NUM_PAMPHLET_BUTTONS
};

// The text file of one pamphlet. The size is 0x1b8.
class PamphletFile
{
	public:

					PamphletFile();						// 0x200dedf0

		bool		Open(int nPamphlet);				// 0x200dee60
		void		Close();							// 0x200def40
		void		Parse();							// 0x200def60
		bool		GetField(char *pName, char *pOut, int nMax);	// 0x200df010
		void		DrawTitle();						// 0x200df0d0
		void		DrawBody();							// 0x200df1a0
		char*		DrawLines(char *pText, int x, int y, int nWidth, int nHeight);	// 0x200df200: gives the text that has no place

		void		Free()
		{
			if(m_pText)
			{
				delete m_pText;
				m_pText = 0;
			}
		}

		void		Clear()
		{
			m_Category[0] = 0;
			m_Title[0] = 0;
			m_Model[0] = 0;
			m_Skin[0] = 0;
			m_Anim[0] = 0;
			m_Scale[0] = 0;
			m_YRot[0] = 0;
		}

		DStream		*m_pStream;				// +0x00
		unsigned long	m_nSize;			// +0x04
		char		*m_pText;				// +0x08
		char		*m_pEnd;				// +0x0c
		char		m_Category[32];			// +0x10
		char		m_Title[32];			// +0x30
		char		m_Model[128];			// +0x50
		char		m_Skin[128];			// +0xd0
		char		m_Anim[32];				// +0x150
		char		m_Scale[32];			// +0x170
		char		m_YRot[32];				// +0x190
		bool		m_bRotate;				// +0x1b0: the file has no angle
		DisplayMgr	*m_pDisplay;			// +0x1b4
};

// The pamphlets of one kind. The size is 0xd4.
struct PamphletPage
{
	int				m_nCurrent;				// +0x00
	int				m_nCount;				// +0x04
	int				m_Pamphlets[MAX_PAGE_PAMPHLETS];	// +0x08
	bool			m_bLoaded;				// +0xd0
};

class PamphletViewer
{
	public:

					PamphletViewer();					// 0x200dd020
					~PamphletViewer();					// 0x200dd0b0

		void		Reset();							// 0x200dd110
		bool		Open();								// 0x200dd160
		void		Close();							// 0x200dd420
		void		InitScreen();						// 0x200dd5a0: after a change of the screen mode
		bool		IsOnButton();						// 0x200dd660
		void		Draw();								// 0x200dd6b0
		void		DrawPage();							// 0x200dd840
		void		DrawFrame(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight);	// 0x200ddad0
		bool		OnKey(int nKey);					// 0x200ddbc0
		void		HideCursor();						// 0x200dde80
		void		ShowCursor();						// 0x200ddf10
		void		Press(int nButton);					// 0x200ddf70
		void		PrevPamphlet();						// 0x200de0c0
		void		NextPamphlet();						// 0x200de190
		void		ClearPage();						// 0x200de260
		void		CreateCamera();						// 0x200de2a0
		void		CreateModel(char *pModel, char *pSkin);	// 0x200de370: the model can be a picture
		void		DeleteModel();						// 0x200de590
		void		DrawModel();						// 0x200de5e0
		void		CreateLight();						// 0x200de980
		bool		LoadPage(PamphletPage *pPage);		// 0x200dea70
		void		FreeText();							// 0x200deae0
		bool		Add(int nPamphlet);					// 0x200deb10
		void		Save(HMESSAGEWRITE hWrite);			// 0x200deca0
		void		Load(HMESSAGEREAD hRead);			// 0x200ded40

		bool		m_bOpen;				// +0x00
		int			m_nPage;				// +0x04: PAMPHLET_
		int			m_nSelected;			// +0x08: PAMPHLET_, or -1
		Timer		m_Timer;				// +0x0c: of the button that is down
		int			m_nPressed;				// +0x20: PAMPHLET_, or -1
		PamphletFile	m_File;				// +0x24
		PamphletPage	m_Pages[NUM_PAMPHLET_PAGES];	// +0x1dc
		DBYTE		m_nClose;				// +0x600: the number of frames until the viewer closes
		DisplayMgr	*m_pDisplay;			// +0x604
		MenuCursor	*m_pCursor;				// +0x608
		MenuControl	m_Buttons[NUM_PAMPHLET_BUTTONS];	// +0x60c
		HSURFACE	m_hBackground;			// +0xdac
		DDWORD		m_nScreenWidth;			// +0xdb0
		DDWORD		m_nScreenHeight;		// +0xdb4
		DRect		m_rcScreen;				// +0xdb8
		DRect		m_rcBackground;			// +0xdc8
		DDWORD		m_nCursorX;				// +0xdd8: before HideCursor
		DDWORD		m_nCursorY;				// +0xddc
		bool		m_bCursorHidden;		// +0xde0
		int			m_Unknownde4;
		DRotation	m_rCamera;				// +0xde8: of the game, before the viewer opened
		MouseCamera	*m_pCamera;				// +0xdf8
		HLOCALOBJ	m_hModel;				// +0xdfc
		float		m_fAngle;				// +0xe00: of the model
		int			m_nLights;				// +0xe04
		SceneLight	*m_pLight;				// +0xe08
		HSURFACE	m_hPicture;				// +0xe0c
		DDWORD		m_nPictureWidth;		// +0xe10
		DDWORD		m_nPictureHeight;		// +0xe14
		DRect		m_rcPicture;			// +0xe18
};

extern PamphletViewer	g_PamphletViewer;	// 0x201d7bb8

#endif  // __PAMPHLETVIEWER_H__
