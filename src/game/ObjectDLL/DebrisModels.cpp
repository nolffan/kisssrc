// DebrisModels.cpp -- the models of each type of debris.
//
// object.lto 0x10037fa0 to 0x10038070.

#include "DebrisModels.h"
#include "CacheList.h"
#include "Random.h"


static DebrisType s_Types[] =			// 0x1012e180
{
	3,	"models/gibs/brick1.abc", 0, "models/gibs/brick2.abc", 0, "models/gibs/brick3.abc", 0, 0, 0,
	3,	"models/gibs/eightblock1.abc", 0, "models/gibs/eightblock2.abc", 0, "models/gibs/eightblock3.abc", 0, 0, 0,
	4,	"models/gibs/generic_gib1.abc", 0, "models/gibs/generic_gib2.abc", 0, "models/gibs/generic_gib3.abc", 0, "models/gibs/generic_gib4.abc", 0,
	0,	0, 0, 0, 0, 0, 0, 0, 0,
	3,	"models/gibs/wood1.abc", 0, "models/gibs/wood2.abc", 0, "models/gibs/wood3.abc", 0, 0, 0,
};

DebrisModels g_DebrisModels;


DebrisModels::DebrisModels()
{
}


void DebrisModels::GetRandomModel(int nType, int *pModel, char **ppModel, char **ppSkin)
{
	*pModel = RandomInt(0, s_Types[nType].m_nModels - 1);
	*ppModel = s_Types[nType].m_Models[*pModel].m_pModel;
	*ppSkin = s_Types[nType].m_Models[*pModel].m_pSkin;
}


void DebrisModels::CacheModels(int nType)
{
	for(int i=0; i < s_Types[nType].m_nModels; i++)
	{
		g_CacheList.Add(FT_MODEL, s_Types[nType].m_Models[i].m_pModel);
		if(s_Types[nType].m_Models[i].m_pSkin)
			g_CacheList.Add(FT_TEXTURE, s_Types[nType].m_Models[i].m_pSkin);
	}
}
