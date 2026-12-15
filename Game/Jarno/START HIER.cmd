@echo off
setlocal
cd /d "%~dp0"
if not exist "Bestanden\Game\Jarno\Start.ps1" (
  echo Pak eerst de hele ZIP uit en open START HIER opnieuw.
  pause
  exit /b 1
)
if "%~1"=="" (
  powershell.exe -NoProfile -STA -ExecutionPolicy Bypass -File "%~dp0Bestanden\Game\Jarno\Start.ps1"
) else (
  powershell.exe -NoProfile -STA -ExecutionPolicy Bypass -File "%~dp0Bestanden\Game\Jarno\Start.ps1" -ChosenProject "%~f1"
)
if errorlevel 1 (
  echo Lees de melding hierboven. De uitgepakte map bevat het testverslag UITSLAG.txt.
  pause
  exit /b 1
)
