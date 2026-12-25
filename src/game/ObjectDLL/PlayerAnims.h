// PlayerAnims.h -- the animations of the players.
//
// object.lto 0x100eacb0 to 0x100ee650. The names of the animations are in the
// retail binary. The other names are ours.

#ifndef __PLAYERANIMS_H__
#define __PLAYERANIMS_H__

#include <string.h>
#include "cpp_server_de.h"

extern ServerDE	*g_pServerDE;

class CPlayerObj;

enum
{
	ANIM_STAND,		// 0x00
	ANIM_STANDTHORNBLADE,
	ANIM_STANDBEASTCLAWS,
	ANIM_STANDTWISTER,
	ANIM_STANDPUNISHER,
	ANIM_STANDSCOURGE,
	ANIM_STANDZEROCANNON,
	ANIM_STANDMAGMACANNON,
	ANIM_STANDWINDBLADE,
	ANIM_STANDDRACO,
	ANIM_STANDGALAXION,
	ANIM_STANDSPIRITLANCE,
	ANIM_STANDSTARGAZE,
	ANIM_RUN,
	ANIM_RUNTHORNBLADE,
	ANIM_RUNBEASTCLAWS,
	ANIM_RUNTWISTER,		// 0x10
	ANIM_RUNPUNISHER,
	ANIM_RUNSCOURGE,
	ANIM_RUNZEROCANNON,
	ANIM_RUNMAGMACANNON,
	ANIM_RUNWINDBLADE,
	ANIM_RUNDRACO,
	ANIM_RUNGALAXION,
	ANIM_RUNSPIRITLANCE,
	ANIM_RUNSTARGAZE,
	ANIM_RUNFIRING,
	ANIM_RUNMELEE,
	ANIM_RUNATTACKTHORNBLADE,
	ANIM_RUNATTACKBEASTCLAWS,
	ANIM_RUNATTACKTWISTER,
	ANIM_RUNATTACKPUNISHER,
	ANIM_RUNATTACKSCOURGE,		// 0x20
	ANIM_RUNATTACKZEROCANNON,
	ANIM_RUNATTACKMAGMACANNON,
	ANIM_RUNATTACKWINDBLADE,
	ANIM_RUNATTACKDRACO,
	ANIM_RUNATTACKGALAXION,
	ANIM_RUNATTACKSPIRITLANCE,
	ANIM_RUNATTACKSTARGAZE,
	ANIM_WALK,
	ANIM_WALKTHORNBLADE,
	ANIM_WALKBEASTCLAWS,
	ANIM_WALKTWISTER,
	ANIM_WALKPUNISHER,
	ANIM_WALKSCOURGE,
	ANIM_WALKZEROCANNON,
	ANIM_WALKMAGMACANNON,
	ANIM_WALKWINDBLADE,		// 0x30
	ANIM_WALKDRACO,
	ANIM_WALKGALAXION,
	ANIM_WALKSPIRITLANCE,
	ANIM_WALKSTARGAZE,
	ANIM_WALKFIRING,
	ANIM_WALKMELEE,
	ANIM_WALKATTACKTHORNBLADE,
	ANIM_WALKATTACKBEASTCLAWS,
	ANIM_WALKATTACKTWISTER,
	ANIM_WALKATTACKPUNISHER,
	ANIM_WALKATTACKSCOURGE,
	ANIM_WALKATTACKZEROCANNON,
	ANIM_WALKATTACKMAGMACANNON,
	ANIM_WALKATTACKWINDBLADE,
	ANIM_WALKATTACKDRACO,
	ANIM_WALKATTACKGALAXION,		// 0x40
	ANIM_WALKATTACKSPIRITLANCE,
	ANIM_WALKATTACKSTARGAZE,
	ANIM_STANDFIRING,
	ANIM_STANDMELEE,
	ANIM_STANDATTACKTHORNBLADE,
	ANIM_STANDATTACKBEASTCLAWS,
	ANIM_STANDATTACKTWISTER,
	ANIM_STANDATTACKPUNISHER,
	ANIM_STANDATTACKSCOURGE,
	ANIM_STANDATTACKZEROCANNON,
	ANIM_STANDATTACKMAGMACANNON,
	ANIM_STANDATTACKWINDBLADE,
	ANIM_STANDATTACKDRACO,
	ANIM_STANDATTACKGALAXION,
	ANIM_STANDATTACKSPIRITLANCE,
	ANIM_STANDATTACKSTARGAZE,		// 0x50
	ANIM_JUMP,
	ANIM_LAND,
	ANIM_DEATHA,
	ANIM_DEATHB,
	ANIM_DEATHC,
	ANIM_DEATHD,
	ANIM_DEATHE,
	ANIM_CROUCH,
	ANIM_CROUCHTHORNBLADE,
	ANIM_CROUCHBEASTCLAWS,
	ANIM_CROUCHTWISTER,
	ANIM_CROUCHPUNISHER,
	ANIM_CROUCHSCOURGE,
	ANIM_CROUCHZEROCANNON,
	ANIM_CROUCHMAGMACANNON,
	ANIM_CROUCHWINDBLADE,		// 0x60
	ANIM_CROUCHDRACO,
	ANIM_CROUCHGALAXION,
	ANIM_CROUCHSPIRITLANCE,
	ANIM_CROUCHSTARGAZE,
	ANIM_CROUCHFIRING,
	ANIM_CROUCHMELEE,
	ANIM_CROUCHATTACKTHORNBLADE,
	ANIM_CROUCHATTACKBEASTCLAWS,
	ANIM_CROUCHATTACKTWISTER,
	ANIM_CROUCHATTACKPUNISHER,
	ANIM_CROUCHATTACKSCOURGE,
	ANIM_CROUCHATTACKZEROCANNON,
	ANIM_CROUCHATTACKMAGMACANNON,
	ANIM_CROUCHATTACKWINDBLADE,
	ANIM_CROUCHATTACKDRACO,
	ANIM_CROUCHATTACKGALAXION,		// 0x70
	ANIM_CROUCHATTACKSPIRITLANCE,
	ANIM_CROUCHATTACKSTARGAZE,
	ANIM_CROUCHRUN,
	ANIM_CROUCHRUNTHORNBLADE,
	ANIM_CROUCHRUNBEASTCLAWS,
	ANIM_CROUCHRUNTWISTER,
	ANIM_CROUCHRUNPUNISHER,
	ANIM_CROUCHRUNSCOURGE,
	ANIM_CROUCHRUNZEROCANNON,
	ANIM_CROUCHRUNMAGMACANNON,
	ANIM_CROUCHRUNWINDBLADE,
	ANIM_CROUCHRUNDRACO,
	ANIM_CROUCHRUNGALAXION,
	ANIM_CROUCHRUNSPIRITLANCE,
	ANIM_CROUCHRUNSTARGAZE,
	ANIM_CROUCHRUNFIRING,		// 0x80
	ANIM_CROUCHRUNMELEE,
	ANIM_CROUCHRUNATTACKTHORNBLADE,
	ANIM_CROUCHRUNATTACKBEASTCLAWS,
	ANIM_CROUCHRUNATTACKTWISTER,
	ANIM_CROUCHRUNATTACKPUNISHER,
	ANIM_CROUCHRUNATTACKSCOURGE,
	ANIM_CROUCHRUNATTACKZEROCANNON,
	ANIM_CROUCHRUNATTACKMAGMACANNON,
	ANIM_CROUCHRUNATTACKWINDBLADE,
	ANIM_CROUCHRUNATTACKDRACO,
	ANIM_CROUCHRUNATTACKGALAXION,
	ANIM_CROUCHRUNATTACKSPIRITLANCE,
	ANIM_CROUCHRUNATTACKSTARGAZE,
	ANIM_CROUCHWALK,
	ANIM_CROUCHWALKTHORNBLADE,
	ANIM_CROUCHWALKBEASTCLAWS,		// 0x90
	ANIM_CROUCHWALKTWISTER,
	ANIM_CROUCHWALKPUNISHER,
	ANIM_CROUCHWALKSCOURGE,
	ANIM_CROUCHWALKZEROCANNON,
	ANIM_CROUCHWALKMAGMACANNON,
	ANIM_CROUCHWALKWINDBLADE,
	ANIM_CROUCHWALKDRACO,
	ANIM_CROUCHWALKGALAXION,
	ANIM_CROUCHWALKSPIRITLANCE,
	ANIM_CROUCHWALKSTARGAZE,
	ANIM_CROUCHWALKFIRING,
	ANIM_CROUCHWALKMELEE,
	ANIM_CROUCHWALKATTACKTHORNBLADE,
	ANIM_CROUCHWALKATTACKBEASTCLAWS,
	ANIM_CROUCHWALKATTACKTWISTER,
	ANIM_CROUCHWALKATTACKPUNISHER,		// 0xa0
	ANIM_CROUCHWALKATTACKSCOURGE,
	ANIM_CROUCHWALKATTACKZEROCANNON,
	ANIM_CROUCHWALKATTACKMAGMACANNON,
	ANIM_CROUCHWALKATTACKWINDBLADE,
	ANIM_CROUCHWALKATTACKDRACO,
	ANIM_CROUCHWALKATTACKGALAXION,
	ANIM_CROUCHWALKATTACKSPIRITLANCE,
	ANIM_CROUCHWALKATTACKSTARGAZE,
	ANIM_CROUCHJUMP,
	ANIM_CROUCHLAND,
	ANIM_CROUCHDEATHA,
	ANIM_CROUCHDEATHB,
	ANIM_CROUCHDEATHC,
	ANIM_CROUCHDEATHD,
	ANIM_CROUCHDEATHE,
	ANIM_POWERUP,		// 0xb0
	NUM_ANIMS
};

