// space.h -- a part of the client shell that draws in a space of its own
// (docs/MODERN.md, M-22; src/engine/client/m22_uiscale.h).
//
// While a ModernSpace exists, the screen has the size of the space for all
// of the client shell: for the draws and GetSurfaceDims, and for the sizes
// that DisplayMgr keeps. KISS gives the positions of the menus for 640x480
// and scales them to these sizes; the HUD puts its items at the edges.
//
// Modern build only (KISSSRC_MODERN).

#ifndef __MODERN_SPACE_H__
#define __MODERN_SPACE_H__

#include "../../engine/client/m22_uiscale.h"

class ModernSpace
{
	public:

						ModernSpace(int nSpace)
						{
							m_nPrevious = M22_Enter(nSpace);
							UpdateDisplay();
						}
						~ModernSpace()
						{
							M22_Leave(m_nPrevious);
							UpdateDisplay();
						}

		// The sizes of DisplayMgr, for the space that is in use.
		static void		UpdateDisplay();		// DisplayMgr.cpp

	private:

		int				m_nPrevious;
};

#define MODERN_PAGE		ModernSpace modernSpace(M22_SPACE_PAGE);
#define MODERN_HUD		ModernSpace modernSpace(M22_SPACE_HUD);

#endif  // __MODERN_SPACE_H__
