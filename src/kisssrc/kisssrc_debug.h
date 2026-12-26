/*
 * kisssrc_debug.h -- diagnostics for the debug build, and nothing in release.
 *
 * The release build has to compile to the retail bytes, so nothing here may
 * reach it: without KISSSRC_DEBUG (which only the debug build defines, see
 * build/variant.sh) every macro below expands to nothing and this header
 * includes nothing. Arguments are not evaluated in release either, so never
 * put a side effect in them.
 *
 * Any file can include it, by its relative path.
 *
 *   #include "kisssrc_debug.h"
 *
 *   KISSSRC_LOG(("loading world %s, %d objects", pName, nObjects));
 *   KISSSRC_ASSERT(pObj != NULL);
 *
 *   #ifdef KISSSRC_DEBUG
 *       ... any other debug-only code ...
 *   #endif
 *
 * KISSSRC_LOG takes printf arguments in a second pair of parentheses (VC6
 * has no variadic macros). Each line is written, with the time in
 * milliseconds and the source file and line, to kisssrc.log in the current
 * directory (the game directory; $KISSSRC_LOG names another file) and to
 * OutputDebugString (shown by Wine with WINEDEBUG=+debugstr). KISSSRC_ASSERT
 * logs a failed condition and carries on.
 *
 * Plain C and C++, VC6, MFC or not: it declares the two
 * Win32 functions it calls rather than including <windows.h>, which MFC
 * files must not see before their own headers.
 */
#ifndef KISSSRC_DEBUG_H
#define KISSSRC_DEBUG_H

#ifdef KISSSRC_DEBUG

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif
__declspec(dllimport) void __stdcall OutputDebugStringA(const char *lpOutputString);
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#ifdef __cplusplus
}
#endif

/* where the next KisssrcLogf line comes from (set by KISSSRC_LOG) */
static const char *g_KisssrcLogFile;
static int g_KisssrcLogLine;

static void KisssrcLogAt(const char *file, int line)
{
    g_KisssrcLogFile = file;
    g_KisssrcLogLine = line;
}

static void __cdecl KisssrcLogf(const char *fmt, ...)
{
    char buf[1024];
    int n;
    va_list ap;
    FILE *f;
    const char *path;

    if (g_KisssrcLogLine > 0)
        n = _snprintf(buf, sizeof(buf) - 2, "[%8lu] %s(%d): ", GetTickCount(),
                      g_KisssrcLogFile ? g_KisssrcLogFile : "?", g_KisssrcLogLine);
    else            /* no source position: just a tag */
        n = _snprintf(buf, sizeof(buf) - 2, "[%8lu] %s: ", GetTickCount(),
                      g_KisssrcLogFile ? g_KisssrcLogFile : "?");
    if (n < 0)
        n = 0;
    va_start(ap, fmt);
    if (_vsnprintf(buf + n, sizeof(buf) - 2 - n, fmt, ap) < 0)
        n = sizeof(buf) - 2;            /* truncated: keep what fits */
    else
        n += (int)strlen(buf + n);
    va_end(ap);
    buf[n++] = '\n';
    buf[n] = '\0';

    OutputDebugStringA(buf);
    path = getenv("KISSSRC_LOG");
    f = fopen(path && *path ? path : "kisssrc.log", "a");
    if (f) {
        fputs(buf, f);
        fclose(f);
    }
}

#define KISSSRC_LOG(args) (KisssrcLogAt(__FILE__, __LINE__), KisssrcLogf args)
#define KISSSRC_ASSERT(expr) \
    ((expr) ? (void)0 : (KisssrcLogAt(__FILE__, __LINE__), \
                         KisssrcLogf("assertion failed: %s", #expr)))

#else /* release: nothing */

#define KISSSRC_LOG(args) ((void)0)
#define KISSSRC_ASSERT(expr) ((void)0)

#endif /* KISSSRC_DEBUG */

#endif /* KISSSRC_DEBUG_H */
