// ShellParts.h -- the parts of the client shell that have no header of their own yet.
//
// Each class here has only the members that the files of the shell use. The
// names are ours. When the full class is written, its header replaces the
// class here.

#ifndef __SHELLPARTS_H__
#define __SHELLPARTS_H__

#include "ClientGlobals.h"
#include "Rotation.h"

#ifndef __CLIENTOBJECT_H__
// A handle that functions take by value. The size is 4.
class ObjectRef
{
	public:

					ObjectRef()							{m_hObject = 0;}
					ObjectRef(HLOCALOBJ hObject)		{m_hObject = hObject;}
					ObjectRef(const ObjectRef &other)	{m_hObject = other.m_hObject;}

		HLOCALOBJ	m_hObject;
};

// A handle that is a member of a class. ClientObject.cpp has the functions.
class ObjectHandle
{
	public:

					ObjectHandle()						{m_hObject = 0;}

		// These are for a model.
		void		HideNode(char *pName, bool bHide);		// 0x200b95d0
		char*		FindNode(char *pName);					// 0x200b96c0: the name in the model, or NULL
		void		SetScale(float fScale);					// 0x200b9820

		HLOCALOBJ	m_hObject;
};

// Something that must know when the client deletes an object.
class ObjectHook
{
	public:

		virtual void	OnDelete(ObjectRef object) = 0;
};

extern ObjectHook	*g_pObjectHook;		// 0x201c5d64
extern HLOCALOBJ	g_hMadeObject;		// 0x201d91e0: what MakeObject made last

// The same as CreateObject. It has its own variable.
inline HLOCALOBJ MakeObject(ObjectCreateStruct *pStruct)
{
	g_TickCounters.Start(g_nCreateTicks);
	g_hMadeObject = g_pClientDE->CreateObject(pStruct);
	g_TickCounters.Stop(g_nCreateTicks);
	return g_hMadeObject;
}
#endif

#ifndef __WEAPONMGR_H__
// The size is 0x24.
class CameraZoom
{
	public:

		bool		IsOn();										// 0x2009f030
		void		Toggle(float fDegrees, float fTime);		// 0x2009f320
		void		Update(float fTime, float *pFovX, float *pFovY);	// 0x2009f350

		DBYTE		m_Unknown00[0x24];
};

// A weapon in the hands of the player.
class ClientWeapon
{
	public:

		virtual			~ClientWeapon();								// slot 0: 0x20094f70
		virtual bool	Create();										// slot 1: 0x20095360
		virtual void	Remove();										// slot 2: 0x200955d0
		virtual void	HideMuzzle();									// slot 3: 0x200956b0
		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x20094fe0
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x200950e0
		virtual bool	Attack();										// slot 6: 0x200951d0
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x20095310
		virtual void	HideLight();									// slot 8: 0x20094f80
		virtual void	Unknown9();										// slot 9: 0x200964c0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x20095b80
		virtual void	UpdateAlways(float fTime);						// slot 11: 0x20095d00
		virtual void	SetPos(DVector *pPos, Rotation *pRot);			// slot 12: 0x20095d10
		virtual void	Show(bool bShow);								// slot 13: 0x200966f0
		virtual void	StopAttack(bool b);								// slot 14: 0x200968f0
		virtual bool	CanAttack();									// slot 15: 0x20096a00
		virtual int		OnOtherKey(int i, char **ppArgs, int nArgs);	// slot 16: 0x20096b80
		virtual void	OnAnimStart();									// slot 17: 0x200966d0
		virtual void	OnAnimEnd();									// slot 18: 0x200966e0
		virtual void	SendAttack(int nIndex, DVector vPos, Rotation rRot, DBYTE nFlags);	// slot 19: 0x20096fd0
		virtual void	WriteAttack(HMESSAGEWRITE hWrite);				// slot 20: 0x20097110
		virtual void	Unknown21(int p1);								// slot 21: 0x20097120

		void			OnModelKey(HLOCALOBJ hObject, ArgList *pArgs);	// 0x20096a70

		HLOCALOBJ		m_hModel;			// +0x04
		CClientShell	*m_pShell;			// +0x08
		struct WeaponType	*m_pType;		// +0x0c
};

// The size is 0x80.
class WeaponMgr
{
	public:

						WeaponMgr();						// 0x2009d890
						~WeaponMgr();						// 0x2009d8c0

		void			Init(CClientShell *pShell);			// 0x2009d900
		void			Term();								// 0x2009e9b0
		void			Select(int nWeapon, bool bSend);	// 0x2009e9e0
		void			ForceReady(int nWeapon);			// 0x2009ea30
		void			Show(bool bShow);					// 0x2009ea80
		void			Update(float fTime);				// 0x2009eae0
		int				GetCharacter();						// 0x2009ed30
		void			OnNewWeapon(int nWeapon);			// 0x2009ee00
		void			SelectPrev();						// 0x2009ee60
		void			SelectNext();						// 0x2009eee0
		void			Save(HMESSAGEWRITE hWrite);			// 0x2009eff0
		void			Load(HMESSAGEREAD hRead);			// 0x2009f000

		ClientWeapon	*m_pCurrent;		// +0x00
		DBYTE			m_Unknown04[0x34];
		CClientShell	*m_pShell;			// +0x38
		CameraZoom		m_Zoom;				// +0x3c
		DVector			m_vRecoil;			// +0x60: in degrees: pitch, yaw, roll
		DVector			m_vAimPoint;		// +0x6c: what the crosshair is on
		DBYTE			m_Unknown78[8];
};
#endif

