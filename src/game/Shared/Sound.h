// Sound.h -- the sounds that the server starts.
//
// object.lto 0x10052840 to 0x10053340. The names are ours.

#ifndef __SOUND_H__
#define __SOUND_H__

#include <string.h>
#include "GameEngine.h"

// The radius of a 3D sound: the inner radius and the outer radius.
enum SoundRadius
{
	SOUNDRADIUS_SMALL,		// 128, 256
	SOUNDRADIUS_MEDIUM,		// 128, 1024
	SOUNDRADIUS_LARGE		// 512, 2048
};

// The size is 0x134. All Play functions give the handle of the sound.
class SoundInfo : public PlaySoundInfo
{
	public:

					SoundInfo();
		void		SetRadii(float fInner, float fOuter);

		HSOUNDDE	PlayVolume(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DBYTE nVolume, DDWORD dwFlags);
		HSOUNDDE	Play3D(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DDWORD dwFlags);
		HSOUNDDE	PlayAmbient(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DDWORD dwFlags);
		HSOUNDDE	Play(char *pName, DVector *pPos);
		HSOUNDDE	PlayLocalVolume(char *pName, DBYTE nPriority, DBYTE nVolume, DDWORD dwFlags);
		HSOUNDDE	PlayLocal(char *pName, DBYTE nPriority, DDWORD dwFlags);
#ifndef CLIENTSHELL
		HSOUNDDE	PlayClientLocal(HOBJECT hObject, char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DDWORD dwFlags);
#endif
		HSOUNDDE	PlayAttachedVolume(char *pName, HOBJECT hObject, DBYTE nPriority, int nRadius, DBYTE nVolume, DDWORD dwFlags);	// 0x20082090: only in cshell.dll
		HSOUNDDE	PlayAttached(char *pName, HOBJECT hObject, int nPriority, int nRadius, DDWORD dwFlags);
#ifdef CLIENTSHELL
		// Nothing calls these three.
		HSOUNDDE	PlayAmbientVolume(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DBYTE nVolume, DDWORD dwFlags);	// 0x20081d60
		HSOUNDDE	PlayAttachedAmbientVolume(char *pName, HOBJECT hObject, DBYTE nPriority, int nRadius, DBYTE nVolume, DDWORD dwFlags);	// 0x20082220
		HSOUNDDE	PlayAttachedAmbient(char *pName, HOBJECT hObject, DBYTE nPriority, int nRadius);	// 0x200822f0
#endif

		void		PrepareName();
		void		Save(HMESSAGEWRITE hWrite);
		void		Load(HMESSAGEREAD hRead);

		void		SetName(char *pName)
		{
			if(pName && pName[0])
			{
				strncpy(m_pName, pName, _MAX_PATH);
				m_pName[_MAX_PATH] = 0;
			}
			else
				m_pName[0] = 0;
		}

		void		SetRadius(int nRadius)
		{
			if(nRadius == SOUNDRADIUS_LARGE)
			{
				m_fInnerRadius = 512.0f;
				m_fOuterRadius = 2048.0f;
			}
			else if(nRadius == SOUNDRADIUS_MEDIUM)
			{
				m_fInnerRadius = 128.0f;
				m_fOuterRadius = 1024.0f;
			}
			else
			{
				m_fInnerRadius = 128.0f;
				m_fOuterRadius = 256.0f;
			}
		}

		HSOUNDDE	Start()
		{
			PrepareName();
			g_pGameDE->PlaySound(this);
			return m_hSound;
		}

		char		*m_pName;			// +0x130
};

// A sound that has an owner. The size is 0x140 in object.lto. In cshell.dll it
// has no virtual functions: the members are 4 bytes nearer, and the size is 0x13c.
class SoundPlayer
{
	public:

						SoundPlayer();
						~SoundPlayer();

		void			PlayAttachedTimed(char *pName, HOBJECT hObject, int nPriority, int nRadius);
		void			Stop();
		void			PlayLoop(char *pName, HOBJECT hObject, int nPriority, int nRadius);
		void			Play3D(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DDWORD dwFlags);
#ifdef CLIENTSHELL
		DBYTE			IsDone();
#else
		bool			IsDone();
#endif
		void			PlayAmbient(char *pName, DVector *pPos, float fInner, float fOuter, bool bLoop);
		void			Play3D(char *pName, DVector *pPos, float fInner, float fOuter, bool bLoop);

#ifndef CLIENTSHELL
		virtual void	Save(HMESSAGEWRITE hWrite);
		virtual void	Load(HMESSAGEREAD hRead);
#endif

		HSOUNDDE		m_hSound;			// +0x04
		bool			m_bLoop;			// +0x08
		SoundInfo		m_Info;				// +0x0c
};

#endif  // __SOUND_H__
