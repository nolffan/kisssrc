/*
 * kisssrc_crash.h -- the debug build's crash handler: on an unhandled
 * exception, write a backtrace (module, function, source file and line) to
 * kisssrc.log, then let the crash carry on as it would have.
 *
 * Include it in ONE file, which already includes <windows.h>, and install
 * the handler once at startup:
 *
 *   #include "kisssrc_crash.h"
 *   ...
 *   KISSSRC_INSTALL_CRASH_HANDLER();
 *
 * client.exe does this in WinMain (src/engine/client/client.cpp), and
 * dedicated.exe in main (src/server/main.cpp). The handler covers the whole
 * process, thus also server.dll, d3d.ren and the game DLLs. The other builds
 * get nothing: without KISSSRC_DEBUG the macro is empty and this header
 * includes nothing. From nolfsrc (our own).
 *
 * The names and lines come from the .pdb files build/variant.sh puts beside
 * each binary, read through dbghelp.dll (Wine has its own), which is loaded
 * only when a crash happens, so nothing is linked against it. Wine's own
 * crash backtrace (winedbg) shows the same, but only when it can open its
 * dialog or a console; this works under the playtest too.
 */
#ifndef KISSSRC_CRASH_H
#define KISSSRC_CRASH_H

#ifdef KISSSRC_DEBUG

#include <imagehlp.h>
#include "kisssrc_debug.h"

/* crash lines are tagged "crash", not with this header's position */
#define KISSSRC_CRASH_LOG(args) (KisssrcLogAt("crash", 0), KisssrcLogf args)

typedef DWORD (WINAPI *KisssrcSymSetOptions_t)(DWORD);
typedef BOOL (WINAPI *KisssrcSymInitialize_t)(HANDLE, LPSTR, BOOL);
typedef BOOL (WINAPI *KisssrcStackWalk_t)(DWORD, HANDLE, HANDLE, LPSTACKFRAME, LPVOID,
    PREAD_PROCESS_MEMORY_ROUTINE, PFUNCTION_TABLE_ACCESS_ROUTINE,
    PGET_MODULE_BASE_ROUTINE, PTRANSLATE_ADDRESS_ROUTINE);
typedef BOOL (WINAPI *KisssrcSymGetSymFromAddr_t)(HANDLE, DWORD, LPDWORD, PIMAGEHLP_SYMBOL);
typedef BOOL (WINAPI *KisssrcSymGetLineFromAddr_t)(HANDLE, DWORD, LPDWORD, PIMAGEHLP_LINE);

/* one code address as a line of the log: module, function, source line
   when the .pdb has them, else the module offset, else nothing */
static void KisssrcCrashAddr(HANDLE process, const char *tag, DWORD addr,
                             PGET_MODULE_BASE_ROUTINE pModuleBase,
                             KisssrcSymGetSymFromAddr_t pSymFromAddr,
                             KisssrcSymGetLineFromAddr_t pLineFromAddr)
{
    char symbuf[sizeof(IMAGEHLP_SYMBOL) + 256];
    PIMAGEHLP_SYMBOL sym = (PIMAGEHLP_SYMBOL)symbuf;
    IMAGEHLP_LINE line;
    char module[MAX_PATH], *modname;
    DWORD base, disp = 0, linedisp = 0;

    modname = (char *)"?";
    base = pModuleBase(process, addr);
    if (base && GetModuleFileNameA((HMODULE)base, module, sizeof(module))) {
        modname = strrchr(module, '\\');
        modname = modname ? modname + 1 : module;
    }
    memset(symbuf, 0, sizeof(symbuf));
    sym->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
    sym->MaxNameLength = 256;
    memset(&line, 0, sizeof(line));
    line.SizeOfStruct = sizeof(line);

    if (pSymFromAddr(process, addr, &disp, sym)) {
        if (pLineFromAddr && pLineFromAddr(process, addr, &linedisp, &line)) {
            /* the compilers record bare file names, which dbghelp
               prefixes with the current directory: keep the name */
            const char *file = strrchr(line.FileName, '\\');
            file = file ? file + 1 : line.FileName;
            KISSSRC_CRASH_LOG(("  %s 0x%08lx %s!%s+0x%lx  [%s:%lu]", tag, addr, modname,
                               sym->Name, disp, file, line.LineNumber));
        } else
            KISSSRC_CRASH_LOG(("  %s 0x%08lx %s!%s+0x%lx", tag, addr, modname, sym->Name, disp));
    } else if (base) {
        /* no symbols (a file without debug information, or a
           dbghelp.dll that cannot read the .pdb files of VC6): give the address
           at the image's preferred base too, which is what its .map
           file (beside it in out/kiss-legacy-debug/) lists */
        IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)base;
        IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + dos->e_lfanew);
        KISSSRC_CRASH_LOG(("  %s 0x%08lx %s+0x%lx  (0x%08lx in its .map)", tag, addr, modname,
                           addr - base, nt->OptionalHeader.ImageBase + (addr - base)));
    } else {
        KISSSRC_CRASH_LOG(("  %s 0x%08lx ?", tag, addr));
    }
}

