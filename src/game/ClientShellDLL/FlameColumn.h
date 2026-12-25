// FlameColumn.h -- a column of flames, wide in the middle.
//
// cshell.dll 0x20062180 to 0x20062580. The names are ours.

#ifndef __FLAMECOLUMN_H__
#define __FLAMECOLUMN_H__

#include "SfxMgr.h"

#define SFX_FLAMECOLUMN		0x2c

class FlameColumnCreator : public SfxCreator
{
	public:

						FlameColumnCreator()	{}					// 0x20062210
						~FlameColumnCreator()	{}					// 0x20062220

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20062230
		void			Add(DVector *pPos, DVector *pDir, char *pSprite, float fTime, float fScale);	// 0x200622e0
};

extern FlameColumnCreator	g_FlameColumns;		// 0x201a0fbc

#endif  // __FLAMECOLUMN_H__