// Each player has two models: the server moves the body. The client moves
// the torso, which has its own animations.
enum
{
	ANIMPART_TORSO	= 0,
	ANIMPART_BODY	= 1
};

#define ANIM_INVALID	((DDWORD)-1)

// The animations of the models of one character. The size is 0x109c.
class PlayerAnimTable
{
	public:

					PlayerAnimTable();						// 0x100eacb0
					~PlayerAnimTable();						// 0x100eacf0

		void		Load(HOBJECT hObject, int nPart);		// 0x100ead30

		DDWORD* GetIndices(int nPart)						// 0x100ed680
		{
			if(nPart == ANIMPART_TORSO)
				return m_TorsoIndices;
			if(nPart == ANIMPART_BODY)
				return m_BodyIndices;
			return 0;
		}

		float* GetTimes(int nPart)							// 0x100ed6a0
		{
			if(nPart == ANIMPART_TORSO)
				return m_TorsoTimes;
			if(nPart == ANIMPART_BODY)
				return m_BodyTimes;
			return 0;
		}

		char** GetNames(int nPart)
		{
			char **ppNames = m_BodyNames;
			if(nPart != ANIMPART_BODY)
				ppNames = m_TorsoNames;
			return ppNames;
		}

		void SetName(int nAnim, char *pName, int nPart)	// 0x100ed4f0
		{
			char **ppNames = GetNames(nPart);

			if(ppNames[nAnim])
				delete[] ppNames[nAnim];
			ppNames[nAnim] = 0;

			if(pName)
			{
				int nLen = strlen(pName);
				ppNames[nAnim] = new char[nLen+1];
				strncpy(ppNames[nAnim], pName, nLen);
				ppNames[nAnim][nLen] = 0;
			}
		}

