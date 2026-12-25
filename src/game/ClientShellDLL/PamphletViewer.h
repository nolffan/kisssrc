// PamphletViewer.h -- the book that shows the pamphlets.
//
// cshell.dll 0x200dd0d0 to 0x200def60. The names are ours.

#ifndef __PAMPHLETVIEWER_H__
#define __PAMPHLETVIEWER_H__

#include "ClientGlobals.h"

class PamphletViewer
{
	public:

		void		Reset();							// 0x200dd110
		void		Draw();								// 0x200dd6b0
		void		OnKey(int nKey);					// 0x200ddbc0
		void		Add(int nPamphlet);					// 0x200deb10
		void		Save(HMESSAGEWRITE hWrite);			// 0x200deca0
		void		Load(HMESSAGEREAD hRead);			// 0x200ded40

		bool		m_bOpen;				// +0x00
};

extern PamphletViewer	g_PamphletViewer;	// 0x201d7bb8

#endif  // __PAMPHLETVIEWER_H__
