// ClientShell.h -- the client shell.
//
// cshell.dll 0x200c5b40 to 0x200ce100. CClientShell is in a string of the
// retail binary. The names of the virtual functions are those of the SDK. The
// other names are ours.

#ifndef __CLIENTSHELL_H__
#define __CLIENTSHELL_H__

#include "ClientGlobals.h"
#include "cpp_clientshell_de.h"
#include "Rotation.h"
#include <string.h>

void	InitEffects();			// 0x2007ffb0

class CameraSway;			// 0x200b73d0, the size is 0x10c: the colors of the view
class ClientInventory;		// 0x200b8150, the size is 0x14: an Inventory
class DisplayMgr;			// 0x200e2720, the size is 0x588
class HudMgr;				// 0x2009f5b0, the size is 0x11c
class MenuMgr;				// 0x2002a3e0, the size is 0x105c
class MoveMgr;				// 0x200ba650, the size is 0x1ec
class ContainerEffects;		// 0x200b99b0, the size is 0x1c8
class ScreenMgr;			// 0x200ad190, the size is 8
class WeaponMgr;			// 0x2009d890, the size is 0x80

// What the client shell does.
enum ClientState
{
	CLIENTSTATE_NONE		= 0,
	CLIENTSTATE_PLAY		= 1,
	CLIENTSTATE_MENU		= 2,
	CLIENTSTATE_MOVIES		= 3,		// the movies at the start of the game
	CLIENTSTATE_LOADING		= 4,
	CLIENTSTATE_LOADSCREEN	= 5,
	CLIENTSTATE_PAUSED		= 6,
	CLIENTSTATE_SCORES		= 7,		// the end of a level
	CLIENTSTATE_SHUTDOWN	= 8,
	CLIENTSTATE_PAMPHLET	= 14,
	CLIENTSTATE_ENDMOVIE	= 15
};

enum PlayerState
{
	PLAYERSTATE_ALIVE		= 1,
	PLAYERSTATE_DEAD		= 3
};

typedef void (*ClientTouchFn)(HOBJECT hMain, CollisionInfo *pInfo, float fForce);

typedef void (*MessageDoneFn)(void *pWindow);

// The line for a message to the other players. The class is not written yet:
// the base class is the menu control of 0x200221d0. The size is 0x12f4.
class MessageWindow
{
	public:

						MessageWindow();				// 0x200d7420
		virtual			~MessageWindow();				// slot 0: 0x200d75a0
		virtual bool	InitCursor(ClientDE *pClientDE, DisplayMgr *pDisplay, void *pCursor);	// slot 1
		virtual bool	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay);		// slot 2
		virtual void	Draw(HSURFACE hDest);			// slot 3
		virtual void	DrawPicture(HSURFACE hDest);
		virtual void	DrawClicked(HSURFACE hDest);
		virtual void	DrawNormal(HSURFACE hDest);
		virtual void	Load(char *pNormal, char *pHighlight, char *pCurrent);
		virtual void	Term();
		virtual void	OnMouseMove(DDWORD x, DDWORD y);
		virtual bool	IsInside(DDWORD x, DDWORD y);
		virtual bool	OnKey(int nKey, bool bFirst);	// slot 11
		virtual void	Reset();						// slot 12: 0x200d7550
		virtual void	OnClick(bool bSound);
		virtual void	SetHighlight(bool bHighlight, bool bSound);
		virtual void	SetCurrent(bool bCurrent);
		virtual void	LoadBox(char *pLabel, char *pText, DDWORD nWidth, int nType, bool b5);	// slot 16: 0x200d7620

		bool			IsOpen();						// 0x200d85f0
		void			SetOpen(bool bOpen);			// 0x200d8600

		void			SetToolTip(char *pText)
		{
			if(pText && strlen(pText))
				strncpy(m_ToolTip, pText, sizeof(m_ToolTip));
		}

		char			m_Unknown0004[0x24];
		DDWORD			m_nX;					// +0x0028
		DDWORD			m_nY;					// +0x002c
		char			m_Unknown0030[0x10];
		char			m_ToolTip[0x80];		// +0x0040
		char			m_Unknown00c0[0xb8];
		char			m_Text[0x80];			// +0x0178
		char			m_Unknown01f8[0x10f0];
		MessageDoneFn	m_pfnDone;				// +0x12e8
		char			m_Unknown12ec[4];
		float			m_fCloseTime;			// +0x12f0
};

// The size is 0x17d0.
class CClientShell : public CClientShellDE
{
	public:

						CClientShell();									// 0x200c5f70
		virtual			~CClientShell();								// 0x200c6d60

