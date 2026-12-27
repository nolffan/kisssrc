# Microsoft Developer Studio Project File - Name="ObjectDLL" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# The project of object.lto. Retail has no project file for it: this one is
# made from that of ClientRes.

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=ObjectDLL - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "ObjectDLL.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "ObjectDLL.mak" CFG="ObjectDLL - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "ObjectDLL - Win32 Release" (based on\
 "Win32 (x86) Dynamic-Link Library")
!MESSAGE "ObjectDLL - Win32 Debug" (based on\
 "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "ObjectDLL - Win32 Release"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /c
# ADD CPP /nologo /MT /W3 /GX /O2 /I "." /I "..\Shared" /I "..\..\AppHeaders" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o NUL /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o NUL /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /machine:I386 /out:"Release/object.lto"

!ELSEIF  "$(CFG)" == "ObjectDLL - Win32 Debug"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /Zi /Od /I "." /I "..\Shared" /I "..\..\AppHeaders" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o NUL /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o NUL /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /debug /machine:I386 /out:"Debug/object.lto" /pdbtype:sept

!ENDIF 

# Begin Target

# Name "ObjectDLL - Win32 Release"
# Name "ObjectDLL - Win32 Debug"
# Begin Source File

SOURCE=..\..\AppHeaders\cpp_engineobjects_de.cpp
# End Source File
# Begin Source File

SOURCE=.\AIScript.cpp
# End Source File
# Begin Source File

SOURCE=.\AmmoItem.cpp
# End Source File
# Begin Source File

SOURCE=.\ArmorItem.cpp
# End Source File
# Begin Source File

SOURCE=.\Attractor.cpp
# End Source File
# Begin Source File

SOURCE=.\Barrel.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseClass.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseNightmareChild.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseProjectile.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseSpawner.cpp
# End Source File
# Begin Source File

SOURCE=.\Blood.cpp
# End Source File
# Begin Source File

SOURCE=.\BoilingTar.cpp
# End Source File
# Begin Source File

SOURCE=.\Boss.cpp
# End Source File
# Begin Source File

SOURCE=.\BossBlackwell.cpp
# End Source File
# Begin Source File

SOURCE=.\BossBlackwellMissile.cpp
# End Source File
# Begin Source File

SOURCE=.\BossEffectBattlePoint.cpp
# End Source File
# Begin Source File

SOURCE=.\BossNode.cpp
# End Source File
# Begin Source File

SOURCE=.\BossObstruction.cpp
# End Source File
# Begin Source File

SOURCE=.\BrainShot.cpp
# End Source File
# Begin Source File

SOURCE=.\CannonBall.cpp
# End Source File
# Begin Source File

SOURCE=.\CinematicPath.cpp
# End Source File
# Begin Source File

SOURCE=.\CinematicPoint.cpp
# End Source File
# Begin Source File

SOURCE=.\CinematicPointCamera.cpp
# End Source File
# Begin Source File

SOURCE=.\CitySquareFountain.cpp
# End Source File
# Begin Source File

SOURCE=.\ColdTar.cpp
# End Source File
# Begin Source File

SOURCE=.\ColdWater.cpp
# End Source File
# Begin Source File

SOURCE=.\Commands.cpp
# End Source File
# Begin Source File

SOURCE=.\Crate.cpp
# End Source File
# Begin Source File

SOURCE=.\CrystalBall.cpp
# End Source File
# Begin Source File

SOURCE=.\Debris.cpp
# End Source File
# Begin Source File

SOURCE=.\DebrisModels.cpp
# End Source File
# Begin Source File

SOURCE=.\Door.cpp
# End Source File
# Begin Source File

SOURCE=.\DoorRotating2WayVertical.cpp
# End Source File
# Begin Source File

SOURCE=.\DoorRotatingStayOpen.cpp
# End Source File
# Begin Source File

SOURCE=.\DoorRotatingStayOpenAxis.cpp
# End Source File
# Begin Source File

SOURCE=.\DoorSliding.cpp
# End Source File
# Begin Source File

SOURCE=.\DynamicLight.cpp
# End Source File
# Begin Source File

SOURCE=.\ElectrifiedWater.cpp
# End Source File
# Begin Source File

SOURCE=.\ExternalFloat.cpp
# End Source File
# Begin Source File

SOURCE=.\EyeTurret.cpp
# End Source File
# Begin Source File

SOURCE=.\FatGub.cpp
# End Source File
# Begin Source File

SOURCE=.\GasbagCloud.cpp
# End Source File
# Begin Source File

SOURCE=.\Headless.cpp
# End Source File
# Begin Source File

SOURCE=.\ItemCounts.cpp
# End Source File
# Begin Source File

SOURCE=.\JackInTheBox.cpp
# End Source File
# Begin Source File

SOURCE=.\JumpStart.cpp
# End Source File
# Begin Source File

SOURCE=.\JumpTarget.cpp
# End Source File
# Begin Source File

SOURCE=.\FerrisWheel.cpp
# End Source File
# Begin Source File

SOURCE=.\FlowingWater.cpp
# End Source File
# Begin Source File

SOURCE=.\Hellspore.cpp
# End Source File
# Begin Source File

SOURCE=.\Ladder.cpp
# End Source File
# Begin Source File

SOURCE=.\Lava.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\LevelStats.cpp
# End Source File
# Begin Source File

SOURCE=.\Leak.cpp
# End Source File
# Begin Source File

SOURCE=.\LeveleffectBatwing.cpp
# End Source File
# Begin Source File

SOURCE=.\LevelEffectLightning.cpp
# End Source File
# Begin Source File

SOURCE=.\LevelEffectQuestBox.cpp
# End Source File
# Begin Source File

SOURCE=.\LeveleffectTrain.cpp
# End Source File
# Begin Source File

SOURCE=.\LevelVars.cpp
# End Source File
# Begin Source File

SOURCE=.\LightFlare.cpp
# End Source File
# Begin Source File

SOURCE=.\MidTexture.cpp
# End Source File
# Begin Source File

SOURCE=.\Model.cpp
# End Source File
# Begin Source File

SOURCE=.\ModelDeco.cpp
# End Source File
# Begin Source File

SOURCE=.\MultiMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\MeaniePin.cpp
# End Source File
# Begin Source File

SOURCE=.\MonsterSpawner.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\MotionMath.cpp
# End Source File
# Begin Source File

SOURCE=.\ExitTrigger.cpp
# End Source File
# Begin Source File

SOURCE=.\GroupTrigger.cpp
# End Source File
# Begin Source File

SOURCE=.\MuzzleFlash.cpp
# End Source File
# Begin Source File

SOURCE=.\NightmareHead.cpp
# End Source File
# Begin Source File

SOURCE=.\NodeGraph.cpp
# End Source File
# Begin Source File

SOURCE=.\NodeLink.cpp
# End Source File
# Begin Source File

SOURCE=.\NodeVolume.cpp
# End Source File
# Begin Source File

SOURCE=.\NullObject.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ObjectCreate.cpp
# End Source File
# Begin Source File

SOURCE=.\ObjectGroup.cpp
# End Source File
# Begin Source File

SOURCE=.\PathTarget.cpp
# End Source File
# Begin Source File

SOURCE=.\PickupTrigger.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerAnims.cpp
# End Source File
# Begin Source File

SOURCE=.\ParticleEmitter.cpp
# End Source File
# Begin Source File

SOURCE=.\ParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=.\PortalBrush.cpp
# End Source File
# Begin Source File

SOURCE=.\PropReader.cpp
# End Source File
# Begin Source File

SOURCE=.\CacheList.cpp
# End Source File
# Begin Source File

SOURCE=.\ObjectMessage.cpp
# End Source File
# Begin Source File

SOURCE=.\Print.cpp
# End Source File
# Begin Source File

SOURCE=.\QuickSand.cpp
# End Source File
# Begin Source File

SOURCE=.\ClientData.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Random.cpp
# End Source File
# Begin Source File

SOURCE=.\RotatingCeilingFan.cpp
# End Source File
# Begin Source File

SOURCE=.\RotatingObject.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Rotation.cpp
# End Source File
# Begin Source File

SOURCE=.\SafeRef.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\SaveFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ScriptMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\ScriptState.cpp
# End Source File
# Begin Source File

SOURCE=.\ScriptObject.cpp
# End Source File
# Begin Source File

SOURCE=.\Slime.cpp
# End Source File
# Begin Source File

SOURCE=.\SoulSoup.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Sound.cpp
# End Source File
# Begin Source File

SOURCE=.\Spawner.cpp
# End Source File
# Begin Source File

SOURCE=.\StargraveGib.cpp
# End Source File
# Begin Source File

SOURCE=.\StarMine.cpp
# End Source File
# Begin Source File

SOURCE=.\SoundAmbient.cpp
# End Source File
# Begin Source File

SOURCE=.\SoundProfiles.cpp
# End Source File
# Begin Source File

SOURCE=.\Spark.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\StringTable.cpp
# End Source File
# Begin Source File

SOURCE=.\StumpFireball.cpp
# End Source File
# Begin Source File

SOURCE=.\Switch.cpp
# End Source File
# Begin Source File

SOURCE=.\SwitchRotating.cpp
# End Source File
# Begin Source File

SOURCE=.\SwitchSlide.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Timer.cpp
# End Source File
# Begin Source File

SOURCE=.\AnimState.cpp
# End Source File
# Begin Source File

SOURCE=.\CharMgr.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ExternalData.cpp
# End Source File
# Begin Source File

SOURCE=.\GameShell.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\IndexFile.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerCamera.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerObj.cpp
# End Source File
# Begin Source File

SOURCE=.\BoundingBox.cpp
# End Source File
# Begin Source File

SOURCE=.\ModelMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\DamageBars.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\GameInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\Gibs.cpp
# End Source File
# Begin Source File

SOURCE=.\SpriteEffects.cpp
# End Source File
# Begin Source File

SOURCE=.\Gib.cpp
# End Source File
# Begin Source File

SOURCE=.\SoundState.cpp
# End Source File
# Begin Source File

SOURCE=.\AxisRotation.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Curve.cpp
# End Source File
# Begin Source File

SOURCE=.\SurfaceSprite.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerInventory.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\Trace.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\TickCounter.cpp
# End Source File
# Begin Source File

SOURCE=.\GenericTarget.cpp
# End Source File
# Begin Source File

SOURCE=.\Grapple.cpp
# End Source File
# Begin Source File

SOURCE=.\DemoPlayerModel.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\WeaponData.cpp
# End Source File
# Begin Source File

SOURCE=.\ViewCone.cpp
# End Source File
# Begin Source File

SOURCE=.\SaveGameObject.cpp
# End Source File
# Begin Source File

SOURCE=.\ClientSFX.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerStart.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerCommands.cpp
# End Source File
# Begin Source File

SOURCE=.\ContainerTracker.cpp
# End Source File
# Begin Source File

SOURCE=.\TextUtil.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\PlayerSounds.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\SessionName.cpp
# End Source File
# Begin Source File

SOURCE=.\ServerShell.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseAI.cpp
# End Source File
# Begin Source File

SOURCE=.\Torch.cpp
# End Source File
# Begin Source File

SOURCE=.\TorchColored.cpp
# End Source File
# Begin Source File

SOURCE=.\TrainBounds.cpp
# End Source File
# Begin Source File

SOURCE=.\Trap.cpp
# End Source File
# Begin Source File

SOURCE=.\TrapSwinging.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerBrush.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushCinematic.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushDamage.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushDoor.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushGeneric.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushHellspore.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushSecret.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerCommand.cpp
# End Source File
# Begin Source File

SOURCE=.\TriggerTeleportStealth.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseStargrave.cpp
# End Source File
# Begin Source File

SOURCE=.\RechargeStation.cpp
# End Source File
# Begin Source File

SOURCE=.\Starburst.cpp
# End Source File
# Begin Source File

SOURCE=.\AIScript.h
# End Source File
# Begin Source File

SOURCE=.\Attractor.h
# End Source File
# Begin Source File

SOURCE=.\BallBuster.h
# End Source File
# Begin Source File

SOURCE=.\BaseNightmareChild.h
# End Source File
# Begin Source File

SOURCE=.\BaseProjectile.h
# End Source File
# Begin Source File

SOURCE=.\Boss.h
# End Source File
# Begin Source File

SOURCE=.\BossBlackwell.h
# End Source File
# Begin Source File

SOURCE=.\BossEffectBattlePoint.h
# End Source File
# Begin Source File

SOURCE=.\BossNode.h
# End Source File
# Begin Source File

SOURCE=.\BossObstruction.h
# End Source File
# Begin Source File

SOURCE=.\BrainShot.h
# End Source File
# Begin Source File

SOURCE=.\CannonBall.h
# End Source File
# Begin Source File

SOURCE=..\Shared\ContainerCodes.h
# End Source File
# Begin Source File

SOURCE=.\DoorSliding.h
# End Source File
# Begin Source File

SOURCE=.\ExitTrigger.h
# End Source File
# Begin Source File

SOURCE=.\EyeTurret.h
# End Source File
# Begin Source File

SOURCE=.\FatGub.h
# End Source File
# Begin Source File

SOURCE=.\FatLady.h
# End Source File
# Begin Source File

SOURCE=.\FormatString.h
# End Source File
# Begin Source File

SOURCE=.\Gasbag.h
# End Source File
# Begin Source File

SOURCE=.\GasbagCloud.h
# End Source File
# Begin Source File

SOURCE=.\GroupTrigger.h
# End Source File
# Begin Source File

SOURCE=.\Hellspore.h
# End Source File
# Begin Source File

SOURCE=.\Inventory.h
# End Source File
# Begin Source File

SOURCE=.\ItemTypes.h
# End Source File
# Begin Source File

SOURCE=.\JumpStart.h
# End Source File
# Begin Source File

SOURCE=.\MeaniePin.h
# End Source File
# Begin Source File

SOURCE=.\MotionMath.h
# End Source File
# Begin Source File

SOURCE=.\MuzzleFlash.h
# End Source File
# Begin Source File

SOURCE=.\NamedList.h
# End Source File
# Begin Source File

SOURCE=.\NightmareFetus.h
# End Source File
# Begin Source File

SOURCE=.\NightmareHead.h
# End Source File
# Begin Source File

SOURCE=.\NodeGraph.h
# End Source File
# Begin Source File

SOURCE=.\NodeLink.h
# End Source File
# Begin Source File

SOURCE=.\ObjectFlags.h
# End Source File
# Begin Source File

SOURCE=.\PlayerAnims.h
# End Source File
# Begin Source File

SOURCE=.\ResetList.h
# End Source File
# Begin Source File

SOURCE=.\ScriptCommands.h
# End Source File
# Begin Source File

SOURCE=.\ScriptMgr.h
# End Source File
# Begin Source File

SOURCE=.\SphereList.h
# End Source File
# Begin Source File

SOURCE=.\StargraveGib.h
# End Source File
# Begin Source File

SOURCE=.\StarMine.h
# End Source File
# Begin Source File

SOURCE=.\StrCopy.h
# End Source File
# Begin Source File

SOURCE=.\Stump.h
# End Source File
# Begin Source File

SOURCE=.\StumpFireball.h
# End Source File
# Begin Source File

SOURCE=.\Trace.h
# End Source File
# Begin Source File

SOURCE=.\TriggerBrush.h
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushCinematic.h
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushDamage.h
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushDoor.h
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushGeneric.h
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushHellspore.h
# End Source File
# Begin Source File

SOURCE=.\TriggerBrushSecret.h
# End Source File
# Begin Source File

SOURCE=.\TriggerCommand.h
# End Source File
# Begin Source File

SOURCE=.\TriggerTeleportStealth.h
# End Source File
# Begin Source File

SOURCE=.\BaseMonster.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseClass.h
# End Source File
# Begin Source File

SOURCE=.\MultiMgr.h
# End Source File
# Begin Source File

SOURCE=.\ObjectCreate.h
# End Source File
# Begin Source File

SOURCE=.\ObjectGroup.h
# End Source File
# Begin Source File

SOURCE=.\CacheList.h
# End Source File
# Begin Source File

SOURCE=.\ObjectMessage.h
# End Source File
# Begin Source File

SOURCE=.\Print.h
# End Source File
# Begin Source File

SOURCE=.\Random.h
# End Source File
# Begin Source File

SOURCE=.\Rotation.h
# End Source File
# Begin Source File

SOURCE=.\SafeRef.h
# End Source File
# Begin Source File

SOURCE=.\Sound.h
# End Source File
# Begin Source File

SOURCE=.\StringTable.h
# End Source File
# Begin Source File

SOURCE=.\TickCounter.h
# End Source File
# Begin Source File

SOURCE=.\Timer.h
# End Source File
# Begin Source File

SOURCE=.\VectorNorm.h
# End Source File
# Begin Source File

SOURCE=.\WeaponAttack.h
# End Source File
# Begin Source File

SOURCE=.\AnimState.h
# End Source File
# Begin Source File

SOURCE=.\CharMgr.h
# End Source File
# Begin Source File

SOURCE=.\ExternalData.h
# End Source File
# Begin Source File

SOURCE=.\IndexFile.h
# End Source File
# Begin Source File

SOURCE=.\PlayerCamera.h
# End Source File
# Begin Source File

SOURCE=.\PlayerObj.h
# End Source File
# Begin Source File

SOURCE=.\PickupItem.h
# End Source File
# Begin Source File

SOURCE=.\PropReader.h
# End Source File
# Begin Source File

SOURCE=.\SaveLoad.h
# End Source File
# Begin Source File

SOURCE=.\SessionName.h
# End Source File
# Begin Source File

SOURCE=.\ServerShell.h
# End Source File
# Begin Source File

SOURCE=.\MonsterAnims.h
# End Source File
# Begin Source File

SOURCE=.\AIGoal.h
# End Source File
# Begin Source File

SOURCE=.\Intersect.h
# End Source File
# Begin Source File

SOURCE=.\BaseAI.h
# End Source File
# Begin Source File

SOURCE=..\Shared\ItemTypes.cpp
# End Source File
# Begin Source File

SOURCE=.\PickupItem.cpp
# End Source File
# Begin Source File

# End Source File
# Begin Source File

SOURCE=.\WaterLeak.cpp
# End Source File
# Begin Source File

SOURCE=.\WaterMesh.cpp
# End Source File
# Begin Source File

SOURCE=.\WeaponItem.cpp
# End Source File
# Begin Source File

SOURCE=.\BossWalker.cpp
# End Source File
# Begin Source File

SOURCE=.\BossCharacterBlackwell.cpp
# End Source File
# Begin Source File

SOURCE=.\BossCathFatlady.cpp
# End Source File
# Begin Source File

SOURCE=.\BossFortunado.cpp
# End Source File
# Begin Source File

SOURCE=.\BossFortunadoEffects.cpp
# End Source File
# Begin Source File

SOURCE=.\Water.cpp
# End Source File
# Begin Source File

SOURCE=.\Window.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseStargrave.h
# End Source File
# Begin Source File

SOURCE=.\BossCommon.h
# End Source File
# Begin Source File

SOURCE=.\Damage.h
# End Source File
# Begin Source File

SOURCE=.\RechargeStation.h
# End Source File
# Begin Source File

SOURCE=.\Starburst.h
# End Source File
# Begin Source File

SOURCE=.\Stargrave.h
# End Source File
# Begin Source File

SOURCE=..\Shared\WeaponType.cpp
# End Source File
# Begin Source File

SOURCE=.\PlayerWeapon.cpp
# End Source File
# Begin Source File

# End Source File
# Begin Source File

SOURCE=.\BossMap24Unipsycho.cpp
# End Source File
# Begin Source File

SOURCE=.\ProjectileUni.cpp
# End Source File
# Begin Source File

SOURCE=.\BossCharacterTiberius.cpp
# End Source File
# Begin Source File

SOURCE=.\BossNightmare.cpp
# End Source File
# Begin Source File

SOURCE=.\BossTiberius.cpp
# End Source File
# Begin Source File

SOURCE=.\Stargrave.cpp
# End Source File
# Begin Source File

SOURCE=.\NightmareFetus.cpp
# End Source File
# Begin Source File

SOURCE=.\NightmareSpider.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseMonster.h
# End Source File
# Begin Source File

SOURCE=.\BaseSpawner.h
# End Source File
# Begin Source File

SOURCE=.\DeadList.h
# End Source File
# Begin Source File

SOURCE=.\Gibs.h
# End Source File
# Begin Source File

SOURCE=.\NodeVolume.h
# End Source File
# Begin Source File

SOURCE=.\ScriptState.h
# End Source File
# Begin Source File

SOURCE=.\Volume.cpp
# End Source File
# Begin Source File

SOURCE=.\BeastClaws.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\BeastClawsType.cpp
# End Source File
# Begin Source File

SOURCE=.\Fists.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\FistsType.cpp
# End Source File
# Begin Source File

SOURCE=.\Draco.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\DracoType.cpp
# End Source File
# Begin Source File

SOURCE=.\Galaxion.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\GalaxionType.cpp
# End Source File
# Begin Source File

SOURCE=.\MagmaCannon.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\MagmaCannonType.cpp
# End Source File
# Begin Source File

SOURCE=.\Punisher.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\PunisherType.cpp
# End Source File
# Begin Source File

SOURCE=.\ThornBlade.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ThornBladeType.cpp
# End Source File
# Begin Source File

SOURCE=.\Scourge.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ScourgeType.cpp
# End Source File
# Begin Source File

SOURCE=.\SpiritLance.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\SpiritLanceType.cpp
# End Source File
# Begin Source File

SOURCE=.\Stargaze.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\StargazeType.cpp
# End Source File
# Begin Source File

SOURCE=.\BossWalker.h
# End Source File
# Begin Source File

SOURCE=.\ObjectCalls.h
# End Source File
# Begin Source File

SOURCE=.\Barrel.h
# End Source File
# Begin Source File

SOURCE=.\BossCathFatlady.h
# End Source File
# Begin Source File

SOURCE=.\BossFortunado.h
# End Source File
# Begin Source File

SOURCE=.\CinematicPoint.h
# End Source File
# Begin Source File

SOURCE=.\SoundState.h
# End Source File
# Begin Source File

SOURCE=.\AmmoItem.h
# End Source File
# Begin Source File

SOURCE=.\ArmorItem.h
# End Source File
# Begin Source File

SOURCE=.\AxisRotation.h
# End Source File
# Begin Source File

SOURCE=.\Blood.h
# End Source File
# Begin Source File

SOURCE=.\BoilingTar.h
# End Source File
# Begin Source File

SOURCE=.\ClassName.h
# End Source File
# Begin Source File

SOURCE=.\ColdTar.h
# End Source File
# Begin Source File

SOURCE=.\ColdWater.h
# End Source File
# Begin Source File

SOURCE=.\Door.h
# End Source File
# Begin Source File

SOURCE=.\DoorRotating2WayVertical.h
# End Source File
# Begin Source File

SOURCE=.\DoorRotatingStayOpen.h
# End Source File
# Begin Source File

SOURCE=.\DoorRotatingStayOpenAxis.h
# End Source File
# Begin Source File

SOURCE=.\ElectrifiedWater.h
# End Source File
# Begin Source File

SOURCE=.\JackInTheBox.h
# End Source File
# Begin Source File

SOURCE=.\Ladder.h
# End Source File
# Begin Source File

SOURCE=.\Lava.h
# End Source File
# Begin Source File

SOURCE=.\LevelStats.h
# End Source File
# Begin Source File

SOURCE=.\LevelVars.h
# End Source File
# Begin Source File

SOURCE=.\ObjectPool.h
# End Source File
# Begin Source File

SOURCE=.\PickupTrigger.h
# End Source File
# Begin Source File

SOURCE=.\PolyGrid.h
# End Source File
# Begin Source File

SOURCE=.\QuickSand.h
# End Source File
# Begin Source File

SOURCE=.\RayCast.h
# End Source File
# Begin Source File

SOURCE=.\SaveFile.h
# End Source File
# Begin Source File

SOURCE=.\Slime.h
# End Source File
# Begin Source File

SOURCE=.\SoulSoup.h
# End Source File
# Begin Source File

SOURCE=.\Spawner.h
# End Source File
# Begin Source File

SOURCE=.\VecMath.h
# End Source File
# Begin Source File

SOURCE=.\Volume.h
# End Source File
# Begin Source File

SOURCE=.\Water.h
# End Source File
# Begin Source File

SOURCE=.\WeaponItem.h
# End Source File
# Begin Source File

SOURCE=.\WeaponType.h
# End Source File
# Begin Source File

SOURCE=.\BossMap24Unipsycho.h
# End Source File
# Begin Source File

SOURCE=.\ProjectileUni.h
# End Source File
# Begin Source File

SOURCE=.\BossNightmare.h
# End Source File
# Begin Source File

SOURCE=.\BossTiberius.h
# End Source File
# Begin Source File

SOURCE=.\Crate.h
# End Source File
# Begin Source File

SOURCE=.\Twister.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\TwisterType.cpp
# End Source File
# Begin Source File

SOURCE=.\WindBlade.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\WindBladeType.cpp
# End Source File
# Begin Source File

SOURCE=.\ZeroCannon.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ZeroCannonType.cpp
# End Source File
# Begin Source File

SOURCE=.\AcidBall.cpp
# End Source File
# Begin Source File

SOURCE=.\BossAI.h
# End Source File
# Begin Source File

SOURCE=.\NightmareSpider.h
# End Source File
# Begin Source File

SOURCE=.\ArachniClown.cpp
# End Source File
# Begin Source File

SOURCE=.\BallBuster.cpp
# End Source File
# Begin Source File

SOURCE=.\BladeDisc.cpp
# End Source File
# Begin Source File

SOURCE=.\BladeMaster.cpp
# End Source File
# Begin Source File

SOURCE=.\CameraCurve.cpp
# End Source File
# Begin Source File

SOURCE=.\CinematicCamera.cpp
# End Source File
# Begin Source File

SOURCE=.\CinematicEvent.cpp
# End Source File
# Begin Source File

SOURCE=.\CinematicScript.cpp
# End Source File
# Begin Source File

SOURCE=.\EventAmbientSound.cpp
# End Source File
# Begin Source File

SOURCE=.\EventBatwing.cpp
# End Source File
# Begin Source File

SOURCE=.\EventBossController.cpp
# End Source File
# Begin Source File

SOURCE=.\EventCameraFOV.cpp
# End Source File
# Begin Source File

SOURCE=.\EventCameraPath.cpp
# End Source File
# Begin Source File

SOURCE=.\EventCameraPos.cpp
# End Source File
# Begin Source File

SOURCE=.\EventDamageBrush.cpp
# End Source File
# Begin Source File

SOURCE=.\EventEarthquake.cpp
# End Source File
# Begin Source File

SOURCE=.\EventExplosion.cpp
# End Source File
# Begin Source File

SOURCE=.\EventFogFade.cpp
# End Source File
# Begin Source File

SOURCE=.\EventFountain.cpp
# End Source File
# Begin Source File

SOURCE=.\EventHellspore.cpp
# End Source File
# Begin Source File

SOURCE=.\EventHint.cpp
# End Source File
# Begin Source File

SOURCE=.\EventInventory.cpp
# End Source File
# Begin Source File

SOURCE=.\EventItem.cpp
# End Source File
# Begin Source File

SOURCE=.\EventLetterbox.cpp
# End Source File
# Begin Source File

SOURCE=.\EventLevelVar.cpp
# End Source File
# Begin Source File

SOURCE=.\EventLightning.cpp
# End Source File
# Begin Source File

SOURCE=.\EventModel.cpp
# End Source File
# Begin Source File

SOURCE=.\EventMonster.cpp
# End Source File
# Begin Source File

SOURCE=.\EventMovePlayer.cpp
# End Source File
# Begin Source File

SOURCE=.\EventMusic.cpp
# End Source File
# Begin Source File

SOURCE=.\EventNightmareChild.cpp
# End Source File
# Begin Source File

SOURCE=.\EventPlayer.cpp
# End Source File
# Begin Source File

SOURCE=.\EventScript.cpp
# End Source File
# Begin Source File

SOURCE=.\EventScriptObject.cpp
# End Source File
# Begin Source File

SOURCE=.\EventSound.cpp
# End Source File
# Begin Source File

SOURCE=.\EventStargrave.cpp
# End Source File
# Begin Source File

SOURCE=.\EventStreamSound.cpp
# End Source File
# Begin Source File

SOURCE=.\EventSwitch.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTorch.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTrigger.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTriggerGeneric.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTurnPlayer.cpp
# End Source File
# Begin Source File

SOURCE=.\EventUserInput.cpp
# End Source File
# Begin Source File

SOURCE=.\EventWater.cpp
# End Source File
# Begin Source File

SOURCE=.\EventWaterLeak.cpp
# End Source File
# Begin Source File

SOURCE=.\EventWindow.cpp
# End Source File
# Begin Source File

SOURCE=.\FatLady.cpp
# End Source File
# Begin Source File

SOURCE=.\Gasbag.cpp
# End Source File
# Begin Source File

SOURCE=.\Grinder.cpp
# End Source File
# Begin Source File

SOURCE=.\GroundPound.cpp
# End Source File
# Begin Source File

SOURCE=.\MeanieBeanie.cpp
# End Source File
# Begin Source File

SOURCE=.\ScriptCommands.cpp
# End Source File
# Begin Source File

SOURCE=.\Strongman.cpp
# End Source File
# Begin Source File

SOURCE=.\StrutterFire.cpp
# End Source File
# Begin Source File

SOURCE=.\StrutterIce.cpp
# End Source File
# Begin Source File

SOURCE=.\Stump.cpp
# End Source File
# Begin Source File

SOURCE=.\Tickler.cpp
# End Source File
# Begin Source File

SOURCE=.\Unipsycho.cpp
# End Source File
# Begin Source File

SOURCE=.\WorldProperties.cpp
# End Source File
# Begin Source File

SOURCE=.\WorldProperties.h
# End Source File
# Begin Source File

SOURCE=.\PathCurve.cpp
# End Source File
# Begin Source File

SOURCE=.\GibDetail.cpp
# End Source File
# Begin Source File

SOURCE=.\GibDetail.h
# End Source File
# Begin Source File

SOURCE=..\Shared\GameTables.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\MessageNames.cpp
# End Source File
# Begin Source File

SOURCE=..\Shared\ArmorModels.cpp
# End Source File
# Begin Source File

SOURCE=.\DeadList.cpp
# End Source File
# Begin Source File

SOURCE=.\ClientData.h
# End Source File
# Begin Source File

SOURCE=.\PolyGrid.cpp
# End Source File
# End Target
# End Project
