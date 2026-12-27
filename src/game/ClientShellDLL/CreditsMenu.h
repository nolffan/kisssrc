// CreditsMenu.h -- the names of the people who made the game, in front of a scene
// with a logo, stars and lightning.
//
// cshell.dll 0x20001030 to 0x20004180. The names are ours.

#ifndef __CREDITSMENU_H__
#define __CREDITSMENU_H__

#include "Menu.h"
#include "BitmapFont.h"
#include "Lightning.h"
#include "SceneLight.h"
#include "StarField.h"
#include "StrCopy.h"

#define NUM_LOGO_NODES			9
#define MAX_CREDITS_OBJECTS		0x218
#define MAX_CREDITS_LIGHTS		1
#define MAX_NEAR_STARS			16
#define NUM_CREDITS_BOLTS		6

void	OrbitObject2(HLOCALOBJ hObject, DVector vCenter, float *pPitch, float fPitchChange, float *pYaw, float fYawChange, float fDist, bool bLimitPitch);	// 0x20002c60
void	TurnVector(DVector *pVector, float fPitch, float fYaw, float fRoll, float fTime, DVector *pOut);	// 0x20002e60: changes also pVector

// Flies around an object. The size is 0x1c.
class CreditsCamera
{
	public:

		CreditsCamera()
		{
			m_hCamera = 0;
			m_hTarget = 0;
			m_fPitchSpeed = 1.57079637f;
			m_fYawSpeed = 1.57079637f;
			VEC_SET(m_vOffset, 0.0f, 0.0f, -128.0f);
		}

		~CreditsCamera()						{Term();}

		void			Term();								// 0x200031e0

		void			Create(HLOCALOBJ hTarget, DDWORD nWidth, DDWORD nHeight, float fPitchSpeed, float fYawSpeed);	// 0x20002ff0
		void			PointAt(HLOCALOBJ hObject);			// 0x20003200
		void			Update(float fTime);				// 0x200032e0

		HLOCALOBJ		m_hCamera;				// +0x00
		HLOCALOBJ		m_hTarget;				// +0x04
		float			m_fYawSpeed;			// +0x08
		float			m_fPitchSpeed;			// +0x0c
		DVector			m_vOffset;				// +0x10: from the target
};

// The model: it flies in random directions. The size is 0x24.
class CreditsLogo
{
	public:

		CreditsLogo()							{m_hObject = 0;}
		~CreditsLogo()							{Term();}	// 0x200011e0

		void Term()
		{
			if(m_hObject)
				g_pClientDE->DeleteObject(m_hObject);
			m_hObject = 0;
		}

		void			Create();							// 0x20003370
		void			Update(float fTime);				// 0x20003590

		HLOCALOBJ		m_hObject;				// +0x00
		DVector			m_vVelocity;			// +0x04
		float			m_fNextTurn;			// +0x10: the time
		DRotation		m_rTurn;				// +0x14
};

// The place of a node of the logo, in this frame. The size is 0x10.
struct LogoNode
{
	DVector			m_vPos;
	bool			m_bValid;					// +0x0c
};

class LogoNodes
{
	public:

		LogoNodes()								{Clear();}
		void			Clear()					{memset(m_Nodes, 0, sizeof(m_Nodes));}

		LogoNode		m_Nodes[NUM_LOGO_NODES];
};

// What the engine draws. The size is 0x864.
class CreditsObjects
{
	public:

		CreditsObjects()						{Clear();}

		void Clear()
		{
			m_nObjects = 0;
			memset(m_hObjects, 0, sizeof(m_hObjects));
		}

		void Add(HLOCALOBJ hObject)
		{
			if(m_nObjects < MAX_CREDITS_OBJECTS)
				m_hObjects[m_nObjects++] = hObject;
		}

		int				m_nObjects;				// +0x00
		HLOCALOBJ		m_hObjects[MAX_CREDITS_OBJECTS];	// +0x04
};

// The size is 0x08.
class CreditsLights
{
	public:

		CreditsLights()
		{
			for(int i=0; i < MAX_CREDITS_LIGHTS; i++)
				m_pLights[i] = 0;
			m_nLights = 0;
		}

		~CreditsLights()						{Term();}

		void			Add(SceneLight *pLight);	// 0x20002bd0

		void			Term();								// 0x20002c10

		int				m_nLights;				// +0x00
		SceneLight		*m_pLights[MAX_CREDITS_LIGHTS];	// +0x04
};

// Lightning between a star and the logo. The size is 0x10.
class CreditsBolt
{
	public:

						CreditsBolt();						// 0x20003750
						~CreditsBolt();						// 0x200037e0

		Lightning		*m_pLightning;			// +0x00
		Star			*m_pStar;				// +0x04
		int				m_nNode;				// +0x08: of the logo. NUM_LOGO_NODES if there is no node
		int				m_nFrame;				// +0x0c: the last frame that used it
};

enum CreditsLineType
{
	CREDITS_TEXT,
	CREDITS_TITLE,								// with a line below the text
	CREDITS_PICTURE
};