#ifndef __HUDMGR_H__
enum HudItemID
{
	HUD_HEALTH,
	HUD_AMMO,
	HUD_INVENTORY,
	HUD_3,
	HUD_4,
	HUD_CLUE,
	HUD_CHAOS,
	HUD_9			= 9,
	HUD_TIMERS,
	HUD_INFO,
	NUM_HUDITEMS
};

// One part of the screen.
class HudItem
{
	public:

		virtual			~HudItem();										// slot 0: 0x2009ff80
		virtual void	Update(float fTime) = 0;						// slot 1
		virtual void	Draw(float fTime);								// slot 2: 0x200a0530
		virtual void	GetSize(int *pWidth, int *pHeight);				// slot 3: 0x200a01f0
		virtual void	Command(char *pCommand, void *pData);			// slot 4: 0x200a0220

		bool			IsVisible()		{return (m_bOn || m_nSlide) && m_bEnabled;}

		DBYTE			m_Unknown04[0x40];
		bool			m_bEnabled;				// +0x44
		bool			m_bOn;					// +0x45
		DBYTE			m_Unknown46[0x0a];
		int				m_nSlide;				// +0x50: 1 or -1 when the item slides
};

// The data of the command "timer".
struct HudTimerData
{
	float			m_fDuration;		// +0x00
	float			m_fElapsed;			// +0x04
	int				m_nTimer;			// +0x08
};

class HudChaos : public HudItem
{
	public:

		void			Reset();										// 0x200a36d0
};

// The size is 0x11c.
class HudMgr
{
	public:

						HudMgr();								// 0x2009f5b0
						~HudMgr();								// 0x2009f640

		void			Init(CClientShell *pShell);				// 0x2009f6b0
		void			Update(float fTime);					// 0x2009f920
		void			Draw(float fTime);						// 0x2009f9b0
		void			Command(int nItem, char *pCommand);		// 0x2009fae0
		void			Command(int nItem, char *pCommand, void *pData);	// 0x2009fb00
		bool			IsOn();									// 0x2009fb30
		void			SetOn(bool bOn);						// 0x2009fb40
		void			ShowMore();								// 0x2009fb50
		void			ShowLess();								// 0x2009fbc0
		void			Unknown9fd70(int p1);					// 0x2009fd70
		bool			IsVisible();							// 0x2009fda0
		void			Save(HMESSAGEWRITE hWrite);				// 0x2009fea0
		void			Load(HMESSAGEREAD hRead);				// 0x2009fed0

		bool			IsItemVisible(int nItem)
		{
			return m_pItems[nItem] && m_pItems[nItem]->IsVisible();
		}

		CClientShell	*m_pShell;				// +0x000
		HudItem			*m_pItems[NUM_HUDITEMS];	// +0x004
		DBYTE			m_Unknown034[0xdc];
		float			m_Unknown110;			// from MID_PLAYER_INFOCHANGE
		float			m_Unknown114;
		float			m_Unknown118;
};
#endif

#ifndef __MENUMGR_H__
enum MenuState
{
	MENUSTATE_NONE,
	MENUSTATE_READY,
	MENUSTATE_OPEN,
	MENUSTATE_CLOSED
};

// The size is 0x105c.
class MenuMgr
{
	public:

						MenuMgr();						// 0x2002a3e0
						~MenuMgr();						// 0x2002a4e0

		bool			Init(ClientDE *pClientDE, CClientShell *pShell);	// 0x2002a5f0
		bool			Open(int nType, int nMode);		// 0x2002a6f0
		bool			Close(bool bForce);				// 0x2002ad20
		bool			OnKey(int nKey);				// 0x2002b1b0
		void			Update();						// 0x2002b470
		void			ShowMessage(char *pText);		// 0x2002b630
		void			SendMessage5();					// 0x2002bb80
		void			OnMessage(int nMessage);		// 0x2002bba0
		void			OnNewMode();					// 0x2002bea0
		void			OpenDisplayMenu(int bAsk);		// 0x2002bf40
		void			OpenLoadMenu();					// 0x2002bf70
		void			OpenSaveMenu();					// 0x2002bf90
		void			OpenGameMenu();					// 0x2002bfb0
		void			OpenViewMenu();					// 0x2002bfd0

		DBYTE			m_Unknown0000[0xfd0];
		int				m_nState;				// +0xfd0: MENUSTATE_
		DBYTE			m_Unknown0fd4[0x88];
};
#endif

#ifndef __SFXMGR_H__
void	CreateSfx(ObjectRef object, HMESSAGEREAD hMessage);			// 0x20080020
void	OnSfxMessage(HMESSAGEREAD hMessage);						// 0x20080080
void	TermEffects();												// 0x200800f0
void	UpdateEffects();											// 0x20080120
void	OnSfxObjectRemove(ObjectRef object, bool bKeepItems);		// 0x20080180
void	ClearEffects();												// 0x20080260
#endif

// The cinematic scenes. (Another file has them.)
void	ReadScene(HMESSAGEREAD hRead);		// 0x200a7a60
void	StopScene();						// 0x200a7c60
bool	IsSceneOn();						// 0x200a7cb0: not sure
void	SkipScene();						// 0x200a7cc0: not sure

// To delete an object that the hook must know about.
inline void DeleteHooked(HLOCALOBJ &hObject)
{
	if(g_pObjectHook)
		g_pObjectHook->OnDelete(ObjectRef(hObject));
	g_pClientDE->DeleteObject(hObject);
	hObject = 0;
}

#endif  // __SHELLPARTS_H__
