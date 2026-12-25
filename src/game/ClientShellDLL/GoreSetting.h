// GoreSetting.h -- the settings for the blood and the gibs.
//
// The names are ours.

#ifndef __GORESETTING_H__
#define __GORESETTING_H__

#include "Settings.h"

#define GORE_LEVEL()		((DBYTE)g_pSettings->m_Group1068[0].m_fValue)	// +0x1090: 0 is no blood
#define GIB_AMOUNT()		(g_pSettings->m_Group1068[1].m_fValue)			// +0x10e4
#define EFFECT_DETAIL()		(g_pSettings->m_Group0a2c[5].m_fValue)			// +0x0bf8: 0 is low, 1 is high

#endif  // __GORESETTING_H__