// The size is 0x110.
class CreditsLine
{
	public:

		CreditsLine()
		{
			m_hPicture = 0;
			m_hTransparent = 0;
			m_pNext = 0;
			m_Text[0] = 0;
		}

		~CreditsLine()
		{
			if(m_hPicture)
				g_pClientDE->DeleteSurface(m_hPicture);
			if(m_hTransparent)
				g_pClientDE->DeleteColor(m_hTransparent);
			m_hPicture = 0;
		}

		void			Draw(HSURFACE hDest, BitmapFont *pFont, DDWORD nWidth, DDWORD nHeight, float *pY, HSURFACE hUnderline);	// 0x20003d50
		void			DrawLine(HSURFACE hDest, BitmapFont *pFont, DDWORD nWidth, DDWORD nHeight, float *pY, HSURFACE hUnderline);	// 0x20003db0
		void			DrawPicture(HSURFACE hDest, BitmapFont *pFont, DDWORD nWidth, DDWORD nHeight, float *pY);	// 0x20004060

		int				m_nType;				// +0x000: CREDITS_
		char			m_Text[0x7f];			// +0x004: or the file of the picture
		char			m_SecretText[0x7f];		// +0x083: for Ctrl + Alt + Scroll Lock
		HSURFACE		m_hPicture;				// +0x104
		HDECOLOR		m_hTransparent;			// +0x108
		CreditsLine		*m_pNext;				// +0x10c
};

// The size is 0x14.
class CreditsText
{
	public:

		CreditsText()
		{
			m_pFirst = 0;
			m_fSpeed = 12.0f;
			m_nLines = 0;
			m_hUnderline = 0;
		}

		~CreditsText()										// 0x20001130
		{
			Clear();
			if(m_hUnderline)
			{
				g_pClientDE->DeleteSurface(m_hUnderline);
				m_hUnderline = 0;
			}
		}

		void Clear()
		{
			CreditsLine *pLine = m_pFirst;
			while(pLine)
			{
				CreditsLine *pNext = pLine->m_pNext;
				delete pLine;
				pLine = pNext;
			}
			m_nLines = 0;
			m_pFirst = 0;
		}

		void			Start(DisplayMgr *pDisplay, char *pUnderline);	// 0x20003ae0
		void			Draw(HSURFACE hDest, DisplayMgr *pDisplay, BitmapFont *pFont, float fTime);	// 0x20003b50
		void			Add(int nType, char *pText, char *pSecretText);	// 0x20003c20
		void			Add(int nType, char *pText);		// 0x20003d30

		CreditsLine		*m_pFirst;				// +0x00
		float			m_fSpeed;				// +0x04: pixels in one second
		float			m_fTime;				// +0x08
		HSURFACE		m_hUnderline;			// +0x0c
		int				m_nLines;				// +0x10
};

// The size is 0xf60.
class CreditsMenu : public Menu
{
	public:

						CreditsMenu();						// 0x20001030
		virtual			~CreditsMenu();						// 0x20001220

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20001550
		virtual void	Load();								// 0x20001580
		virtual void	Term();								// 0x20001360
		virtual void	Draw(HSURFACE hDest);				// 0x200020c0
		virtual void	Update();							// 0x20002130
		virtual bool	OnKey(int nKey, bool bFirst);		// 0x20002140
		virtual void	Start();							// 0x20002180
		virtual bool	IsMouseOverItem();					// 0x20002190
		virtual void	Apply();							// 0x20002060

		void			CreateStars();						// 0x200021a0
		void			CreateLights();						// 0x20002280
		void			FillObjects();						// 0x20002430
		void			AddStars();							// 0x20002490
		void			AddLights();						// 0x20002690
		void			AddBolts();							// 0x20002760
		void			MoveStars(float fTime);				// 0x200027f0
		void			UpdateLights(float fTime);			// 0x20002830
		void			UpdateScene();						// 0x200028a0
		void			DrawScene();						// 0x20002900
		void			Strike(Star *pStar);				// 0x20002950: lightning between the star and the logo

		int				m_nState;				// +0x064: only Start writes it
		CreditsCamera	m_Camera;				// +0x068
		CreditsLogo		m_Logo;					// +0x084
		LogoNodes		m_Nodes;				// +0x0a8
		CreditsObjects	m_Objects;				// +0x138
		CreditsLights	m_Lights;				// +0x99c
		StarField		*m_pStarField;			// +0x9a4
		SceneLight		*m_pStarLights[MAX_NEAR_STARS];	// +0x9a8
		CreditsBolt		*m_pBolts[NUM_CREDITS_BOLTS];	// +0x9e8
		int				m_Unknowna00;
		CreditsText		m_Text;					// +0xa04
		BitmapFont		m_Font;					// +0xa18
		bool			m_bLoaded;				// +0xf54
		float			m_fOldFogEnable;		// +0xf58
		float			m_fOldFarZ;				// +0xf5c
};

#endif  // __CREDITSMENU_H__