		// The animation that the others fall back to.
		void SetFirst(HOBJECT hObject, int nAnim, char *pName, int nPart)
		{
			DDWORD *pIndices = GetIndices(nPart);
			DDWORD nIndex = g_pServerDE->GetAnimIndex(hObject, pName);
			if(nIndex == ANIM_INVALID)
				nIndex = 0;
			pIndices[nAnim] = nIndex;

			float *pTimes = GetTimes(nPart);
			DDWORD nTime;
			g_pServerDE->GetAnimTime(hObject, nIndex, &nTime);
			pTimes[nAnim] = nTime * 0.001f;

			SetName(nAnim, pName, nPart);
		}

		void Set(HOBJECT hObject, int nAnim, char *pName, int nFallback, int nPart)	// 0x100ed570
		{
			DDWORD *pIndices = GetIndices(nPart);
			DDWORD nIndex = g_pServerDE->GetAnimIndex(hObject, pName);
			if(nIndex == ANIM_INVALID)
				nIndex = pIndices[nFallback];
			pIndices[nAnim] = nIndex;

			DDWORD nTime;
			float *pTimes = GetTimes(nPart);
			g_pServerDE->GetAnimTime(hObject, nIndex, &nTime);
			float fTime = (float)nTime * 0.001f;
			pTimes[nAnim] = fTime;

			SetName(nAnim, pName, nPart);
		}

