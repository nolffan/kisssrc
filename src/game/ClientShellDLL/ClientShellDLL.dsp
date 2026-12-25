# Microsoft Developer Studio Project File - Name="ClientShellDLL" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# The project of cshell.dll. Retail has no project file for it: this one is
# made from that of ObjectDLL.

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=ClientShellDLL - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "ClientShellDLL.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "ClientShellDLL.mak" CFG="ClientShellDLL - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "ClientShellDLL - Win32 Release" (based on\
 "Win32 (x86) Dynamic-Link Library")
!MESSAGE "ClientShellDLL - Win32 Debug" (based on\
 "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "ClientShellDLL - Win32 Release"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "CLIENTSHELL" /c
# ADD CPP /nologo /MT /W3 /GX /O2 /I "." /I "..\Shared" /I "..\..\AppHeaders" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "CLIENTSHELL" /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o NUL /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o NUL /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib winmm.lib /nologo /subsystem:windows /dll /machine:I386 /FORCE:UNRESOLVED /out:"Release/cshell.dll"

!ELSEIF  "$(CFG)" == "ClientShellDLL - Win32 Debug"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "CLIENTSHELL" /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /Zi /Od /I "." /I "..\Shared" /I "..\..\AppHeaders" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "CLIENTSHELL" /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o NUL /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o NUL /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib winmm.lib /nologo /subsystem:windows /dll /debug /machine:I386 /out:"Debug/cshell.dll" /pdbtype:sept

!ENDIF 

# Begin Target

# Name "ClientShellDLL - Win32 Release"
# Name "ClientShellDLL - Win32 Debug"
# Begin Source File

SOURCE=.\ClientShell.cpp
# End Source File
# Begin Source File

SOURCE=.\ClientUtil.cpp
# End Source File
# Begin Source File

SOURCE=.\KeyBindings.cpp
# End Source File
# Begin Source File

SOURCE=.\MainMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\Menu.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuButton.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuCheckBox.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuControl.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuCursor.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuDialog.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuEditBox.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\MouseCamera.cpp
# End Source File
# Begin Source File

SOURCE=.\RotatingCamera.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ExternalData.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\GameTables.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\IndexFile.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\LevelStats.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\MotionMath.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Random.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\SaveFile.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\SessionName.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\StringTable.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\TickCounter.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Timer.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\WeaponData.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Trace.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\WeaponType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ItemTypes.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Rotation.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ObjectCreate.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Sound.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Curve.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\BeastClawsType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\DracoType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\FistsType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\GalaxionType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\MagmaCannonType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\PunisherType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ScourgeType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\SpiritLanceType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\StargazeType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ThornBladeType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\TwisterType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\WindBladeType.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ZeroCannonType.cpp
# End Source File
# Begin Source File

SOURCE=.\GameMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\JoinMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\MultiplayerMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\PreferencesMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\SetupMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\ViewMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuSlider.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuOptionList.cpp
# End Source File
# Begin Source File

SOURCE=.\GameOptionsMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\ViolenceMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\WeaponOptionsMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\InterfaceMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\DetailMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\SoundMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionNames.cpp
# End Source File
# Begin Source File

SOURCE=.\MouseMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\JoystickMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\HostMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\MessageWindow.cpp
# End Source File
# Begin Source File

SOURCE=.\SceneLight.cpp
# End Source File
# Begin Source File

SOURCE=.\SceneLights.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuListBox.cpp
# End Source File
# Begin Source File

SOURCE=.\JoinTcpMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\NewGameMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\UserMapsMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\TitleMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\SaveGameMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\LoadGameMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\KeysMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\KeysListBox.cpp
# End Source File
# Begin Source File

SOURCE=.\DisplayMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\Lightning.cpp
# End Source File
# Begin Source File

SOURCE=.\StarField.cpp
# End Source File
# Begin Source File

SOURCE=.\CreditsMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\CharacterModels.cpp
# End Source File
# Begin Source File

SOURCE=.\CharacterMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\ChangeCharacterMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\StatsPage.cpp
# End Source File
# Begin Source File

SOURCE=.\IntermissionMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\WeaponEffect.cpp
# End Source File
# Begin Source File

SOURCE=.\WeaponEffects.cpp
# End Source File
# End Target
# End Project
