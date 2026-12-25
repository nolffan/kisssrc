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

void	InitEffects();			// 0x2007ffb0

class CameraSway;			// 0x200b73d0, the size is 0x10c
class ClientInventory;		// 0x200b8150, the size is 0x14: an Inventory
class DisplayMgr;			// 0x200e2720, the size is 0x588
class HudMgr;				// 0x2009f5b0, the size is 0x11c
class MenuMgr;				// 0x2002a3e0, the size is 0x105c
class MoveMgr;				// 0x200ba650, the size is 0x1ec
class PlayerModel;			// 0x200b99b0, the size is 0x1c8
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
	CLIENTSTATE_ENDMOVIE	= 15
};

// A member of the client shell. The class is not written yet: the base class
// is the menu of 0x200221d0. The size is 0x12f4.
class MessageWindow
{
	public:

						MessageWindow();				// 0x200d7420
		virtual			~MessageWindow();				// 0x200d75a0

		char			m_Unknown04[0x12f0];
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
		bool			IsNetClient();						// 0x200cab80: false for a game on this computer
		bool			IsInWorld();						// 0x200cabc0
		void			UpdateFOV();						// 0x200c7140
		void			SetFOV(float fDegrees);				// 0x200c71a0

		// pWorld is "" for a demo, and NULL for a saved game. pRecord is the
		// file for a new demo, and pDemo is the demo to play: or NULL.
		bool			StartGame(char *pWorld, char *pSave, int nMode, char *pRecord, char *pDemo, int p6);	// 0x200cd030
		void			StartLoading(int bScreen);			// 0x200cdc80
		void			StopLoading(int nState);			// 0x200cdcf0
		void			SaveProfile();						// 0x200cc220: not sure
		void			GetCameraPos(DVector *pPos);		// 0x200cd8f0
		void			SetCameraPos(DVector *pPos);		// 0x200cd8d0
		MoveMgr*		GetMoveMgr()			{return m_pMoveMgr;}	// 0x200cde10
		bool			IsPointClear(DVector vPos);			// 0x200cc690: not sure

		MoveMgr			*m_pMoveMgr;			// +0x5c
		DDWORD			m_Unknown60;
		DVector			m_vCameraPos;			// +0x64
		Rotation		m_rCamera;				// +0x70
		HLOCALOBJ		m_hCamera;				// +0x80
		int				m_Unknown84;
		CameraSway		*m_pCameraSway;			// +0x88
		MessageWindow	m_Messages;				// +0x8c
		MenuMgr			*m_pMenuMgr;			// +0x1380
		int				m_Unknown1384;
		DisplayMgr		*m_pDisplay;			// +0x1388
		ScreenMgr		*m_pScreenMgr;			// +0x138c
		D_WORD			m_Unknown1390;
		int				m_nPlayerState;			// +0x1394: PLAYERSTATE_
		int				m_Unknown1398;
		bool			m_bInWorld;				// +0x139c
		bool			m_Unknown139d;
		bool			m_Unknown139e;
		bool			m_Unknown139f;
		bool			m_Unknown13a0;
		bool			m_Unknown13a1;
		bool			m_Unknown13a2;
		bool			m_Unknown13a3;
		bool			m_Unknown13a4;
		bool			m_Unknown13a5;
		int				m_Unknown13a8;
		int				m_Unknown13ac;
		float			m_Unknown13b0;
		int				m_Unknown13b4;
		DDWORD			m_Unknown13b8[4];
		PlayerModel		*m_pPlayerModel;		// +0x13c8
		DDWORD			m_Unknown13cc;
		bool			m_Unknown13d0;
		bool			m_Unknown13d1;
		DBYTE			m_Unknown13d2[0x100];
		DBYTE			m_Unknown14d2[0x2e];
		char			m_WorldName[0x104];		// +0x1500
		DBYTE			m_Unknown1604[0x1a4];
		bool			m_Unknown17a8;
		int				m_Unknown17ac;
		int				m_nGameMode;			// +0x17b0
		bool			m_Unknown17b4;
		HudMgr			*m_pHudMgr;				// +0x17b8
		ClientInventory	*m_pInventory;			// +0x17bc
		WeaponMgr		*m_pWeaponMgr;			// +0x17c0
		DDWORD			m_Unknown17c4[3];
};

#endif  // __CLIENTSHELL_H__