		DDWORD		m_BodyIndices[NUM_ANIMS];		// +0x000
		DDWORD		m_TorsoIndices[NUM_ANIMS];		// +0x2c4
		float		m_BodyTimes[NUM_ANIMS];			// +0x588: seconds
		float		m_TorsoTimes[NUM_ANIMS];		// +0x84c
		char		*m_BodyNames[NUM_ANIMS];		// +0xb10
		char		*m_TorsoNames[NUM_ANIMS];		// +0xdd4
		bool		m_bBodyLoaded;					// +0x1098
		bool		m_bTorsoLoaded;					// +0x1099
};

// The animations that a player plays. The size is 0x10.
class PlayerAnims
{
	public:

					PlayerAnims();												// 0x100ed6d0
					~PlayerAnims();												// 0x1009c0e0
		bool		IsBusy()			{return g_pServerDE->GetTime() < m_fUnknown0c;}

		void		Load(HOBJECT hObject, int nCharacter, int nPart);			// 0x100ed6f0

		// The animation for the weapon of the player.
		int			GetWalkAttackAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart);	// 0x100ed730
		int			GetRunAttackAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart);		// 0x100ed8f0
		int			GetStandAttackAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart);	// 0x100edab0
		int			GetWalkAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart);			// 0x100edc70
		int			GetRunAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart);			// 0x100ede30
		int			GetStandAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart);			// 0x100edff0

		void		GetAnims(CPlayerObj *pPlayer, int *pBody, int *pTorso, int nUnused1, bool *pLoop);	// 0x100ee1b0
		void		GetDeathAnims(CPlayerObj *pPlayer, int *pBody, int *pTorso);			// 0x100ee380

		void		PlayBodyIndex(CPlayerObj *pPlayer, DDWORD nIndex, bool bLoop, bool bForce);	// 0x100ee3a0
		void		PlayBody(CPlayerObj *pPlayer, int nAnim, bool bLoop, bool bForce);	// 0x100ee430
		void		PlayTorso(CPlayerObj *pPlayer, int nAnim, bool bLoop, bool bForce, bool bUnknown);	// 0x100ee470
		int			FindAnim(CPlayerObj *pPlayer, char *pName, int nPart);				// 0x100ee5d0

		DDWORD		m_nBody;			// +0x00: the index in the model
		DDWORD		m_nTorso;			// +0x04
		float		m_fTorsoEnd;		// +0x08: when the attack animation of the torso ends
		float		m_fUnknown0c;		// +0x0c
};

#endif  // __PLAYERANIMS_H__
