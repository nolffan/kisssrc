// LevelVars.h -- the variables of the level: a name and a number.
//
// object.lto 0x1003e210 to 0x1003ebf0. The names of the functions, of LevelVar
// and of the members are ours.

#ifndef __LEVELVARS_H__
#define __LEVELVARS_H__

#include "SaveGameObject.h"

void	DeleteLevelVars();											// 0x1003e270
void	ClearLevelVars();											// 0x1003e2e0
void	SetLevelVar(char *pName, float fValue);						// 0x1003e350
void	AddLevelVar(char *pName, float fValue);						// 0x1003e530
float	GetLevelVar(char *pName);									// 0x1003e720
DBOOL	IsLevelVarInRange(char *pName, float fLow, float fHigh);	// 0x1003e7f0

// Makes the object that saves the variables, and puts it in the list.
void	AddLevelVarSaveObject(ObjectList *pList);					// 0x1003eb70


// The size is 0x54.
class CLevelVarSaveObject : public CSaveGameObject
{
	public:

						CLevelVarSaveObject();					// 0x1003ea20
		virtual			~CLevelVarSaveObject();					// 0x1003ea60

		static CLevelVarSaveObject*	Create(ObjectCreateStruct *pStruct);	// 0x1003e9d0

		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1003eb00
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1003ea70
};

#endif  // __LEVELVARS_H__