		virtual void	OnCommandOn(int command);						// 0x200c9d80
		virtual void	OnCommandOff(int command);						// 0x200cab60
		virtual void	OnKeyDown(int key, int rep);					// 0x200ccab0
		virtual void	OnKeyUp(int key);								// 0x200ccc60
		virtual void	OnMessage(DBYTE messageID, HMESSAGEREAD hMessage);	// 0x200cad30
		virtual void	OnModelKey(HLOCALOBJ hObj, ArgList *pArgs);		// 0x200cd690
		virtual void	PreLoadWorld(char *pWorldName);					// 0x200cd360
		virtual void	OnEnterWorld();									// 0x200c7d20
		virtual void	OnExitWorld();									// 0x200c7e90
		virtual void	SpecialEffectNotify(HLOCALOBJ hObj, HMESSAGEREAD hMessage);	// 0x200cc3c0
		virtual void	OnObjectRemove(HLOCALOBJ hObj);					// 0x200cd420
		virtual void	PreUpdate();									// 0x200c8890
		virtual void	Update();										// 0x200c8bc0
		virtual void	PostUpdate();									// 0x200c9d00
		virtual DRESULT	OnObjectMove(HLOCALOBJ hObj, DBOOL bTeleport, DVector *pNewPos);		// 0x200cc410
		virtual DRESULT	OnObjectRotate(HLOCALOBJ hObj, DBOOL bTeleport, DRotation *pNewRot);	// 0x200cc430
		virtual DRESULT	OnEngineInitialized(struct RMode_t *pMode, DGUID *pAppGuid);			// 0x200c74c0
		virtual void	OnEngineTerm();									// 0x200c7c70
		virtual void	OnEvent(DDWORD dwEventID, DDWORD dwParam);		// 0x200c7f40
		virtual DRESULT	OnTouchNotify(HOBJECT hMain, CollisionInfo *pInfo, float forceMag);		// 0x200cc450
		virtual void	SRand();										// 0x200cdfb0
		virtual void	DemoSerialize(DStream *pStream, DBOOL bLoad);	// 0x200cdf80

		// The functions that other files use.
		void			ShowMenu(bool bMenu, int nMenu, bool bSound);	// 0x200c6f30: false for the game (nMenu and bSound are not sure)
		void			BindKeys();							// 0x200c6ff0
		void			InitConsoleVars();					// 0x200c7010
		void			UpdateFOV();						// 0x200c7140
		void			SetFOV(float fDegrees);				// 0x200c71a0
		bool			Connect(char *pAddress);			// 0x200c71d0
		void			ReadLevelVars();					// 0x200c8290
		void			SendPlayerUpdate();					// 0x200c8650
		void			UpdateMenu();						// 0x200c8810
		void			UpdatePlayerVisibility();			// 0x200c8830
		void			PlayEndMovie();						// 0x200c88b0
		void			PlayNextMovie();					// 0x200c8910
		void			UpdateMovie();						// 0x200c8b70
		bool			IsNetClient();						// 0x200cab80: false for a game on this computer
		bool			IsInWorld();						// 0x200cabc0
		void			SendReady();						// 0x200cac00
		void			ReadPlayerState(HMESSAGEREAD hRead);	// 0x200cac40
		void			RunConfig();						// 0x200cc000
		void			LoadProfile();						// 0x200cc0a0
		void			SaveProfile();						// 0x200cc220
		void			SetTouchFn(ClientTouchFn pFn);		// 0x200cc480
		bool			IsPointVisible(DVector *pPos);		// 0x200cc490
		void			StartFlashCurve(DVector *pPos);		// 0x200cc860
		void			AddFlash(DVector *pPos, float fRadius, DVector vColor, float fTime);	// 0x200cc880
		void			UpdateContainers();					// 0x200cc990
		void			ReadEffect(HMESSAGEREAD hRead);		// 0x200cc400
		bool			IsSpectator();						// 0x200ccc70
		bool			IsNoClip();							// 0x200ccc80
		bool			GetWorldName(char *pWorld, char *pBuffer, int nLen);	// 0x200ccc90
		int				GetWorldRealm(char *pWorld);		// 0x200ccde0
		void			Save(HMESSAGEWRITE hWrite);			// 0x200ccf20
		void			Load(HMESSAGEREAD hRead);			// 0x200ccfb0

