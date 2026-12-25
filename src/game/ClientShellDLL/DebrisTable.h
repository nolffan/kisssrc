// DebrisTable.h -- the models of the parts of an object that breaks.
//
// cshell.dll 0x20075d20 to 0x20075dd0. The names are ours.

#ifndef __DEBRISTABLE_H__
#define __DEBRISTABLE_H__

#define MAX_DEBRISMODELS	4

// It has no data.
class DebrisTable
{
	public:

						DebrisTable();												// 0x20075d20

		// Selects one of the models of the type.
		void			GetRandom(int nType, int *pModel, char **ppModel, char **ppSkin);	// 0x20075d30
		void			Get(int nType, int nModel, char **ppModel, char **ppSkin);	// 0x20075d80
};

extern DebrisTable	g_DebrisTable;		// 0x201bf7b4

#endif  // __DEBRISTABLE_H__
