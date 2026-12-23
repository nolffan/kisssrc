// ----------------------------------------------------------------------- //
//
// MODULE  : STDAFX.H
//
// PURPOSE : What each source of psycho.exe includes (the precompiled header)
//
// ----------------------------------------------------------------------- //

#ifndef __STDAFX_H__
#define __STDAFX_H__

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>			// MFC core and standard components
#include <afxext.h>			// MFC extensions
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif

#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>

#endif  // __STDAFX_H__
