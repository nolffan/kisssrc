# Microsoft Developer Studio Project File - Name="dedicated" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# The dedicated server, dedicated.exe. Retail has no project file for it:
# this one is ours. The sources are in the order of the retail image (the
# link order). Each source says its address range.
#
# gamespy/ is GameSpy's Query & Reporting SDK, in C (the two C objects of
# 8447 in the Rich header). Its nonport.c asks for wsock32.lib; retail
# imports from WS2_32.dll, thus ws2_32.lib is on the link line, before it.

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=dedicated - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "dedicated.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "dedicated.mak" CFG="dedicated - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "dedicated - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "dedicated - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "dedicated - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /ML /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /FD /c
# ADD CPP /nologo /ML /W3 /GX /O2 /I "..\engine\inc" /I "..\AppHeaders" /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o NUL /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o NUL /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib winmm.lib ws2_32.lib /nologo /subsystem:console /machine:I386 /out:"Release/dedicated.exe"

!ELSEIF  "$(CFG)" == "dedicated - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MLd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /FD /c
# ADD CPP /nologo /MLd /W3 /Gm /GX /Zi /Od /I "..\engine\inc" /I "..\AppHeaders" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o NUL /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o NUL /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib winmm.lib ws2_32.lib /nologo /subsystem:console /debug /machine:I386 /out:"Debug/dedicated.exe" /pdbtype:sept

!ENDIF 

# Begin Target

# Name "dedicated - Win32 Release"
# Name "dedicated - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\gamedefs.cpp
# End Source File
# Begin Source File

SOURCE=.\commands.cpp
# End Source File
# Begin Source File

SOURCE=.\concmd.cpp
# End Source File
# Begin Source File

SOURCE=.\console.cpp
# End Source File
# Begin Source File

SOURCE=.\main.cpp
# End Source File
# Begin Source File

SOURCE=.\gamespy.cpp
# End Source File
# Begin Source File

SOURCE=.\coninput.cpp
# End Source File
# Begin Source File

SOURCE=.\dedserver.cpp
# End Source File
# Begin Source File

SOURCE=.\netutil.cpp
# End Source File
# Begin Source File

SOURCE=.\cmdline.cpp
# End Source File
# Begin Source File

SOURCE=.\gamespymgr.cpp
# End Source File
# Begin Source File

SOURCE=.\gamespy\gqueryreporting.c
# End Source File
# Begin Source File

SOURCE=.\gamespy\nonport.c
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\cmdline.h
# End Source File
# Begin Source File

SOURCE=.\commands.h
# End Source File
# Begin Source File

SOURCE=.\concmd.h
# End Source File
# Begin Source File

SOURCE=.\coninput.h
# End Source File
# Begin Source File

SOURCE=.\console.h
# End Source File
# Begin Source File

SOURCE=.\dedserver.h
# End Source File
# Begin Source File

SOURCE=.\gamedefs.h
# End Source File
# Begin Source File

SOURCE=.\gamespy.h
# End Source File
# Begin Source File

SOURCE=.\gamespymgr.h
# End Source File
# Begin Source File

SOURCE=.\netgame.h
# End Source File
# Begin Source File

SOURCE=.\netutil.h
# End Source File
# Begin Source File

SOURCE=.\gamespy\gqueryreporting.h
# End Source File
# Begin Source File

SOURCE=.\gamespy\nonport.h
# End Source File
# End Group
# End Target
# End Project
