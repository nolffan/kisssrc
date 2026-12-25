@echo off
rem windows-run.bat -- start KISS Psycho Circus: The Nightmare Child (built
rem from source), with the command line of the launcher.
rem
rem   windows-run.bat [engine args...]
rem
rem For example: windows-run.bat ++screenwidth 1024 ++screenheight 768
rem The dedicated server is dedicated.exe (dedicated.txt).
setlocal
cd /d "%~dp0" || exit /b 1
if not exist PSYCHO.REZ (echo No PSYCHO.REZ here: this is not a complete game directory. & pause & exit /b 1)
if not exist Save mkdir Save
set "D=%~dp0"
set "D=%D:~0,-1%"
start "" client.exe -windowtitle "The Nightmare Child" -exedir "%D%" -rez "%D%\psycho.rez" -rez "%D%" -rez "%D%\KPCPatch.rez" ++RenderDll d3d.ren %*