/* one code address as module+offset, without dbghelp; 0 when it is not in
   the code of a module */
static int KisssrcCrashPlain(const char *tag, DWORD addr)
{
    MEMORY_BASIC_INFORMATION mbi;
    IMAGE_DOS_HEADER *dos;
    IMAGE_NT_HEADERS *nt;
    char module[MAX_PATH], *modname;
    DWORD base;

    if (!VirtualQuery((LPCVOID)addr, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT ||
        !(mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
                         PAGE_EXECUTE_WRITECOPY)))
        return 0;
    base = (DWORD)mbi.AllocationBase;
    if (!base || !GetModuleFileNameA((HMODULE)base, module, sizeof(module)))
        return 0;
    modname = strrchr(module, '\\');
    modname = modname ? modname + 1 : module;
    dos = (IMAGE_DOS_HEADER *)base;
    nt = (IMAGE_NT_HEADERS *)(base + dos->e_lfanew);
    KISSSRC_CRASH_LOG(("  %s 0x%08lx %s+0x%lx  (0x%08lx in its .map)", tag, addr, modname,
                       addr - base, nt->OptionalHeader.ImageBase + (addr - base)));
    return 1;
}

static LONG WINAPI KisssrcCrashFilter(EXCEPTION_POINTERS *ep)
{
    HMODULE dbghelp;
    KisssrcSymSetOptions_t pSymSetOptions;
    KisssrcSymInitialize_t pSymInitialize;
    KisssrcStackWalk_t pStackWalk;
    PFUNCTION_TABLE_ACCESS_ROUTINE pTableAccess;
    PGET_MODULE_BASE_ROUTINE pModuleBase;
    KisssrcSymGetSymFromAddr_t pSymFromAddr;
    KisssrcSymGetLineFromAddr_t pLineFromAddr;
    HANDLE process = GetCurrentProcess(), thread = GetCurrentThread();
    CONTEXT ctx = *ep->ContextRecord;
    STACKFRAME frame;
    int i;

    KISSSRC_CRASH_LOG(("CRASH: exception 0x%08lx at 0x%08lx",
                 ep->ExceptionRecord->ExceptionCode,
                 (unsigned long)ep->ExceptionRecord->ExceptionAddress));
    /* an access violation says what it touched: 0 read, 1 write, 8 run */
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION &&
        ep->ExceptionRecord->NumberParameters >= 2)
        KISSSRC_CRASH_LOG(("CRASH: %s of 0x%08lx",
                     ep->ExceptionRecord->ExceptionInformation[0] == 8 ? "execute" :
                     ep->ExceptionRecord->ExceptionInformation[0] == 1 ? "write" : "read",
                     (unsigned long)ep->ExceptionRecord->ExceptionInformation[1]));
    /* which thread (the game has more than one: the loading screen draws
       from its own), and the registers: after a call through a bad
       pointer, ecx is often the object and esp holds the return address */
    KISSSRC_CRASH_LOG(("CRASH: thread %lu, eax %08lx ebx %08lx ecx %08lx edx %08lx esi %08lx edi %08lx ebp %08lx esp %08lx",
                 GetCurrentThreadId(), ctx.Eax, ctx.Ebx, ctx.Ecx, ctx.Edx,
                 ctx.Esi, ctx.Edi, ctx.Ebp, ctx.Esp));

    /* first without dbghelp.dll: it can fail, and then the log ends there */
    KISSSRC_CRASH_LOG(("CRASH: the place, and the stack words that point into code:"));
    if (!KisssrcCrashPlain("eip", ctx.Eip))
        KISSSRC_CRASH_LOG(("  eip 0x%08lx is not in a module", ctx.Eip));
    {
        DWORD *sp = (DWORD *)ctx.Esp;
        int found = 0;

        for (i = 0; i < 1024 && found < 24; i++) {
            char tag[16];

            if (IsBadReadPtr(sp + i, sizeof(DWORD)))
                break;
            sprintf(tag, "[esp+0x%03x]", i * 4);
            found += KisssrcCrashPlain(tag, sp[i]);
        }
    }
    KISSSRC_CRASH_LOG(("CRASH: the functions, from dbghelp.dll:"));

    dbghelp = LoadLibraryA("dbghelp.dll");
    if (!dbghelp)
        dbghelp = LoadLibraryA("imagehlp.dll");
    if (!dbghelp) {
        KISSSRC_CRASH_LOG(("CRASH: no dbghelp.dll, no backtrace"));
        return EXCEPTION_CONTINUE_SEARCH;
    }
    pSymSetOptions = (KisssrcSymSetOptions_t)GetProcAddress(dbghelp, "SymSetOptions");
    pSymInitialize = (KisssrcSymInitialize_t)GetProcAddress(dbghelp, "SymInitialize");
    pStackWalk = (KisssrcStackWalk_t)GetProcAddress(dbghelp, "StackWalk");
    pTableAccess = (PFUNCTION_TABLE_ACCESS_ROUTINE)GetProcAddress(dbghelp, "SymFunctionTableAccess");
    pModuleBase = (PGET_MODULE_BASE_ROUTINE)GetProcAddress(dbghelp, "SymGetModuleBase");
    pSymFromAddr = (KisssrcSymGetSymFromAddr_t)GetProcAddress(dbghelp, "SymGetSymFromAddr");
    pLineFromAddr = (KisssrcSymGetLineFromAddr_t)GetProcAddress(dbghelp, "SymGetLineFromAddr");
    if (!pSymInitialize || !pStackWalk || !pTableAccess || !pModuleBase || !pSymFromAddr) {
        KISSSRC_CRASH_LOG(("CRASH: dbghelp.dll lacks the stack-walk functions, no backtrace"));
        return EXCEPTION_CONTINUE_SEARCH;
    }
    if (pSymSetOptions)
        pSymSetOptions(SYMOPT_UNDNAME | SYMOPT_LOAD_LINES | SYMOPT_DEFERRED_LOADS);
    /* the .pdbs are beside each binary */
    pSymInitialize(process, (LPSTR)".", TRUE);

    memset(&frame, 0, sizeof(frame));
    frame.AddrPC.Offset = ctx.Eip;
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrFrame.Offset = ctx.Ebp;
    frame.AddrFrame.Mode = AddrModeFlat;
    frame.AddrStack.Offset = ctx.Esp;
    frame.AddrStack.Mode = AddrModeFlat;

    for (i = 0; i < 64; i++) {
        char tag[8];
        DWORD addr;

        if (!pStackWalk(IMAGE_FILE_MACHINE_I386, process, thread, &frame, &ctx,
                        NULL, pTableAccess, pModuleBase, NULL))
            break;
        addr = frame.AddrPC.Offset;
        if (!addr)
            break;
        sprintf(tag, "#%-2d", i);
        KisssrcCrashAddr(process, tag, addr, pModuleBase, pSymFromAddr, pLineFromAddr);
    }

    /* The walk stops at a frame without a frame pointer, and it cannot start
       from an address in no module (a call through a bad pointer). Thus also
       list the stack words that point into a module: return addresses, some
       of them old. */
    {
        DWORD *sp = (DWORD *)ep->ContextRecord->Esp;
        int found = 0;

        KISSSRC_CRASH_LOG(("CRASH: the stack words that point into a module:"));
        for (i = 0; i < 1024 && found < 40; i++) {
            char tag[16];
            DWORD word;

            if (IsBadReadPtr(sp + i, sizeof(DWORD)))
                break;
            word = sp[i];
            if (!word || !pModuleBase(process, word))
                continue;
            sprintf(tag, "[esp+0x%03x]", i * 4);
            KisssrcCrashAddr(process, tag, word, pModuleBase, pSymFromAddr, pLineFromAddr);
            found++;
        }
    }
    return EXCEPTION_CONTINUE_SEARCH;   /* the crash goes on as before */
}

#define KISSSRC_INSTALL_CRASH_HANDLER() \
    ((void)SetUnhandledExceptionFilter(KisssrcCrashFilter))

#else /* release: nothing */

#define KISSSRC_INSTALL_CRASH_HANDLER() ((void)0)

#endif /* KISSSRC_DEBUG */

#endif /* KISSSRC_CRASH_H */
