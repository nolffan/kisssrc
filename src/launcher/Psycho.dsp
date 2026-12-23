# Microsoft Developer Studio Project File - Name="Psycho" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# The launcher, psycho.exe. Retail has no project file for it: this one is
# ours. The sources are in the order of the retail image (the link order).
# Each source says its address range.

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=Psycho - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "Psycho.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Psycho.mak" CFG="Psycho - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Psycho - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "Psycho - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Psycho - Win32 Release"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /I "..\AppHeaders" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MT /W3 /GX /O2 /I "..\AppHeaders" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib /nologo /subsystem:windows /machine:I386 /out:"Release/psycho.exe"
# ADD LINK32 winmm.lib /nologo /subsystem:windows /machine:I386 /out:"Release/psycho.exe"

!ELSEIF  "$(CFG)" == "Psycho - Win32 Debug"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /I "..\AppHeaders" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /I "..\AppHeaders" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib /nologo /subsystem:windows /debug /machine:I386 /out:"Debug/psycho.exe" /pdbtype:sept
# ADD LINK32 winmm.lib /nologo /subsystem:windows /debug /machine:I386 /out:"Debug/psycho.exe" /pdbtype:sept

!ENDIF 

# Begin Target

# Name "Psycho - Win32 Release"
# Name "Psycho - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\AdvancedDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\CDCheck.cpp
# End Source File
# Begin Source File

SOURCE=.\CRegKey.cpp
# End Source File
# Begin Source File

SOURCE=.\DisplayDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\DisplayMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\Launch.cpp
# End Source File
# Begin Source File

SOURCE=.\Pic.cpp
# End Source File
# Begin Source File

SOURCE=.\PicButton.cpp
# End Source File
# Begin Source File

SOURCE=.\Psycho.cpp
# End Source File
# Begin Source File

SOURCE=.\PsychoDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\Settings.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\StringMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\TextDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\CmdLineArgs.cpp
# End Source File
# Begin Source File

SOURCE=.\Psycho.rc
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\AdvancedDlg.h
# End Source File
# Begin Source File

SOURCE=.\CDCheck.h
# End Source File
# Begin Source File

SOURCE=.\CRegKey.h
# End Source File
# Begin Source File

SOURCE=.\CmdLineArgs.h
# End Source File
# Begin Source File

SOURCE=.\DisplayDlg.h
# End Source File
# Begin Source File

SOURCE=.\DisplayMgr.h
# End Source File
# Begin Source File

SOURCE=.\Launch.h
# End Source File
# Begin Source File

SOURCE=.\Pic.h
# End Source File
# Begin Source File

SOURCE=.\PicButton.h
# End Source File
# Begin Source File

SOURCE=.\Psycho.h
# End Source File
# Begin Source File

SOURCE=.\PsychoDlg.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\Settings.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\StringMgr.h
# End Source File
# Begin Source File

SOURCE=.\TextDlg.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\ADVANCED_MO.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ADVANCED_N.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Background.act
# End Source File
# Begin Source File

SOURCE=.\res\Background.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CLICK.wav
# End Source File
# Begin Source File

SOURCE=.\res\DISPLAY_MO.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DISPLAY_N.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GETLATEST_MO.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GETLATEST_N.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HELP_MO.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HELP_N.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HORN.wav
# End Source File
# Begin Source File

SOURCE=.\res\LAUNCH.wav
# End Source File
# Begin Source File

SOURCE=.\res\MOUSEOVER.wav
# End Source File
# Begin Source File

SOURCE=.\res\PLAY_MO.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PLAY_N.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Psycho.ico
# End Source File
# Begin Source File

SOURCE=.\res\QUIT_MO.bmp
# End Source File
# Begin Source File

SOURCE=.\res\QUIT_N.bmp
# End Source File
# Begin Source File

SOURCE=.\res\UPDATES_MO.bmp
# End Source File
# Begin Source File

SOURCE=.\res\UPDATES_N.bmp
# End Source File
# End Group
# End Target
# End Project
