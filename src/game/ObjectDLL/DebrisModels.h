// DebrisModels.h -- the models of each type of debris.
//
// object.lto 0x10037fa0 to 0x10038070. The names are ours.

#ifndef __DEBRISMODELS_H__
#define __DEBRISMODELS_H__

#include "cpp_server_de.h"

#define MAX_DEBRIS_MODELS	4

struct DebrisModel
{
	char		*m_pModel;
	char		*m_pSkin;
};

struct DebrisType
{
	int			m_nModels;
	DebrisModel	m_Models[MAX_DEBRIS_MODELS];
};

class DebrisModels
{
	public:

					DebrisModels();

		// Gets a random model of the type.
		void		GetRandomModel(int nType, int *pModel, char **ppModel, char **ppSkin);	// 0x10037fc0
		void		CacheModels(int nType);					// 0x10038010
};

extern DebrisModels		g_DebrisModels;						// 0x10152360

#endif  // __DEBRISMODELS_H__
