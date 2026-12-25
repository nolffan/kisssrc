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
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib winmm.lib /nologo /subsystem:windows /dll /machine:I386 /OPT:NOREF /out:"Release/cshell.dll"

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

SOURCE=.\AcidBall.cpp
# End Source File
# Begin Source File

SOURCE=.\AcidSplash.cpp
# End Source File
# Begin Source File

SOURCE=.\BarrelFlame.cpp
# End Source File
# Begin Source File

SOURCE=.\BatSwarm.cpp
# End Source File
# Begin Source File

SOURCE=.\BeamTrail.cpp
# End Source File
# Begin Source File

SOURCE=.\BlackwellFire.cpp
# End Source File
# Begin Source File

SOURCE=.\BladeCharge.cpp
# End Source File
# Begin Source File

SOURCE=.\BladeDisc.cpp
# End Source File
# Begin Source File

SOURCE=.\BloodSplat.cpp
# End Source File
# Begin Source File

SOURCE=.\BloodSpurt.cpp
# End Source File
# Begin Source File

SOURCE=.\Canvas.cpp
# End Source File
# Begin Source File

SOURCE=.\DeadBody.cpp
# End Source File
# Begin Source File

SOURCE=.\DebrisTable.cpp
# End Source File
# Begin Source File

SOURCE=.\Effect.cpp
# End Source File
# Begin Source File

SOURCE=.\Effect5b.cpp
# End Source File
# Begin Source File

SOURCE=.\EffectRemover.cpp
# End Source File
# Begin Source File

SOURCE=.\EmitTracker.cpp
# End Source File
# Begin Source File

SOURCE=.\EyeShot.cpp
# End Source File
# Begin Source File

SOURCE=.\FireBurst.cpp
# End Source File
# Begin Source File

SOURCE=.\FirePillar.cpp
# End Source File
# Begin Source File

SOURCE=.\FlameColumn.cpp
# End Source File
# Begin Source File

SOURCE=.\FlickerLight.cpp
# End Source File
# Begin Source File

SOURCE=.\FlowingWater.cpp
# End Source File
# Begin Source File

SOURCE=.\FlyingDebris.cpp
# End Source File
# Begin Source File

SOURCE=.\FlyingGib.cpp
# End Source File
# Begin Source File

SOURCE=.\FlyingSprite.cpp
# End Source File
# Begin Source File

SOURCE=.\FortunadoCloud.cpp
# End Source File
# Begin Source File

SOURCE=.\FountainFlow.cpp
# End Source File
# Begin Source File

SOURCE=.\GasJet.cpp
# End Source File
# Begin Source File

SOURCE=.\GibCloud.cpp
# End Source File
# Begin Source File

SOURCE=.\GibTrail.cpp
# End Source File
# Begin Source File

SOURCE=.\GibTrailSfx.cpp
# End Source File
# Begin Source File

SOURCE=.\GrinderBlast.cpp
# End Source File
# Begin Source File

SOURCE=.\GroundWave.cpp
# End Source File
# Begin Source File

SOURCE=.\GubSplat.cpp
# End Source File
# Begin Source File

SOURCE=.\HeartbeatSound.cpp
# End Source File
# Begin Source File

SOURCE=.\Leak.cpp
# End Source File
# Begin Source File

SOURCE=.\LightFlare.cpp
# End Source File
# Begin Source File

SOURCE=.\LightningEffect.cpp
# End Source File
# Begin Source File

SOURCE=.\LightningLine.cpp
# End Source File
# Begin Source File

SOURCE=.\LineMesh.cpp
# End Source File
# Begin Source File

SOURCE=.\LocalSound.cpp
# End Source File
# Begin Source File

SOURCE=.\MeanieBeanie.cpp
# End Source File
# Begin Source File

SOURCE=.\MeaniePin.cpp
# End Source File
# Begin Source File

SOURCE=.\ModelTurn.cpp
# End Source File
# Begin Source File

SOURCE=.\Motion.cpp
# End Source File
# Begin Source File

SOURCE=.\NightmareEye.cpp
# End Source File
# Begin Source File

SOURCE=.\NodeSphere.cpp
# End Source File
# Begin Source File

SOURCE=.\NodeSprite.cpp
# End Source File
# Begin Source File

SOURCE=.\NullEffect.cpp
# End Source File
# Begin Source File

