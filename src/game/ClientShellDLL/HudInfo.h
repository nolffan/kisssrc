// HudInfo.h -- the messages of the crystal ball: a text, a voice and a model of the ball.
//
// cshell.dll 0x200a49b0 to 0x200a7170. The names are ours.

#ifndef __HUDINFO_H__
#define __HUDINFO_H__

#include "EffectDecls.h"
#include "HudMgr.h"

#define MAX_INFO_TEXT		0x200
#define MAX_INFO_MESSAGES	1

class PlayerView;

// The size is 0x81.
struct HudMessage
{
					HudMessage()	{m_Name[0] = 0; m_bNew = true; m_bSound = true;}

	char			m_Name[0x7f];		// +0x00: a file in mapdata
	bool			m_bNew;				// +0x7f
	bool			m_bSound;			// +0x80: the voice did not start
};

// The size is 0x488.
class HudInfo : public HudItem
{
	public:

						HudInfo(int nID, HudMgr *pMgr);					// 0x200a49b0
		virtual			~HudInfo();										// slot 0: 0x200a4b00

		virtual void	Update(float fTime);							// slot 1: 0x200a5810
		virtual void	Draw(float fTime);								// slot 2: 0x200a59a0
		virtual void	GetSize(int *pWidth, int *pHeight);				// slot 3: 0x200a57e0
		virtual void	Command(char *pCommand, void *pData);			// slot 4: 0x200a4b50
		virtual void	Save(HMESSAGEWRITE hWrite);						// slot 7: 0x200a6f40
		virtual void	Load(HMESSAGEREAD hRead);						// slot 8: 0x200a7030

		bool			CreateObjects();								// 0x200a4d60
		void			DeleteObjects();								// 0x200a5320
		bool			CreatePlayer();									// 0x200a5410: does nothing
		void			DeletePlayer();									// 0x200a5420
		int				AddMessage(char *pName);						// 0x200a5490
		void			OpenMessage(int nMessage);						// 0x200a5510
		void			DrawLines(char *pText);							// 0x200a6d70

		int				m_nMessage;			// +0x0a0: -1 for none
		int				m_nMessages;		// +0x0a4
		int				m_nTextStart;		// +0x0a8
		HudMessage		m_Messages[MAX_INFO_MESSAGES];	// +0x0ac
		char			m_Text[MAX_INFO_TEXT];	// +0x12d
		bool			m_bEnd;				// +0x32d: the last line is on the screen
		int				m_nLine;			// +0x330: the first line on the screen
		bool			m_bPlayer;			// +0x334: show the player, and not the ball
		Timer			m_ShowTimer;		// +0x338
		HSOUNDDE		m_hSound;			// +0x34c
		float			m_fPrevTime;		// +0x350: the arrow is bright until this is 0
		float			m_fNextTime;		// +0x354
		bool			m_bSpeaks;			// +0x358
		ObjectRef		m_hBase;			// +0x35c
		ObjectRef		m_hBall;			// +0x360
		ObjectRef		m_hContainer;		// +0x364
		StripPoly		m_Background;		// +0x368
		PlayerView		*m_pPlayer;			// +0x45c: always NULL, because CreatePlayer does nothing
		float			m_fLightAngles[3];	// +0x460
		Timer			m_FlickerTimer;		// +0x46c: of the light
		bool			m_Unknown480;		// a fixed camera; always false
		float			m_fCameraAngle;		// +0x484
};

#endif  // __HUDINFO_H__
