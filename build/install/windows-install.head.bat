@echo off
rem windows-install.bat -- install the game data from your KISS Psycho Circus disc.
rem
rem   Drop the image of the disc -- KISS Psycho Circus: The Nightmare Child,
rem   the Europe disc or the USA disc -- onto this file, or put it in this
rem   folder or the one above it and double-click this file. The files of the
rem   patches are in this archive: you need no patch. An image is a plain
rem   .iso, a raw .bin (or its .cue), or a .zip that holds the .bin; a .bin
rem   or .zip is first converted to a temporary .iso in this folder (0.7 GB,
rem   removed at the end).
rem
rem   windows-install.bat --prepare   prepares the retail files that you
rem                                   copied here yourself
rem   windows-install.bat --verify    checks the retail files here against
rem                                   RETAIL.sha256
rem
rem It checks the image's SHA-256, copies the game's data out of it into
rem this folder and checks every file it writes. Then it does what
rem --prepare and --verify do. Nothing is installed or run from the disc.
setlocal
set "KISSSRC_SELF=%~f0"
set "KISSSRC_PS1=%TEMP%\kiss-install-%RANDOM%%RANDOM%.ps1"
set "KISSSRC_MODE=install"
if /i "%~1"=="--prepare" set "KISSSRC_MODE=prepare"
if /i "%~1"=="--verify" set "KISSSRC_MODE=verify"
powershell -NoProfile -ExecutionPolicy Bypass -Command "$t=[IO.File]::ReadAllText($env:KISSSRC_SELF); $m='#'+'__KISS_PS__'; $a=$t.IndexOf($m); $b=$t.IndexOf($m,$a+1); [IO.File]::WriteAllText($env:KISSSRC_PS1,$t.Substring($a,$b-$a))"
if errorlevel 1 goto failed
if not "%KISSSRC_MODE%"=="install" goto mode
powershell -NoProfile -ExecutionPolicy Bypass -File "%KISSSRC_PS1%" "%~f0" %*
goto ran
:mode
powershell -NoProfile -ExecutionPolicy Bypass -File "%KISSSRC_PS1%" "%~f0"
:ran
set "KISSSRC_RC=%errorlevel%"
del "%KISSSRC_PS1%" 2>nul
pause
exit /b %KISSSRC_RC%
:failed
echo Could not start PowerShell.
pause
exit /b 1