SOURCE=.\Particle.cpp
# End Source File
# Begin Source File

SOURCE=.\ParticleEmitter.cpp
# End Source File
# Begin Source File

SOURCE=.\ParticleSpawn.cpp
# End Source File
# Begin Source File

SOURCE=.\ParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=.\PickupItem.cpp
# End Source File
# Begin Source File

SOURCE=.\PlasmaBall.cpp
# End Source File
# Begin Source File

SOURCE=.\PlasmaSphere.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerSound.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerViewSfx.cpp
# End Source File
# Begin Source File

SOURCE=.\PolyGrid.cpp
# End Source File
# Begin Source File

SOURCE=.\PowerUp.cpp
# End Source File
# Begin Source File

SOURCE=.\RailBeam.cpp
# End Source File
# Begin Source File

SOURCE=.\SfxMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\ShakeEffect.cpp
# End Source File
# Begin Source File

SOURCE=.\ShatterGlass.cpp
# End Source File
# Begin Source File

SOURCE=.\SparkShower.cpp
# End Source File
# Begin Source File

SOURCE=.\SpawnSphere.cpp
# End Source File
# Begin Source File

SOURCE=.\SphereBlast.cpp
# End Source File
# Begin Source File

SOURCE=.\StrutterBeam.cpp
# End Source File
# Begin Source File

SOURCE=.\StumpTrail.cpp
# End Source File
# Begin Source File

SOURCE=.\TiberiusWhip.cpp
# End Source File
# Begin Source File

SOURCE=.\TicklerHead.cpp
# End Source File
# Begin Source File

SOURCE=.\TicklerShot.cpp
# End Source File
# Begin Source File

SOURCE=.\TorchFire.cpp
# End Source File
# Begin Source File

SOURCE=.\TrainFire.cpp
# End Source File
# Begin Source File

SOURCE=.\UniBoss.cpp
# End Source File
# Begin Source File

SOURCE=.\UnicycleFire.cpp
# End Source File
# Begin Source File

SOURCE=.\UnipsychoBall.cpp
# End Source File
# Begin Source File

SOURCE=.\UnipsychoBurst.cpp
# End Source File
# Begin Source File

SOURCE=.\UniRider.cpp
# End Source File
# Begin Source File

SOURCE=.\VelocityTracker.cpp
# End Source File
# Begin Source File

SOURCE=.\Visual.cpp
# End Source File
# Begin Source File

SOURCE=.\WallMark.cpp
# End Source File
# Begin Source File

SOURCE=.\WaterLeak.cpp
# End Source File
# Begin Source File

SOURCE=.\PlasmaExplosion.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerRespawn.cpp
# End Source File
# Begin Source File

SOURCE=.\FlashEffect.cpp
# End Source File
# Begin Source File

SOURCE=.\OrbitTrail.cpp
# End Source File
# Begin Source File

SOURCE=.\Explosion.cpp
# End Source File
# Begin Source File

SOURCE=.\SceneMove.cpp
# End Source File
# Begin Source File

SOURCE=.\HudInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\HudInventory.cpp
# End Source File
# Begin Source File

SOURCE=.\HudMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\HudItems.cpp
# End Source File
# Begin Source File

SOURCE=.\HudItem.cpp
# End Source File
# Begin Source File

SOURCE=.\HudView.cpp
# End Source File
# Begin Source File

SOURCE=.\WeaponMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\ShotMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\DracoShot.cpp
# End Source File
# Begin Source File

SOURCE=.\ZeroCannonShot.cpp
# End Source File
# Begin Source File

SOURCE=.\WindBladeShot.cpp
# End Source File
# Begin Source File

SOURCE=.\TwisterShot.cpp
# End Source File
# Begin Source File

SOURCE=.\ThornBladeWeapon.cpp
# End Source File
# Begin Source File

SOURCE=.\StargazeShot.cpp
# End Source File
# Begin Source File

SOURCE=.\SpiritLanceShot.cpp
# End Source File
# Begin Source File

SOURCE=.\ScourgeShot.cpp
# End Source File
# Begin Source File

SOURCE=.\PunisherWeapon.cpp
# End Source File
# Begin Source File

SOURCE=.\MagmaCannonShot.cpp
# End Source File
# Begin Source File

