// ScreenText.h -- the text that the screen shows for some seconds.
//
// cshell.dll 0x200d4ea0 to 0x200d6000. The names are ours.

#ifndef __SCREENTEXT_H__
#define __SCREENTEXT_H__

#include "ClientGlobals.h"

class ScreenText
{
	public:

		void		Init(char *pFont, int p2, int x, int y, int p5, int p6);	// 0x200d4f70
		void		Clear();											// 0x200d4fe0
		void		Print(char *pText, float fTime, int p3, int p4);	// 0x200d56d0
		void		Draw(HSURFACE hDest);								// 0x200d5d80
};

extern ScreenText	g_ScreenText;		// 0x201d24b8

#endif  // __SCREENTEXT_H__
