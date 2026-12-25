// MonsterAnims.h -- the animations of a monster, by number. (The names are ours.)
//
// object.lto. The first copy of the functions is in the code of the bosses
// (0x10002ca0, 0x10002cd0).

#ifndef __MONSTERANIMS_H__
#define __MONSTERANIMS_H__

#include <string.h>
#include "cpp_server_de.h"
#include "ObjectGroup.h"

extern ServerDE	*g_pServerDE;

#define MONSTER_ANIMS			20
#define MONSTER_ANIM_NAME_LEN	16

enum MonsterAnim
{
	MA_RUN,				// two of them
	MA_RUN2,
	MA_WALK,			// two of them
	MA_WALK2,
	MA_AMBIENT,			// three of them
	MA_AMBIENT2,
	MA_AMBIENT3,
	MA_ATTACK,			// four of them
	MA_ATTACK2,
	MA_ATTACK3,
	MA_ATTACK4,
	MA_UNKNOWN11,
	MA_DEATH,			// three of them
	MA_DEATH2,
	MA_DEATH3,
	MA_PAIN,			// two of them: a hard hit, and all others
	MA_PAIN2,
	MA_JUMP,
	MA_FALL,
	MA_LAND
};

// The names of the animations, and their indices in the model. The size is 0x210.
class MonsterAnims
{
	public:

					MonsterAnims()
		{
			Set(MA_RUN, "Run");
			Set(MA_RUN2, "Run");
			Set(MA_WALK, "Walk");
			Set(MA_WALK2, "Walk");
			Set(MA_AMBIENT, "AmbA");
			Set(MA_AMBIENT2, "AmbA");
			Set(MA_AMBIENT3, "AmbA");
			Set(MA_ATTACK, "AttackA");
			Set(MA_ATTACK2, "AttackA");
			Set(MA_ATTACK3, "AttackA");
			Set(MA_ATTACK4, "AttackA");
			Set(MA_DEATH, "DeathA");
			Set(MA_DEATH2, "DeathA");
			Set(MA_DEATH3, "DeathA");
			Set(MA_PAIN, "PainA");
			Set(MA_PAIN2, "PainA");
			Set(MA_JUMP, "Jump");
			Set(MA_FALL, "Fall");
			Set(MA_LAND, "Land");
			m_bInit = false;
		}

		char*		GetModelName()		{return m_ModelName;}

		void		Set(int nAnim, char *pName)			// 0x10002ca0
		{
			strncpy(m_Names[nAnim], pName, MONSTER_ANIM_NAME_LEN-1);
			m_Names[nAnim][MONSTER_ANIM_NAME_LEN-1] = 0;
		}

		void		Init(HOBJECT hObject)				// 0x10002cd0
		{
			if(m_bInit == true)
				return;

			for(int i=0; i < MONSTER_ANIMS; i++)
				m_hAnims[i] = g_pServerDE->GetAnimIndex(hObject, m_Names[i]);
			m_bInit = true;
		}

		char		m_Names[MONSTER_ANIMS][MONSTER_ANIM_NAME_LEN];
		HMODELANIM	m_hAnims[MONSTER_ANIMS];			// +0x140
		bool		m_bInit;							// +0x190
		char		m_ModelName[0x7f];					// +0x191
};

// The animations of the models that are loaded.
class MonsterAnimList : public OwnerPtrList<MonsterAnims>
{
	public:

					MonsterAnimList() : OwnerPtrList<MonsterAnims>(16)	{}
					~MonsterAnimList()					{DeleteAll();}

		MonsterAnims*	Find(char *pModelName)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(stricmp(m_pItems[i]->GetModelName(), pModelName) == 0)
					return m_pItems[i];
			}
			return 0;
		}
};

extern MonsterAnimList	*g_pMonsterAnims;		// 0x1016de70: this can be NULL

#endif  // __MONSTERANIMS_H__