SOURCE=.\BeastClaws.cpp
# End Source File
# Begin Source File

SOURCE=.\Ribbon.cpp
# End Source File
# Begin Source File

SOURCE=.\GalaxionShot.cpp
# End Source File
# Begin Source File

SOURCE=.\Fists.cpp
# End Source File
# Begin Source File

SOURCE=.\ClientWeapon.cpp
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

SOURCE=..\Shared\ArmorModels.cpp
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

SOURCE=.\Settings.cpp
# End Source File
# Begin Source File

SOURCE=.\FogMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\ContainerEffects.cpp
# End Source File
# Begin Source File

SOURCE=.\DisplayMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\Crosshair.cpp
# End Source File
# Begin Source File

SOURCE=.\Projection.cpp
# End Source File
# Begin Source File

SOURCE=.\Matrix.cpp
# End Source File
# Begin Source File

SOURCE=.\CameraStates.cpp
# End Source File
# Begin Source File

SOURCE=.\EyeDrop.cpp
# End Source File
# Begin Source File

SOURCE=.\HeadBob.cpp
# End Source File
# Begin Source File

SOURCE=.\InputLock.cpp
# End Source File
# Begin Source File

SOURCE=.\MouseLook.cpp
# End Source File
# Begin Source File

SOURCE=.\MoveMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\TrigTable.cpp
# End Source File
# Begin Source File

SOURCE=.\ViewSize.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\PlayerSounds.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\MessageNames.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionNames.cpp
# End Source File
# Begin Source File

SOURCE=.\ConsoleCommands.cpp
# End Source File
# Begin Source File

SOURCE=.\BitmapFont.cpp
# End Source File
# Begin Source File

SOURCE=.\FontFile.cpp
# End Source File
# Begin Source File

SOURCE=.\KeyNames.cpp
# End Source File
# Begin Source File

SOURCE=.\ScreenMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\Screen.cpp
# End Source File
# Begin Source File

SOURCE=.\IntermissionScreen.cpp
# End Source File
# Begin Source File

SOURCE=.\ConnectScreen.cpp
# End Source File
# Begin Source File

SOURCE=.\PauseScreen.cpp
# End Source File
# Begin Source File

SOURCE=.\ScoreScreen.cpp
# End Source File
# Begin Source File

SOURCE=.\PauseTextScreen.cpp
# End Source File
# Begin Source File

SOURCE=.\LoadingScreen.cpp
# End Source File
# Begin Source File

SOURCE=.\PolyStrip.cpp
# End Source File
# Begin Source File

SOURCE=.\StripSphere.cpp
# End Source File
# Begin Source File

SOURCE=.\ColorCurve.cpp
# End Source File
# Begin Source File

SOURCE=.\WheelTracker.cpp
# End Source File
# Begin Source File

SOURCE=.\CameraSway.cpp
# End Source File
# Begin Source File

SOURCE=.\BouncingObject.cpp
# End Source File
# Begin Source File

SOURCE=.\MovingObject.cpp
# End Source File
# Begin Source File

SOURCE=.\ClientInventory.cpp
# End Source File
# Begin Source File

SOURCE=.\MapErrors.cpp
# End Source File
# Begin Source File

SOURCE=.\MonsterHealth.cpp
# End Source File
# Begin Source File

SOURCE=.\ClientObject.cpp
# End Source File
# Begin Source File

SOURCE=.\ClientData.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerView.cpp
# End Source File
# Begin Source File

SOURCE=.\NetClient.cpp
# End Source File
# Begin Source File

SOURCE=.\MusicPlayer.cpp

!IF  "$(CFG)" == "ClientShellDLL - Win32 Release"

# ADD CPP /Od

!ELSEIF  "$(CFG)" == "ClientShellDLL - Win32 Debug"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MusicLoader.cpp
# End Source File
# Begin Source File

SOURCE=.\MusicMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\Joystick.cpp
# End Source File
# Begin Source File

SOURCE=.\WorldNames.cpp
# End Source File
# Begin Source File

SOURCE=.\ScreenText.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\GameInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\SoundStart.cpp
# End Source File
# Begin Source File

SOURCE=.\Interval.cpp
# End Source File
# Begin Source File

SOURCE=.\ObjectCache.cpp
# End Source File
# Begin Source File

SOURCE=.\PamphletViewer.cpp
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
