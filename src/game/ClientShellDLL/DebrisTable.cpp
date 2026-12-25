// DebrisTable.cpp -- see DebrisTable.h
//
// cshell.dll 0x20075d20 to 0x20075dd0.

#include "DebrisTable.h"
#include "GameEngine.h"
#include "Random.h"

struct DebrisModel
{
	char		*m_pModel;
	char		*m_pSkin;
};

struct DebrisType
{
	int			m_nModels;
	DebrisModel	m_Models[MAX_DEBRISMODELS];
};

static DebrisType s_Types[] =				// 0x2010f690
{
	{3, {{"models/gibs/brick1.abc", 0}, {"models/gibs/brick2.abc", 0}, {"models/gibs/brick3.abc", 0}, {0, 0}}},
	{3, {{"models/gibs/eightblock1.abc", 0}, {"models/gibs/eightblock2.abc", 0}, {"models/gibs/eightblock3.abc", 0}, {0, 0}}},
	{4, {{"models/gibs/generic_gib1.abc", 0}, {"models/gibs/generic_gib2.abc", 0}, {"models/gibs/generic_gib3.abc", 0}, {"models/gibs/generic_gib4.abc", 0}}},
	{0, {{0, 0}, {0, 0}, {0, 0}, {0, 0}}},
	{3, {{"models/gibs/wood1.abc", 0}, {"models/gibs/wood2.abc", 0}, {"models/gibs/wood3.abc", 0}, {0, 0}}}
};

DebrisTable	g_DebrisTable;


DebrisTable::DebrisTable()
{
}


void DebrisTable::GetRandom(int nType, int *pModel, char **ppModel, char **ppSkin)
{
	*pModel = RandomInt(0, s_Types[nType].m_nModels-1);
	*ppModel = s_Types[nType].m_Models[*pModel].m_pModel;
	*ppSkin = s_Types[nType].m_Models[*pModel].m_pSkin;
}


void DebrisTable::Get(int nType, int nModel, char **ppModel, char **ppSkin)
{
	if(nModel <= MAX_DEBRISMODELS)
	{
		*ppModel = s_Types[nType].m_Models[nModel].m_pModel;
		*ppSkin = s_Types[nType].m_Models[nModel].m_pSkin;
	}
	else
	{
		*ppModel = 0;
		*ppSkin = 0;
	}
}