		// pWorld is "" for a demo, and NULL for a saved game. pRecord is the
		// file for a new demo, and pDemo is the demo to play: or NULL.
		bool			StartGame(char *pWorld, char *pSave, int nMode, char *pRecord, char *pDemo, int p6);	// 0x200cd030
		void			SendFlags();						// 0x200cd3c0
		void			HidePlayer(bool bHide);				// 0x200cd4d0
		void			GetPlayerObject(HLOCALOBJ *phObj);	// 0x200cd5e0: no change without a player
		void			Pause();							// 0x200cd700
		void			Resume();							// 0x200cd750
		void			PauseServer(bool bPause, bool p2);	// 0x200cd7b0
		void			UpdateCamera();						// 0x200cd810
		void			GetCameraRotation(DRotation *pRot);	// 0x200cd8d0
		void			GetCameraPos(DVector *pPos);		// 0x200cd8f0
		void			GetPlayerPos(DVector *pPos);		// 0x200cddf0
		void			OnFire()				{}			// 0x200cd3b0: the player attacks or uses something
		void			OnDeathCameraEnd();					// 0x200cd600
		void			ReadInfoChange(HMESSAGEREAD hRead);	// 0x200cd610
		void			GetMoveState(float *pSpeed, bool *pRuns);	// 0x200cd7f0
		void			ClearScreen();						// 0x200cd910
		void			Draw();								// 0x200cd990
		void			ReadDisconnect(HMESSAGEREAD hRead);	// 0x200cdc00
		void			StartLoading(int bScreen);			// 0x200cdc80
		void			StopLoading(int nState);			// 0x200cdcf0
		void			ShowIntermission();					// 0x200cdd50
		void			ShowPauseText();					// 0x200cdd80
		bool			AreScoresOn();						// 0x200cddb0
		DDWORD			GetControlFlags();					// 0x200cddd0: CONTROL_
		void			SetPlayerSpeed(float fSpeed);			// 0x200cdde0
		bool			IsInWater();						// 0x200cde20: the camera is in a container with effects
		void			CreateMarker(DVector *pPos);		// 0x200cde30
		void			StartSavePicture();					// 0x200cdfc0
		void			UpdateSavePicture();				// 0x200ce010
		void			ToggleNoClip();						// 0x200c3850
		void			ToggleSpectator();					// 0x200c3920
		void			Unknowncab70();						// 0x200cab70
		DisplayMgr*		GetDisplay()			{return m_pDisplay;}
		MoveMgr*		GetMoveMgr();						// 0x200cde10

		MoveMgr			*m_pMoveMgr;			// +0x5c
		float			m_fPlayerSpeed;			// +0x60
		DVector			m_vCameraPos;			// +0x64
		Rotation		m_rCamera;				// +0x70
		HLOCALOBJ		m_hCamera;				// +0x80
		ClientTouchFn	m_pTouchFn;				// +0x84
		CameraSway		*m_pCameraSway;			// +0x88
		MessageWindow	m_Messages;				// +0x8c
		MenuMgr			*m_pMenuMgr;			// +0x1380
		int				m_Unknown1384;
		DisplayMgr		*m_pDisplay;			// +0x1388
		ScreenMgr		*m_pScreenMgr;			// +0x138c
		D_WORD			m_wUpdateFlags;			// +0x1390: what SendPlayerUpdate must send
		int				m_nPlayerState;			// +0x1394: PLAYERSTATE_
		int				m_nState;				// +0x1398: CLIENTSTATE_
		bool			m_bInWorld;				// +0x139c
		bool			m_bSentReady;			// +0x139d
		bool			m_bReadVars;			// +0x139e: the next Update calls ReadLevelVars
		bool			m_Unknown139f;
		bool			m_Unknown13a0;
		bool			m_Unknown13a1;
		bool			m_Unknown13a2;
		bool			m_Unknown13a3;
		bool			m_Unknown13a4;
		bool			m_bHidePlayer;			// +0x13a5
		bool			m_bNewDisplay;			// +0x13a6: each buffer needs a clear
		float			m_fLastSend;			// +0x13a8: the time of the last update for the server
		int				m_Unknown13ac;
		float			m_Unknown13b0;
		int				m_Unknown13b4;
		DDWORD			m_Unknown13b8[4];
		ContainerEffects *m_pContainers;		// +0x13c8
		float			m_fFrameTime;			// +0x13cc: not more than 0.2
		bool			m_Unknown13d0;
		bool			m_Unknown13d1;
		char			m_ConfigName[0x100];	// +0x13d2
		DBYTE			m_Unknown14d2[0xe];
		bool			m_bPanSky;				// +0x14e0
		float			m_fPanSkyOffsetX;		// +0x14e4
		float			m_fPanSkyOffsetZ;		// +0x14e8
		float			m_fPanSkyScaleX;		// +0x14ec
		float			m_fPanSkyScaleZ;		// +0x14f0
		DVector			m_vWind;				// +0x14f4
		char			m_WorldName[0x104];		// +0x1500
		DBYTE			m_Unknown1604[0x1a4];
		bool			m_bReadyToDraw;			// +0x17a8
		int				m_nLoadMode;			// +0x17ac: the same value as m_nGameMode
		int				m_nGameMode;			// +0x17b0: the argument nMode of StartGame
		bool			m_bSavePicture;			// +0x17b4: make the picture of the automatic save
		HudMgr			*m_pHudMgr;				// +0x17b8
		ClientInventory	*m_pInventory;			// +0x17bc
		WeaponMgr		*m_pWeaponMgr;			// +0x17c0
		DDWORD			m_dwFragLimit;			// +0x17c4: not sure, from MID_HUD_SCORE
		float			m_fLevelTime;			// +0x17c8
		float			m_Unknown17cc;			// 1800 at the start of a level: it counts down to 0
};

#endif  // __CLIENTSHELL_H__
