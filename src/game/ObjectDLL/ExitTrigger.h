// ExitTrigger.h -- CExitTrigger, a volume that sends the player to the next level.
//
// object.lto 0x1002cf60 to 0x1002d7e0. The names of the functions and of the members are ours.

#ifndef __EXITTRIGGER_H__
#define __EXITTRIGGER_H__

#include "TriggerBrush.h"
#include "ContainerCodes.h"
#include "StrCopy.h"

// Where the player goes. The size is 0xfe.
class LevelExit
{
	public:

					LevelExit()
		{
			memset(m_NextWorld, 0, sizeof(m_NextWorld));
			memset(m_StartPoint, 0, sizeof(m_StartPoint));
		}

		// 0x100fb5f0. The same as CopyPath.
		void		SetNextWorld(char *pWorld)
		{
			if(!pWorld)
			{
				m_NextWorld[0] = 0;
				return;
			}

			unsigned int i, j;
			for(i=0, j=0; i < PATHNAME_LEN-1 && pWorld[i]; i++, j++)
			{
				if(pWorld[i] == '\\')
				{
					m_NextWorld[j] = '/';
					if(pWorld[i+1] == '\\')
						i++;
				}
				else
					m_NextWorld[j] = pWorld[i];
			}

			if(i < PATHNAME_LEN-1)
				m_NextWorld[j] = 0;
			else
				m_NextWorld[PATHNAME_LEN-1] = 0;
		}

		void		Go(HOBJECT hPlayer);				// 0x1002d510
		void		Go(HOBJECT hPlayer, char *pWorld, char *pNextWorld);	// 0x1002d530
		void		Save(HMESSAGEWRITE hWrite);			// 0x1002d740
		void		Load(HMESSAGEREAD hRead);			// 0x1002d770

		char		m_NextWorld[PATHNAME_LEN];
		char		m_StartPoint[PATHNAME_LEN];			// +0x7f
};

// The size is 0x154.
class CExitTrigger : public CTriggerBrush
{
	public:

						CExitTrigger();					// 0x1002d160
		virtual			~CExitTrigger();				// 0x1002d1c0

		DECLARE_GAMECLASS(CExitTrigger)					// 0x1002d0e0

		virtual DDWORD	ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead);	// 0x1002d400
		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1002d1d0
		virtual void	InitialUpdate(int nType);		// 0x1002d380
		virtual void	Update();						// 0x1002d3e0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1002d4d0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002d490
		virtual void	Enter(HOBJECT &hObject);		// 0x1002d450

		LevelExit		m_Exit;							// +0x54
		bool			m_bInvalid;						// +0x152
};

#endif  // __EXITTRIGGER_H__
